#pragma once

// Kích thước bàn chơi, dùng chung cho cả project
constexpr int H = 20;
constexpr int W = 15;

extern char board[H][W];  // Định nghĩa duy nhất nằm trong main.cpp
void draw();              // Định nghĩa trong main.cpp