# Run one columbo_rt.py mode with a hard timeout (NEW CE task script, 2026-11-25).
#   powershell -File run_rt.ps1 <mode> [extra] [-TimeoutMinutes N]
param([string]$Mode, [string]$Extra = '', [int]$TimeoutMinutes = 12, [string]$Script = 'columbo_rt.py', [string]$Image = 'C:\workspace\columbo1-port-20261125\BAG2_build\tests\columbo1')
$root = 'C:\workspace\columbo1-port-20261125'
$here = Join-Path $root 'notes\columbo1_port\runtime'
$py = 'C:\Users\NinSe\AppData\Local\Python\pythoncore-3.14-64\python.exe'
$log = Join-Path $here ("run_" + [IO.Path]::GetFileNameWithoutExtension($Script) + "_$Mode.log")
$job = Start-Job -ScriptBlock {
    param($root, $here, $py, $Mode, $Extra, $Script, $Image)
    Set-Location $here
    $env:BAG2CE_MAIN = $root
    $env:BAG2CE_CANDIDATE = $Image
    $env:COLUMBO1_MCP_URL = 'http://127.0.0.1:2481/mcp'
    $env:PYTHONUNBUFFERED = '1'
    if ($Extra) { & $py $Script $Mode $Extra 2>&1 } else { & $py $Script $Mode 2>&1 }
} -ArgumentList $root, $here, $py, $Mode, $Extra, $Script, $Image
$deadline = (Get-Date).AddMinutes($TimeoutMinutes)
$quiet = Get-Date
while ($job.State -eq 'Running' -and (Get-Date) -lt $deadline) {
    Start-Sleep -Seconds 5
    $out = Receive-Job $job
    if ($out) { $out | Out-File -FilePath $log -Append -Encoding utf8; $quiet = Get-Date }
    elseif (((Get-Date) - $quiet).TotalSeconds -gt 120) { 'NO OUTPUT FOR 120 s' | Out-File $log -Append -Encoding utf8; $quiet = Get-Date }
}
if ($job.State -eq 'Running') { Stop-Job $job; 'TIMEOUT' | Out-File $log -Append -Encoding utf8 }
Receive-Job $job | Out-File -FilePath $log -Append -Encoding utf8
Get-Content $log | Select-String -Pattern '^(PASS|FAIL|ALL PASS|FAILED|TIMEOUT|Traceback|NO OUTPUT)|Error' | Select-Object -Last 40
