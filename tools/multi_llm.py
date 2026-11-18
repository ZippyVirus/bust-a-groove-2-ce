"""Local coordination for cooperating CE clients. See docs/MULTI_LLM_WORKFLOW.md."""
import argparse
from contextlib import contextmanager
from datetime import datetime, timezone
import json
import os
from pathlib import Path
import re
import subprocess
import sys


def git(root, *args):
    return subprocess.check_output(['git', '-C', str(root), *args], text=True).strip()


def common_dir(root):
    p = Path(git(root, 'rev-parse', '--git-common-dir'))
    return (p if p.is_absolute() else Path(root)/p).resolve()


def key(value):
    if not re.fullmatch(r'[a-z0-9][a-z0-9_-]{0,63}', value):
        raise ValueError('IDs must be lowercase letters, digits, hyphens or underscores')
    return value


@contextmanager
def exclusive(root, name):
    """OS lock shared by every worktree; process exit releases it automatically."""
    folder = common_dir(root)/'bag2ce-coordination'
    folder.mkdir(exist_ok=True)
    with (folder/(key(name)+'.lock')).open('a+b') as f:
        f.seek(0, 2)
        if f.tell() == 0:
            f.write(b'0'); f.flush()
        f.seek(0)
        try:
            if os.name == 'nt':
                import msvcrt
                msvcrt.locking(f.fileno(), msvcrt.LK_NBLCK, 1)
            else:
                import fcntl
                fcntl.flock(f, fcntl.LOCK_EX | fcntl.LOCK_NB)
        except OSError as e:
            raise RuntimeError(f'{name} is busy; do not remove the lock file') from e
        try:
            yield
        finally:
            f.seek(0)
            if os.name == 'nt':
                msvcrt.locking(f.fileno(), msvcrt.LK_UNLCK, 1)
            else:
                fcntl.flock(f, fcntl.LOCK_UN)


def isolated_build_scope(project, argv):
    """'-<worktree>' when a ce_build.py run cannot touch shared state, else '' (the shared locks).

    2026-11-18: an isolated worktree build used to wait on the shared 'ghidra' and 'build' locks although it
    reads only its own checkout's export and writes only its own folders. It is isolated when all hold:
    the command is 'build' with --out outside the shared candidate; the checkout is a linked worktree, not
    the primary checkout; its BAG2_build/generated is a real folder (not a link into another checkout); and
    BAG2CE_MAIN names this checkout (so helpers such as tools/pinky_env.py write here). Anything else,
    including every publish, keeps the shared locks. Studio transactions are unaffected: they still take
    'ghidra' through `multi_llm.py run --resource ghidra`."""
    project = Path(project).resolve()
    args = list(argv)
    if not args or args[0] != 'build' or '--out' not in args:
        return ''
    try:
        out = Path(args[args.index('--out') + 1])
    except IndexError:
        return ''
    out = (out if out.is_absolute() else project / out).resolve()
    shared = (project / 'BAG2_build' / 'candidate').resolve()
    primary = common_dir(project).parent.resolve()
    generated = project / 'BAG2_build' / 'generated'
    main = os.environ.get('BAG2CE_MAIN')
    if (out == shared or shared in out.parents or project == primary or not generated.is_dir()
            or generated.is_symlink() or generated.resolve() != generated.absolute()
            or not main or Path(main).resolve() != project):
        return ''
    return '-' + re.sub(r'[^a-z0-9_-]', '-', project.name.lower())[:48]


def save(path, data):
    tmp = path.with_suffix('.tmp')
    tmp.write_text(json.dumps(data, indent=2)+'\n', encoding='utf-8')
    os.replace(tmp, path)


PROTECTED = ('patches/ghidra/', 'BAG2_ghidra/', 'extracted/', 'roms/')


def integrate(root, path, batch):
    if not batch['sealed'] or not all(t['status']=='ready' for t in batch['tasks'].values()):
        print('Waiting for a sealed batch with every task ready.')
        return
    if batch['status'] != 'collecting':
        print('Integration already attempted: '+batch['status'])
        return
    # Never resolve a Studio export as a textual JSON merge.
    for task in batch['tasks'].values():
        names = git(root, 'diff', '--name-only', batch['base'], task['commit']).splitlines()
        if any(n.startswith(PROTECTED) for n in names):
            batch['status'] = 'needs_studio_reconciliation'
            save(path, batch)
            raise RuntimeError('Protected Studio/disc changes require guarded reconciliation; no merges started')
    checkout = common_dir(root)/'bag2ce-integration'/batch['id']
    checkout.parent.mkdir(exist_ok=True)
    branch = 'codex/integrate-'+batch['id']
    git(root, 'worktree', 'add', '-b', branch, str(checkout), batch['base'])
    batch.update(status='integrating', checkout=str(checkout), branch=branch)
    save(path, batch)
    try:
        for name, task in batch['tasks'].items():
            git(checkout, 'merge', '--no-edit', '--no-ff', task['commit'])
            task['merged'] = True
            save(path, batch)
    except subprocess.CalledProcessError:
        # Abort only our own merge; retain the checkout and all completed merges.
        if (Path(git(checkout, 'rev-parse', '--absolute-git-dir'))/'MERGE_HEAD').exists():
            git(checkout, 'merge', '--abort')
        batch['status'] = 'conflict'
        save(path, batch)
        raise RuntimeError('Merge conflict. Preserved integration checkout; resolve deliberately before resuming.')
    batch.update(status='awaiting_validation', integration_commit=git(checkout, 'rev-parse', 'HEAD'))
    save(path, batch)
    print('Source commits merged at '+str(checkout)+'. Combined Studio/build/runtime validation is still required.')


def main():
    p = argparse.ArgumentParser(description=__doc__)
    p.add_argument('--root', type=Path, default=Path(__file__).resolve().parents[1])
    sub = p.add_subparsers(dest='action', required=True)
    q = sub.add_parser('init'); q.add_argument('batch'); q.add_argument('--base', required=True)
    q = sub.add_parser('register'); q.add_argument('batch'); q.add_argument('task'); q.add_argument('--worktree', type=Path, required=True)
    for action in ('seal', 'status', 'integrate'):
        q = sub.add_parser(action); q.add_argument('batch')
    q = sub.add_parser('ready'); q.add_argument('batch'); q.add_argument('task'); q.add_argument('--evidence', required=True); q.add_argument('--integrate', action='store_true')
    q = sub.add_parser('run'); q.add_argument('--resource', required=True); q.add_argument('command', nargs=argparse.REMAINDER)
    a = p.parse_args(); root = a.root.resolve()
    if a.action == 'run':
        command = a.command[1:] if a.command[:1] == ['--'] else a.command
        if not command: p.error('run needs a command after --')
        with exclusive(root, a.resource):
            raise SystemExit(subprocess.call(command, cwd=root))
    folder = common_dir(root)/'bag2ce-coordination'
    folder.mkdir(exist_ok=True)
    path = folder/(key(a.batch)+'.json')
    with exclusive(root, 'registry'):
        if a.action == 'init':
            if path.exists(): raise ValueError('Batch already exists')
            batch = dict(id=a.batch, base=git(root, 'rev-parse', a.base+'^{commit}'),
                         sealed=False, status='collecting', tasks={})
        else:
            batch = json.loads(path.read_text(encoding='utf-8'))
        if a.action == 'register':
            if batch['sealed']: raise ValueError('Batch is sealed')
            name = key(a.task)
            if name in batch['tasks']: raise ValueError('Task already registered')
            worktree = a.worktree.resolve()
            if common_dir(worktree) != common_dir(root): raise ValueError('Different repository')
            if any(Path(t['worktree']).resolve() == worktree for t in batch['tasks'].values()):
                raise ValueError('Each task needs a separate worktree')
            batch['tasks'][name] = dict(worktree=str(worktree), status='working')
        if a.action == 'seal':
            if not batch['tasks']: raise ValueError('Cannot seal an empty batch')
            batch['sealed'] = True
        if a.action == 'ready':
            task = batch['tasks'][a.task]; worktree = task['worktree']
            if batch['status'] != 'collecting': raise ValueError('Integration already started')
            if git(worktree, 'status', '--porcelain'): raise ValueError('Task worktree must be clean and committed')
            commit = git(worktree, 'rev-parse', 'HEAD')
            git(root, 'merge-base', '--is-ancestor', batch['base'], commit)
            evidence = a.evidence.replace('\\', '/')
            if evidence.startswith('/') or '..' in evidence.split('/') or ':' in evidence:
                raise ValueError('Evidence must be a committed repository-relative path')
            if not git(worktree, 'show', commit+':'+evidence): raise ValueError('Empty evidence')
            task.update(status='ready', commit=commit, evidence=evidence,
                        completed_utc=datetime.now(timezone.utc).isoformat())
        if a.action != 'status': save(path, batch)
        if a.action == 'integrate' or a.action == 'ready' and a.integrate:
            integrate(root, path, batch)
        print(json.dumps(batch, indent=2))


if __name__ == '__main__':
    main()
