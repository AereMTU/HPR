@echo off
setlocal

call :build_core CM4 Release
if errorlevel 1 exit /b 1
call :build_core CM7 Release
if errorlevel 1 exit /b 1
exit /b 0

:build_core
pushd "%~dp0%~1"
if errorlevel 1 exit /b 1
cmake --preset %~2
if errorlevel 1 goto build_failed
cmake --build --preset %~2
if errorlevel 1 goto build_failed
popd
exit /b 0

:build_failed
popd
exit /b 1
