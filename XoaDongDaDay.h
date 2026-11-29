#ifndef REMOVELINE_H
#define REMOVELINE_H

// Kiem tra mot hang trong vung choi co day khoi hay khong
bool laHangDay(int chiSoHang) {
    for (int cot = 1; cot < W - 1; cot++) {
        if (board[chiSoHang][cot] == ' ') {
            return false; // Con it nhat 1 o trong -> chua day
        }
    }
    return true;
}

// Kiem tra mot hang co trong hoan toan hay khong (de dung duyet som)
bool laHangTrong(int chiSoHang) {
    for (int cot = 1; cot < W - 1; cot++) {
        if (board[chiSoHang][cot] != ' ') {
            return false; // Co it nhat 1 khoi -> khong trong
        }
    }
    return true;
}

// Xoa tat ca cac hang day, don cac hang phia tren xuong va tra ve so dong da xoa
int removeLine() {
    int soDongDaXoa = 0;
    int hangGhi = H - 2; // Con tro ghi bat dau tu hang choi thap nhat

    // Duyet nguoc tu day vung choi len dinh vung choi
    for (int hangDoc = H - 2; hangDoc >= 1; hangDoc--) {
        // Neu gap hang trong hoan toan thi cac hang phia tren cung trong -> dung som
        if (laHangTrong(hangDoc)) {
            break;
        }

        if (laHangDay(hangDoc)) {
            soDongDaXoa++;
        } else {
            // Chi sao chep khi co it nhat 1 hang ben duoi da bi xoa
            if (hangGhi != hangDoc) {
                for (int cot = 1; cot < W - 1; cot++) {
                    board[hangGhi][cot] = board[hangDoc][cot];
                }
            }
            hangGhi--;
        }
    }

    // Chi xoa trang dung so dong da bi xoa (tranh xoa thua cac hang von da trong)
    for (int i = 0; i < soDongDaXoa; i++) {
        int hangCanXoa = hangGhi - i;
        for (int cot = 1; cot < W - 1; cot++) {
            board[hangCanXoa][cot] = ' ';
        }
    }

    return soDongDaXoa;
}

#endif
