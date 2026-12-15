@echo off
rem Builds the fail-fast MSPDB60.DLL stand-in with Visual Studio 2022 (x86).
rem Usage: tools\mspdb_stub\build.cmd <output-dir>
setlocal
set VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe
set VS=
if exist "%VSWHERE%" for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -property installationPath`) do set VS=%%i
if not defined VS set VS=%ProgramFiles%\Microsoft Visual Studio\2022\Enterprise
call "%VS%\VC\Auxiliary\Build\vcvarsall.bat" x86 >nul || exit /b 1
cd /d "%~dp0"
cl /nologo /O1 /GS- /LD mspdb60_stub.cpp /link /NODEFAULTLIB /ENTRY:DllMain kernel32.lib /OUT:"%~1\MSPDB60.DLL" || exit /b 1
del mspdb60_stub.obj "%~1\MSPDB60.lib" "%~1\MSPDB60.exp" 2>nul
