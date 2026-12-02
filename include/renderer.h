#pragma once

class Board;
class Piece;

// Ve game ra console Windows (khung, khoi co mau, thong ke)
class Renderer {
public:
    Renderer();

    // piece = nullptr thi chi ve ban choi, khong ve khoi dang roi
    void draw(const Board& board, const Piece* piece, int totalLines, int fallDelayMs);
    void showGameOver();

private:
    void setColor(int code);
    static int colorOf(char cell);

    void* console;      // HANDLE cua console
    int currentColor;   // mau dang dung, de tranh goi API thua
};
