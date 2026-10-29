@powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0qwen.ps1" status %*
@if "%~1"=="" pause
