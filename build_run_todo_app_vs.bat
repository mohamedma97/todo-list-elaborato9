@echo off
title Build & Run - todo-app (auto VS env)
setlocal enableextensions enabledelayedexpansion

REM Resolve script dir
set "SCRIPT_DIR=%~dp0"
cd /d "%SCRIPT_DIR%"
echo Working directory: %CD%
echo.

REM --- Initialize Visual Studio Developer environment (x64) ---
set "VSWHERE=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
if exist "%VSWHERE%" (
  for /f "usebackq tokens=*" %%i in (`"%VSWHERE%" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSINSTALL=%%i"
) else (
  echo vswhere.exe not found. Trying default VS path...
  set "VSINSTALL=%ProgramFiles%\Microsoft Visual Studio\2022\Community"
)

if exist "%VSINSTALL%\Common7\Tools\VsDevCmd.bat" (
  echo Initializing VS env from: %VSINSTALL%
  call "%VSINSTALL%\Common7\Tools\VsDevCmd.bat" -arch=x64 >nul
) else (
  echo ERROR: Could not find VsDevCmd.bat. Please ensure Visual Studio with C++ workload is installed.
  pause
  exit /b 1
)

REM Ensure CMake is on PATH (fallback)
where cmake >nul 2>&1
if errorlevel 1 (
  if exist "C:\Program Files\CMake\bin\cmake.exe" (
    set "PATH=C:\Program Files\CMake\bin;%PATH%"
  )
)

REM Create build folder if not exists
if not exist build (
  echo Creating build folder...
  mkdir build
)
cd build

echo === [1/3] Configure with CMake ===
cmake ..
if errorlevel 1 goto :fail

echo.
echo === [2/3] Build (Release) ===
cmake --build . --config Release
if errorlevel 1 goto :fail

echo.
echo === [3/3] Run tests ===
ctest --output-on-failure -C Release

echo.
echo === Launching the app ===
if exist "Release\todo.exe" (
  pushd Release
  todo.exe
  popd
) else if exist "todo.exe" (
  todo.exe
) else (
  echo Executable not found. Check the build output above.
)

echo.
echo Done.
pause
exit /b 0

:fail
echo.
echo *** Build failed. Scroll up to see the error messages. ***
pause
exit /b 1
