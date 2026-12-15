# Test Cases and Recorded Results

All automated checks live in `tests/tests.cpp`. The table below is the exact output of the last run
(kept in `tests/TEST_RESULTS.txt`), so every result listed here was produced by running the code.

**Last recorded run: 47 checks, 47 passed, 0 failed.**

## How to reproduce

```bash
g++ -std=c++17 -Isrc src/board.cpp src/player.cpp src/humanplayer.cpp src/computerplayer.cpp \
    src/strategy.cpp src/randomstrategy.cpp src/mediumstrategy.cpp src/minimaxstrategy.cpp \
    src/scoreboard.cpp tests/tests.cpp -o tests
./tests
```

## Board

| # | Test case | Result |
|---|---|---|
| 1 | empty board has no winner | PASS |
| 2 | empty board is not a draw | PASS |
| 3 | empty board has 9 available moves | PASS |
| 4 | position 0 is invalid | PASS |
| 5 | position 10 is invalid | PASS |
| 6 | position 1 is valid on empty board | PASS |
| 7 | valid move accepted | PASS |
| 8 | occupied cell rejected | PASS |
| 9 | invalid symbol rejected | PASS |
| 10 | getCell returns the placed symbol | PASS |
| 11 | getCell out of range returns null char | PASS |
| 12 | 8 available moves after one move | PASS |
| 13 | reset clears the board | PASS |
| 14 | row 1 win detected | PASS |
| 15 | row 2 win detected | PASS |
| 16 | row 3 win detected | PASS |
| 17 | column 1 win detected | PASS |
| 18 | column 2 win detected | PASS |
| 19 | column 3 win detected | PASS |
| 20 | main diagonal win detected | PASS |
| 21 | anti diagonal win detected | PASS |
| 22 | full board with no line has no winner | PASS |
| 23 | full board with no line is a draw | PASS |
| 24 | no available moves on a full board | PASS |
| 25 | board with an empty cell is not a draw | PASS |

## Scoreboard

| # | Test case | Result |
|---|---|---|
| 26 | new scoreboard starts at zero | PASS |
| 27 | player 1 win counted | PASS |
| 28 | player 2 win counted | PASS |
| 29 | draw counted | PASS |
| 30 | reset clears the scores | PASS |

## Strategies

| # | Test case | Result |
|---|---|---|
| 31 | random strategy returns a position in range | PASS |
| 32 | random strategy returns an empty cell | PASS |
| 33 | random strategy returns -1 on a full board | PASS |
| 34 | medium strategy completes its own line | PASS |
| 35 | medium strategy blocks the opponent | PASS |
| 36 | medium strategy takes the centre when free | PASS |
| 37 | medium strategy returns -1 on a full board | PASS |
| 38 | minimax completes its own line | PASS |
| 39 | minimax blocks the opponent | PASS |
| 40 | minimax returns -1 on a full board | PASS |
| 41 | minimax never loses in 100 games against random play | PASS |

## Player hierarchy

| # | Test case | Result |
|---|---|---|
| 42 | human player keeps its name | PASS |
| 43 | human player keeps its symbol | PASS |
| 44 | computer player name through the base class | PASS |
| 45 | computer player symbol through the base class | PASS |
| 46 | base-class pointer asks the computer for a move | PASS |
| 47 | strategy can be swapped at runtime | PASS |

## Manual scenarios

These are checked by running the game itself, since they need interactive input.

| # | Scenario | Steps | Expected result |
|---|---|---|---|
| 1 | Player vs Player win | Mode 1, symbol X, Player 1 starts, play 1, 4, 2, 5, 3 | Player 1 wins, scoreboard shows Player 1 Wins: 1 |
| 2 | Player vs Player draw | Mode 1, fill the board with no line | The round ends as a draw and Draws increases by 1 |
| 3 | Player vs Computer, Easy | Mode 2, difficulty 1 | Computer picks random empty cells |
| 4 | Player vs Computer, Medium | Mode 2, difficulty 2 | Computer completes its own line when it can, otherwise blocks |
| 5 | Player vs Computer, Hard | Mode 2, difficulty 3 | Computer never loses; best result for the human is a draw |
| 6 | Occupied cell rejected | Enter a cell that is already taken | Message asking for the move again, board unchanged |
| 7 | Out of range rejected | Enter 0 or 10 | Message asking for the move again |
| 8 | Non-numeric input rejected | Enter a letter | Message asking for the move again |
| 9 | New Round | Finish a round, choose New Round | Board is cleared, scores are kept |
| 10 | Reset Score | Choose Reset Score | Board is cleared and the three counters return to zero |
| 11 | Who starts each round | Finish a round, choose New Round | The starting player is asked again for the new round |

## Known limitations

- The console version only accepts uppercase `X` and `O` when choosing a symbol; lowercase input is rejected.
- Medium and Hard can look similar in short play, because both win and block correctly; the difference shows
  when the human plays perfectly, where Medium can still be beaten and Hard cannot.
- If standard input is closed (end of file) while the game is asking for a move, the input loop keeps
  re-asking. Interactive use is not affected.
- The Qt GUI in `gui/` is a placeholder and is not part of the submitted build.
