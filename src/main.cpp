#include <iostream>
#include <conio.h>
#include <windows.h>
#include <cstdlib>
#include <ctime>
#include "board.h"
#include "removeLine.h"
#include "rotation.h"
#include "sound.h"
#include "color.h"
#include <memory>
#include "blocks.h"

using namespace std;

char board[H][W] = {};

int x, y, b;

// Phần 5 khai báo hằng số và biến quản lí tốc độ rơi
const int TOC_DO_BAN_DAU = 500;
const int TOC_DO_NHANH_NHAT = 100;
const int BUOC_GIAM_THOI_GIAN = 40;
int tocDoRoi = TOC_DO_BAN_DAU;
int tongSoDongDaXoa = 0;

// Thoi diem khoi roi lan cuoi (ms). Dat ve 0 de ep khoi roi/cham day ngay
ULONGLONG lastDrop = 0;

char blocks[7][4][4] = {
    {{' ',' ',' ',' '}, {'I','I','I','I'}, {' ',' ',' ',' '}, {' ',' ',' ',' '}}, // I
    {{' ',' ',' ',' '}, {' ','O','O',' '}, {' ','O','O',' '}, {' ',' ',' ',' '}}, // O
    {{' ',' ',' ',' '}, {' ','T',' ',' '}, {'T','T','T',' '}, {' ',' ',' ',' '}}, // T
    {{' ',' ',' ',' '}, {' ','S','S',' '}, {'S','S',' ',' '}, {' ',' ',' ',' '}}, // S
    {{' ',' ',' ',' '}, {'Z','Z',' ',' '}, {' ','Z','Z',' '}, {' ',' ',' ',' '}}, // Z
    {{' ',' ',' ',' '}, {'J',' ',' ',' '}, {'J','J','J',' '}, {' ',' ',' ',' '}}, // J
    {{' ',' ',' ',' '}, {' ',' ','L',' '}, {'L','L','L',' '}, {' ',' ',' ',' '}}  // L
};

const int SO_KHOI = sizeof(blocks) / sizeof(blocks[0]);

std::unique_ptr<Blocks> activeBlock;

void loadActiveBlock() {
    if (b == 1)
        activeBlock.reset(new OBlock(blocks[b]));
    else
        activeBlock.reset(new RotatableBlock(blocks[b]));
}

bool canMove(int dx, int dy) 
{
    const char (*shape)[4] = activeBlock->getShape();

    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (shape[i][j] != ' ') {
                int xt = x + j + dx;
                int yt = y + i + dy;

                if (xt < 1 || xt >= W - 1 || yt >= H - 1)
                    return false;

                if (board[yt][xt] != ' ')
                    return false;
            }

    return true;
}

void softDrop() {
    // Xuống nhanh một hàng
    if (canMove(0, 1))
        y++;
}

void hardDrop() {
    // Space đưa khối xuống vị trí thấp nhất có thể
    while (canMove(0, 1))
        y++;
    lastDrop = 0; // Ep khoi cham day va khoa lai ngay, khong cho them
}

void handleArrowKey(int arrowKey) {
    if (arrowKey == 75 && canMove(-1, 0)) { x--; sound_DiChuyenNgang(); }      // ←
    else if (arrowKey == 77 && canMove(1, 0)) { x++; sound_DiChuyenNgang(); }  // →
    else if (arrowKey == 80) softDrop();                                       // ↓
    else if (arrowKey == 72) {                                                 // ↑ xoay
        if (activeBlock->rotate(board, x, y))
            sound_XoayKhoi();
    }
}

void handleDropInput(int key) 
{
    // Phím mũi tên trong _getch() gồm mã mở rộng rồi đến mã phím
    if (key == 0 || key == 0xE0) {
        handleArrowKey(_getch());
        return;
    }

    if (key == 's' || key == 'S') 
    {
        softDrop();
    }
    else if (key == ' ') 
    {
        hardDrop();
    }
}

void block2Board() 
{
    const char (*shape)[4] = activeBlock->getShape();

    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (shape[i][j] != ' ')
                board[y + i][x + j] = shape[i][j];
}

void boardDelBlock() 
{
    const char (*shape)[4] = activeBlock->getShape();

    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (shape[i][j] != ' ')
                board[y + i][x + j] = ' ';
}

void initBoard() {
    for (int i = 0; i < H; i++)
        for (int j = 0; j < W; j++)
            if (i == 0 || i == H - 1 || j == 0 || j == W - 1) board[i][j] = '#';
            else board[i][j] = ' ';
}

// PHẦN 5: HÀM CẬP NHẬT TỐC ĐỘ RƠI KHI XÓA DÒNG
// Tham số SoDongXoa: số hàng đầy vừa bị xóa ở lượt khối chạm đáy hiện tại
void CapNhatTocDo(int SoDongXoa) {
    // Nếu lượt này không xóa được dòng nào thì giữ nguyên tốc độ, thoát hàm sớm
    if (SoDongXoa <= 0) return;

    // 1. Cộng dồn số dòng vừa phá vào tổng số dòng đã xóa của ván chơi
    tongSoDongDaXoa += SoDongXoa;

    // 2. Giảm thời gian chờ (tăng tốc độ rơi): xóa càng nhiều dòng cùng lúc giảm càng nhiều
    tocDoRoi -= SoDongXoa * BUOC_GIAM_THOI_GIAN;

    // 3. Chặn dưới (Clamping): đảm bảo độ trễ không bao giờ giảm thấp hơn 100ms
    if (tocDoRoi < TOC_DO_NHANH_NHAT) {
        tocDoRoi = TOC_DO_NHANH_NHAT;
    }
}

// Phan 2: chinh sua lai khung vien va khoi sao cho vuong vuc
void draw() {
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    COORD cursorPos = { 0, 0 };
    SetConsoleCursorPosition(hConsole, cursorPos);
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            // Ve 4 goc khung vien
            if (i == 0 && j == 0)
            {
                setColor(getCellColor('#'));
                cout << " ╔";
            }
            else if (i == 0 && j == W - 1)
            {
                setColor(getCellColor('#'));
                cout << "╗ ";
            }
            else if (i == H - 1 && j == 0)
            {
                setColor(getCellColor('#'));
                cout << " ╚";
            }
            else if (i == H - 1 && j == W - 1)
            {
                setColor(getCellColor('#'));
                cout << "╝ ";
            }
            // Ve canh tren va canh duoi
            else if (i == 0 || i == H - 1)
            {
                setColor(getCellColor('#'));
                cout << "══";
            }
            // Ve canh trai va canh phai (ap sat vao long bang)
            else if (j == 0)
            {
                setColor(getCellColor('#'));
                cout << " ║";
            }
            else if (j == W - 1)
            {
                setColor(getCellColor('#'));
                cout << "║ ";
            }
            // Ve long bang: khoang trong hoac block vuong
            else if (board[i][j] == ' ') cout << "  ";
            else
            {
                setColor(getCellColor(board[i][j]));
                cout << "██";
            }
        }
        cout << '\n';
    }

    setColor(7); // Trả về màu trắng mặc định của console
    // Phần 5: Hiển thị thông số để quan sát tốc độ rơi
    cout << " So dong da xoa: " << tongSoDongDaXoa
        << " | Toc do (ms): " << tocDoRoi << "      " << '\n';
}

int main() {
    SetConsoleOutputCP(65001); // Bat UTF-8 de hien thi ky tu khung va khoi dac
    system("cls");             // Xoa man hinh dung 1 lan truoc khi bat dau
    srand(static_cast<unsigned int>(time(0)));
    x = 5; y = 0; b = rand() % SO_KHOI;
    initBoard();
    loadActiveBlock();
    initSound();           // Khoi tao he thong am thanh
    sound_BatDauNhacNen(); // Bat dau phat nhac nen

    lastDrop = GetTickCount64();
    draw();

    bool quit = false;

    while (!quit) {
        boardDelBlock();
        bool changed = false;

        // 1. Doc HET cac phim dang cho, khong bo sot phim nao
        while (_kbhit()) {
            int key = _getch();
            changed = true;

            // Xu ly phim S, mui ten va Space
            handleDropInput(key);

            if (key != 0 && key != 0xE0) 
            {
                char c = static_cast<char>(key);

                if ((c == 'a' || c == 'A') && canMove(-1, 0)) {
                    x--;
                    sound_DiChuyenNgang();
                }

                if ((c == 'd' || c == 'D') && canMove(1, 0)) {
                    x++;
                    sound_DiChuyenNgang();
                }

                else if (c == 'x' || c == 'X') 
                {
                    softDrop();
                }

                if (c == 'w' || c == 'W') {
                    if (activeBlock->rotate(board, x, y))
                        sound_XoayKhoi();
                }

                if (c == 'q' || c == 'Q')
                    quit = true;
            }
        }

        // 2. Khoi roi theo bo dem thoi gian rieng, khong phu thuoc Sleep
        ULONGLONG now = GetTickCount64();
        if (!quit && now - lastDrop >= (ULONGLONG)tocDoRoi) {
            lastDrop = now;
            changed = true;

            if (canMove(0, 1)) {
                y++;
            }
            else {
                block2Board();

                // Phần 5: Gọi removeLine() và cập nhật tốc độ rơi
                int SoDongXoa = removeLine();
                CapNhatTocDo(SoDongXoa);

                if (SoDongXoa > 0) {
                    sound_XoaKhoi(); // Phat am thanh khi co hang duoc xoa
                }

                bool isOver = false;
                for (int j = 1; j < W - 1; j++) {
                    if (board[2][j] != ' ') {
                        isOver = true;
                        break;
                    }
                }
                if (isOver) {
                    draw();
                    cout << "\n";
                    cout << "           GAME OVER!" << endl;
                    cout << "       Hay choi lai nhe!!" << endl;

                    sound_KetThuc();
                    Sleep(1500);
                    break;
                }

                x = 5; y = 0; b = rand() % SO_KHOI;
                loadActiveBlock();
                lastDrop = GetTickCount64();
            }
        }

        block2Board();

        // 3. Chi ve lai man hinh khi co thay doi
        if (changed)
            draw();

        Sleep(10); // Nghi ngan de khong chiem 100% CPU
    }

    closeSound();
    return 0;
}