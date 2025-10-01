@echo off
echo Building wallpaper changer...

windres resource.rc -o resource.o
g++ Script.cpp resource.o -o wallpaper.exe -mwindows -static -static-libgcc -static-libstdc++

if %errorlevel% equ 0 (
    echo Build successful! wallpaper.exe created.
    del resource.o
) else (
    echo Build failed!
)

pause