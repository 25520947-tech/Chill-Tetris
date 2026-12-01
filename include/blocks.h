#pragma once

#include "board.h"

class Blocks {
public:
    explicit Blocks(const char initialShape[4][4]);
    virtual ~Blocks() = default;

    // Hàm ảo thuần: lớp con quyết định cách xoay.
    virtual bool rotate(
        const char board[H][W],
        int& pieceX,
        int pieceY
    ) = 0;

    const char (*getShape() const)[4] {
        return shape_;
    }

protected:
    char shape_[4][4];
};

class RotatableBlock : public Blocks {
public:
    explicit RotatableBlock(const char initialShape[4][4])
        : Blocks(initialShape) {
    }

    bool rotate(
        const char board[H][W],
        int& pieceX,
        int pieceY
    ) override;
};

class OBlock : public Blocks {
public:
    explicit OBlock(const char initialShape[4][4])
        : Blocks(initialShape) {
    }

    // Khối O xoay không đổi hình dạng.
    bool rotate(
        const char board[H][W],
        int& pieceX,
        int pieceY
    ) override;
};