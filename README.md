# Console Chess

A two-player chess game for the terminal, written in C++11 with no external dependencies. It validates how every piece moves, including blocked paths and captures.

Built as a first-semester Computer Programming project at Bahria University.

```text
  a b c d e f g h
8 r n b q k b n r 8
7 p p p p p p p p 7
6 - - - - - - - - 6
5 - - - - - - - - 5
4 - - - - P - - - 4
3 - - - - - - - - 3
2 P P P P - P P P 2
1 R N B Q K B N R 1
  a b c d e f g h
Black's turn. Enter move (e.g., e2 e4):
```

## Features

- Standard 8×8 setup. White is uppercase, Black is lowercase, and White moves first
- Movement rules for pawns, rooks, knights, bishops, queens and kings
- Path checking, so only knights can jump over pieces
- Captures, including diagonal pawn captures
- Rejection of malformed input, off-board squares and moves of the opponent's pieces

## Build and run

Requires a C++11 compiler. CMake 3.10+ is optional.

```bash
git clone https://github.com/Shaariff53/Console-Chess-Game-CPP.git
cd Console-Chess-Game-CPP
g++ -std=c++11 -o chess src/chess.cpp
./chess
```

With CMake, which also builds the tests:

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build --output-on-failure
```

## How to play

Enter a move as `source destination`, for example `e2 e4` or `g1 f3`. Type `quit` to end the game.

## How it works

| Function | Responsibility |
|---|---|
| `initializeBoard`, `printBoard` | Set up and draw the board |
| `parsePosition` | Convert a square such as `e2` to array indices |
| `isValidPawnMove` … `isValidKingMove` | Movement rule for each piece |
| `canLandOn` | Shared check that a destination is empty or holds an opponent |
| `isValidMove` | Check ownership, then dispatch to the piece rule |
| `makeMove`, `playGame` | Apply a move and alternate turns |

```text
├── src/chess.cpp          # Game
├── tests/test_chess.cpp   # Move-rule regression tests
└── CMakeLists.txt
```

## Limitations

The game checks how pieces move, not the full rules of chess. Check, checkmate, stalemate, castling, en passant and promotion are not implemented.

## Possible next steps

- Check and checkmate detection
- Castling, en passant and promotion
- Move history and undo

## Authors

Muhammad Bin Ahsan, Shaariff Mujtaba Bhatti and Laiba Tahir.

## License

[MIT](LICENSE)
