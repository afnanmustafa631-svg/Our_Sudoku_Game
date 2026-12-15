# Tic-Tac-Toe (X-O) Game — C++ OOP Project

**العربية:** نسخة عربية من هذا الملف في [README.ar.md](README.ar.md)

A console Tic-Tac-Toe game written in C++17 for an Object-Oriented Programming course project.
It supports two game modes (Player vs Player and Player vs Computer), three computer difficulty
levels built with the Strategy pattern, symbol selection, a choice of who starts each round, and a
scoreboard that survives across rounds.

## Features

- **Two game modes:** Player vs Player, and Player vs Computer.
- **Three difficulty levels** for the computer, swappable at runtime:
  - **Easy** — random legal move (`RandomStrategy`).
  - **Medium** — wins if it can, otherwise blocks the opponent, otherwise takes the centre, then a corner, then a random cell (`MediumStrategy`).
  - **Hard** — Minimax search, unbeatable (`MinimaxStrategy`).
- **Symbol choice:** the human plays X or O.
- **Who starts:** chosen before the first round and asked again for every new round.
- **Scoreboard:** Player 1 wins, Player 2 / Computer wins, draws, with **New Round** (keeps scores) and **Reset Score**.
- **Input validation:** non-numeric input, out-of-range numbers and occupied cells are rejected and re-asked.
- **Win and draw detection** for all rows, columns and both diagonals.

## OOP concepts demonstrated

| Concept | Where it appears |
|---|---|
| Inheritance | `HumanPlayer` and `ComputerPlayer` both derive from the abstract `Player`. |
| Polymorphism | `Game` holds `std::unique_ptr<Player>` and calls `getMove()` without knowing the concrete type. |
| Encapsulation | `Board` keeps its `cells[3][3]` private; the board can only change through `makeMove()`, which validates the position and the symbol. |
| Strategy pattern | `Strategy` is an interface; `RandomStrategy`, `MediumStrategy` and `MinimaxStrategy` are interchangeable implementations injected into `ComputerPlayer`. |

## Project structure

```
Tic_Tac_Toe_Game/
├── src/                  game source code
│   ├── Board.h / .cpp         3x3 grid, move validation, win and draw detection
│   ├── Player.h / .cpp        abstract base class (name, symbol, pure virtual getMove)
│   ├── HumanPlayer.h / .cpp   reads and validates a move from the keyboard
│   ├── ComputerPlayer.h / .cpp Player that delegates its move to a Strategy
│   ├── Strategy.h             strategy interface (chooseMove)
│   ├── RandomStrategy.h / .cpp
│   ├── MediumStrategy.h / .cpp
│   ├── MinimaxStrategy.h / .cpp
│   ├── Scoreboard.h / .cpp    wins and draws across rounds
│   ├── Game.h / .cpp          menus, turn loop, round results
│   └── main.cpp               entry point
├── tests/
│   ├── tests.cpp              automated test suite (47 checks)
│   └── TEST_RESULTS.txt       output of the last recorded run
├── docs/
│   ├── UML_Class_Diagram.md   class diagram (Mermaid, renders on GitHub)
│   ├── UML_Class_Diagram.png  the same diagram as an image, for the written report
│   ├── Minimax_Explanation.md how the Hard level works
│   ├── Test_Cases.md          test cases and their recorded results
│   └── OOP_Design.md          where each OOP concept lives in the code
├── README.ar.md          النسخة العربية من هذا الملف
└── gui/                  optional Qt GUI, not implemented (console version was submitted)
```

## Build and run

Linux, macOS or WSL:

```bash
g++ -std=c++17 src/*.cpp -o tictactoe
./tictactoe
```

Windows with MSYS2 / MinGW:

```bash
g++ -std=c++17 src/board.cpp src/player.cpp src/humanplayer.cpp src/computerplayer.cpp src/strategy.cpp src/randomstrategy.cpp src/mediumstrategy.cpp src/minimaxstrategy.cpp src/scoreboard.cpp src/game.cpp src/main.cpp -o TicTacToe.exe
TicTacToe.exe
```

`src/*.cpp` works on Linux and macOS but not in the Windows command prompt, so the explicit file list
is given for Windows.

## Run the tests

```bash
g++ -std=c++17 -Isrc src/board.cpp src/player.cpp src/humanplayer.cpp src/computerplayer.cpp \
    src/strategy.cpp src/randomstrategy.cpp src/mediumstrategy.cpp src/minimaxstrategy.cpp \
    src/scoreboard.cpp tests/tests.cpp -o tests
./tests
```

Last recorded run: **47 passed, 0 failed** (see `tests/TEST_RESULTS.txt`).

## Notes

- The project targets C++17 and uses only the standard library.
- The Qt GUI was started but not finished, so the submitted version is the console version, which the
  assignment allows. The placeholder GUI files are kept in `gui/` for reference.
- Known limitations are listed at the end of `docs/Test_Cases.md`.
