@echo off
REM FKLatex Windows Build Script
REM Requires: Qt 6.7.0, CMake, MSVC 2022

setlocal enabledelayedexpansion

set VERSION=0.1.0-beta
set QT_PATH=C:\Qt\6.7.0\msvc2019_64
set CMAKE_PATH="C:\Program Files\Microsoft Visual Studio\2022\Community\Common7\IDE\CommonExtensions\Microsoft\CMake\CMake\bin\cmake.exe"

echo === FKLatex Windows Build Script ===
echo Version: %VERSION%
echo.

cd /d "%~dp0.."
set PROJECT_DIR=%CD%

echo Project directory: %PROJECT_DIR%
echo.

REM Check if Qt exists
if not exist "%QT_PATH%" (
    echo Error: Qt not found at %QT_PATH%
    echo Please install Qt 6.7.0 or update QT_PATH in this script.
    exit /b 1
)

REM Create build directory
echo Configuring build...
if exist build rmdir /s /q build
mkdir build
cd build

%CMAKE_PATH% .. -DCMAKE_PREFIX_PATH=%QT_PATH%
if errorlevel 1 (
    echo CMake configuration failed!
    exit /b 1
)

REM Build
echo.
echo Building...
%CMAKE_PATH% --build . --config Release
if errorlevel 1 (
    echo Build failed!
    exit /b 1
)

REM Deploy Qt
echo.
echo Deploying Qt DLLs...
cd Release
%QT_PATH%\bin\windeployqt.exe fklatex.exe
if errorlevel 1 (
    echo Qt deployment failed!
    exit /b 1
)

REM Copy additional files
echo.
echo Copying additional files...
copy "%PROJECT_DIR%\README.md" .
copy "%PROJECT_DIR%\LICENSE" .
copy "%PROJECT_DIR%\NOTICE" .
copy "%PROJECT_DIR%\logo.jpg" .

REM Create ZIP
echo.
echo Creating ZIP package...
cd ..
powershell -Command "Compress-Archive -Path Release\* -DestinationPath FKLatex-%VERSION%-windows-x64.zip -Force"

echo.
echo === Build Complete ===
echo Package: %PROJECT_DIR%\build\FKLatex-%VERSION%-windows-x64.zip
echo.

endlocal
