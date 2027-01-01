# Interval Scheduling and Activity Selection (Greedy Algorithms & Weighted DP)

**Môn học:** Cấu trúc dữ liệu & Giải thuật (`DASA240179E_01FIE`)  
**GVHD:** Huỳnh Xuân Phụng  
**Nhóm thực hiện:**
- **Mến** - MSSV: `25110041`
- **Khang** - MSSV: `25110028`

Xem [báo cáo tiến độ tuần 3](report/week3_report.md) và [nhật ký sử dụng AI](AI_USAGE_LOG.md). Nhóm sẽ bổ sung thông tin kế thừa vòng 1 sau khi xác nhận chênh lệch MSSV.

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
    |-- proof_and_complexity.md      # Chứng minh Greedy (Exchange Argument) & Phân tích độ phức tạp
    |-- research_notes.md            # Đọc & phân tích CLRS 16.1, TAOCP và bài báo Erlebach & Spieksma (2003)
    |-- application_plan.md          # Thiết kế mô hình hóa bài toán thực tế (100+ bản ghi) cho Tuần 2
    +-- self_explanation_week1.md    # Bản nháp Self-Explanation cho các phần hoàn thành ở Tuần 1
```

---

## Yêu cầu hệ thống & Hướng dẫn Build / Run

### Yêu cầu
- Trình biên dịch C++17 trở lên (đã kiểm thử với `g++ 16.1.0` trên Windows / MSYS2).

### Biên dịch (Build)
Chạy từ thư mục gốc của repo.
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

# 5. Giải một file CSV bất kỳ (định dạng: id,start,finish,weight)
.\build\scheduler.exe --solve tests/hand_traceable.csv
```

Hoặc chạy toàn bộ quy trình kiểm thử Tuần 1 bằng một lệnh:
```powershell
.\scripts\verify_all.ps1
```

---

## Kiểm chứng nghiên cứu và ứng dụng FOSDEM

Từ thư mục gốc, biên dịch và chạy hai chương trình. Experiment C dùng `generate_intervals()` với seed gốc `20261225` và xuất `900` mẫu vào `data/erlebach_verify_main_gen.csv`. Ứng dụng FOSDEM đọc `data/app_fosdem2026.csv` và xuất `data/app_results.csv` cùng lịch đã chọn.

```powershell
New-Item -ItemType Directory -Force build | Out-Null
g++ -std=c++17 -O2 -Wall -Wextra -Isrc src/algorithms.cpp src/generator.cpp src/research_verify.cpp -o build/research_verify.exe
.\build\research_verify.exe

g++ -std=c++17 -O2 -Wall -Wextra src/app_scheduler.cpp -o build/app_scheduler.exe
.\build\app_scheduler.exe
```

Sau khi chạy hai chương trình, dùng Python 3 và Windows PowerShell để vẽ lại ba cặp biểu đồ trong [report/figures](report/figures).

```powershell
python scripts/plot_research_app.py
powershell -ExecutionPolicy Bypass -File scripts/render_research_app_png.ps1
```

Xem phương pháp, kết quả và giới hạn của phép thử trong [bản nháp nghiên cứu và ứng dụng](report/week3_khang_final_draft.md).

---

## Phân công Tuần 1 & Tiến độ

| Thành viên | Nhiệm vụ chính Tuần 1 | Trạng thái |
| :--- | :--- | :--- |
| **Mến (25110041)** | Greedy `O(n log n)`, Weighted DP (`O(n log n)` & `O(n^2)` + traceback), 3+ phản ví dụ, bộ test tối thiểu, Chứng minh Exchange Argument & Phân tích độ phức tạp | Hoàn thành Tuần 1 |
| **Khang (25110028)** | Nâng cấp Brute-Force Verifier (Weighted bitmask, >= 1.000 trials, 0 mismatches), bộ sinh 3 regimes (`uniform`, `clustered`, `long-tail`) xuất CSV + seed, Nghiên cứu bài báo khoa học & thiết kế kịch bản ứng dụng 100+ bản ghi | Hoàn thành Tuần 1 |
