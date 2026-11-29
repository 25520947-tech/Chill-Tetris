#pragma once
#include "board.h"

// Xoay khối 90 độ theo chiều kim đồng hồ, có "kick" ngang khi vướng tường.
// Trả về true nếu xoay thành công.
bool rotateBlock(
    char piece[4][4],
    const char board[H][W],
    int& pieceX,
    int pieceY
);