# Qt GUI

A Qt Widgets interface for the same game, built on top of the classes in `../src`.

## What it has

- A start screen with the same choices as the console version: game mode (Player vs Player / Player vs
  Computer), symbol (X or O), who starts, and the computer difficulty (Easy / Medium / Hard).
- A 3x3 board of buttons, with X in red and O in blue.
- A status line that shows whose turn it is and who won.
- A scoreboard that keeps the score across rounds, plus **New Round**, **Reset Score** and **Menu**.

The computer levels use the same `ComputerPlayer` and the same three `Strategy` classes as the console
version, so the difficulty logic is not duplicated.

## Build and run

1. Open `gui/CMakeLists.txt` in Qt Creator (File > Open File or Project).
2. Choose a Qt 6 kit (for example Desktop Qt 6.x MinGW 64-bit).
3. Press the green Run button (Ctrl+R).

Or from a terminal with CMake and Qt installed:

```bash
cd gui
cmake -S . -B build
cmake --build build
./build/TicTacToeGUI
```

The CMake project compiles the game classes from `../src` directly, so nothing needs to be copied.
