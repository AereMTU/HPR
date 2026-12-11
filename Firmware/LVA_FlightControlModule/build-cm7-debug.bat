@echo off
setlocal
pushd "%~dp0CM7"
if errorlevel 1 exit /b 1
cmake --preset Debug
if errorlevel 1 goto build_failed
cmake --build --preset Debug
if errorlevel 1 goto build_failed
popd
exit /b 0

:build_failed
popd
exit /b 1
