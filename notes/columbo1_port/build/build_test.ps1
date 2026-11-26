# Columbo (1G) test build (NEW CE task script, 2026-11-25). Isolated BAG2_build in this worktree; output
# BAG2_build/tests/columbo1. One hard timeout around the whole build; progress lines; CRLF mirror applied for the
# receipts and restored afterwards (never commit while mirrored).
param([int]$TimeoutMinutes = 90, [switch]$ImportC)
$ErrorActionPreference = 'Stop'
$root = 'C:\workspace\columbo1-port-20261125'
$py = 'C:\Users\NinSe\AppData\Local\Python\pythoncore-3.14-64\python.exe'
Set-Location $root
$log = Join-Path $root 'notes\columbo1_port\build\build_test.log'
"[$(Get-Date -Format s)] mirror apply" | Tee-Object -FilePath $log
& $py notes\versus_cpu_20261120\tools\crlf_mirror.py apply 2>&1 | Tee-Object -FilePath $log -Append
if ($ImportC) {
    # Studio C (select_pool.c, 2026-11-25): compile the plan and import it offline into this checkout's edits.json
    # (notes/arcade_songs_20261118/c_import_offline.py); the live Studio import stays an integration step.
    $env:BAG2CE_MAIN = $root
    $env:BAG2_MIPS_BIN = 'C:\Bust a Groove 2 CE\tools\toolchains\psn00bsdk-0.24\bin'
    "[$(Get-Date -Format s)] ce_c compile + offline import" | Tee-Object -FilePath $log -Append
    & $py -W ignore tools\ce_c.py compile 2>&1 | Select-Object -Last 2 | Tee-Object -FilePath $log -Append
    & $py -W ignore notes\arcade_songs_20261118\c_import_offline.py 2>&1 | Tee-Object -FilePath $log -Append
}
$job = Start-Job -ScriptBlock {
    param($root, $py)
    Set-Location $root
    $env:BAG2CE_MAIN = $root
    $env:BAG2_MIPS_BIN = 'C:\Bust a Groove 2 CE\tools\toolchains\psn00bsdk-0.24\bin'
    $env:PYTHONUNBUFFERED = '1'
    & $py tools\ce_build.py build --experiment community --out BAG2_build\tests\columbo1 2>&1
} -ArgumentList $root, $py
"[$(Get-Date -Format s)] build job $($job.Id) started" | Tee-Object -FilePath $log -Append
$deadline = (Get-Date).AddMinutes($TimeoutMinutes)
while ($job.State -eq 'Running' -and (Get-Date) -lt $deadline) {
    Start-Sleep -Seconds 20
    Receive-Job $job | Tee-Object -FilePath $log -Append | Select-Object -Last 3
}
if ($job.State -eq 'Running') { Stop-Job $job; "[$(Get-Date -Format s)] TIMEOUT" | Tee-Object -FilePath $log -Append }
Receive-Job $job | Tee-Object -FilePath $log -Append | Select-Object -Last 40
"[$(Get-Date -Format s)] job state $($job.State); mirror restore" | Tee-Object -FilePath $log -Append
& $py notes\versus_cpu_20261120\tools\crlf_mirror.py restore 2>&1 | Tee-Object -FilePath $log -Append
