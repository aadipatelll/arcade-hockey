# Arcade Hockey

[![CI](https://github.com/aadipatelll/arcade-hockey/actions/workflows/ci.yml/badge.svg)](https://github.com/aadipatelll/arcade-hockey/actions/workflows/ci.yml)

A 2D top-down arcade hockey game written in C++20 with raylib. You control the blue paddle against an AI opponent: first to 7 goals wins, or whoever leads when the 3-minute clock runs out.

- Fixed 60 Hz simulation with interpolated rendering
- Custom circle physics: friction, wall and goal-post bounces, moving-paddle collisions
- AI opponent with three difficulty levels
- All game logic is independent of raylib and unit tested without opening a window
- Pooled particles and a live performance overlay (F3)

<!-- Gameplay GIF: save it as docs/gameplay.gif and replace the line below with
     ![Gameplay](docs/gameplay.gif) -->
![Goal celebration](docs/screenshot.png)

## Controls

| Action | Input |
| --- | --- |
| Move | Mouse, WASD or arrow keys |
| Choose difficulty (menu) | 1, 2, 3 |
| Start / play again | Enter (or click, in the menu) |
| Pause / resume | P or Esc |
| Back to menu | M (paused or game over) |
| Performance overlay | F3 |
| Quit | Esc in the main menu |

## Build (Windows)

1. Install [Git](https://git-scm.com/download/win) and [Visual Studio 2022](https://visualstudio.microsoft.com/downloads/) with the **Desktop development with C++** workload. It includes a compiler and CMake.
2. Open **Developer PowerShell for VS 2022** from the Start menu, so that `cmake` is on your PATH.
3. Clone, build, test and play:

```powershell
git clone https://github.com/aadipatelll/arcade-hockey.git
cd arcade-hockey
cmake --preset windows
cmake --build --preset release --parallel
ctest --preset release
.\build\Release\arcade_hockey.exe
```

The first configure downloads raylib and Catch2, so it needs an internet connection and takes a minute or two.

## Architecture

```mermaid
flowchart TD
    main["main.cpp<br/>game loop"]

    subgraph app["Uses raylib"]
        input["PlayerInput"]
        renderer["Renderer, Hud,<br/>DebugOverlay"]
        sound["SoundBank"]
    end

    subgraph logic["hockey_logic library (no raylib)"]
        timestep["core: FixedTimestep,<br/>ObjectPool, FrameStats"]
        game["game: Game, Match,<br/>StateMachine, ParticleSystem"]
        ai["ai: AiController"]
        physics["physics: PhysicsWorld,<br/>Puck, Paddle, Collision"]
    end

    tests["tests (Catch2)"]

    main --> input & renderer & sound
    main --> timestep & game
    renderer -. reads state .-> game
    game --> ai & physics
    ai --> physics
    tests --> logic
```

| Folder | Contents |
| --- | --- |
| `src/core` | Vector maths, fixed timestep, object pool, frame statistics |
| `src/physics` | Rink geometry, collision detection and response, puck, paddles |
| `src/ai` | Opponent decision making |
| `src/game` | Match rules, clock, state machine, particles |
| `src/render` | Everything that touches raylib: window, drawing, input, sound |
| `tests` | Unit tests and benchmarks |

Each step, `PhysicsWorld::step` returns a small `StepEvents` value (wall hit, paddle hit, goal). The rules, sounds and particles react to it, so the physics code knows nothing about any of them.

## Design decisions

**Why a fixed timestep?** If physics used the raw frame time, the puck would travel and bounce differently at 30 and 240 FPS, and one slow frame could push it through a wall. `FixedTimestep` collects frame time and releases it in 1/60 s steps. The same inputs always give the same match, which makes tests repeatable. The renderer blends the last two states, so motion is still smooth on fast monitors. Catch-up time is capped, so a long stall cannot snowball.

**Why separate logic from rendering?** `hockey_logic` never links raylib, so tests can play hours of simulated hockey in under a second with no window or graphics card. The AI-vs-AI tests found real bugs this way: the AI getting stuck when the puck was against the boards, and circling the puck carelessly enough to score on itself.

**Why object pooling?** Hits and goals create bursts of up to 200 short-lived particles. Allocating each one would cost time at the busiest moments and scatter them in memory. `ObjectPool` is one fixed array: spawning writes to the next slot, and removing moves the last live particle into the gap. Nothing is allocated during play and iteration stays contiguous.

**Why does the AI have a reaction time?** A bot that reads the exact puck position every step is unbeatable and feels unfair. This one gets a fresh look only every 0.10 to 0.35 s and extrapolates in between, so bank shots can fool it. Difficulty changes its reaction time, aim and speed.

## Performance

Press F3 for FPS, average and worst frame time over the last 120 frames, simulation time, and live particle count. The worst frame is shown because averages hide stutter.

On my laptop, one simulation step (physics and AI) and an update of a full 512-particle pool each take about 2 µs, out of a 16.7 ms frame. To measure it yourself:

```powershell
.\build\tests\Release\hockey_tests.exe "[!benchmark]"
```

## Testing

The Catch2 tests cover collision maths, puck physics, scoring, the clock, the state machine, AI decisions, particles and the timestep. One test plays 200,000 random steps to check that the puck never exceeds its speed cap or leaves the rink. GitHub Actions builds the game and runs the tests on Windows for every push and pull request, and also runs the logic tests on Linux with GCC.

## What I'd improve next

- Pause automatically when the window loses focus
- Gamepad support and local two-player
- Swept collision detection, so speed limits no longer have to prevent tunnelling
- Replays: the simulation is deterministic, so recording the inputs and random seed is enough
- Resizable window and full screen

## Credits

- [raylib](https://github.com/raysan5/raylib) by Ramon Santamaria and contributors (zlib license), including its built-in font
- [Catch2](https://github.com/catchorg/Catch2) (Boost Software License 1.0)
- Sound effects are original, synthesised by [`tools/generate_sounds.py`](tools/generate_sounds.py). All graphics are drawn in code.
