. "$PSScriptRoot/common.ps1"
Need npm "Install Node.js 22.6 or later."
$python = "backend/.venv/Scripts/python.exe"
$engine = "build/Release/twistcube.exe", "build/twistcube.exe" | Where-Object { Test-Path $_ }
if (-not $engine -or -not (Test-Path $python) -or -not (Test-Path frontend/node_modules)) { throw "Setup is incomplete. Run .\scripts\setup.ps1 first." }
$api = Start-Process -PassThru -NoNewWindow -WorkingDirectory backend -FilePath (Resolve-Path $python).Path -ArgumentList "-m", "uvicorn", "app.main:app", "--port", "8000"
try {
  Start-Sleep -Seconds 3
  if ($api.HasExited) { throw "The backend stopped during startup. Read the error above; port 8000 may be in use." }
  npm --prefix frontend run dev
} finally { if (-not $api.HasExited) { Stop-Process -Id $api.Id } }
