# Isolated build of the combat tip for the ending check (NEW CE helper, 2026-11-25). Run from the worktree root.
param([string]$Out = 'combat-tip')
$ErrorActionPreference = 'Continue'
$env:BAG2CE_MAIN = (Get-Location).Path
$log = 'notes/combat_ending_check_20261125'
python notes/combat_rebalance_20261117/tools/crlf_mirror.py apply
try {
    $t0 = Get-Date
    "[$(Get-Date -Format HH:mm:ss)] build -> $Out"
    python tools/ce_build.py build --experiment community --out "BAG2_build/tests/$Out" *> "$log/logs_build_$Out.log"
    "[$(Get-Date -Format HH:mm:ss)] exit $LASTEXITCODE after $((Get-Date) - $t0)"
} finally {
    python notes/combat_rebalance_20261117/tools/crlf_mirror.py restore
}
