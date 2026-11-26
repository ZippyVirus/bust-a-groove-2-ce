"""Refuse to drive an emulator that is not ours (NEW CE tool, 2026-11-25).

DuckStation folders get copied between sessions together with their settings.ini, so two sessions can end up with
the same MCP port. Before connecting, check that the process listening on the port runs from the expected folder.
Found the hard way: a copy of ds_module_slot_20261123 (port 2471) became another session's emulator.

    from emu_guard import require_own
    require_own(2472, r'C:\\workspace\\ds_module_slot_b_20261125')
"""
import subprocess
from pathlib import Path

DEFAULT_PORT = 2472
DEFAULT_DIR = r'C:\workspace\ds_module_slot_b_20261125'


def listener_path(port):
    ps = ('$c = Get-NetTCPConnection -State Listen -LocalPort %d -ErrorAction SilentlyContinue | Select-Object -First 1;'
          'if ($c) { (Get-CimInstance Win32_Process -Filter "ProcessId=$($c.OwningProcess)").ExecutablePath }') % port
    out = subprocess.run(['powershell', '-NoProfile', '-Command', ps], capture_output=True, text=True, timeout=30)
    return out.stdout.strip() or None


def require_own(port, folder):
    path = listener_path(port)
    if not path:
        raise SystemExit(f'emu_guard: nothing listens on port {port}; start {folder}\\duckstation-qt-x64-ReleaseLTCG.exe')
    if Path(path).resolve().parent != Path(folder).resolve():
        raise SystemExit(f'emu_guard: port {port} belongs to {path}, not {folder}: another session\'s emulator. '
                         'Do not drive it; give your own copy a free MCPServerPort.')
    return path
