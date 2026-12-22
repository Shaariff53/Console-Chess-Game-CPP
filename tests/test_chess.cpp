// Regression tests for the move rules. The game is a single source file, so it is
// included directly with its main() renamed.
#define main chess_main
#include "../src/chess.cpp"
#undef main

static int failures = 0;

static void check(bool actual, bool expected, const string& name) {
    if (actual != expected) ++failures;
    cout << (actual == expected ? "[PASS] " : "[FAIL] ") << name << "\n";
}

static void clearBoard() {
    for (auto& row : board)
        for (char& square : row) square = '-';
}

static void place(const string& square, char piece) {
    int row, col;
    parsePosition(square, row, col);
    board[row][col] = piece;
}

int main() {
    initializeBoard();
    check(makeMove("e2 e4", 'w'), true, "white pawn opens e2 e4");
    check(makeMove("d7 d5", 'b'), true, "black pawn replies d7 d5");
    check(makeMove("e4 d5", 'w'), true, "white pawn captures diagonally");
    check(makeMove("d8 d5", 'b'), true, "black queen captures along a file");
    check(makeMove("b1 c3", 'w'), true, "knight jumps over pawns");
    check(makeMove("a8 a5", 'b'), false, "rook blocked by its own pawn");
    check(makeMove("a7 a5", 'w'), false, "player cannot move opponent piece");
    check(makeMove("e2", 'w'), false, "short input is rejected");
    check(makeMove("", 'w'), false, "empty input is rejected");
    check(makeMove("z9 e4", 'w'), false, "off-board square is rejected");

    initializeBoard();
    check(makeMove("a1 a2", 'w'), false, "white cannot capture its own piece");
    check(makeMove("a8 a7", 'b'), false, "black cannot capture its own piece");

    clearBoard();
    place("a1", 'R');
    place("h1", 'r');
    place("a5", 'p');
    check(makeMove("a1 a6", 'w'), false, "rook cannot jump vertically");
    check(makeMove("a1 h1", 'w'), true, "rook captures horizontally");

    clearBoard();
    place("e2", 'P');
    place("e3", 'n');
    check(makeMove("e2 e4", 'w'), false, "pawn cannot jump on its double step");

    clearBoard();
    place("c1", 'B');
    place("e3", 'p');
    check(makeMove("c1 f4", 'w'), false, "bishop cannot jump");
    check(makeMove("c1 e3", 'w'), true, "bishop captures diagonally");

    cout << (failures ? "FAILED\n" : "All tests passed\n");
    return failures ? 1 : 0;
}
