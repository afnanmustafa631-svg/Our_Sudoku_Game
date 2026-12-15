# The Minimax Algorithm (Hard level)

The Hard computer player uses Minimax, a search algorithm that plays the game out to the end and
picks the move with the best guaranteed outcome. Because Tic-Tac-Toe is small, the full game tree can
be searched, so Hard can never lose: it wins if the opponent makes a mistake, and draws otherwise.

## The idea

- **Maximizing player**: the computer. It picks the move with the highest score.
- **Minimizing player**: the human. We assume the human plays perfectly, so the search picks the
  move that is worst for the computer among the moves the human could answer with.
- The search recurses until the board is decided: a win, a loss, or a draw.

## Scoring

| Result from the computer's point of view | Score |
|---|---|
| Computer wins | `10 - depth` |
| Computer loses | `depth - 10` |
| Draw | `0` |

`depth` is how many moves deep the result was found. Subtracting the depth means the computer prefers
to win **quickly** (`10 - depth` is higher for a shallow win) and to lose **slowly** (`depth - 10` is
higher for a deep loss, which delays the defeat and leaves room for an opponent mistake).

## Pseudocode

```
minimax(board, isMaximizing, computerSymbol, opponentSymbol, depth):
    if board has a winner:
        return 10 - depth   if the winner is the computer
        return depth - 10   if the winner is the opponent
    if board is a draw:
        return 0

    if isMaximizing:
        best = -infinity
        for each empty cell:
            play computerSymbol on that cell
            best = max(best, minimax(..., isMaximizing = false, depth + 1))
            undo the move
        return best
    else:
        best = +infinity
        for each empty cell:
            play opponentSymbol on that cell
            best = min(best, minimax(..., isMaximizing = true, depth + 1))
            undo the move
        return best
```

`chooseMove()` is the entry point: it plays each legal move for the computer, scores the resulting
position with `minimax()`, and returns the move with the highest score.

## Complexity

A full search of Tic-Tac-Toe visits at most 9! = 362,880 leaf paths, and the first move already cuts
this down by a factor of about 9. On any modern machine the move is computed in well under a second,
so no pruning (alpha-beta) was needed. Alpha-beta pruning would be the next optimisation if the board
were larger.

## Where it lives in the code

- `src/MinimaxStrategy.h` / `src/MinimaxStrategy.cpp`
- `chooseMove()` builds the candidate moves and picks the best score.
- `minimax()` is the private recursive function that does the search.
- `ComputerPlayer` receives the strategy as a `std::unique_ptr<Strategy>`, so switching difficulty is
  just `setStrategy(std::make_unique<MinimaxStrategy>())`.

## Why it is unbeatable

The search evaluates **every** legal continuation, so the score it returns for a move is the outcome
under best play from both sides. If any move guarantees at least a draw, its score is >= 0 and it will
be chosen over a move that allows a loss. The only way to beat it is a bug in the search, which is why
`tests/tests.cpp` includes a check that plays 100 games of Minimax against random play and asserts that
Minimax never loses.
