# UML Class Diagram

Two copies are provided:

- `UML_Class_Diagram.png` — an image of the diagram, ready to drop into the written report.
- The Mermaid source below, which GitHub renders automatically on this page.

```mermaid
classDiagram
    class Board {
        -char cells[3][3]
        +Board()
        +display() void
        +isValidMove(int position) bool
        +makeMove(int position, char symbol) bool
        +checkWinner() char
        +isDraw() bool
        +reset() void
        +getCell(int position) char
        +getAvailableMoves() vector~int~
    }

    class Player {
        #string name
        #char symbol
        +Player(string name, char symbol)
        +getName() string
        +getSymbol() char
        +getMove(Board board) int
        +~Player()
    }

    class HumanPlayer {
        +HumanPlayer(string name, char symbol)
        +getMove(Board board) int
    }

    class ComputerPlayer {
        -unique_ptr~Strategy~ strategy
        +ComputerPlayer(string name, char symbol, unique_ptr~Strategy~ strategy)
        +getMove(Board board) int
        +setStrategy(unique_ptr~Strategy~ newStrategy) void
    }

    class Strategy {
        +chooseMove(Board board, char computerSymbol) int
        +~Strategy()
    }

    class RandomStrategy {
        +chooseMove(Board board, char computerSymbol) int
    }

    class MediumStrategy {
        +chooseMove(Board board, char computerSymbol) int
    }

    class MinimaxStrategy {
        -minimax(Board board, bool isMaximizing, char computerSymbol, char opponentSymbol, int depth) int
        +chooseMove(Board board, char computerSymbol) int
    }

    class Scoreboard {
        -int player1Wins
        -int player2Wins
        -int draws
        +Scoreboard()
        +addWin(int playerNumber) void
        +addDraw() void
        +getPlayer1Wins() int
        +getPlayer2Wins() int
        +getDraws() int
        +resetScores() void
        +displayScores() void
    }

    class Game {
        -Board board
        -Scoreboard scoreboard
        -unique_ptr~Player~ player1
        -unique_ptr~Player~ player2
        -int currentPlayer
        -bool againstComputer
        -bool roundFinished
        +Game()
        +setupPlayers() void
        +playRound() void
        +startNewRound() void
        +resetScore() void
        +displayScore() void
        +displayBoard() void
        -switchPlayer() void
        -checkRoundResult() void
    }

    Player <|-- HumanPlayer : inheritance
    Player <|-- ComputerPlayer : inheritance
    Strategy <|.. RandomStrategy : implements
    Strategy <|.. MediumStrategy : implements
    Strategy <|.. MinimaxStrategy : implements
    ComputerPlayer o-- Strategy : composition
    Game *-- Board : composition
    Game *-- Scoreboard : composition
    Game o-- Player : aggregation (player1, player2)
```

## Legend

- `Player <|-- HumanPlayer` / `ComputerPlayer`: inheritance from the abstract base class.
- `Strategy <|.. RandomStrategy`: the three strategies implement the `Strategy` interface.
- `ComputerPlayer o-- Strategy`: composition. `ComputerPlayer` owns a `std::unique_ptr<Strategy>`, so the
  algorithm can be replaced at runtime with `setStrategy()` without changing the class.
- `Game *-- Board`, `Game *-- Scoreboard`: the game owns the board and the scoreboard.
- `Game o-- Player`: the game holds the two players through base-class pointers, which is where
  polymorphism happens.
