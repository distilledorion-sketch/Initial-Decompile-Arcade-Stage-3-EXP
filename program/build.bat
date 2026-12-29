@echo off
rem Needs Visual Studio with "Desktop development with C++" (CMake and Ninja come with it). Makes build\IDAS_TEST.exe
cd /d "%~dp0"
set VS=
for /f "usebackq delims=" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set VS=%%i
if "%VS%"=="" echo Visual Studio with the C++ tools was not found. & exit /b 1
call "%VS%\VC\Auxiliary\Build\vcvars64.bat" >nul
if not exist build\build.ninja cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release || exit /b 1
ninja -C build %*
