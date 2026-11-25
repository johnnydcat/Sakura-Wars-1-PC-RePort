@echo off
rem The installer in windows (tools\install_gui.py). Needs Python 3.10 or newer.
where pyw >nul 2>nul && (start "" pyw -3 "%~dp0tools\install_gui.py" & exit /b)
where pythonw >nul 2>nul && (start "" pythonw "%~dp0tools\install_gui.py" & exit /b)
echo Python 3.10 or newer is needed: https://www.python.org/downloads/
pause
