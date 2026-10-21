@powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0qwen.ps1" start %*
@if "%~1"=="" pause
