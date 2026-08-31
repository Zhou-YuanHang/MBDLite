@echo off
chcp 65001 >nul
setlocal

rem ================== Config ==================
set "KEIL_UV4=F:\Keil_v5\UV4\UV4.exe"
set "PROJECT=C:\Users\ZYH\Desktop\MBDLite\MDK\Motor.uvprojx"
set "TARGET=Motor"
set "LOG=C:\Users\ZYH\Desktop\MBDLite\MDK\build_log.txt"
rem ============================================

rem Optional arg 1: target name (Motor / gpio_output_Release)
if not "%~1"=="" set "TARGET=%~1"

if not exist "%KEIL_UV4%" (
    echo [ERROR] Keil UV4 not found: %KEIL_UV4%
    goto :end
)
if not exist "%PROJECT%" (
    echo [ERROR] Project file not found: %PROJECT%
    goto :end
)

echo Target : %TARGET%
echo Build  : %PROJECT%
echo.

rem -b  build in background (no Keil GUI)
rem -t  target name
rem -j0 parallel build (all CPU cores)
rem -o  build log file
"%KEIL_UV4%" -b "%PROJECT%" -t"%TARGET%" -j0 -o"%LOG%"
set "ERR=%errorlevel%"

echo.
echo ------------------- Build Log -------------------
if exist "%LOG%" type "%LOG%"
echo -------------------------------------------------
echo.

rem UV4 exit codes: 0=success, 1=success with warnings, 2=errors, 3=fatal
if %ERR% EQU 0 (
    echo ================ BUILD OK ================
    echo Output:
    echo   MDK\output\debug\Motor.axf
    echo   MDK\output\debug\Motor.hex
    echo   MDK\output\Motor.s19
) else if %ERR% EQU 1 (
    echo ================ BUILD OK with warnings ================
    echo Output:
    echo   MDK\output\debug\Motor.axf
    echo   MDK\output\debug\Motor.hex
    echo   MDK\output\Motor.s19
) else (
    echo ================ BUILD FAILED, exit code %ERR% ================
    echo See log: %LOG%
)

:end
echo.
pause
