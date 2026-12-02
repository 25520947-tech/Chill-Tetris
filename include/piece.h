#pragma once

class Board;

// Khoi dang roi: hinh dang (ma tran 4x4), vi tri, di chuyen va xoay.
class Piece {
public:
    static const int SIZE = 4;
    static const int TYPES = 7;   // I, O, T, S, Z, J, L

    Piece();

    // Dat khoi moi theo loai (0..TYPES-1) o dinh ban choi
    void spawn(int type);

    char cell(int row, int col) const { return shape[row][col]; }
    int x() const { return px; }
    int y() const { return py; }

    // Dich chuyen (dx, dy) neu khong va cham. Tra ve true neu thanh cong
    bool move(const Board& board, int dx, int dy);

    // Roi xuong thap nhat co the
    void hardDrop(const Board& board);

    // Xoay 90 do theo chieu kim dong ho, co wall kick. Tra ve true neu xoay duoc
    bool rotate(const Board& board);

    // Khoa khoi vao ban choi
    void lockInto(Board& board) const;

private:
    char shape[SIZE][SIZE];
    int px, py;

    static const char SHAPES[TYPES][SIZE][SIZE];
};
