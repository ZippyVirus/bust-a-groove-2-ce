# Control the headless Qwen research worker (tools\ollama\qwen_worker.py). See notes\qwen_queue\README.md.
#   qwen start [mine] [fast] [--quiet]  start Ollama + the worker; "mine" = research on its own when the queue is empty
#   qwen stop [now]            finish the current job (default) or abort it now, stop the worker, free the GPU
#   qwen status                running?, current job, queue, last results, VRAM
#   qwen reload                reload worker code after its current job; keep model and flags
#   qwen queue <addr|file>...  add functions to research
#   qwen watch | dashboard     live output window | status page http://127.0.0.1:8090
param([Parameter(Position = 0)][string]$Command = "status", [Parameter(ValueFromRemainingArguments)][string[]]$Rest)

$Root = Resolve-Path (Join-Path $PSScriptRoot "..\..")
$Q = Join-Path $Root "notes\qwen_queue"
$Out = Join-Path $Root "notes\qwen_out"
$Worker = Join-Path $PSScriptRoot "qwen_worker.py"
foreach ($d in "inbox", "working", "done", "failed") { New-Item -ItemType Directory -Force (Join-Path $Q $d) | Out-Null }

function Get-WorkerProcess {
    $lock = Join-Path $Q "worker.lock"
    if (-not (Test-Path $lock)) { return $null }
    $p = Get-Process -Id ([int](Get-Content $lock)) -ErrorAction SilentlyContinue
    if ($p -and $p.ProcessName -like "python*") { return $p }
    return $null
}

function Set-Flag($name, [bool]$on) {
    $f = Join-Path $Q $name
    if ($on) { Set-Content $f "" } elseif (Test-Path $f) { Remove-Item $f }
}

function Stop-Models {
    try { (Invoke-RestMethod http://127.0.0.1:11434/api/ps -TimeoutSec 10).models | ForEach-Object { ollama stop $_.name | Out-Null } } catch {}
}

switch ($Command.ToLower()) {
    "start" {
        if (-not (Get-Process ollama -ErrorAction SilentlyContinue)) {
            Write-Host "Starting Ollama..."
            Start-Process (Join-Path $env:LOCALAPPDATA "Programs\Ollama\ollama app.exe") -ArgumentList "--hide"
            Start-Sleep 8
        }
        Set-Flag "PAUSE" $false
        Set-Flag "MINE" ($Rest -contains "mine")
        Set-Flag "FAST" ($Rest -contains "fast")
        if ($Rest -contains "fast") { Write-Host "Fast model (58 GPU layers): close games and other GPU-heavy apps first." }
        if (Get-WorkerProcess) { Write-Host "Worker already running; settings updated." }
        else {
            Start-Process pythonw -ArgumentList "-I", "`"$Worker`"" -WorkingDirectory $PSScriptRoot -WindowStyle Hidden
            Start-Sleep 3
            if (Get-WorkerProcess) { Write-Host "Worker started." } else { Write-Host "Worker did not start; see $Q\worker.log" }
        }
        $mode = if ($Rest -contains "mine") { "queue + mining" } else { "queue only" }
        Write-Host "Mode: $mode. Results: $Out\INDEX.md   Dashboard: http://127.0.0.1:8090"
        if (-not ($Rest -contains "--quiet")) { & $PSCommandPath watch }
    }
    "watch" {
        $live = Join-Path $Out "live\current.log"
        New-Item -ItemType Directory -Force (Split-Path $live) | Out-Null
        if (-not (Test-Path $live)) { Set-Content $live "Waiting for the first job..." }
        $cmd = "`$Host.UI.RawUI.WindowTitle = 'Qwen Live'; Get-Content -LiteralPath '$live' -Wait -Tail 80 -Encoding UTF8"
        Start-Process powershell -ArgumentList "-NoProfile", "-NoExit", "-Command", $cmd
        Write-Host "Opened the Qwen Live window (closing it does not stop Qwen)."
    }
    "dashboard" { Start-Process "http://127.0.0.1:8090" }
    "reload" {
        $p = Get-WorkerProcess
        if (-not $p) { throw "Worker is stopped. Use 'qwen start' or 'qwen start mine'." }
        $taskQwenExecutable = $p.Path
        if (-not $taskQwenExecutable) { throw "Could not determine the worker's Python executable." }
        $taskQwenOwnedPause = -not (Test-Path (Join-Path $Q "PAUSE"))
        if ($taskQwenOwnedPause) { Set-Flag "PAUSE" $true }
        try {
            if (Get-ChildItem (Join-Path $Q "working") -Filter *.json) {
                Write-Host "Waiting for the current job before reloading worker code..."
                while (Get-ChildItem (Join-Path $Q "working") -Filter *.json) { Start-Sleep 2 }
            }
            Stop-Process -Id $p.Id -Force -ErrorAction Stop
            Wait-Process -Id $p.Id -Timeout 10 -ErrorAction SilentlyContinue
            Remove-Item -LiteralPath (Join-Path $Q "worker.lock") -ErrorAction SilentlyContinue
            Start-Process -FilePath $taskQwenExecutable -ArgumentList "-I", "`"$Worker`"" -WorkingDirectory $PSScriptRoot -WindowStyle Hidden
            Start-Sleep 3
            if (-not (Get-WorkerProcess)) { throw "Worker reload failed; see notes/qwen_queue/worker.log." }
            Write-Host "Worker reloaded. Loaded model and mining/model-selection flags preserved."
        } finally {
            if ($taskQwenOwnedPause) { Set-Flag "PAUSE" $false }
        }
    }
    "stop" {
        $p = Get-WorkerProcess
        if ($p -and -not ($Rest -contains "now") -and (Get-ChildItem (Join-Path $Q "working") -Filter *.json)) {
            Set-Flag "PAUSE" $true
            Write-Host "Letting the current job finish (use 'qwen stop now' to abort it)..."
            while (Get-ChildItem (Join-Path $Q "working") -Filter *.json) { Start-Sleep 10 }
        }
        if ($p) { Stop-Process -Id $p.Id -Force; Write-Host "Worker stopped." } else { Write-Host "Worker was not running." }
        Get-ChildItem (Join-Path $Q "working") -Filter *.json | ForEach-Object { Move-Item $_.FullName (Join-Path $Q "inbox") -Force; Write-Host "Requeued $($_.Name)" }
        Remove-Item (Join-Path $Q "worker.lock") -ErrorAction SilentlyContinue
        $live = Join-Path $Out "live\current.log"
        if (Test-Path $live) { Add-Content $live "`n`n=== Qwen stopped $(Get-Date -Format 'yyyy-MM-dd HH:mm:ss') (qwen stop). Start it again with 'qwen start' or 'qwen start mine'. ===" -Encoding UTF8 }
        Set-Flag "PAUSE" $false
        Stop-Models
        Start-Sleep 3
        Write-Host ("Model unloaded. RTX VRAM in use: " + (nvidia-smi --query-gpu=memory.used --format=csv,noheader))
    }
    "status" {
        $p = Get-WorkerProcess
        Write-Host ("Worker:  " + $(if ($p) { "running (pid $($p.Id))" } else { "stopped" }))
        $flags = "PAUSE", "MINE", "FAST", "SAFE" | Where-Object { Test-Path (Join-Path $Q $_) }
        Write-Host ("Flags:   " + $(if ($flags) { $flags -join ", " } else { "none (queue only, model picked by free VRAM)" }))
        Get-ChildItem (Join-Path $Q "working") -Filter *.json | ForEach-Object {
            $job = Get-Content $_.FullName -Raw | ConvertFrom-Json
            Write-Host ("Current: {0} for {1:N0} min" -f $job.addr, ((Get-Date) - $_.LastWriteTime).TotalMinutes)
        }
        Write-Host ("Queue:   {0} waiting, {1} failed" -f @(Get-ChildItem (Join-Path $Q "inbox") -Filter *.json).Count, @(Get-ChildItem (Join-Path $Q "failed") -Filter *.json).Count)
        $index = Join-Path $Out "INDEX.md"
        if (Test-Path $index) { Write-Host "Last results:"; Get-Content $index | Select-String '^\| 0x' | Select-Object -Last 5 | ForEach-Object { Write-Host "  $($_.Line)" } }
        Write-Host ("VRAM:    " + (nvidia-smi --query-gpu=memory.used,memory.total --format=csv,noheader))
        try { (Invoke-RestMethod http://127.0.0.1:11434/api/ps -TimeoutSec 5).models | ForEach-Object { Write-Host "Loaded:  $($_.name)" } } catch { Write-Host "Ollama:  not reachable" }
    }
    "queue" {
        foreach ($item in $Rest) {
            if (Test-Path $item) { Copy-Item $item (Join-Path $Q "inbox"); Write-Host "Queued file $item"; continue }
            if ($item -notmatch '^(0x)?[0-9a-fA-F]{8}$') { Write-Host "Skipped '$item' (not an 8-digit hex address or a file)"; continue }
            $addr = "0x" + ($item -replace '^0x', '').ToUpper()
            $name = "q_{0}_{1}.json" -f ($addr.Substring(2)), (Get-Date -Format "yyyyMMddHHmmss")
            (@{ addr = $addr } | ConvertTo-Json -Compress) | Set-Content -Encoding ascii (Join-Path $Q "inbox\$name")
            Write-Host "Queued $addr"
        }
        if (-not (Get-WorkerProcess)) { Write-Host "Note: the worker is stopped; run 'qwen start' to process the queue." }
    }
    default { Get-Content $PSCommandPath | Select-Object -Skip 1 -First 5 | ForEach-Object { Write-Host ($_ -replace '^# ?', '') } }
}
