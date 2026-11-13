# Wait for the shared ghidra lock (another session may hold it), then import the timing HUD into
# Studio, export, restore foreign components, and build a test image. Usage:
#   powershell -File import_and_build.ps1 <out dir under BAG2_build/tests> <log name>
param([string]$Out, [string]$Log)
$py = 'C:\Users\NinSe\AppData\Local\Python\pythoncore-3.14-64\python.exe'
Set-Location C:\workspace\song-title-20261112
for ($i = 0; $i -lt 240; $i++) {
    $o = & $py tools\multi_llm.py run --resource ghidra -- $py notes\song_title_20261112\studio_apply.py 2>&1 | Out-String
    if ($o -notmatch 'ghidra is busy') { break }
    Start-Sleep 30
}
$o | Select-String -Pattern 'changes|restored|Traceback|Error' | ForEach-Object { $_.Line }
if ($o -match 'Traceback') { exit 2 }
for ($i = 0; $i -lt 240; $i++) {
    & $py tools\ce_build.py build --experiment community --out "BAG2_build/tests/$Out" *> "notes\song_title_20261112\$Log"
    $code = $LASTEXITCODE
    if (-not (Select-String -Path "notes\song_title_20261112\$Log" -Pattern 'is busy; do not remove' -Quiet)) { break }
    Start-Sleep 30
}
"build exit $code"
Get-Content "notes\song_title_20261112\$Log" -Tail 2
exit $code
