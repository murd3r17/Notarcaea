@echo off
setlocal
cd /d "%~dp0.."

set SFML=sfml\win64
if not exist "%SFML%\lib\libsfml-graphics.a" (
    echo Bundled SFML not found. Run scripts\fetch-sfml-windows.sh in WSL first.
    exit /b 1
)

g++ -std=c++17 -Wall -Wextra -O2 main.cpp parser.cpp userdata.cpp utils.cpp jsoncpp.cpp -o notarcaea.exe ^
    -I"%SFML%\include" ^
    -L"%SFML%\lib" ^
    -lsfml-graphics -lsfml-window -lsfml-system -lsfml-audio
if errorlevel 1 exit /b 1

copy /Y "%SFML%\bin\sfml-graphics-2.dll" . >nul
copy /Y "%SFML%\bin\sfml-window-2.dll" . >nul
copy /Y "%SFML%\bin\sfml-system-2.dll" . >nul
copy /Y "%SFML%\bin\sfml-audio-2.dll" . >nul
copy /Y "%SFML%\bin\openal32.dll" . >nul

echo Built notarcaea.exe (DLLs copied to project root)
