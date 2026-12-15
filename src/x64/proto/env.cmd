@echo off
call "C:\Program Files (x86)\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars%1.bat" >nul
set > "%~dp0env%1.txt"
