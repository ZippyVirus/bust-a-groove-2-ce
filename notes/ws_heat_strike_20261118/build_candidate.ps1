# Candidate build from this worktree into BAG2_build/tests/<out>, retrying while another session holds the shared Studio lock.
$W = Split-Path (Split-Path $PSScriptRoot)
Set-Location $W
$out = $args[0]
$log = "notes/ws_heat_strike_20261118/$out.log"
for ($i = 0; $i -lt 40; $i++) {
    python tools/ce_build.py build --experiment community --out "BAG2_build/tests/$out" *> $log
    $code = $LASTEXITCODE
    if ($code -eq 0 -or -not (Select-String -Path $log -Pattern 'ghidra is busy' -Quiet)) { break }
    Start-Sleep -Seconds 60
}
"exit $code attempts $($i + 1)" | Out-File -Append -Encoding ascii $log
