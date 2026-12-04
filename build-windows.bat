@echo off
REM Usage: set QT_DIR=C:\Qt\6.7.3\msvc2019_64  then run this file (from a VS Developer prompt)
if "%QT_DIR%"=="" (echo Set QT_DIR first & exit /b 1)
cmake -S . -B build -G Ninja -DCMAKE_BUILD_TYPE=Release -DCMAKE_PREFIX_PATH=%QT_DIR% || exit /b 1
cmake --build build || exit /b 1
mkdir dist & copy build\SHINOVA.exe dist\ >nul
"%QT_DIR%\bin\windeployqt.exe" --qmldir qml dist\SHINOVA.exe
echo Done: dist\SHINOVA.exe
