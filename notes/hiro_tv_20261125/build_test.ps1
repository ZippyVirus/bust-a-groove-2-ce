# Hiro (1G) stage TV stripe fix: isolated test build (NEW CE task script, 2026-11-25; from the Columbo (1G) script).
# Isolated BAG2_build in this worktree; output BAG2_build/tests/hiro_tv. One hard timeout around the whole build;
# progress lines; CRLF mirror applied for the receipts and restored afterwards (never commit while mirrored).
param([int]$TimeoutMinutes = 100)
$ErrorActionPreference = 'Stop'
$root = 'C:\workspace\hiro-tv-20261125'
$py = 'C:\Users\NinSe\AppData\Local\Python\pythoncore-3.14-64\python.exe'
Set-Location $root
$log = Join-Path $root 'notes\hiro_tv_20261125\build_test.log'
"[$(Get-Date -Format s)] mirror apply" | Out-File -FilePath $log -Encoding utf8
& $py notes\versus_cpu_20261120\tools\crlf_mirror.py apply 2>&1 | Out-File -FilePath $log -Append -Encoding utf8
$job = Start-Job -ScriptBlock {
    param($root, $py)
    Set-Location $root
    $env:BAG2CE_MAIN = $root
    $env:BAG2_MIPS_BIN = 'C:\Bust a Groove 2 CE\tools\toolchains\psn00bsdk-0.24\bin'
    $env:PYTHONUNBUFFERED = '1'
    & $py tools\ce_build.py build --experiment community --out BAG2_build\tests\hiro_tv 2>&1
} -ArgumentList $root, $py
"[$(Get-Date -Format s)] build job $($job.Id) started" | Out-File -FilePath $log -Append -Encoding utf8
$deadline = (Get-Date).AddMinutes($TimeoutMinutes)
while ($job.State -eq 'Running' -and (Get-Date) -lt $deadline) {
    Start-Sleep -Seconds 20
    Receive-Job $job | Out-File -FilePath $log -Append -Encoding utf8
}
if ($job.State -eq 'Running') { Stop-Job $job; "[$(Get-Date -Format s)] TIMEOUT" | Out-File -FilePath $log -Append -Encoding utf8 }
Receive-Job $job | Out-File -FilePath $log -Append -Encoding utf8
"[$(Get-Date -Format s)] job state $($job.State); mirror restore" | Out-File -FilePath $log -Append -Encoding utf8
& $py notes\versus_cpu_20261120\tools\crlf_mirror.py restore 2>&1 | Out-File -FilePath $log -Append -Encoding utf8
"[$(Get-Date -Format s)] done" | Out-File -FilePath $log -Append -Encoding utf8
