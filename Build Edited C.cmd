@echo off
cd /d "%~dp0"
powershell.exe -NoProfile -Command "$cePython = (Get-Content -LiteralPath 'BAG2_build/generated/ghidra/workspace.json' -Raw | ConvertFrom-Json).python; & $cePython 'tools/ce_c.py' 'build'; exit $LASTEXITCODE"
if errorlevel 1 pause
