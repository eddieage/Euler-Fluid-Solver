# Build the project from any PowerShell window.
#   .\build.ps1                 build (release)
#   .\build.ps1 -Test           build, then run the tests
#   .\build.ps1 -Run            build, then run the program
#   .\build.ps1 -Config debug   build the debug version
param(
  [ValidateSet("release", "debug")] [string]$Config = "release",
  [switch]$Test,
  [switch]$Run
)

# Load the Visual Studio tools (compiler, CMake, Ninja) if this window does not have them yet.
if (-not (Get-Command cl.exe -ErrorAction SilentlyContinue)) {
  $installer = "${env:ProgramFiles(x86)}\Microsoft Visual Studio\Installer"
  $vs = & "$installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath
  if (-not $vs) { throw "Visual Studio with the C++ tools was not found." }
  $env:PATH = "$installer;$env:PATH"
  Import-Module "$vs\Common7\Tools\Microsoft.VisualStudio.DevShell.dll"
  Enter-VsDevShell -VsInstallPath $vs -SkipAutomaticLocation -DevCmdArguments "-arch=x64 -host_arch=x64" | Out-Null
}

Push-Location $PSScriptRoot
try {
  cmake --preset $Config            # 1. configure: read CMakeLists.txt, prepare build\<config>
  if ($LASTEXITCODE) { exit $LASTEXITCODE }
  cmake --build --preset $Config    # 2. compile what changed
  if ($LASTEXITCODE) { exit $LASTEXITCODE }
  if ($Test) { ctest --preset $Config; if ($LASTEXITCODE) { exit $LASTEXITCODE } }
  if ($Run) { & ".\build\$Config\euler.exe"; exit $LASTEXITCODE }
} finally { Pop-Location }
