@echo off
echo ========================================
echo   Building OpenGL Project
echo ========================================
echo.

set PATH=C:\msys64\mingw64\bin;%PATH%
gcc project.c -o project.exe -lfreeglut -lopengl32 -lglu32 -lm

if %ERRORLEVEL% EQU 0 (
    echo Build successful!
    echo.
    echo Running project...
    echo ========================================
    project.exe
) else (
    echo.
    echo Build failed! Check for errors above.
    pause
)
