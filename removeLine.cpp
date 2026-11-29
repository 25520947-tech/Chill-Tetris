#include <cstdlib>
#include <windows.h>
#include "removeLine.h"

// Hàm kiểm tra và xóa các hàng đã đầy khối, dồn các hàng phía trên xuống
// Giá trị trả về: tổng số dòng đã xóa trong lượt kiểm tra hiện tại
int removeLine()
{
    int i, j;
    int cleared = 0; // Biến đếm số hàng đầy đã bị xóa

    // Duyệt ngược từ đáy vùng chơi (H - 2) lên đỉnh vùng chơi (1)
    // (Bỏ qua hàng 0 và hàng H - 1 vì đây là khung viền bảng)
    for (i = H - 2; i > 0; --i)
    {
        // Kiểm tra từng ô trong vùng chơi của hàng i (từ cột 1 đến W - 2)
        for (j = 1; j < W - 1; ++j)
            if (board[i][j] == ' ')
                break; // Gặp ô trống -> hàng i chưa đầy, thoát vòng lặp kiểm tra ngay

        // Nếu vòng lặp chạy hết mà không bị break (j đạt tới W - 1)
        // đồng nghĩa tất cả các ô trên hàng i đều đã kín khối -> hàng đầy
        if (j == W - 1)
        {
            // Dồn toàn bộ các hàng phía trên (từ hàng i - 1 lên tới hàng 1) xuống 1 bậc
            for (int ii = i; ii > 1; --ii)
                for (int jj = 1; jj < W - 1; ++jj)
                    board[ii][jj] = board[ii - 1][jj];

            // Xóa trắng hàng trên cùng của vùng chơi (hàng 1) sau khi đã dồn xuống
            for (int jj = 1; jj < W - 1; ++jj)
                board[1][jj] = ' ';

            ++cleared; // Tăng số dòng đã xóa thêm 1

            // Giữ nguyên chỉ số hàng i ở lần lặp kế tiếp (vì vòng for sẽ thực hiện --i).
            // Lý do: các hàng phía trên vừa tụt xuống 1 bậc nên hàng mới tại vị trí i
            // chưa được kiểm tra; nếu không có ++i sẽ bị bỏ sót khi 2 hàng đầy nằm kề nhau.
            ++i;
        }
    }

    return cleared; // Trả về số dòng đã xóa để cập nhật tốc độ rơi / điểm số
}
