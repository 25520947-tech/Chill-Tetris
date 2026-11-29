#include <iostream>
#include <conio.h>
#include <windows.h> 
#include <cstdlib>
#include <ctime>
#include "removeLine.h"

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
        {{' ','I',' ',' '},
         {' ','I',' ',' '},
         {' ','I',' ',' '},
         {' ','I',' ',' '}},
        {{' ','I',' ',' '},
         {' ','I',' ',' '},
         {' ','I',' ',' '},
         {' ','I',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {'I','I','I','I'},
         {' ',' ',' ',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','O','O',' '},
         {' ','O','O',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','T',' ',' '},
         {'T','T','T',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ','S','S',' '},
         {'S','S',' ',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {'Z','Z',' ',' '},
         {' ','Z','Z',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {'J',' ',' ',' '},
         {'J','J','J',' '},
         {' ',' ',' ',' '}},
        {{' ',' ',' ',' '},
         {' ',' ','L',' '},
         {'L','L','L',' '},
         {' ',' ',' ',' '}}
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

void block2Board() {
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

void initBoard(){
    for (int i = 0 ; i < H ; i++)
        for (int j = 0 ; j < W ; j++)
            if (i == 0 || i == H-1 || j ==0 || j == W-1) board[i][j] = '#';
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
    system("cls");
    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            // Ve 4 goc khung vien
            if (i == 0 && j == 0) cout << " ╔";
            else if (i == 0 && j == W - 1) cout << "╗ ";
            else if (i == H - 1 && j == 0) cout << " ╚";
            else if (i == H - 1 && j == W - 1) cout << "╝ ";
            // Ve canh tren va canh duoi
            else if (i == 0 || i == H - 1) cout << "══";
            // Ve canh trai va canh phai (ap sat vao long bang)
            else if (j == 0) cout << " ║";
            else if (j == W - 1) cout << "║ ";
            // Ve long bang: khoang trong hoac block vuong
            else if (board[i][j] == ' ') cout << "  ";
            else cout << "██";
        }
        cout << '\n';
    }
    // Phần 5:Hiển thị thông số để quan sát tốc độ rơi
    cout << " So dong da xoa: " << tongSoDongDaXoa
        << " | Toc do (ms): " << tocDoRoi << '\n';
}

int main() {
    SetConsoleOutputCP(65001); // Bat UTF-8 de hien thi ky tu khung va khoi dac
    srand(time(0));
    x = 5; y = 0; b = rand() % 7;
    initBoard();
    loadActiveBlock();

    while (1) {
        boardDelBlock();
        if (kbhit()) {
            char c = getch();
            if (c == 'a' && canMove(-1,0)) x--;
            if (c == 'd' && canMove( 1,0)) x++;
            if (c == 'x' && canMove( 0,1)) y++;
            if (c == 'w' || c == 'W')
                rotateBlock(activeBlock, board, x, y);
            if (c == 'q') break;
        }
        if (canMove(0, 1)) {
            y++;
        }
        else {
            block2Board();

            // Phần 5: Gọi removeLine() và cập nhập tốc độ rơi
            int SoDongXoa = removeLine();
            CapNhatTocDo(SoDongXoa);

            bool isOver = false;
            for (int j = 1; j < W - 1; j++) {
                if (board[2][j] != ' ') {
                    isOver = true;
                    break;
                }
            }
            if (isOver) {
                draw();
                cout << "\n   GAME OVER! Tro choi ket thuc." << endl;
                break;
            }

            x = 5; y = 0; b = rand()%7;
            loadActiveBlock();
        }
        block2Board();
        draw();

        // Phần 5: Tạm dừng vòng lặp theo biến động tocDoRoi (thay cho hằng số cố định 500ms)
        // để tạo hiệu ứng khối rơi nhanh dần mỗi khi người chơi phá được hàng.
        Sleep(tocDoRoi);
    }
    return 0;
}
