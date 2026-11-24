"""Verify the guarded native integration against a downloaded upstream fixture."""
import argparse
import difflib
import json
from pathlib import Path
import shutil
import tempfile

from apply import HERE, apply


def verify(source, patch_path):
    with tempfile.TemporaryDirectory(prefix='duckstation-identity-') as temporary:
        target = Path(temporary)
        manifest = json.loads((HERE / 'upstream.json').read_text())
        for name in manifest['sha256_lf']:
            (target / name).parent.mkdir(parents=True, exist_ok=True)
            shutil.copyfile(source / name, target / name)
        original, modified = apply(target, check=True)
        assert not (target / 'src/core/mcp_window_identity.h').exists()
        assert all((target / name).read_text(encoding='utf-8') == text for name, text in original.items())
        apply(target)
        assert all((target / name).read_text(encoding='utf-8') == text for name, text in modified.items())
        try:
            apply(target)
        except ValueError:
            pass
        else:
            raise AssertionError('Second application must refuse changed source')
        # Check that a conflict in the final input leaves the first input intact.
        for name, text in original.items():
            (target / name).write_text(text, encoding='utf-8')
        conflict = target / 'src/duckstation-qt/mainwindow.cpp'
        conflict.write_text(conflict.read_text(encoding='utf-8') + '// another client edit\n', encoding='utf-8')
        first = target / 'src/core/mcp_server.cpp'
        before = first.read_bytes()
        try:
            apply(target)
        except ValueError:
            pass
        else:
            raise AssertionError('Divergent upstream must be rejected')
        assert first.read_bytes() == before

    mcp = modified['src/core/mcp_server.cpp']
    start = mcp.index('static constexpr const char TOOLS_JSON[] = R"json(') + len('static constexpr const char TOOLS_JSON[] = R"json(')
    end = mcp.index(')json";', start)
    tools = json.loads(mcp[start:end].replace(')json" R"json(', ''))['tools']
    identities = [tool for tool in tools if tool['name'] == 'mcp_identity']
    assert len(identities) == 1
    assert identities[0]['inputSchema']['properties']['action']['enum'] == ['get', 'set', 'clear']
    assert mcp.index('s_window_identity.Start(port') > mcp.index('if (!s_mcp_listen_socket)')
    assert 's_window_identity.Stop();' in mcp
    diff = ''.join(''.join(difflib.unified_diff(
        original.get(name, '').splitlines(keepends=True), text.splitlines(keepends=True),
        fromfile='a/' + name if name in original else '/dev/null', tofile='b/' + name))
        for name, text in modified.items())
    patch_path.parent.mkdir(parents=True, exist_ok=True)
    patch_path.write_text(diff, encoding='utf-8', newline='\n')
    print('Source hashes, dry run, application, repeat/conflict refusal and MCP tool JSON passed')
    print(f'Wrote {patch_path}')


if __name__ == '__main__':
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('--upstream', required=True, type=Path)
    parser.add_argument('--patch', type=Path, default=HERE / 'window-identity.patch')
    args = parser.parse_args()
    verify(args.upstream, args.patch)
