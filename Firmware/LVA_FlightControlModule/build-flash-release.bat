@echo off
setlocal

set "SCRIPT_DIR=%~dp0"
set "BUILD_ONLY=0"
if /I "%~1"=="--build-only" set "BUILD_ONLY=1"
if not "%~1"=="" if not "%BUILD_ONLY%"=="1" goto usage

call "%SCRIPT_DIR%build-release-all.bat"
if errorlevel 1 exit /b 1

set "CM4_ELF=%SCRIPT_DIR%CM4\build\Release\LVA_FlightControlModule_CM4.elf"
set "CM7_ELF=%SCRIPT_DIR%CM7\build\Release\LVA_FlightControlModule_CM7.elf"

if not exist "%CM4_ELF%" (
    echo CM4 Release ELF was not produced.
    exit /b 1
)
if not exist "%CM7_ELF%" (
    echo CM7 Release ELF was not produced.
    exit /b 1
)

if "%BUILD_ONLY%"=="1" (
    echo Release builds complete; skipping flash.
    exit /b 0
)

set "PROGRAMMER="
for /f "delims=" %%P in ('where STM32_Programmer_CLI.exe 2^>nul') do if not defined PROGRAMMER set "PROGRAMMER=%%P"
if not defined PROGRAMMER (
    echo STM32_Programmer_CLI.exe was not found on PATH.
    echo Install STM32CubeProgrammer and add its bin directory to PATH.
    exit /b 1
)

"%PROGRAMMER%" -c port=SWD -w "%CM4_ELF%" -v
if errorlevel 1 exit /b 1

"%PROGRAMMER%" -c port=SWD -w "%CM7_ELF%" -v -rst
if errorlevel 1 exit /b 1

echo CM4 and CM7 Release images flashed and verified.
exit /b 0

:usage
echo Usage: %~nx0 [--build-only]
exit /b 2
