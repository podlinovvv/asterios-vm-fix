@echo off
setlocal

set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" (
    echo Visual Studio / Build Tools not found.
    exit /b 1
)

for /f "usebackq tokens=*" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSDIR=%%i"
if not defined VSDIR (
    echo MSVC C++ tools not found.
    exit /b 1
)

call "%VSDIR%\VC\Auxiliary\Build\vcvarsall.bat" x86 || exit /b 1

if not exist build mkdir build
cl /nologo /O2 /GS- /Oi /LD src\wtsapi32.c /Fo:build\wtsapi32.obj /link /NODEFAULTLIB /ENTRY:DllMain /SUBSYSTEM:WINDOWS,6.00 /DEF:src\wtsapi32.def /OUT:build\wtsapi32.dll /IMPLIB:build\wtsapi32.lib kernel32.lib || exit /b 1

echo.
echo Built: build\wtsapi32.dll
