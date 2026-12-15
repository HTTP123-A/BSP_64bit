@echo off
rem bspx launcher (Windows). Uses the py launcher because "python" may be the Store stub.
setlocal
set "H=%~dp0"
if exist "%H%dist\bspx.exe" goto exe
if exist "%H%dist\bspx.pyz" goto pyz
py -3 -B "%H%bspx.py" %*
exit /b %errorlevel%
:exe
"%H%dist\bspx.exe" %*
exit /b %errorlevel%
:pyz
py -3 -B "%H%dist\bspx.pyz" %*
exit /b %errorlevel%
