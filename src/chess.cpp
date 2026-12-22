/**
 * @file chess.cpp
 * @brief A console-based chess game implementation in C++
 * @author Muhammad Bin Ahsan, Shaariff Mujtaba Bhatti, Laiba Tahir
 * @date 2024
 * @version 1.0
 * 
 * This program implements a two-player chess board with:
 * - Full board initialization with standard piece positions
 * - Move validation for all piece types
 * - Two-player turn-based gameplay
 * - Coordinate notation input (e.g. "e2 e4")
 * 
 * To compile: g++ -std=c++11 -o chess src/chess.cpp
 * To run: ./chess
 */

#include <iostream>
#include <string>
#include <cctype>
#include <cmath>

using namespace std;

const int BOARD_SIZE = 8;
char board[BOARD_SIZE][BOARD_SIZE];

// ============================================================================
// BOARD INITIALIZATION AND DISPLAY
// ============================================================================

// Initialize the chessboard. Row index is (rank - 1), so row 0 is rank 1 (White's
// back rank) and row 7 is rank 8 (Black's back rank).
void initializeBoard() {
    for (int i = 0; i < BOARD_SIZE; ++i) {
        board[1][i] = 'P'; // White pawns
        board[6][i] = 'p'; // Black pawns
    }
    const char white_pieces[] = { 'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R' };
    const char black_pieces[] = { 'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r' };
    for (int i = 0; i < BOARD_SIZE; ++i) {
        board[0][i] = white_pieces[i];
        board[7][i] = black_pieces[i];
    }
    for (int i = 2; i < 6; ++i) {
        for (int j = 0; j < BOARD_SIZE; ++j) {
            board[i][j] = '-';
        }
    }
}

// Print the chessboard
void printBoard() {
    cout << "  a b c d e f g h\n";
    for (int i = BOARD_SIZE - 1; i >= 0; --i) {
        cout << i + 1 << " ";
        for (int j = 0; j < BOARD_SIZE; ++j) {
            cout << board[i][j] << " ";
        }
        cout << i + 1 << "\n";
    }
    cout << "  a b c d e f g h\n";
}

// Convert chess notation to board coordinates
bool parsePosition(const string& position, int& row, int& col) {
    if (position.length() != 2) return false;
    col = position[0] - 'a';
    row = position[1] - '1';
    return row >= 0 && row < BOARD_SIZE && col >= 0 && col < BOARD_SIZE;
}

// True if the square is empty or holds an opponent's piece
bool canLandOn(int row, int col, char player) {
    unsigned char piece = board[row][col];
    if (piece == '-') return true;
    return (player == 'w') ? islower(piece) != 0 : isupper(piece) != 0;
}

// Validate pawn moves
bool isValidPawnMove(int srcRow, int srcCol, int destRow, int destCol, char player) {
    int direction = (player == 'w') ? 1 : -1; // White advances to higher ranks
    bool isOpponentPiece = (player == 'w') ? islower(board[destRow][destCol]) : isupper(board[destRow][destCol]);

    // Regular move
    if (srcCol == destCol && board[destRow][destCol] == '-') {
        if (destRow - srcRow == direction) return true;
        int startRow = (player == 'w') ? 1 : 6;
        return srcRow == startRow && destRow - srcRow == 2 * direction &&
            board[srcRow + direction][srcCol] == '-';
    }

    // Capture move
    if (abs(srcCol - destCol) == 1 && destRow - srcRow == direction && isOpponentPiece) {
        return true;
    }

    return false;
}


// Validate rook moves
bool isValidRookMove(int srcRow, int srcCol, int destRow, int destCol, char player) {
    if (srcRow != destRow && srcCol != destCol) return false;
    if (srcRow == destRow && srcCol == destCol) return false;
    int rowStep = (destRow > srcRow) - (destRow < srcRow);
    int colStep = (destCol > srcCol) - (destCol < srcCol);
    for (int r = srcRow + rowStep, c = srcCol + colStep; r != destRow || c != destCol; r += rowStep, c += colStep) {
        if (board[r][c] != '-') return false;
    }
    return canLandOn(destRow, destCol, player);
}

// Validate bishop moves
bool isValidBishopMove(int srcRow, int srcCol, int destRow, int destCol, char player) {
    if (abs(srcRow - destRow) != abs(srcCol - destCol)) return false;
    int rowStep = (srcRow < destRow) ? 1 : -1;
    int colStep = (srcCol < destCol) ? 1 : -1;
    for (int r = srcRow + rowStep, c = srcCol + colStep; r != destRow; r += rowStep, c += colStep) {
        if (board[r][c] != '-') return false;
    }
    return canLandOn(destRow, destCol, player);
}

// Validate knight moves
bool isValidKnightMove(int srcRow, int srcCol, int destRow, int destCol, char player) {
    int rowDiff = abs(srcRow - destRow);
    int colDiff = abs(srcCol - destCol);

    return ((rowDiff == 2 && colDiff == 1) || (rowDiff == 1 && colDiff == 2)) &&
        canLandOn(destRow, destCol, player);
}

// Validate queen moves
bool isValidQueenMove(int srcRow, int srcCol, int destRow, int destCol, char player) {
    return isValidRookMove(srcRow, srcCol, destRow, destCol, player) ||
        isValidBishopMove(srcRow, srcCol, destRow, destCol, player);
}

// Validate king moves
bool isValidKingMove(int srcRow, int srcCol, int destRow, int destCol, char player) {
    int rowDiff = abs(srcRow - destRow);
    int colDiff = abs(srcCol - destCol);

    return rowDiff <= 1 && colDiff <= 1 && canLandOn(destRow, destCol, player);
}

// Validate moves for a piece
bool isValidMove(int srcRow, int srcCol, int destRow, int destCol, char player) {
    char piece = board[srcRow][srcCol];
    if (player == 'w' && !isupper(piece)) return false;
    if (player == 'b' && !islower(piece)) return false;
    piece = tolower(piece);

    switch (piece) {
    case 'p': return isValidPawnMove(srcRow, srcCol, destRow, destCol, player);
    case 'r': return isValidRookMove(srcRow, srcCol, destRow, destCol, player);
    case 'n': return isValidKnightMove(srcRow, srcCol, destRow, destCol, player);
    case 'b': return isValidBishopMove(srcRow, srcCol, destRow, destCol, player);
    case 'q': return isValidQueenMove(srcRow, srcCol, destRow, destCol, player);
    case 'k': return isValidKingMove(srcRow, srcCol, destRow, destCol, player);
    default: return false;
    }
}

// Execute a move
bool makeMove(const string& move, char player) {
    int srcRow, srcCol, destRow, destCol;
    if (move.length() != 5 || move[2] != ' ') {
        cout << "Invalid move format!\n";
        return false;
    }
    string src = move.substr(0, 2), dest = move.substr(3, 2);

    if (!parsePosition(src, srcRow, srcCol) || !parsePosition(dest, destRow, destCol)) {
        cout << "Invalid move format!\n";
        return false;
    }

    if (isValidMove(srcRow, srcCol, destRow, destCol, player)) {
        board[destRow][destCol] = board[srcRow][srcCol];
        board[srcRow][srcCol] = '-';
        return true;
    }
    cout << "Invalid move!\n";
    return false;
}

// Main game loop
void playGame() {
    char currentPlayer = 'w';
    string move;

    while (true) {
        printBoard();
        cout << (currentPlayer == 'w' ? "White" : "Black") << "'s turn. Enter move (e.g., e2 e4): ";
        if (!getline(cin, move)) {
            cout << "\nGame ended!\n";
            break;
        }

        if (move == "quit") {
            cout << "Game ended!\n";
            break;
        }

        if (makeMove(move, currentPlayer)) {
            currentPlayer = (currentPlayer == 'w' ? 'b' : 'w');
        }
    }
}

int main() {
    initializeBoard();
    playGame();
    return 0;
}
