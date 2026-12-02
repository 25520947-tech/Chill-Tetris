#pragma once
#include <memory>

// Quan ly am thanh (miniaudio duoc giau trong file .cpp)
class SoundManager {
public:
    SoundManager();
    ~SoundManager();

    SoundManager(const SoundManager&) = delete;
    SoundManager& operator=(const SoundManager&) = delete;

    // Nap tat ca am thanh. Tra ve false neu loi (game van chay, khong tieng)
    bool init();
    void shutdown();

    void startMusic();
    void playMove();
    void playRotate();
    void playClear();
    void playGameOver();

private:
    struct Impl;
    std::unique_ptr<Impl> impl;
    bool ok;

    void play(int id);
};
