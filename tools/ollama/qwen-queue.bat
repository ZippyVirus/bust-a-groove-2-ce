@powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0qwen.ps1" queue %*
@if "%~1"=="" pause
