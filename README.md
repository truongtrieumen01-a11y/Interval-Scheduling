# Interval Scheduling and Activity Selection (Greedy Algorithms & Weighted DP)

**Môn học:** Cấu trúc dữ liệu & Giải thuật (`DASA240179E_01FIE`)  
**GVHD:** Huỳnh Xuân Phụng  
**Nhóm thực hiện:**
- **Mến** - MSSV: `25110041`
- **Khang** - MSSV: `25110028`

Toàn bộ mã nguồn, bộ kiểm chứng và tài liệu kỹ thuật trong kho lưu trữ này được hai thành viên (`25110041`, `25110028`) tự thiết kế và xây dựng từ đầu.

---

## Cấu trúc thư mục

```text
Interval Scheduling/
|-- README.md                        # Hướng dẫn build, chạy chương trình và tổng quan dự án
|-- AI_USAGE_LOG.md                  # Nhật ký sử dụng AI trung thực theo quy định đồ án
|-- src/
|   |-- interval.hpp                 # Cấu trúc Interval, ScheduleResult và đọc/ghi CSV
|   |-- algorithms.hpp               # Khai báo các thuật toán Greedy, DP và Brute-Force
|   |-- algorithms.cpp               # Cài đặt Greedy O(n log n), DP O(n log n) & O(n^2), Bitmask Verifier
|   |-- generator.hpp                # Khai báo bộ sinh dữ liệu 3 chế độ (uniform, clustered, long-tail)
|   |-- generator.cpp                # Cài đặt bộ sinh dữ liệu kèm seed tái lập và xuất CSV
|   +-- main.cpp                     # CLI chạy kiểm chứng, phản ví dụ, test tối thiểu và giải bài toán
|-- tests/
|   |-- hand_traceable.csv           # Ví dụ nhỏ tự tính tay và đối chiếu bảng DP
|   |-- counterexample_1_eft.csv     # Phản ví dụ 1: Greedy Earliest Finish Time thất bại
|   |-- counterexample_2_maxw.csv    # Phản ví dụ 2: Greedy Max Weight thất bại
|   |-- counterexample_3_density.csv # Phản ví dụ 3: Greedy Max Weight Density thất bại
|   +-- edge_cases_summary.txt       # Mô tả các edge cases đã kiểm thử tự động
|-- data/
|   +-- week1_gap_prototype.csv      # Dữ liệu thử nghiệm bước đầu của bộ sinh 3 regimes (có seed)
|-- scripts/
|   +-- verify_all.ps1               # Script biên dịch và chạy toàn bộ bộ test Tuần 1
+-- report/
    |-- week1_report.md              # Báo cáo tiến độ Tuần 1 (bản tổng hợp duy nhất)
    +-- figures/                     # Biểu đồ Gap Study & Runtime Scaling Tuần 2 (SVG & PNG)
```

---

## Yêu cầu hệ thống & Hướng dẫn Build / Run

### Yêu cầu
- Trình biên dịch C++17 trở lên (đã kiểm thử với `g++ 16.1.0` trên Windows / MSYS2).

### Biên dịch (Build)
Tại thư mục gốc `d:\Interval Scheduling`:
```powershell
New-Item -ItemType Directory -Force build | Out-Null
g++ -std=c++17 -O2 -Wall -Wextra -Isrc src/algorithms.cpp src/generator.cpp src/main.cpp -o build/scheduler.exe
```

### Chạy chương trình (Run)
```powershell
# 1. Chạy bộ kiểm chứng Brute-Force (1500 trials Weighted n<=20 + 500 trials Unweighted)
.\build\scheduler.exe --verify 1500 20261211

# 2. Chạy 3 phản ví dụ nhỏ nơi Greedy thất bại trước Weighted DP (đối chiếu Brute-Force)
.\build\scheduler.exe --counterexamples

# 3. Chạy bộ test tối thiểu (hand-traceable + edge cases + benchmark quy mô lớn)
.\build\scheduler.exe --min-tests

# 4. Sinh thử nghiệm dữ liệu Gap Study (kèm seed) ra CSV
.\build\scheduler.exe --generate-sample-csv data/week1_gap_prototype.csv 42

# 5. Chạy full Gap Study Tuần 2 (n=50..500, 3 regimes, 100 trials/điểm = 3000 mẫu)
.\build\scheduler.exe --gap-study 100 20261219 data/gap_study_raw.csv data/gap_study_summary.csv

# 6. Chạy đo đạc hiệu năng O(n log n) vs O(n^2) (n=500..20000)
.\build\scheduler.exe --scaling data/complexity_scaling.csv 20261219

# 7. Vẽ biểu đồ Gap Study & Complexity Scaling (SVG & PNG)
python scripts/plot_gap_study.py
powershell -ExecutionPolicy Bypass -File scripts/render_charts_png.ps1

# 8. Giải một file CSV bất kỳ (định dạng: id,start,finish,weight)
.\build\scheduler.exe --solve tests/hand_traceable.csv
```

Hoặc chạy toàn bộ quy trình kiểm thử Tuần 1 bằng một lệnh:
```powershell
.\scripts\verify_all.ps1
```

---

## Phân công Tuần 1 & Tiến độ

| Thành viên | Nhiệm vụ chính Tuần 1 | Trạng thái |
| :--- | :--- | :--- |
| **Mến (25110041)** | Greedy `O(n log n)`, Weighted DP (`O(n log n)` & `O(n^2)` + traceback), 3+ phản ví dụ, bộ test tối thiểu, Chứng minh Exchange Argument & Phân tích độ phức tạp | Hoàn thành Tuần 1 |
| **Khang (25110028)** | Nâng cấp Brute-Force Verifier (Weighted bitmask, >= 1.000 trials, 0 mismatches), bộ sinh 3 regimes (`uniform`, `clustered`, `long-tail`) xuất CSV + seed, Nghiên cứu bài báo khoa học & thiết kế kịch bản ứng dụng 100+ bản ghi | Hoàn thành Tuần 1 |
