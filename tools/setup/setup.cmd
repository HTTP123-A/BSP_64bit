@echo off
rem setup.cmd - double-click to set up this PC for the Battlestations Pacific 64-bit port.
rem It runs setup.ps1 with Windows PowerShell; arguments given here go straight to it, e.g.  setup.cmd -Mode Builder -DryRun
rem It does not ask for admin rights itself: only installers that need them ask (UAC).
setlocal
cd /d "%~dp0"
if not "%~1"=="" goto run
echo.
echo  Battlestations Pacific x64 - setup
echo.
echo    1  Player   : check this PC for PLAYING a built package (installs nothing that is not needed)
echo    2  Builder  : install everything to BUILD from source (Visual Studio Build Tools, Python, Git), then build
echo    3  Check only (Builder list, changes nothing)
echo    4  Dry run   (Builder: show what would be downloaded and installed, changes nothing)
echo    5  Test build tools (Builder: compile, link and run a tiny program, fxc, Python; takes seconds)
echo.
choice /c 12345 /n /m "Choose 1, 2, 3, 4 or 5: "
if errorlevel 5 ( set "ARGS=-Mode Builder -SelfTest" & goto go )
if errorlevel 4 ( set "ARGS=-Mode Builder -DryRun" & goto go )
if errorlevel 3 ( set "ARGS=-Mode Builder -CheckOnly" & goto go )
if errorlevel 2 ( set "ARGS=-Mode Builder" & goto go )
set "ARGS=-Mode Player"
:go
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%~dp0setup.ps1" %ARGS%
set RC=%errorlevel%
echo.
echo  Finished (code %RC%). The log is in %LOCALAPPDATA%\BSP64
pause
exit /b %RC%
:run
powershell.exe -NoProfile -ExecutionPolicy Bypass -File "%~dp0setup.ps1" %*
exit /b %errorlevel%
