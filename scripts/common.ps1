$ErrorActionPreference = "Stop"
Set-Location (Join-Path $PSScriptRoot "..")
function Run([scriptblock]$c) { & $c; if ($LASTEXITCODE -ne 0) { throw "Command failed (exit $LASTEXITCODE): $c" } }
function Need($name, $hint) { if (-not (Get-Command $name -ErrorAction SilentlyContinue)) { throw "$name was not found. $hint Then open a new terminal." } }
function Check-Tools {
  Need cmake "Install CMake and the Visual Studio C++ Build Tools (Desktop development with C++)."
  Need python "Install Python 3.9 to 3.13 and select 'Add to PATH'."
  Need node "Install Node.js 22.6 or later."
  Need npm "Reinstall Node.js."
  & python -c "import sys; sys.exit(0 if (3,9) <= sys.version_info[:2] <= (3,13) else 1)"
  if ($LASTEXITCODE -ne 0) { throw "Python 3.9 to 3.13 is required (the pinned packages do not support other versions)." }
  $v = [version]((& node -v).TrimStart("v").Split("-")[0])
  if ($v -lt [version]"22.6.0") { throw "Node.js 22.6 or later is required; found $v." }
}
