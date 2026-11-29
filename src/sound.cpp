// Tao phan cai dat cua thu vien Miniaudio
#define MINIAUDIO_IMPLEMENTATION

#include "miniaudio.h" // Thu vien am thanh
#include <iostream>
#include "sound.h"
using namespace std;

ma_engine engine; // Doi tuong quan ly he thong am thanh
// Cac doi tuong am thanh trong game
ma_sound nhacNen;
ma_sound diChuyen;
ma_sound xoayKhoi;
ma_sound xoaKhoi;
ma_sound ketThuc;

// Kiem tra he thong am thanh
bool soundOK = false;

// Nap mot file am thanh, in thong bao neu loi
static bool loadSound(const char* path, ma_sound* sound) {
    if (ma_sound_init_from_file(&engine, path, 0, NULL, NULL, sound) != MA_SUCCESS) {
        cout << "Khong nap duoc: " << path << endl;
        return false;
    }
    return true;
}

// Khoi tao he thong am thanh
void initSound() {
    if (ma_engine_init(NULL, &engine) != MA_SUCCESS) {
        cout << "Khong khoi tao duoc am thanh!" << endl;
        return;
    }

    bool ok = true;
    ok &= loadSound("assets/sounds/Nhac_nen.wav",        &nhacNen);
    ok &= loadSound("assets/sounds/di_chuyen_ngang.wav", &diChuyen);
    ok &= loadSound("assets/sounds/Xoay_khoi.wav",       &xoayKhoi);
    ok &= loadSound("assets/sounds/xoa_khoi.wav",        &xoaKhoi);
    ok &= loadSound("assets/sounds/ket_thuc.wav",        &ketThuc);

    if (!ok) {
        ma_engine_uninit(&engine);
        return; // soundOK van false, game chay khong tieng
    }

    // Cho nhac nen lap lai lien tuc
    ma_sound_set_looping(&nhacNen, MA_TRUE);

    // Danh dau he thong da khoi tao
    soundOK = true;
}

// Ham phat am thanh dung chung
void playSound(ma_sound* sound) {
    if (!soundOK) return; // Neu am thanh chua khoi tao thi khong phat
    ma_sound_seek_to_pcm_frame(sound, 0); // Dua am thanh ve vi tri ban dau
    ma_sound_start(sound); // Phat am thanh
}

// Bat dau phat nhac nen
void sound_BatDauNhacNen() {
    if (!soundOK) return;
    ma_sound_start(&nhacNen);
}

// Phat am thanh khi di chuyen ngang
void sound_DiChuyenNgang() {
    playSound(&diChuyen);
}

// Phat am thanh khi xoay khoi
void sound_XoayKhoi() {
    playSound(&xoayKhoi);
}

// Phat am thanh khi xoa hang
void sound_XoaKhoi() {
    playSound(&xoaKhoi);
}

// Phat am thanh khi ket thuc game
void sound_KetThuc() {
    if (!soundOK) return;
    ma_sound_stop(&nhacNen); // Dung nhac nen
    playSound(&ketThuc);
}

// Dong he thong am thanh
void closeSound() {
    if (!soundOK) return;
    // Giai phong cac am thanh
    ma_sound_uninit(&ketThuc);
    ma_sound_uninit(&xoaKhoi);
    ma_sound_uninit(&xoayKhoi);
    ma_sound_uninit(&diChuyen);
    ma_sound_uninit(&nhacNen);
    // Giai phong engine
    ma_engine_uninit(&engine);
    soundOK = false;
}
