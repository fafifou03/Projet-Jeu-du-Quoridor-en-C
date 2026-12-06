# Quoridor in C

A student project that recreates the board game **Quoridor** in C.

This was my **first substantial C project** and one of my first programming projects overall. I was still learning, so some design choices could be improved and there are probably bugs. I keep it here as a record of my progress.

## Project goal

I set out to build a console version of Quoridor with the following features:

- A main menu
- The option to start a new game
- A game board displayed in the terminal
- A name, pawn, score, and remaining wall count for each player
- Pawn movement
- Wall placement
- A basic save and load system
- A score file

## Repository structure

```text
.
├── include/          # Header files (.h)
├── src/              # Source files (.c)
├── CMakeLists.txt    # CMake build configuration
├── Makefile          # Simple build with gcc / make
├── .gitignore        # Files excluded from version control
└── README.md
```

## Build instructions

### With Make

```bash
make
./quoridor
```

To remove generated files, run:

```bash
make clean
```

### With CMake

```bash
mkdir build
cd build
cmake ..
cmake --build .
./quoridor
```

On Windows, the executable may be called `quoridor.exe`, depending on the compiler.

## How to play

The startup menu lets you:

1. Start a new game.
2. Load a saved game.
3. Delete saved games.
4. Quit.

Play in the terminal using the keyboard. The movement keys are:

```text
z: up
s: down
q: left
d: right
```

## Project notes

I removed old versions, build directories, executables, temporary files, and generated saves before publishing the project on GitHub.

The code compiles with `gcc -std=c11 -Wall -Wextra`. This was a learning project, and the implementation may differ from the official Quoridor rules in places.

## Author

I built this project as part of my studies.
