# Chill-Tetris

Trò chơi Tetris chạy trên Windows Console được viết bằng C++ (C++11 trở lên), sử dụng ký tự khung Unicode, hiển thị 7 màu theo từng loại khối và tích hợp hệ thống âm thanh thư giãn với thư viện **miniaudio**.

## Tính năng chính

- **7 loại khối chuẩn:** Gồm các khối `I`, `O`, `T`, `S`, `Z`, `J`, `L` với 7 màu sắc phân biệt trực quan trên Console.
- **Điều khiển đầy đủ:** Di chuyển trái/phải, rơi nhanh từng hàng (Soft Drop) và thả thẳng xuống đáy (Hard Drop).
- **Xoay khối thông minh:** Hỗ trợ xoay khối 90 độ theo chiều kim đồng hồ kèm cơ chế *wall kick* khi vướng tường.
- **Cơ chế xóa hàng & tăng tốc độ:** Tự động phát hiện, xóa các hàng đã lấp đầy, đếm tổng số hàng đã xóa và tăng dần tốc độ rơi (bắt đầu từ `500 ms`, giảm `40 ms` cho mỗi hàng xóa, tối đa `100 ms`).
- **Hệ thống âm thanh sống động:** Tích hợp nhạc nền phát lặp và hiệu ứng âm thanh khi di chuyển ngang, xoay khối, xóa hàng và kết thúc trò chơi.
- **Phát hiện kết thúc:** Tự động nhận diện điều kiện thua và hiển thị thông báo `GAME OVER`.

## Hướng dẫn điều khiển

| Phím | Chức năng |
| :--- | :--- |
| `W` hoặc `↑` | Xoay khối (90° theo chiều kim đồng hồ) |
| `A` hoặc `←` | Di chuyển sang trái |
| `D` hoặc `→` | Di chuyển sang phải |
| `S`, `↓` hoặc `X` | Xuống nhanh một hàng (Soft Drop) |
| `Space` | Thả thẳng xuống đáy và khóa khối ngay (Hard Drop) |
| `Q` | Thoát game |

## Cấu trúc thư mục

```text
Chill-Tetris/
├── assets/
│   └── sounds/             # Chứa 5 file âm thanh (.wav)
│       ├── Nhac_nen.wav
│       ├── Xoay_khoi.wav
│       ├── di_chuyen_ngang.wav
│       ├── ket_thuc.wav
│       └── xoa_khoi.wav
├── external/
│   └── miniaudio.h         # Thư viện âm thanh bên thứ ba (header-only)
├── include/                # Các file header (.h)
│   ├── blocks.h            # Khai báo khối, hình dạng và các hàm di chuyển
│   ├── board.h             # Kích thước bàn chơi, khai báo board và draw()
│   ├── color.h
│   ├── removeLine.h
│   ├── rotation.h
│   └── sound.h
├── src/                    # Mã nguồn chính (.cpp)
│   ├── blocks.cpp          # Quản lý và khởi tạo khối
│   ├── color.cpp           # Đổi màu console, ánh xạ ký tự khối sang màu
│   ├── main.cpp            # Vòng lặp game và hiển thị màn hình
│   ├── movement.cpp        # Xử lý di chuyển khối
│   ├── piece_shape.cpp     # Định nghĩa hình dạng các loại khối
│   ├── removeLine.cpp      # Phát hiện và xóa hàng đầy
│   ├── rotation.cpp        # Xoay khối và wall kick
│   └── sound.cpp           # Khởi tạo và phát âm thanh
├── .gitignore
└── README.md
```

## Công nghệ & Yêu cầu hệ thống

- **Ngôn ngữ:** C++ (chuẩn C++11 trở lên)
- **Nền tảng:** Windows (sử dụng `conio.h` và `windows.h`)
- **Thư viện âm thanh:** [miniaudio](https://miniaud.io/) (header-only)
- **Trình biên dịch khuyến nghị:** `g++` (MinGW-w64 / WinLibs) hoặc Microsoft Visual Studio

## Hướng dẫn cài đặt và chạy game

### Bước 1: Tải mã nguồn về máy

Mở PowerShell hoặc Command Prompt và chạy lệnh:

```bash
git clone [https://github.com/25520947-tech/Chill-Tetris.git](https://github.com/25520947-tech/Chill-Tetris.git)
cd Chill-Tetris
```

### Bước 2: Biên dịch và chạy game

Bạn có thể chọn một trong hai cách dưới đây:

#### Cách 1: Dùng `g++` (VS Code / PowerShell)

1. Nếu chưa có trình biên dịch `g++` (MinGW-w64), bạn có thể cài nhanh bằng `winget`:
   ```powershell
   winget install -e --id BrechtSanders.WinLibs.POSIX.UCRT
   ```
2. Mở lại PowerShell tại thư mục gốc `Chill-Tetris` và chạy lệnh biên dịch toàn bộ 8 file `.cpp`:
   ```powershell
   g++ src/main.cpp src/blocks.cpp src/color.cpp src/movement.cpp src/piece_shape.cpp src/removeLine.cpp src/rotation.cpp src/sound.cpp -Iinclude -Iexternal -o tetris.exe
   ```
3. Chạy game:
   ```powershell
   .\tetris.exe
   ```

#### Cách 2: Dùng Visual Studio

1. Tạo một **Empty Project (C++)**, sau đó thêm toàn bộ 8 file `.cpp` trong thư mục `src/` vào project.
2. Vào **Properties → C/C++ → General → Additional Include Directories**, thêm:
   ```text
   include;external
   ```
3. Vào **Properties → Debugging → Working Directory**, trỏ về thư mục gốc của dự án (nơi chứa thư mục `assets/`).
4. Nhấn **F5** để build và chạy game.

> **Lưu ý:** Luôn chạy file thực thi từ thư mục gốc `Chill-Tetris` để chương trình tìm đúng đường dẫn tương đối tới `assets/sounds/`.

## Xử lý lỗi thường gặp

| Hiện tượng | Nguyên nhân | Cách xử lý |
| :--- | :--- | :--- |
| `'g++' is not recognized` | Chưa cài `g++` hoặc chưa mở lại terminal sau khi cài | Cài đặt `g++` và mở lại PowerShell |
| `undefined reference to ...` | Thiếu file `.cpp` trong câu lệnh biên dịch | Liệt kê đầy đủ cả 8 file `.cpp` trong thư mục `src/` |
| Không tìm thấy `miniaudio.h` | Thiếu cờ `-Iexternal` | Thêm `-Iinclude -Iexternal` vào lệnh build |
| In dòng `"Khong nap duoc: ..."` | Sai đường dẫn hoặc thiếu file âm thanh | Kiểm tra 5 file `.wav` trong `assets/sounds/` và chạy từ thư mục gốc |
| Ký tự khung/khối hiển thị sai | Console không ở chế độ UTF-8 hoặc font không hỗ trợ | Chạy bằng Windows Terminal hoặc đổi font hỗ trợ Unicode |

## Hạn chế hiện tại & Hướng phát triển

- **Hạn chế:** Hiện game chỉ hỗ trợ nền tảng Windows; chưa có hệ thống tính điểm, cấp độ (level), xem trước khối kế tiếp, giữ khối (hold), tạm dừng hay chơi lại trực tiếp.
- **Định hướng sắp tới:**
  - Bổ sung tính điểm theo số hàng xóa cùng lúc, cấp độ, màn hình bắt đầu và chức năng chơi lại.
  - Thêm tính năng xem trước khối tiếp theo (Next Piece), giữ khối (Hold) và tạm dừng (Pause).
  - Nâng cấp thuật toán sinh khối theo cơ chế túi 7 khối (*7-bag*) và tối ưu bộ đệm vẽ Console.
  - Thêm `CMakeLists.txt` để đồng bộ hóa quy trình build.
