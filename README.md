# Checkers | C++ & SFML

A two-player desktop checkers game built as a team project using C++ and SFML 2.6.1. It combines an interactive interface with object-oriented game logic and custom data structures.

## Features

- Interactive 8×8 board with legal move highlighting
- Mandatory captures, multi-jumps and king promotion
- 10-minute timer for each player
- Undo and redo for completed turns
- Save and load the game and its history
- In-game rules and win detection

## Technical design

- `Board`, `Piece` and `Position` represent the board state.
- `MoveGenerator` calculates legal moves.
- `Game` handles turns, move validation, game state and persistence.
- A custom linked list stores legal moves.
- Custom stacks store game snapshots for undo/redo.
- `GUI` draws the board and handles SFML events.

## Run on Windows

Clone the repository and open a terminal in the project root:

```powershell
git clone https://github.com/Abdullah-Ahmed419/Checkers.git
cd Checkers
.\checkers.exe
```

Keep the bundled runtime DLLs next to the executable and the `Files/` directory in the project root. The current GUI uses the Windows Arial font.

### Build from source

The source includes SFML 2.6.1. Use a compatible MinGW-w64 C++ compiler and run the project's build command from the root:

```powershell
g++ src/*.cpp -I"include" -I"include/SFML-2.6.1/include" -L"include/SFML-2.6.1/lib" -lsfml-graphics -lsfml-window -lsfml-system -o checkers.exe
.\checkers.exe
```

## Project structure

```text
src/                   Game logic and SFML interface
include/               Headers and custom data structures
include/SFML-2.6.1/    Bundled SFML SDK
Files/                 Saved game and timer data
checkers.exe           Windows executable
```

Built as a collaborative academic project to practice C++, data structures, file handling and separation of game logic from the UI.
