# NEW (2026-11-14): cold-boot matrix for the giant Robo-Z rule on the task DuckStation (MCP 2412).
# Each case: stop emulation, delete the resume state, run one mode, file its results/log/screenshots under its name.
param([string[]]$Cases)
$py = 'C:/Users/NinSe/AppData/Local/Python/pythoncore-3.14-64/python.exe'
$here = 'C:/workspace/candidate-build-20261112/notes/candidate_20261115_robo_giant/runtime'
$env:BAG2CE_CANDIDATE = 'C:\Bust a Groove 2 CE\BAG2_build\candidate'
Set-Location $here
foreach ($case in $Cases) {
    $parts = $case.Split(' ')
    $name = ($parts -join '_')
    & $py -c "import os,sys; os.environ['DUCKSTATION_MCP_URL']='http://127.0.0.1:2412/mcp'; sys.path.insert(0,'../../gaso_port/runtime'); import drv`ntry: drv.call('shutdown_system')`nexcept Exception: pass" 2>$null
    Remove-Item -LiteralPath 'C:\workspace\ds_robo_giant\savestates\SLUS-01159_resume.sav' -ErrorAction SilentlyContinue
    & $py robo_rt.py @parts *> "run_$name.log"
    $mode = $parts[0]
    if (Test-Path "$($mode)_results.json") { Move-Item "$($mode)_results.json" "$($name)_results.json" -Force }
    New-Item -ItemType Directory -Force "shots/$name" | Out-Null
    Get-ChildItem "shots/$($mode)_*.png" -ErrorAction SilentlyContinue | Move-Item -Destination "shots/$name" -Force
    $summary = Get-Content "run_$name.log" | Select-String -Pattern '^PASS|^FAIL|ALL PASS|FAILED|Error' | ForEach-Object { $_.Line.Substring(0, [Math]::Min(160, $_.Line.Length)) }
    "== $name"; $summary
}
