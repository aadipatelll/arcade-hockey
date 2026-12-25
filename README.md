# Arcade Hockey

A 2D top-down arcade hockey game in C++20 and raylib. **Work in progress**: the game is playable against an AI opponent; sound, effects and full documentation come next.

## Build (Windows)

Needs [CMake 3.25+](https://cmake.org/download/), Git, and Visual Studio 2022 with the "Desktop development with C++" workload. raylib and Catch2 are downloaded automatically.

```powershell
cmake --preset windows
cmake --build --preset release
ctest --preset release
.\build\Release\arcade_hockey.exe
```

## Controls

| Action | Input |
| --- | --- |
| Move | Mouse, WASD or arrow keys |
| Choose difficulty (menu) | 1, 2, 3 |
| Start / play again | Enter |
| Pause / resume | P or Esc |
| Back to menu | M (paused or game over) |
| Quit | Esc in the main menu |
