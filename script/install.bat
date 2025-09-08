@echo off
setlocal

REM Set paths
set BUILD_DIR=C:\Users\jbordas\CLionProjects\ForestEngine\cmake-build-debug
set INSTALL_DIR=C:\Users\jbordas\ForestEngine

REM Install to specified directory
cmake --install %BUILD_DIR% --prefix "%INSTALL_DIR%"
if errorlevel 1 (
    echo Installation failed.
    exit /b 1
)

echo ForestEngine successfully built and installed to %INSTALL_DIR%
exit /b 0
