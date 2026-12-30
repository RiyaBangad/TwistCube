. "$PSScriptRoot/common.ps1"
Check-Tools
Run { cmake -S . -B build }
Run { cmake --build build --config Release }
if (-not (Test-Path backend/.venv/Scripts/python.exe)) { Run { python -m venv backend/.venv } }
Run { backend/.venv/Scripts/python.exe -m pip install -r backend/requirements.txt }
Run { npm --prefix frontend install }
Write-Host "Setup complete. Run .\scripts\start.ps1"
