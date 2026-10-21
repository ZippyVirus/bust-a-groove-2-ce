# Registers the "BAG2 Qwen worker" scheduled task: starts tools\ollama\qwen_worker.py hidden (pythonw) at
# logon for the current user, below-normal priority, restarting every minute (up to 999 times) if it stops.
# Remove it with: Unregister-ScheduledTask -TaskName "BAG2 Qwen worker" -Confirm:$false
$worker = Join-Path $PSScriptRoot "qwen_worker.py"
$pythonw = Join-Path (Split-Path (Get-Command python).Source) "pythonw.exe"
if (-not (Test-Path $pythonw)) { $pythonw = (Get-Command pythonw).Source }
$action = New-ScheduledTaskAction -Execute $pythonw -Argument "-I `"$worker`"" -WorkingDirectory $PSScriptRoot
$trigger = New-ScheduledTaskTrigger -AtLogOn -User $env:USERNAME
$settings = New-ScheduledTaskSettingsSet -AllowStartIfOnBatteries -DontStopIfGoingOnBatteries `
    -ExecutionTimeLimit ([TimeSpan]::Zero) -RestartCount 999 -RestartInterval (New-TimeSpan -Minutes 1) `
    -Priority 7 -MultipleInstances IgnoreNew
Register-ScheduledTask -TaskName "BAG2 Qwen worker" -Action $action -Trigger $trigger -Settings $settings `
    -Description "Headless Qwen decompile queue for Bust a Groove 2 CE (notes\qwen_queue\README.md)" -Force | Out-Null
Start-ScheduledTask -TaskName "BAG2 Qwen worker"
Get-ScheduledTask -TaskName "BAG2 Qwen worker" | Select-Object TaskName, State
