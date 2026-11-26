# For the CI's Windows job (.gitlab-ci.yml): the Python that packaging/build_windows.py is run with, and that the
# Windows package carries. Prints the path of its python.exe.
#
#     $python = & packaging/ci_python.ps1
#     packaging/ci_python.ps1 -VerifyOnly     downloads the installer and checks it, and installs nothing
#                                             (prints the installer's path): to try this script anywhere
#
# It is python.org's Python of one version: its installer is downloaded into build/package/dl (which the job
# keeps from run to run), checked against the SHA-256 written here, and run without questions for this user only,
# into build/package/python-VERSION; nothing is added to the PATH. A `python` that is on the PATH and is that
# version already is taken as it is.
#
# The SHA-256 is of the file python.org serves, whose MD5 is the one python.org's release page gives
# (https://www.python.org/downloads/release/python-31210/). To move to another version, change both.
param([switch]$VerifyOnly)
$ErrorActionPreference = "Stop"
$version = "3.12.10"
$sha256 = "67b5635e80ea51072b87941312d00ec8927c4db9ba18938f7ad2d27b328b95fb"

$found = if ($VerifyOnly) { $null } else { Get-Command python -ErrorAction SilentlyContinue }
if ($found) {
    try { $have = "$(& $found.Source --version 2>$null)" } catch { $have = "" }
    if ($have -eq "Python $version") {
        return $found.Source
    }
}
$root = Split-Path -Parent $PSScriptRoot
$downloads = Join-Path $root "build\package\dl"
$target = Join-Path $root "build\package\python-$version"
$python = Join-Path $target "python.exe"
if ($VerifyOnly -or -not (Test-Path $python)) {
    New-Item -ItemType Directory -Force $downloads | Out-Null
    $installer = Join-Path $downloads "python-$version-amd64.exe"
    if (-not (Test-Path $installer)) {
        $ProgressPreference = "SilentlyContinue"
        Invoke-WebRequest -UseBasicParsing -UserAgent "sw1port-packaging" -OutFile $installer `
            -Uri "https://www.python.org/ftp/python/$version/python-$version-amd64.exe"
    }
    $hash = (Get-FileHash -Algorithm SHA256 $installer).Hash.ToLower()
    if ($hash -ne $sha256) {
        throw "ci_python.ps1: $installer is not the file expected (SHA-256 $hash, wanted $sha256): delete it to download it again"
    }
    if ($VerifyOnly) {
        return $installer
    }
    $arguments = "/quiet", "InstallAllUsers=0", "TargetDir=`"$target`"", "PrependPath=0", "Include_launcher=0",
                 "Include_test=0", "Include_doc=0", "Shortcuts=0", "AssociateFiles=0"
    $process = Start-Process -FilePath $installer -ArgumentList $arguments -Wait -PassThru
    if ($process.ExitCode -ne 0 -or -not (Test-Path $python)) {
        throw "ci_python.ps1: Python's installer failed (exit code $($process.ExitCode))"
    }
}
return $python
