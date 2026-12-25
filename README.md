# Arcade Hockey

A 2D top-down arcade hockey game in C++20 and raylib. **Work in progress**: physics and the game loop are done; the AI opponent, match rules and polish come next.

## Build (Windows)

Needs [CMake 3.25+](https://cmake.org/download/), Git, and Visual Studio 2022 with the "Desktop development with C++" workload. raylib and Catch2 are downloaded automatically.

```powershell
cmake --preset windows
cmake --build --preset release
ctest --preset release
.\build\Release\arcade_hockey.exe
```

## Controls

Move with the mouse, WASD or the arrow keys. Esc quits.
