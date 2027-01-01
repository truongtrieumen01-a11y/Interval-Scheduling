
# Bằng chứng kiểm thử tuần 4

Đã chạy trên nhánh `feat/research-and-app` sau khi nhánh có mốc [`a3e4c4e`](https://github.com/truongtrieumen01-a11y/Interval-Scheduling/commit/a3e4c4ec824a7f0b675b94228acf26ba85d2bb90). Môi trường kiểm tra dùng Windows, g++ 15.2.0 (MSYS2 UCRT64), `-std=c++17 -O2 -Wall -Wextra`. Lần chạy dùng một bản sao của `src/`, `scripts/`, `tests/` và `data/` trong `build/week4-audit/` để giữ nguyên dữ liệu đã commit.

## Các lệnh tái lập

Chạy trong checkout sạch hoặc trong bản sao tạm. Các chương trình ghi lại CSV và hình.

```powershell
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/verify_all.ps1
.\build\scheduler.exe --gap-study 100 20261219 data/gap_study_raw.csv data/gap_study_summary.csv
.\build\scheduler.exe --scaling data/complexity_scaling.csv 20261219

g++ -std=c++17 -O2 -Wall -Wextra -Isrc src/algorithms.cpp src/generator.cpp src/research_verify.cpp -o build/research_verify.exe
.\build\research_verify.exe

python scripts/prepare_fosdem.py
g++ -std=c++17 -O2 -Wall -Wextra src/app_scheduler.cpp -o build/app_scheduler.exe
.\build\app_scheduler.exe

python scripts/plot_gap_study.py
python scripts/plot_research_app.py
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/render_charts_png.ps1
powershell -NoProfile -ExecutionPolicy Bypass -File scripts/render_research_app_png.ps1
```

## Kết quả đã đối chiếu

| Hạng mục | Kết quả lần chạy |
| --- | --- |
| Bitmask (`--verify 1500 20261211`) | Trọng số: 0 sai lệch / 1.500. Không trọng số: 0 sai lệch / 500. Cả hai dùng `n ≤ 20`. |
| Phản ví dụ | EFT 6 vs 105, Max-Weight 10 vs 12, Max-Density 10 vs 18. DP và vét cạn khớp cả ba. |
| Ca tính tay | DP và vét cạn cùng tổng 8, 3 hoạt động, ID `[1, 3, 5]`. |
| Ca biên | 4/4 đạt. Rỗng 0, một khoảng 42, trùng nhau 15, lồng nhau `n = 18` cho 180. |
| Gap Study | 3.000 mẫu và 30 nhóm. Số gap không trọng số khác 0 là 0. [Thô](../data/gap_study_raw.csv) và [tổng hợp](../data/gap_study_summary.csv) tái lập khớp. |
| Scaling | Nghiệm tối ưu khớp dữ liệu đã lưu ở 12 điểm. Với `nested_worst, n = 20000`, DP nhanh 0.4948 ms và DP quét ngược 45.0147 ms trong lần chạy này. [CSV thời gian của lần đo trước](../data/complexity_scaling.csv). |
| Nghiên cứu | `0/600` vi phạm WJISP, `0/540` WIS tải nặng, `0/900` ở bộ sinh chính. Cả [WJISP](../data/erlebach_verify_wjisp.csv), [WIS](../data/erlebach_verify_wis.csv) và [Experiment C](../data/erlebach_verify_main_gen.csv) tái lập khớp. |
| FOSDEM | `554 → 553` phiên. [Dữ liệu đã lọc](../data/app_fosdem2026.csv), [bảng kết quả](../data/app_results.csv) và [lịch truy vết](../data/app_fosdem_selected_summary.txt) tái lập khớp. |
| Biểu đồ | Tạo lại 6 cặp PNG/SVG. Hình scaling sử dụng thời gian của dữ liệu benchmark đầu vào. [Biểu đồ trong repo](figures/) |

So sánh CSV và truy vết theo nội dung sau khi bỏ khác biệt xuống dòng. Cột thời gian scaling được đo lại và có thể thay đổi theo môi trường. Phép so sánh scaling dựa vào loại đầu vào, kích thước, số lần lặp và trọng số tối ưu.

## Đối chiếu yêu cầu nộp

| Yêu cầu | Bằng chứng hoặc phần chờ xác nhận |
| --- | --- |
| Phát biểu, thiết kế và phần kế thừa | [Báo cáo mục 1](final_report.md). Đã giải trình rõ MSSV `25110041`, `25110028` tự xây dựng lại từ đầu (không kế thừa mã nguồn từ `25110024`, `25110016`). |
| Chứng minh EFT và DP, 3 phản ví dụ | [Báo cáo mục 2–3](final_report.md), [CSV kiểm thử](../tests/), [mã thuật toán](../src/algorithms.cpp). |
| Độ phức tạp, gap, verifier và minimum tests | [Báo cáo mục 4–6](final_report.md) và kết quả chạy ở trên. |
| Tài liệu chuẩn, bài báo, kiểm chứng trên bộ sinh và ứng dụng thật | [Báo cáo mục 7–8, 11](final_report.md), [mã nghiên cứu](../src/research_verify.cpp), [mã ứng dụng](../src/app_scheduler.cpp). Experiment C (`900` mẫu `seed = 20261225`) và 3 cặp biểu đồ đã có trên `origin/main` tại [`7fb2595`](https://github.com/truongtrieumen01-a11y/Interval-Scheduling/commit/7fb2595). |
| Self-Explanation, AI, số giờ và bảo vệ | [Báo cáo mục 9–10](final_report.md), [nhật ký AI](../AI_USAGE_LOG.md), [kịch bản bảo vệ](oral_defense.md). Hai thành viên điền số giờ thực tế còn thiếu (Tuần 1, 2, 4), đối chiếu tên công cụ AI với bản khai hệ thống và tập dượt vấn đáp. |
