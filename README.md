# Breakout Game — 2D OpenGL

A 2D Breakout/Arkanoid game written in C++/OpenGL (on the UPB EGC graphics framework),
featuring a custom paddle-designer menu, circle-vs-AABB collision, multi-hit bricks, and
particle + screen-shake effects.

> Built as a scene (`Tema1`) inside the UPB `lab_m1` / `gfx-framework`.

## Gameplay

- **Design your paddle** — before playing, place squares on a grid to build a custom paddle
  shape; constraint validation checks the shape is legal, and the paddle's real width/height
  are derived from it.
- **Break the wall** — clear a wall of **5 × 12 bricks**, color-coded by hit points
  (orange = 5 HP down to blue = 1 HP). Each hit scores a point; destroying a brick spawns a
  particle burst and a screen shake.
- **Lives & win/lose** — lose a life when the ball falls past the bottom; win by clearing all
  bricks, lose when lives reach zero.

### Controls
| Key | Action |
|-----|--------|
| `←` / `→` | Move the paddle |
| `Space` | Launch the ball (released from the paddle) |

## Technical highlights

- **Custom collision detection** — hand-written **circle-vs-AABB** test (closest-point +
  squared-distance), used for both paddle and bricks.
- **Physics-based bounce** — paddle rebound angle depends on where the ball hits (edge hits
  send it off at a sharper angle); brick rebound resolves along the axis of smallest overlap
  and pushes the ball out of penetration.
- **Multi-hit bricks** — per-brick HP, destroyed only after enough hits.
- **Particle system** — 12 particles per broken brick, random radial velocities with gravity
  and a short lifetime, tinted to the brick's color.
- **Screen shake** — brief camera offset triggered on brick destruction.
- **State machine** — separate menu (paddle designer) and gameplay states.
- **2D rendering** — `mat3` translate/scale transforms, meshes (squares, circles) generated
  in code, and on-screen text via the framework's text renderer.

## Tech stack
C++ · OpenGL · GLM · UPB `lab_m1` / EGC graphics framework

## Project structure

Tema1.h / Tema1.cpp # scene: menu, rendering, input, state machine
Tema1joc.h / Tema1joc.cpp # game logic: ball, paddle, bricks, collisions, particles
Shaders/ # GLSL shaders
VertexShader.glsl
FragmentShader.glsl


## Build & run

This is a scene inside the UPB `lab_m1` framework, not standalone:
1. Clone the framework (`gfx-framework` / `lab_m1`).
2. Place `Tema1.*`, `Tema1joc.*` and the shader files into `src/lab_m1/Tema1/`.
3. Register the `Tema1` scene in the framework's main, build with CMake, and run.
