# Interval Scheduling and Activity Selection (Greedy Algorithms & Weighted DP)

**Môn học:** Cấu trúc dữ liệu & Giải thuật (`DASA240179E_01FIE`)  
**GVHD:** Huỳnh Xuân Phụng  
**Nhóm thực hiện:**
- **Mến** - MSSV: `25110041`
- **Khang** - MSSV: `25110028`

**Repository:** https://github.com/truongtrieumen01-a11y/Interval-Scheduling

Phần kế thừa vòng 1 và thông tin nhóm được ghi trong [báo cáo cuối kỳ](report/final_report.md). Phạm vi hỗ trợ AI được ghi trong [nhật ký AI](AI_USAGE_LOG.md).

---

## Cấu trúc thư mục

```text
Interval Scheduling/
|-- .gitignore
|-- README.md                        # Hướng dẫn build/run thống nhất cho toàn bộ dự án
|-- AI_USAGE_LOG.md                  # Nhật ký sử dụng AI trung thực theo quy định đồ án
|-- src/
|   |-- interval.hpp                 # Cấu trúc Interval, ScheduleResult, DPTraceStep & đọc CSV
|   |-- algorithms.hpp               # Khai báo Greedy, Weighted DP và Bitmask Verifier
|   |-- algorithms.cpp               # Cài đặt Greedy O(n log n), DP O(n log n)/O(n^2), Bitmask 2^n
|   |-- generator.hpp                # Khai báo bộ sinh 3 regimes, Gap Study & Complexity Scaling
|   |-- generator.cpp                # Cài đặt sinh dữ liệu deterministic (mt19937_64), xuất CSV
|   |-- main.cpp                     # CLI chính (verify, counterexamples, min-tests, gap-study, scaling, solve)
|   |-- research_verify.cpp          # Kiểm chứng Erlebach & Spieksma (2003) GREEDY_alpha (WIS & WJISP)
|   +-- app_scheduler.cpp            # Ứng dụng lập lịch thực tế FOSDEM 2026 (553 phiên sự kiện)
|-- tests/
|   |-- hand_traceable.csv           # Ví dụ nhỏ tự tính tay (n = 6) đối chiếu bảng DP
|   |-- counterexample_1_eft.csv     # Phản ví dụ 1: Greedy EFT thất bại (6 vs 105)
|   |-- counterexample_2_maxw.csv    # Phản ví dụ 2: Greedy Max-Weight thất bại (10 vs 12)
|   |-- counterexample_3_density.csv # Phản ví dụ 3: Greedy Max-Density thất bại (10 vs 18)
|   +-- edge_cases_summary.txt       # Mô tả các edge cases kiểm thử tự động
|-- data/
|   |-- week1_gap_prototype.csv      # Dữ liệu mẫu Tuần 1 (base_seed = 42, 180 dòng)
|   |-- gap_study_raw.csv            # Dữ liệu thô Gap Study (3.000 trials, lưu seed 64-bit)
|   |-- gap_study_summary.csv        # Thống kê median/max và worst_seed theo (regime, n)
|   |-- complexity_scaling.csv       # Số liệu runtime scaling (n = 500..20.000)
|   |-- erlebach_verify_wis.csv      # Kết quả kiểm chứng WIS (540 instances)
|   |-- erlebach_verify_wjisp.csv    # Kết quả kiểm chứng WJISP (600 instances)
|   |-- erlebach_verify_main_gen.csv # Kết quả Experiment C trên generator chính (900 instances, seed 20261225)
|   |-- raw_fosdem2026_schedule.xml  # Dữ liệu gốc lịch hội nghị FOSDEM 2026
|   |-- app_fosdem2026.csv           # Dữ liệu FOSDEM 2026 đã làm sạch (553 phiên)
|   |-- app_fosdem_selected_summary.txt # Traceback lịch chọn của các thuật toán trên FOSDEM 2026
|   +-- app_results.csv              # Kết quả đối chiếu Greedy vs GREEDY_0.5 vs DP trên FOSDEM 2026
|-- scripts/
|   |-- verify_all.ps1               # Biên dịch và chạy toàn bộ bộ test hồi quy lõi
|   |-- plot_gap_study.py            # Xuất biểu đồ SVG Gap Study & Scaling (thuần Python stdlib)
|   |-- render_charts_png.ps1        # Xuất biểu đồ PNG Gap Study & Scaling (.NET System.Drawing)
|   |-- plot_research_app.py         # Xuất biểu đồ SVG Research & FOSDEM (thuần Python stdlib)
|   |-- render_research_app_png.ps1  # Xuất biểu đồ PNG Research & FOSDEM (.NET System.Drawing)
|   +-- prepare_fosdem.py            # Làm sạch raw_fosdem2026_schedule.xml -> app_fosdem2026.csv
+-- report/
    |-- final_report.md              # Báo cáo cuối kỳ tổng hợp (bản chính thức)
    |-- week1_report.md              # Báo cáo tiến độ Tuần 1
    |-- week2_report.md              # Báo cáo tiến độ Tuần 2 & Kế hoạch Tuần 3
    |-- week3_report.md              # Báo cáo tiến độ Tuần 3 & Kế hoạch Tuần 4
    |-- week3_men_final_draft.md     # Bản nháp phần Mến (Proof, Complexity, Gap Study, Self-Explanation)
    |-- week3_khang_final_draft.md   # Bản nháp phần Khang (Research, FOSDEM 2026, Self-Explanation)
    |-- week4_verification.md        # Bằng chứng kiểm thử tái lập Tuần 4
    |-- oral_defense.md              # Kịch bản demo và câu hỏi bảo vệ vấn đáp
    +-- figures/                     # 6 cặp biểu đồ SVG & PNG (Gap Study, Scaling, Research, FOSDEM)
```

---

## Yêu cầu hệ thống

- Trình biên dịch C++17 trở lên (đã kiểm thử với `g++ 16.1.0` trên Windows / MSYS2).
- Python 3 (chỉ cần thư viện chuẩn cho `scripts/plot_gap_study.py` và `scripts/prepare_fosdem.py`).
- Windows PowerShell 5.1 (cho `scripts/verify_all.ps1` và `scripts/render_charts_png.ps1`).

> **Lưu ý khi mở file CSV:** Không mở và bấm **Save** các file `data/gap_study_*.csv` bằng Microsoft Excel, vì Excel sẽ tự động làm tròn `seed` 64-bit (19–20 chữ số) sang dạng khoa học (`1.30E+19`), làm mất khả năng tái lập. Hãy dùng VS Code hoặc trình đọc văn bản.

---

## Hướng dẫn Build & Run thống nhất

### Biên dịch (Build)
Chạy từ thư mục gốc của repo.
```powershell
New-Item -ItemType Directory -Force build | Out-Null
g++ -std=c++17 -O2 -Wall -Wextra -Isrc src/algorithms.cpp src/generator.cpp src/main.cpp -o build/scheduler.exe

# Kiểm chứng Brute-Force bitmask (1500 trials Weighted n<=20 + 500 trials Unweighted)
.\build\scheduler.exe --verify 1500 20261211

# Chạy 3 phản ví dụ nơi Greedy thất bại trước Weighted DP / Brute-Force
.\build\scheduler.exe --counterexamples

# Chạy bộ test tối thiểu (ví dụ tính tay, 4 edge cases, benchmark lớn)
.\build\scheduler.exe --min-tests

# Chạy full Gap Study (n=50..500, 3 regimes, 100 trials/điểm = 3000 mẫu, kèm seed)
.\build\scheduler.exe --gap-study 100 20261219 data/gap_study_raw.csv data/gap_study_summary.csv

# Đo đạc runtime scaling O(n log n) vs O(n^2) (n=500..20000)
.\build\scheduler.exe --scaling data/complexity_scaling.csv 20261219

# Giải một file CSV bất kỳ (định dạng: id,start,finish,weight)
.\build\scheduler.exe --solve tests/hand_traceable.csv
```

Hoặc chạy toàn bộ bài kiểm thử lõi bằng một lệnh:
```powershell
.\scripts\verify_all.ps1
```

### 2. Kiểm chứng bài báo Erlebach & Spieksma (2003) (`build/research_verify.exe`)
```powershell
g++ -std=c++17 -O2 -Wall -Wextra -Isrc src/algorithms.cpp src/generator.cpp src/research_verify.cpp -o build/research_verify.exe
.\build\research_verify.exe
```
Experiments A và B dùng bộ sinh riêng trong `research_verify.cpp`. Experiment C chạy 900 mẫu với seed gốc `20261225` từ `generate_intervals()` trong `src/generator.cpp` và ghi kết quả vào `data/erlebach_verify_main_gen.csv`.

### 3. Ứng dụng lập lịch thực tế FOSDEM 2026 (`build/app_scheduler.exe`)
```powershell
# (Tùy chọn) Chạy lại bước làm sạch từ XML gốc
python scripts/prepare_fosdem.py

# Biên dịch và chạy so sánh Greedy vs GREEDY_0.5 vs Weighted DP trên 553 phiên thật
g++ -std=c++17 -O2 -Wall -Wextra src/app_scheduler.cpp -o build/app_scheduler.exe
.\build\app_scheduler.exe
```

### 4. Vẽ lại sáu cặp biểu đồ

Chạy các chương trình trên trước để tạo hoặc cập nhật CSV đầu vào.
```powershell
python scripts/plot_gap_study.py
powershell -ExecutionPolicy Bypass -File scripts/render_charts_png.ps1
python scripts/plot_research_app.py
powershell -ExecutionPolicy Bypass -File scripts/render_research_app_png.ps1
```

---

## Quy ước kỹ thuật quan trọng

- **Khoảng nửa mở `[start, finish)`:** Hai khoảng chạm đầu mút (`finish_a == start_b`) được coi là **tương thích** (không xung đột).
- **Công thức Gap:** Luôn tính theo `optimal / greedy - 1` (không dùng `(optimal - greedy) / optimal`).
- **Tính độc lập của `unweighted_gap`:** Trong `--gap-study`, giá trị tối ưu không trọng số được tính thực tế bằng **DP có trọng số đơn vị (`w_i = 1`)** chứ không gán cứng `0.0`.

## Báo cáo và bảo vệ

- [Báo cáo cuối kỳ](report/final_report.md)
- [Bằng chứng kiểm thử tuần 4](report/week4_verification.md)
- [Kịch bản bảo vệ và câu hỏi tập dượt](report/oral_defense.md)
