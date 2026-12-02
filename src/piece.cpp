#include "piece.h"
#include "board.h"

const char Piece::SHAPES[Piece::TYPES][Piece::SIZE][Piece::SIZE] = {
    {{' ',' ',' ',' '}, {'I','I','I','I'}, {' ',' ',' ',' '}, {' ',' ',' ',' '}}, // I
    {{' ',' ',' ',' '}, {' ','O','O',' '}, {' ','O','O',' '}, {' ',' ',' ',' '}}, // O
    {{' ',' ',' ',' '}, {' ','T',' ',' '}, {'T','T','T',' '}, {' ',' ',' ',' '}}, // T
    {{' ',' ',' ',' '}, {' ','S','S',' '}, {'S','S',' ',' '}, {' ',' ',' ',' '}}, // S
    {{' ',' ',' ',' '}, {'Z','Z',' ',' '}, {' ','Z','Z',' '}, {' ',' ',' ',' '}}, // Z
    {{' ',' ',' ',' '}, {'J',' ',' ',' '}, {'J','J','J',' '}, {' ',' ',' ',' '}}, // J
    {{' ',' ',' ',' '}, {' ',' ','L',' '}, {'L','L','L',' '}, {' ',' ',' ',' '}}  // L
};

Piece::Piece() : px(5), py(0) {
    spawn(0);
}

void Piece::spawn(int type) {
    for (int i = 0; i < SIZE; i++)
        for (int j = 0; j < SIZE; j++)
            shape[i][j] = SHAPES[type][i][j];
    px = 5;
    py = 0;
}

bool Piece::move(const Board& board, int dx, int dy) {
    if (!board.canPlace(shape, px + dx, py + dy))
        return false;
    px += dx;
    py += dy;
    return true;
}

void Piece::hardDrop(const Board& board) {
    while (move(board, 0, 1)) {
    }
}

bool Piece::rotate(const Board& board) {
    char rotated[SIZE][SIZE];

    // Xoay ma tran 4x4 90 do theo chieu kim dong ho
    for (int row = 0; row < SIZE; row++)
        for (int col = 0; col < SIZE; col++)
            rotated[col][SIZE - 1 - row] = shape[row][col];

    // Thu vi tri hien tai truoc, roi dich ngang neu bi vuong tuong
    const int kicks[] = {0, -1, 1, -2, 2};

    for (int kick : kicks) {
        if (board.canPlace(rotated, px + kick, py)) {
            px += kick;
            for (int row = 0; row < SIZE; row++)
                for (int col = 0; col < SIZE; col++)
                    shape[row][col] = rotated[row][col];
            return true;
        }
    }
    return false;
}

void Piece::lockInto(Board& board) const {
    board.lock(shape, px, py);
}
