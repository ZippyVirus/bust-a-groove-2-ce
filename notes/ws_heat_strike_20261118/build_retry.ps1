# Rebuild the test image, retrying while another session holds the shared Studio lock.
$W = Split-Path (Split-Path $PSScriptRoot)
Set-Location $W
$env:BAG2CE_MAIN = $W; $env:BAG2_MIPS_BIN = "$W\tools\toolchains\psn00bsdk-0.24\bin"
$log = "notes/ws_heat_strike_20261118/$($args[0]).log"
for ($i = 0; $i -lt 40; $i++) {
    python tools/ce_build.py build --experiment community --out BAG2_build/tests/ws-heat-strike *> $log
    $code = $LASTEXITCODE
    if ($code -eq 0 -or -not (Select-String -Path $log -Pattern 'ghidra is busy' -Quiet)) { break }
    Start-Sleep -Seconds 60
}
"exit $code attempts $($i + 1)" | Out-File -Append -Encoding ascii $log
