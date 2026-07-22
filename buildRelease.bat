rmdir build /s /q   
mkdir build
.\cmake\bin\cmake.exe -B build
cd build
..\cmake\bin\cmake.exe --build . --config Release
robocopy "..\assets" ".\assets" /E
.\Release\game.exe