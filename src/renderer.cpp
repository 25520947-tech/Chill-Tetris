#include <iostream>
#include <cstdlib>
#include <windows.h>
#include "renderer.h"
#include "board.h"
#include "piece.h"

using namespace std;

Renderer::Renderer() : console(nullptr), currentColor(-1) {
    SetConsoleOutputCP(65001); // Bat UTF-8 de hien thi ky tu khung va khoi dac
    system("cls");             // Xoa man hinh dung 1 lan
    console = GetStdHandle(STD_OUTPUT_HANDLE);
}

void Renderer::setColor(int code) {
    if (code == currentColor)
        return;
    SetConsoleTextAttribute(static_cast<HANDLE>(console), static_cast<WORD>(code));
    currentColor = code;
}

int Renderer::colorOf(char cell) {
    switch (cell) {
    case 'I': return 11; // Cyan
    case 'O': return 14; // Yellow
    case 'T': return 13; // Magenta
    case 'S': return 10; // Green
    case 'Z': return 12; // Red
    case 'J': return 9;  // Blue
    case 'L': return 6;  // Gold
    case '#': return 8;  // Xam dam cho khung vien
    default:  return 7;  // Trang mac dinh cua Console
    }
}

void Renderer::draw(const Board& board, const Piece* piece, int totalLines, int fallDelayMs) {
    COORD pos = { 0, 0 };
    SetConsoleCursorPosition(static_cast<HANDLE>(console), pos);

    const int H = Board::H;
    const int W = Board::W;

    for (int i = 0; i < H; i++) {
        for (int j = 0; j < W; j++) {
            char cell = board.at(i, j);

            // Khoi dang roi duoc ve de len ban choi
            if (piece) {
                int r = i - piece->y();
                int c = j - piece->x();
                if (r >= 0 && r < 4 && c >= 0 && c < 4 && piece->cell(r, c) != ' ')
                    cell = piece->cell(r, c);
            }

            const bool top = (i == 0), bottom = (i == H - 1);
            const bool left = (j == 0), right = (j == W - 1);

            if (top || bottom || left || right) {
                setColor(colorOf('#'));
                if (top && left)          cout << " ╔";
                else if (top && right)    cout << "╗ ";
                else if (bottom && left)  cout << " ╚";
                else if (bottom && right) cout << "╝ ";
                else if (top || bottom)   cout << "══";
                else if (left)            cout << " ║";
                else                      cout << "║ ";
            }
            else if (cell == ' ') {
                cout << "  ";
            }
            else {
                setColor(colorOf(cell));
                cout << "██";
            }
        }
        cout << '\n';
    }

    setColor(7); // Tra ve mau trang mac dinh
    cout << " So dong da xoa: " << totalLines
         << " | Toc do (ms): " << fallDelayMs << "      " << '\n';
    cout << flush;
}

void Renderer::showGameOver() {
    setColor(7);
    cout << "\n";
    cout << "           GAME OVER!" << endl;
    cout << "       Hay choi lai nhe!!" << endl;
}
