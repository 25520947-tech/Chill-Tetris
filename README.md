# Chill-Tetris

Trò chơi Tetris chạy trên Windows Console được viết bằng C++ (chuẩn C++11 trở lên, đã kiểm thử với C++17) theo phong cách **lập trình hướng đối tượng (OOP)**, không sử dụng biến toàn cục. Dự án được tổ chức thành 5 lớp tách biệt trách nhiệm (`Board`, `Piece`, `Renderer`, `SoundManager`, `Game`), sử dụng ký tự khung Unicode, hiển thị 7 màu theo từng loại khối và tích hợp âm thanh bằng thư viện **miniaudio**.

## Tính năng chính 

- **7 loại khối chuẩn:** Gồm các khối `I`, `O`, `T`, `S`, `Z`, `J`, `L`, mỗi loại hiển thị bằng một màu riêng trên vùng chơi `18 × 13` (lưới tổng `20 × 15` tính cả khung viền `#`).
- **Điều khiển mượt mà:** Di chuyển trái/phải, rơi nhanh từng hàng (Soft Drop) và thả thẳng xuống đáy (Hard Drop). Vòng lặp tách biệt việc đọc phím (`_kbhit()`) khỏi bộ đếm trọng lực (`GetTickCount64()`) giúp phím phản hồi gần như tức thì.
- **Xoay khối thông minh:** Hỗ trợ xoay 90° theo chiều kim đồng hồ kèm cơ chế *wall kick* dịch ngang `{0, -1, 1, -2, 2}` khi vướng tường.
- **Xóa hàng & tăng tốc độ rơi:** Tự động xóa nhiều hàng đầy liên tiếp, đếm tổng số hàng đã xóa và tăng dần tốc độ rơi (`INITIAL_DELAY = 500 ms`, giảm `DELAY_STEP = 40 ms` cho mỗi hàng xóa, nhanh nhất đạt `MIN_DELAY = 100 ms` sau 10 hàng).
- **Hệ thống âm thanh an toàn:** Phát nhạc nền lặp lại cùng hiệu ứng âm thanh khi di chuyển ngang, xoay khối, xóa hàng và kết thúc. Nếu thiếu file âm thanh, chương trình thông báo lỗi và vẫn chạy bình thường ở chế độ không tiếng.
- **Phát hiện thua:** Tự động kiểm tra điều kiện chạm đỉnh (hàng 2 của vùng chơi) và hiển thị thông báo `GAME OVER!`.

## Hướng dẫn điều khiển

Hỗ trợ cả chữ hoa và chữ thường:

| Phím | Chức năng |
| :--- | :--- |
| `W` hoặc `↑` | Xoay khối (90° theo chiều kim đồng hồ) |
| `A` hoặc `←` | Di chuyển sang trái |
| `D` hoặc `→` | Di chuyển sang phải |
| `S`, `X` hoặc `↓` | Xuống nhanh một hàng (Soft Drop) |
| `Space` | Thả thẳng xuống đáy và khóa khối ngay (Hard Drop) |
| `Q` | Thoát game |

## Kiến trúc & Thiết kế OOP

Dự án áp dụng lập trình hướng đối tượng với 5 lớp độc lập (mỗi lớp gồm một cặp `.h`/`.cpp` cùng tên):

- **`Game`**: Lớp điều phối chính, sở hữu 4 đối tượng còn lại theo quan hệ hợp thành (*composition*); quản lý vòng lặp game (`Sleep(10)`), xử lý phím, trọng lực và tốc độ rơi.
- **`Board`**: Quản lý ma trận bàn chơi `20 × 15` (vùng chơi thực tế `18 × 13`), kiểm tra va chạm (`canPlace`), khóa khối (`lock`), xóa hàng đầy (`clearFullLines`) và phát hiện thua (`isTopReached`).
- **`Piece`**: Quản lý ma trận `4 × 4` của khối đang rơi, tọa độ `(px, py)` (sinh tại `(5, 0)`), di chuyển, thả thẳng (`hardDrop`) và xoay khối có *wall kick* (`rotate`).
- **`Renderer`**: Chỉ đọc dữ liệu (`const`) từ `Board` và `Piece` để vẽ khung Unicode và tô màu theo loại khối; bật UTF-8 (`SetConsoleOutputCP(65001)`), đặt lại con trỏ về `(0, 0)` để tránh nhấp nháy và lưu trạng thái màu (`currentColor`) nhằm giảm gọi API Windows thừa.
- **`SoundManager`**: Nạp và phát 5 file `.wav` qua `miniaudio.h`. Áp dụng kỹ thuật **Pimpl** (`std::unique_ptr<Impl>`) để ẩn hoàn toàn `miniaudio.h` trong `sound_manager.cpp`, cấm sao chép (`= delete`) và dùng **RAII** (`~SoundManager()`) để tự động giải phóng tài nguyên.

## Cấu trúc thư mục

```text
Chill-Tetris/
├── assets/
│   └── sounds/               # Chứa 5 file âm thanh (.wav)
│       ├── Nhac_nen.wav
│       ├── Xoay_khoi.wav
│       ├── di_chuyen_ngang.wav
│       ├── ket_thuc.wav
│       └── xoa_khoi.wav
├── external/
│   └── miniaudio.h           # Thư viện âm thanh bên thứ ba (header-only, không sửa)
├── include/                  # Các file header (.h)
│   ├── board.h
│   ├── game.h
│   ├── piece.h
│   ├── renderer.h
│   └── sound_manager.h
├── src/                      # Mã nguồn chính (.cpp)
│   ├── main.cpp              # Điểm vào: tạo đối tượng Game và chạy
│   ├── board.cpp             # Lớp Board
│   ├── game.cpp              # Lớp Game
│   ├── piece.cpp             # Lớp Piece
│   ├── renderer.cpp          # Lớp Renderer
│   └── sound_manager.cpp     # Lớp SoundManager
├── .gitignore
└── README.md
```

## Công nghệ & Yêu cầu hệ thống

- **Ngôn ngữ:** C++ (chuẩn C++11 trở lên, đã kiểm thử trên C++17)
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

#### Cách 1: Dùng `g++` (VS Code / PowerShell)

1. Nếu chưa có trình biên dịch `g++` (MinGW-w64), cài đặt nhanh bằng `winget`:
   ```powershell
   winget install -e --id BrechtSanders.WinLibs.POSIX.UCRT
   ```
2. Mở lại PowerShell tại thư mục gốc `Chill-Tetris` và chạy lệnh biên dịch toàn bộ 6 file `.cpp` (một dòng):
   ```powershell
   g++ src/main.cpp src/game.cpp src/board.cpp src/piece.cpp src/renderer.cpp src/sound_manager.cpp -Iinclude -Iexternal -o tetris.exe
   ```
   *(Lưu ý: Lần build đầu có thể hơi lâu do `miniaudio.h` có dung lượng lớn hơn 4 MB.)*
3. Chạy game:
   ```powershell
   .\tetris.exe
   ```

#### Cách 2: Dùng Visual Studio

1. Tạo một **Empty Project (C++)**, sau đó thêm cả 6 file `.cpp` trong thư mục `src/` vào project.
2. Vào **Properties → C/C++ → General → Additional Include Directories**, thêm:
   ```text
   include;external
   ```
3. Vào **Properties → Debugging → Working Directory**, trỏ về thư mục gốc của dự án (nơi chứa thư mục `assets/`).
4. Nhấn **F5** để build và chạy game.

> **Lưu ý:** Luôn chạy file thực thi từ thư mục gốc `Chill-Tetris` để chương trình nạp đúng đường dẫn tương đối tới `assets/sounds/`.

## Xử lý lỗi thường gặp

| Hiện tượng | Nguyên nhân | Cách xử lý |
| :--- | :--- | :--- |
| `'g++' is not recognized` | Chưa cài `g++` hoặc chưa mở lại terminal sau khi cài | Cài đặt `g++` và mở lại PowerShell |
| `undefined reference to ...` | Thiếu file `.cpp` trong lệnh build | Liệt kê đầy đủ cả 6 file `.cpp` trong thư mục `src/` |
| `No such file or directory` cho file `.h` | Thiếu cờ `-Iinclude` / `-Iexternal` hoặc file bị đổi tên | Kiểm tra lại cờ `-Iinclude -Iexternal` và tên file |
| In dòng `"Khong nap duoc: ..."` | Sai đường dẫn hoặc tên file âm thanh | Kiểm tra đủ 5 file `.wav` đúng tên trong `assets/sounds/` và chạy từ thư mục gốc |
| `Permission denied` khi build | `tetris.exe` vẫn đang mở | Thoát game đang chạy rồi build lại |
| Ký tự khung/khối hiển thị sai | Console không ở chế độ UTF-8 hoặc font không hỗ trợ | Chạy bằng Windows Terminal hoặc đổi font hỗ trợ Unicode |

## Quy trình làm việc với Git

- **Nhánh chính:** `main`. Mỗi tính năng phát triển trên nhánh riêng và hợp nhất qua Pull Request.
- **Đặt tên nhánh:** Dùng tiếng Anh, chữ thường, nối bằng gạch ngang theo quy ước `feat/<tên>`, `fix/<tên>`, `refactor/<tên>`, `test/<tên>`.
- **Đồng bộ trước khi mở PR:** Cập nhật `main` mới nhất (`git fetch origin` rồi `git merge origin/main`) để xử lý xung đột sớm; đảm bảo giữ nguyên chức năng của thành viên khác và không đẩy file bản sao tạm lên repository.

## Hạn chế hiện tại & Hướng phát triển

**Hạn chế hiện tại:**
- Chỉ hỗ trợ nền tảng Windows do phụ thuộc `conio.h` và `windows.h`.
- Chưa có hệ thống điểm số, cấp độ, màn hình bắt đầu, xem trước khối kế tiếp, giữ khối (hold), tạm dừng hay chơi lại trực tiếp (khi thua game tự thoát sau 1,5 giây).
- Chưa có hiệu ứng nháy khi xóa hàng và chưa có kiểm thử tự động.
- Sinh khối bằng `rand()` thuần (chưa dùng cơ chế túi 7 khối); xoay bằng ma trận `4 × 4` cố định khiến tâm xoay của nhóm khối `T`, `S`, `Z`, `J`, `L` bị lệch so với Tetris chuẩn và khối không xoay được khi đang sát viền trên cùng (`py = 0`).
- `Renderer::draw()` còn gọi API Console nhiều lần mỗi khung hình; thông báo và đường dẫn âm thanh còn pha trộn tiếng Việt không dấu và tiếng Anh.

**Hướng phát triển sắp tới:**
1. Bổ sung hệ thống tính điểm theo số hàng xóa cùng lúc và cấp độ (level).
2. Thêm các tính năng xem trước khối tiếp theo (Next Piece), giữ khối (Hold), tạm dừng (Pause) và chơi lại.
3. Nâng cấp thuật toán sinh khối sang cơ chế túi 7 khối (*7-bag*).
4. Tách lớp trừu tượng `Renderer` (hàm `virtual`) và lớp con `ConsoleRenderer` để dễ mở rộng sang giao diện đồ họa mà không sửa `Game`.
5. Viết kiểm thử đơn vị (unit test) cho `Board` và `Piece` (không phụ thuộc Windows).
6. Bổ sung hiệu ứng nháy khi xóa hàng ở lớp `Game` (không đặt trong `Board`).
7. Thêm `CMakeLists.txt` để đồng bộ hóa quy trình build cho cả nhóm.
8. Thống nhất quy ước đặt tên (tiếng Anh, `camelCase`) cho hàm, biến và thông báo.
