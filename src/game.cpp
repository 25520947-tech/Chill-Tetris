#include <conio.h>
#include <windows.h>
#include <cstdlib>
#include <ctime>
#include "game.h"

Game::Game()
    : fallDelay(INITIAL_DELAY), totalLines(0), lastDrop(0),
      running(true), needRedraw(true) {
    srand(static_cast<unsigned int>(time(0)));
}

void Game::run() {
    sound.init();
    sound.startMusic();

    spawnPiece();
    redraw();

    while (running) {
        needRedraw = false;

        handleInput();      // 1. doc HET cac phim dang cho
        if (running)
            update();       // 2. khoi roi theo bo dem thoi gian

        if (needRedraw && running)
            redraw();       // 3. chi ve lai khi co thay doi

        Sleep(10);          // nghi ngan de khong chiem 100% CPU
    }

    sound.shutdown();
}

void Game::handleInput() {
    while (_kbhit()) {
        handleKey(_getch());
        needRedraw = true;
        if (!running)
            return;
    }
}

void Game::handleKey(int key) {
    // Phim mui ten: _getch() tra ve 0 hoac 0xE0 roi moi den ma phim
    if (key == 0 || key == 0xE0) {
        handleArrowKey(_getch());
        return;
    }

    switch (key) {
    case 'a': case 'A': tryMoveSide(-1); break;
    case 'd': case 'D': tryMoveSide(1);  break;
    case 's': case 'S':
    case 'x': case 'X': softDrop();      break;
    case ' ':           hardDrop();      break;
    case 'w': case 'W': tryRotate();     break;
    case 'q': case 'Q': running = false; break;
    default: break;
    }
}

void Game::handleArrowKey(int code) {
    switch (code) {
    case 75: tryMoveSide(-1); break;  // trai
    case 77: tryMoveSide(1);  break;  // phai
    case 80: softDrop();      break;  // xuong
    case 72: tryRotate();     break;  // len: xoay
    default: break;
    }
}

void Game::tryMoveSide(int dx) {
    if (piece.move(board, dx, 0))
        sound.playMove();
}

void Game::softDrop() {
    piece.move(board, 0, 1);
}

void Game::hardDrop() {
    piece.hardDrop(board);
    lastDrop = 0;   // ep khoi cham day va khoa lai ngay
}

void Game::tryRotate() {
    if (piece.rotate(board))
        sound.playRotate();
}

void Game::update() {
    unsigned long long now = GetTickCount64();
    if (now - lastDrop < static_cast<unsigned long long>(fallDelay))
        return;

    lastDrop = now;
    needRedraw = true;

    if (!piece.move(board, 0, 1))
        lockPiece();
}

void Game::lockPiece() {
    piece.lockInto(board);

    int cleared = board.clearFullLines();
    if (cleared > 0) {
        updateSpeed(cleared);
        sound.playClear();
    }

    if (board.isTopReached()) {
        renderer.draw(board, nullptr, totalLines, fallDelay);
        renderer.showGameOver();
        sound.playGameOver();
        Sleep(1500);
        running = false;
        return;
    }

    spawnPiece();
}

void Game::spawnPiece() {
    piece.spawn(rand() % Piece::TYPES);
    lastDrop = GetTickCount64();
}

void Game::updateSpeed(int clearedLines) {
    totalLines += clearedLines;
    fallDelay -= clearedLines * DELAY_STEP;
    if (fallDelay < MIN_DELAY)
        fallDelay = MIN_DELAY;
}

void Game::redraw() {
    renderer.draw(board, &piece, totalLines, fallDelay);
}
