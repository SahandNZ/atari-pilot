# Atari Pilot

Atari Pilot is a C++ and SDL2 remake of the game I built as the final project for my first-semester programming course at Iran University of Science and Technology.

![Atari Pilot gameplay with the plane firing at red enemies between blue walls](gameplay.png)

## How to play

Fly between the moving walls and shoot the red enemies. You start with three lives and earn 10 points for each enemy you hit. Hitting a wall or crashing into an enemy costs one life.

| Key | Action |
| --- | --- |
| Left and right arrows | Steer the plane |
| Space | Shoot |
| Enter | Start, pause, or resume |
| Esc | Quit |

When you lose your last life, the menu shows your final score. Press Enter to play again.

## Build and run

You'll need a C++11 compiler, CMake 3.13 or newer, and the SDL2 development libraries.

Run these commands from the project directory on macOS or Linux.

```sh
cmake -S . -B build
cmake --build build
./build/atari-pilot
```
