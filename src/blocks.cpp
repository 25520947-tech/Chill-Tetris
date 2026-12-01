#include "blocks.h"
#include "rotation.h"

Blocks::Blocks(const char initialShape[4][4]) {
    for (int row = 0; row < 4; row++) {
        for (int col = 0; col < 4; col++) {
            shape_[row][col] = initialShape[row][col];
        }
    }
}

bool RotatableBlock::rotate(
    const char board[H][W],
    int& pieceX,
    int pieceY
) {
    return rotateBlock(shape_, board, pieceX, pieceY);
}

bool OBlock::rotate(
    const char[H][W],
    int&,
    int
) {
    // Khối O giữ nguyên hình dạng.
    return false;
}