@echo off
setlocal enabledelayedexpansion

set CMD=%1
if "%CMD%"=="" set CMD=test
set OPT=%OPT%
if "%OPT%"=="" set OPT=-O2

if not exist build mkdir build

if /I "%CMD%"=="run" (
  set FILES=
  for /r src\main %%f in (*.cpp) do set FILES=!FILES! "%%f"
  g++ -std=c++17 %OPT% -I src\main !FILES! -o build\app.exe
  if errorlevel 1 exit /b 1
  build\app.exe
  exit /b %errorlevel%
)

set FILES=
for /r src\main %%f in (*.cpp) do (
  if /I not "%%~nxf"=="App.cpp" set FILES=!FILES! "%%f"
)
for /r src\test %%f in (*.cpp) do set FILES=!FILES! "%%f"

g++ -std=c++17 %OPT% -I src\main -I src\test !FILES! -o build\tests.exe
if errorlevel 1 exit /b 1
build\tests.exe
exit /b %errorlevel%
