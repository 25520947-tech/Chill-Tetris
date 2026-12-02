#pragma once

// Ban choi: luu cac o da khoa, kiem tra va cham, xoa hang day.
class Board {
public:
    static const int H = 20;   // so hang (gom 2 hang vien)
    static const int W = 15;   // so cot (gom 2 cot vien)

    Board();
    void reset();

    char at(int row, int col) const { return cells[row][col]; }

    // true neu khoi (ma tran 4x4) dat tai (px, py) nam trong vung choi va khong de len o nao
    bool canPlace(const char shape[4][4], int px, int py) const;

    // Ghi khoi vao ban choi (khoa khoi)
    void lock(const char shape[4][4], int px, int py);

    // Xoa cac hang day, tra ve so hang da xoa
    int clearFullLines();

    // true neu cac khoi chat toi hang tren cung (thua game)
    bool isTopReached() const;

private:
    char cells[H][W];
};
