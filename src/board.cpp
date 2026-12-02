#include "board.h"

Board::Board() {
    reset();
}

void Board::reset() {
    for (int i = 0; i < H; i++)
        for (int j = 0; j < W; j++)
            cells[i][j] = (i == 0 || i == H - 1 || j == 0 || j == W - 1) ? '#' : ' ';
}

bool Board::canPlace(const char shape[4][4], int px, int py) const {
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 4; j++) {
            if (shape[i][j] == ' ')
                continue;

            int col = px + j;
            int row = py + i;

            if (col < 1 || col >= W - 1 || row < 1 || row >= H - 1)
                return false;

            if (cells[row][col] != ' ')
                return false;
        }
    }
    return true;
}

void Board::lock(const char shape[4][4], int px, int py) {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (shape[i][j] != ' ')
                cells[py + i][px + j] = shape[i][j];
}

int Board::clearFullLines() {
    int cleared = 0;

    for (int i = H - 2; i > 0; --i) {
        bool full = true;
        for (int j = 1; j < W - 1; ++j) {
            if (cells[i][j] == ' ') {
                full = false;
                break;
            }
        }

        if (full) {
            ++cleared;

            // Keo cac hang phia tren xuong mot hang
            for (int ii = i; ii > 1; --ii)
                for (int jj = 1; jj < W - 1; ++jj)
                    cells[ii][jj] = cells[ii - 1][jj];

            for (int jj = 1; jj < W - 1; ++jj)
                cells[1][jj] = ' ';

            ++i; // kiem tra lai cung hang vua duoc keo xuong
        }
    }
    return cleared;
}

bool Board::isTopReached() const {
    for (int j = 1; j < W - 1; j++)
        if (cells[2][j] != ' ')
            return true;
    return false;
}
