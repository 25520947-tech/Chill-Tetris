#pragma once
#include "board.h"
#include "piece.h"
#include "renderer.h"
#include "sound_manager.h"

// Dieu phoi toan bo game: vong lap, nhan phim, trong luc, tinh diem, ket thuc
class Game {
public:
    Game();
    void run();

private:
    void handleInput();
    void handleKey(int key);
    void handleArrowKey(int code);

    void tryMoveSide(int dx);
    void softDrop();
    void hardDrop();
    void tryRotate();

    void update();          // trong luc theo bo dem thoi gian
    void lockPiece();       // khoa khoi, xoa hang, kiem tra thua
    void spawnPiece();
    void updateSpeed(int clearedLines);
    void redraw();

    static const int INITIAL_DELAY = 500;   // ms
    static const int MIN_DELAY = 100;       // ms
    static const int DELAY_STEP = 40;       // giam moi hang xoa

    Board board;
    Piece piece;
    Renderer renderer;
    SoundManager sound;

    int fallDelay;
    int totalLines;
    unsigned long long lastDrop;   // moc thoi gian (ms) cua lan roi gan nhat
    bool running;
    bool needRedraw;
};
