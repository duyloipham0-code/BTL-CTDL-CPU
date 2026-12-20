# BTL-CTDL-CPU
# BTL Cấu trúc dữ liệu và Giải thuật - Đề tài 01: Mô phỏng điều phối tiến trình CPU

## 1. Giới thiệu & Phân công nhóm (4 thành viên)
Chương trình C++ mô phỏng và so sánh các thuật toán điều phối tiến trình CPU: **FCFS**, **Round Robin (RR)** và **Thuật toán cải tiến**.

* **[Tên Nhóm trưởng]** (`@duyloipham0-code`): Nhóm trưởng – Quản lý repo, code menu chính (`main.cpp`) & thuật toán cải tiến (`improved.cpp`), viết Chương 1 & 5.
* **[Tên TV1]** (`@username1`): Xử lý dữ liệu đầu vào (`input.cpp`), cấu trúc dữ liệu (`structures.h`) & thuật toán FCFS (`fcfs.cpp`), viết Chương 2 & phần FCFS Chương 3.
* **[Tên TV2]** (`@username2`): Thuật toán Round Robin (`round_robin.cpp`) & tính bảng chỉ số hiệu năng, viết phần RR Chương 3.
* **[Tên TV3]** (`@username3`): Vẽ biểu đồ Gantt (`gantt.cpp`), xây dựng bộ kiểm thử (`tests/`) & chạy thực nghiệm, viết Chương 4 & làm Slide.

## 2. Cấu trúc thư mục
```text
├── src/
│   ├── structures.h      # Khai báo struct Process, GanttBlock, SimulationResult
│   ├── input.cpp         # Đọc file dữ liệu và kiểm tra lỗi đầu vào
│   ├── fcfs.cpp          # Thuật toán First-Come, First-Served
│   ├── round_robin.cpp   # Thuật toán Round Robin
│   ├── improved.cpp      # Phiên bản thuật toán cải tiến
│   ├── gantt.cpp         # Vẽ biểu đồ Gantt và kiểm tra tổng thời gian chạy
│   └── main.cpp          # Chương trình chính và menu tương tác
├── tests/
│   └── sample.txt        # Dữ liệu mẫu kiểm thử
└── README.md
```

## 3. Hướng dẫn biên dịch và chạy chương trình

### Biên dịch (sử dụng trình biên dịch `g++` chuẩn C++17):
Mở terminal tại thư mục gốc của dự án và chạy lệnh:
```bash
g++ -std=c++17 src/*.cpp -o cpu_sim
```

### Chạy chương trình:
* **Trên Windows:**
  ```bash
  cpu_sim.exe
  ```
* **Trên Linux / macOS:**
  ```bash
  ./cpu_sim
  ```

## 4. Ví dụ đầu vào & đầu ra mẫu (`tests/sample.txt`)
**Đầu vào (`sample.txt`):**
```text
P1 0 5
P2 1 2
```
*(Định dạng: `<Mã tiến trình> <Thời điểm đến> <Tổng thời gian cần CPU>`)*

**Kết quả minh họa (với lượng tử thời gian `q = 2`):**
* **FCFS:** Thời gian chờ trung bình = `2.00`, Thời gian lưu lại trung bình = `5.50`.
* **Round Robin (`q = 2`):** Thời gian chờ trung bình = `1.50`, Thời gian lưu lại trung bình = `5.00`, Số lần đổi tiến trình = `3`.
