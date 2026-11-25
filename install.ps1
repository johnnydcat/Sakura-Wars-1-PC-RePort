# The installer in windows (tools\install_gui.py). Needs Python 3.10 or newer.
#   Right-click > Run with PowerShell, or:  powershell -ExecutionPolicy Bypass -File install.ps1
$gui = Join-Path $PSScriptRoot 'tools\install_gui.py'
if (Get-Command pyw -ErrorAction SilentlyContinue) {
    Start-Process pyw -ArgumentList '-3', "`"$gui`""
} elseif (Get-Command pythonw -ErrorAction SilentlyContinue) {
    Start-Process pythonw -ArgumentList "`"$gui`""
} elseif (Get-Command python -ErrorAction SilentlyContinue) {
    & python $gui
} else {
    Write-Host 'Python 3.10 or newer is needed: https://www.python.org/downloads/'
    Read-Host 'Press Enter to close'
}
