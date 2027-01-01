# Rubik's Cube Solver

Scan a scrambled 3x3 Rubik's Cube with your webcam and watch the solution animate on a 3D cube. The solver is written in C++.

**Live demo:** https://rubiks-cube-solver-dc7b.onrender.com/

## Features

- Scan all six faces with a webcam, in the browser
- Correct any misread sticker by clicking it
- Checks that the scanned cube is physically possible
- Solves using IDA* with a corner pattern database
- Plays the solution step by step on a 3D cube
- Desktop version using OpenCV

## Tech stack

- **Solver and server:** C++17, [cpp-httplib](https://github.com/yhirose/cpp-httplib)
- **Frontend:** HTML, CSS, JavaScript, [three.js](https://threejs.org)
- **Desktop scanner:** OpenCV
- **Deployment:** Docker, Render

## How it works

1. The browser reads the sticker colours and matches each one to the six centre colours.
2. The 54-sticker state is sent to the C++ server.
3. The server runs IDA*, using the corner database to skip branches that cannot lead to a solution in time.
4. The page animates the returned moves.

## Running locally

Requires a C++17 compiler. On Windows with MSYS2:

```bash
mingw32-make web
```

Then open http://localhost:8080.

To run the desktop webcam version (requires OpenCV):

```bash
mingw32-make
```

## How to scan

| Step | Centre facing camera | On top |
|------|----------------------|--------|
| 1 | White  | Orange |
| 2 | Green  | White  |
| 3 | Red    | White  |
| 4 | Blue   | White  |
| 5 | Orange | White  |
| 6 | Yellow | Red    |

Press **Space** to capture each face. To follow the solution, hold the cube with white on top and red facing you.

## Project structure

```
Model/              Cube representations and moves
PatternDatabases/   Database generation and lookup
Solver/             Search algorithm
Scanner/            OpenCV scanner (desktop)
Databases/          Prebuilt corner database
web/                Frontend
server.cpp          Web server
main.cpp            Desktop entry point
```

## Limitations

- Only corner pieces are used for the search estimate, so it works best on scrambles of about 10 moves or fewer. Fully scrambled cubes can take hours.
- Scanning accuracy depends on lighting. Avoid glare and strong coloured light.

## Future improvements

- Kociemba's two-phase algorithm to solve any scramble quickly
- Edge pattern databases