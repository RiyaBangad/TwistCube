. "$PSScriptRoot/common.ps1"
Check-Tools
if (-not (Test-Path backend/.venv/Scripts/python.exe)) { throw "Run .\scripts\setup.ps1 first." }
Run { cmake --build build --config Release }
Run { ctest --test-dir build -C Release --output-on-failure }
Push-Location backend
try { Run { .venv/Scripts/python.exe -m pytest } } finally { Pop-Location }
Run { npm --prefix frontend test }
Run { npm --prefix frontend run build }
