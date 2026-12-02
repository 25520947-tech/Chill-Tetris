// Tao phan cai dat cua thu vien Miniaudio (chi lam o mot file duy nhat)
#define MINIAUDIO_IMPLEMENTATION

#include "miniaudio.h"
#include <iostream>
#include "sound_manager.h"

using namespace std;

namespace {
    enum SoundId { MUSIC, MOVE, ROTATE, CLEAR, GAME_OVER, SOUND_COUNT };

    const char* const PATHS[SOUND_COUNT] = {
        "assets/sounds/Nhac_nen.wav",
        "assets/sounds/di_chuyen_ngang.wav",
        "assets/sounds/Xoay_khoi.wav",
        "assets/sounds/xoa_khoi.wav",
        "assets/sounds/ket_thuc.wav"
    };
}

struct SoundManager::Impl {
    ma_engine engine;
    ma_sound sounds[SOUND_COUNT];
    bool loaded[SOUND_COUNT];

    Impl() {
        for (int i = 0; i < SOUND_COUNT; i++)
            loaded[i] = false;
    }

    void releaseSounds() {
        for (int i = SOUND_COUNT - 1; i >= 0; i--) {
            if (loaded[i]) {
                ma_sound_uninit(&sounds[i]);
                loaded[i] = false;
            }
        }
    }
};

SoundManager::SoundManager() : impl(new Impl()), ok(false) {
}

SoundManager::~SoundManager() {
    shutdown();
}

bool SoundManager::init() {
    if (ok)
        return true;

    if (ma_engine_init(NULL, &impl->engine) != MA_SUCCESS) {
        cout << "Khong khoi tao duoc am thanh!" << endl;
        return false;
    }

    bool allLoaded = true;
    for (int i = 0; i < SOUND_COUNT; i++) {
        if (ma_sound_init_from_file(&impl->engine, PATHS[i], 0, NULL, NULL, &impl->sounds[i]) == MA_SUCCESS) {
            impl->loaded[i] = true;
        }
        else {
            cout << "Khong nap duoc: " << PATHS[i] << endl;
            allLoaded = false;
        }
    }

    if (!allLoaded) {
        impl->releaseSounds();
        ma_engine_uninit(&impl->engine);
        return false;
    }

    // Cho nhac nen lap lai lien tuc
    ma_sound_set_looping(&impl->sounds[MUSIC], MA_TRUE);
    ok = true;
    return true;
}

void SoundManager::shutdown() {
    if (!ok)
        return;
    impl->releaseSounds();
    ma_engine_uninit(&impl->engine);
    ok = false;
}

void SoundManager::play(int id) {
    if (!ok)
        return;
    ma_sound_seek_to_pcm_frame(&impl->sounds[id], 0); // Dua am thanh ve dau
    ma_sound_start(&impl->sounds[id]);
}

void SoundManager::startMusic() {
    if (!ok)
        return;
    ma_sound_start(&impl->sounds[MUSIC]);
}

void SoundManager::playMove()   { play(MOVE); }
void SoundManager::playRotate() { play(ROTATE); }
void SoundManager::playClear()  { play(CLEAR); }

void SoundManager::playGameOver() {
    if (!ok)
        return;
    ma_sound_stop(&impl->sounds[MUSIC]); // Dung nhac nen
    play(GAME_OVER);
}
