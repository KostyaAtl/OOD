@echo off
set "PROGRAM=%~1"
if "%PROGRAM%"=="" set "PROGRAM=Lab2.exe"

set "OUT=%TEMP%\lab2_output.txt"
set "TEST_IN=%TEMP%\lab2_test_in.txt"
set "EMPTY_IN=%TEMP%\lab2_empty_in.txt"

(
    echo TRIANGLE: P1=0,0; P2=30,0; P3:0, 40
    echo RECTANGLE: P1=10,10; P2=20,30;
    echo CIRCLE: C=0,0; R=10
    echo TRIANGLE: P1=100,100; P2=200,200; P3:150, 150
) > "%TEST_IN%"

"%PROGRAM%" "%TEST_IN%" "%OUT%" --headless
if ERRORLEVEL 1 (
    echo Program execution failed!
    exit /B 1
)

findstr /C:"TRIANGLE: P=120; S=600" "%OUT%" > nul
if ERRORLEVEL 1 (
    echo Triangle verification failed!
    exit /B 1
)

findstr /C:"RECTANGLE: P=60; S=200" "%OUT%" > nul
if ERRORLEVEL 1 (
    echo Rectangle verification failed!
    exit /B 1
)

findstr /C:"CIRCLE: P=63; S=314" "%OUT%" > nul
if ERRORLEVEL 1 (
    echo Circle verification failed!
    exit /B 1
)

findstr /C:"TRIANGLE: P=283; S=0" "%OUT%" > nul
if ERRORLEVEL 1 (
    echo Degenerate triangle verification failed!
    exit /B 1
)

type nul > "%EMPTY_IN%"
"%PROGRAM%" "%EMPTY_IN%" "%OUT%" --headless
if ERRORLEVEL 1 (
    echo Empty input execution failed!
    exit /B 1
)

"%PROGRAM%" "%TEMP%\non_existent_lab2_file_999.txt" "%OUT%" --headless > nul 2>&1
if NOT ERRORLEVEL 1 (
    echo Missing file test should fail!
    exit /B 1
)

echo All Lab2 integration tests passed successfully!
exit /B 0
