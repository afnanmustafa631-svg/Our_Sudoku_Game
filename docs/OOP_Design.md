# OOP Design Notes

## Classes and responsibilities

| Class | Responsibility |
|---|---|
| `Board` | Owns the 3x3 grid. Validates moves, places symbols, detects wins and draws, resets itself. |
| `Player` | Abstract base class: a name, a symbol, and a pure virtual `getMove()`. |
| `HumanPlayer` | Implements `getMove()` by reading and validating keyboard input. |
| `ComputerPlayer` | Implements `getMove()` by delegating to a `Strategy` object. |
| `Strategy` | Interface with one method: `chooseMove(board, computerSymbol)`. |
| `RandomStrategy` | Easy: a random empty cell. |
| `MediumStrategy` | Medium: win, else block, else centre, else corner, else random. |
| `MinimaxStrategy` | Hard: full Minimax search. |
| `Scoreboard` | Counts wins for each side and draws; can be reset. |
| `Game` | Owns the board, the scoreboard and the two players; runs the menus and the turn loop. |

## Where each OOP concept appears

### Encapsulation

`Board` keeps `char cells[3][3]` private. Nothing outside the class can write to the grid directly:
every change goes through `makeMove()`, which checks the range (1-9), checks that the cell is empty and
checks that the symbol is `X` or `O`. `Scoreboard` in the same way exposes only `addWin()`, `addDraw()`
and the getters, so the counters cannot be corrupted from outside.

### Inheritance

```cpp
class Player { ... virtual int getMove(const Board& board) = 0; virtual ~Player(); };
class HumanPlayer : public Player { ... int getMove(const Board& board) override; };
class ComputerPlayer : public Player { ... int getMove(const Board& board) override; };
```

`Player` holds the data and the interface that every player has; the two subclasses provide the two
different ways of producing a move. The virtual destructor matters because `Game` deletes players
through `std::unique_ptr<Player>`.

### Polymorphism

`Game` stores `std::unique_ptr<Player> player1` and `player2`. During the turn loop it simply calls
`player->getMove(board)` and never asks which subclass it is holding. Swapping a human for a computer
requires no change to the loop.

### Strategy pattern

The computer's difficulty is separated from the computer player:

```cpp
class Strategy {
public:
    virtual int chooseMove(const Board& board, char computerSymbol) = 0;
    virtual ~Strategy() = default;
};
```

`ComputerPlayer` owns a `std::unique_ptr<Strategy>` and calls `strategy->chooseMove(board, symbol)`.
Choosing Easy, Medium or Hard creates a different concrete strategy, and `setStrategy()` allows the
algorithm to be changed while the program is running. Adding a fourth difficulty later means adding one
new class and no change to `ComputerPlayer` or `Game`.

## Class interaction during a round

1. `Game::setupPlayers()` asks for the mode, the symbol and the starting player, then builds the two
   players with `std::make_unique<HumanPlayer>` / `std::make_unique<ComputerPlayer>`.
2. `Game::playRound()` loops: display the board, ask the current player for a move, validate it,
   place it, check for a win or a draw.
3. When the round ends, `Scoreboard` is updated and the player is offered New Round or Reset Score.
