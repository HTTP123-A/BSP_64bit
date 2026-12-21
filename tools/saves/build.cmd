@echo off
setlocal
call "%ProgramFiles(x86)%\Microsoft Visual Studio\2022\BuildTools\VC\Auxiliary\Build\vcvars64.bat" || exit /b 1
if not exist out\v1 mkdir out\v1
pushd out\v1
set s=..\..\src\game\save
for %%i in ("%BSP_GAME_EXE%") do set "z=%%~dpi..\src32\thirdparty\zlib"
cl /nologo /DZ_PREFIX /I"%z%" "%z%\adler32.c" "%z%\compress.c" "%z%\crc32.c" "%z%\deflate.c" "%z%\inffast.c" "%z%\inflate.c" "%z%\inftrees.c" "%z%\trees.c" "%z%\uncompr.c" "%z%\zutil.c" %s%\src\archive.cpp /LD /std:c++17 /EHsc /utf-8 /DNOMINMAX /DWIN32_LEAN_AND_MEAN /I%s%\include ..\..\tools\saves\offline.cpp %s%\src\profile.cpp %s%\src\lua_text.cpp %s%\src\options_txt.cpp %s%\src\flat_json.cpp /Fe:offline.dll
exit /b %errorlevel%

