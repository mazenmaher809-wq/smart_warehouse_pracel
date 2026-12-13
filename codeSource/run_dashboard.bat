@echo off
chcp 65001 >nul
cd /d "%~dp0"

set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if not exist "%VSWHERE%" (
  echo Visual Studio C++ tools were not found on this computer.
  echo Tell Claude and we will use another way to build.
  pause
  exit /b 1
)

for /f "usebackq delims=" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSPATH=%%i"
if not defined VSPATH (
  echo C++ build tools were not found inside Visual Studio.
  pause
  exit /b 1
)

call "%VSPATH%\VC\Auxiliary\Build\vcvars64.bat" >nul

echo Building...
cl /EHsc /nologo /std:c++17 web_main.cpp models\Parcel.cpp data_structures\*.cpp services\WarehouseManager.cpp web\WebServer.cpp /Fe:web_app.exe
if errorlevel 1 (
  echo.
  echo BUILD FAILED. Send a screenshot of this window to Claude.
  pause
  exit /b 1
)

echo.
echo Build OK. Starting server... open http://127.0.0.1:8090 in your browser.
start "" http://127.0.0.1:8090
web_app.exe
pause
