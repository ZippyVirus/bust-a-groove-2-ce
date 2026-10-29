@powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0qwen.ps1" stop %*
@if "%~1"=="" pause
