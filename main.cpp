#include <iostream>
#include <conio.h>
#include <windows.h> 
#include <cstdlib>
#include <ctime>
#include "removeLine.h"
#include "sound.h"
#include "color.h"

using namespace std;

#define H 20
#define W 15

#include "rotation.h"

char board[H][W] = {};

int x, y, b;

// PHẦN 5: KHAI BÁO HẰNG SỐ VÀ BIẾN QUẢN LÝ TỐC ĐỘ RƠI
// Nguyên lý: Tốc độ rơi tỉ lệ nghịch với thời gian chờ Sleep(tocDoRoi).
// Thời gian chờ (ms) càng nhỏ thì vòng lặp chạy càng nhanh -> khối rơi càng nhanh.
const int TOC_DO_BAN_DAU = 500; // Độ trễ khởi điểm khi mới vào game: 500ms (0.5 giây / 1 bước rơi)
const int TOC_DO_NHANH_NHAT = 100;  // Giới hạn độ trễ tối thiểu: 100ms (tránh rơi quá nhanh không kịp điều khiển)
const int BUOC_GIAM_THOI_GIAN = 40; // Mỗi 1 dòng xóa được sẽ giảm bớt 40ms thời gian chờ
int tocDoRoi = TOC_DO_BAN_DAU;      // Biến lưu thời gian chờ hiện tại (ms), thay đổi động trong lúc chơi
int tongSoDongDaXoa = 0;            // Biến đếm tổng số dòng đã xóa tích lũy từ đầu ván chơi
char blocks[][4][4] = {
    // I
    { { ' ','I',' ',' ' },
     { ' ','I',' ',' ' },
     { ' ','I',' ',' ' },
     { ' ','I',' ',' ' } },

     // O
     { { ' ',' ',' ',' ' },
      { ' ','O','O',' ' },
      { ' ','O','O',' ' },
      { ' ',' ',' ',' ' } },

      // T
      { { ' ',' ',' ',' ' },
       { ' ','T',' ',' ' },
       { 'T','T','T',' ' },
       { ' ',' ',' ',' ' } },

       // S
       { { ' ',' ',' ',' ' },
        { ' ','S','S',' ' },
        { 'S','S',' ',' ' },
        { ' ',' ',' ',' ' } },

        // Z
        { { ' ',' ',' ',' ' },
         { 'Z','Z',' ',' ' },
         { ' ','Z','Z',' ' },
         { ' ',' ',' ',' ' } },

         // J
         { { ' ',' ',' ',' ' },
          { 'J',' ',' ',' ' },
          { 'J','J','J',' ' },
          { ' ',' ',' ',' ' } },

          // L
          { { ' ',' ',' ',' ' },
           { ' ',' ','L',' ' },
           { 'L','L','L',' ' },
           { ' ',' ',' ',' ' } }
};

char activeBlock[4][4];

void loadActiveBlock() {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            activeBlock[i][j] = blocks[b][i][j];
}

bool canMove(int dx, int dy) {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (activeBlock[i][j] != ' ') {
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
}

void handleDropInput(int key) 
{
    // Phím mũi tên trong _getch() gồm mã mở rộng rồi đến mã phím
    if (key == 0 || key == 0xE0) 
    {
        int arrowKey = _getch();

        switch (arrowKey) 
        {
            case 75: // Mũi tên trái
                if (canMove(-1, 0)) 
                {
                    x--;
                    sound_DiChuyenNgang();
                }
                break;

            case 77: // Mũi tên phải
                if (canMove(1, 0)) 
                {
                    x++;
                    sound_DiChuyenNgang();
                }
                break;

            case 72: // Mũi tên lên: xoay khối
                rotateBlock(activeBlock, board, x, y);
                sound_XoayKhoi();
                break;

            case 80: // Mũi tên xuống: rơi nhanh một ô
                softDrop();
                break;
        }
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
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (activeBlock[i][j] != ' ')
                board[y + i][x + j] = activeBlock[i][j];
}

void boardDelBlock() {
    for (int i = 0; i < 4; i++)
        for (int j = 0; j < 4; j++)
            if (activeBlock[i][j] != ' ')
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

    setColor(7); // Trả về màu trắng mặc đinh của console
    // Phần 5:Hiển thị thông số để quan sát tốc độ rơi
    cout << " So dong da xoa: " << tongSoDongDaXoa
        << " | Toc do (ms): " << tocDoRoi << '\n';

    cout.flush();
}

int main() {
    SetConsoleOutputCP(65001); // Bat UTF-8 de hien thi ky tu khung va khoi dac
    srand(static_cast<unsigned int>(time(0)));

    x = 5; 
    y = 0; 
    b = rand() % 7;

    initBoard();
    loadActiveBlock();
    initSound(); // Khoi tao he thong am thanh
    sound_BatDauNhacNen(); // Bat dau phat nhac nen

    ULONGLONG lastDropTime = GetTickCount64();
    ULONGLONG lastFrameTime = lastDropTime;

    while (1) {
        bool forceLock = false;
        boardDelBlock();

        if (_kbhit()) 
{
            int key = _getch();

            if (key == ' ')
                forceLock = true;

            // Xu ly phim S, mui ten xuong va Space
            handleDropInput(key);

            if (key != 0 && key != 0xE0) 
            {
                char c = static_cast<char>(key);

                if ((c == 'a' || c == 'A') && canMove(-1, 0)) 
                {
                    x--;
                    sound_DiChuyenNgang();
                }

                else if ((c == 'd' || c == 'D') && canMove(1, 0)) 
                {
                    x++;
                    sound_DiChuyenNgang();
                }

                else if (c == 'x' || c == 'X') 
                {
                    softDrop();
                }

                else if (c == 'w' || c == 'W') {
                    rotateBlock(activeBlock, board, x, y);
                    sound_XoayKhoi();
                }

                else if (c == 'q' || c == 'Q') 
                {
                    break;
                }
            }
        }

        ULONGLONG now = GetTickCount64();
        if (forceLock || now - lastDropTime >= static_cast<ULONGLONG>(tocDoRoi))
        {
            if (canMove(0, 1))
            {
                y++;
            }
            else
            {
                block2Board();

                // Phần 5: Gọi removeLine() và cập nhập tốc độ rơi
                int SoDongXoa = removeLine();
                CapNhatTocDo(SoDongXoa);

                if (SoDongXoa > 0)
                {
                    sound_XoaKhoi();// Phat am thanh khi co hang duoc xoa
                }

                bool isOver = false;
                for (int j = 1; j < W - 1; j++)
                {
                    if (board[2][j] != ' ')
                    {
                        isOver = true;
                        break;
                    }
                }

                if (isOver)
                {
                    draw();
                    cout << "\n";
                    cout << "           GAME OVER!" << endl;
                    cout << "       Hay choi lai nhe!!" << endl;

                    sound_KetThuc();
                    Sleep(1500);
                    break;
                }

                x = 5;
                y = 0;
                b = rand() % 7;
                loadActiveBlock();
            }

            lastDropTime = now;
        }

        if (now - lastFrameTime >= 33) {
            block2Board();
            draw();
            lastFrameTime = now;
        }

        Sleep(8);
    }

    closeSound();
    return 0;
}
