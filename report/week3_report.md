# BÁO CÁO TIẾN ĐỘ TUẦN 3 & KẾ HOẠCH TUẦN 4 - ĐỒ ÁN CUỐI KỲ CTDL (`DASA240179E_01FIE`)

- **Đề tài:** Interval Scheduling and Activity Selection (Greedy Algorithms & Weighted DP)
- **GVHD:** Huỳnh Xuân Phụng
- **Nhóm thực hiện:** Mến (`25110041`) & Khang (`25110028`)

---

## 1. Thông tin GitHub & Quy trình Branch / Commit Tuần 3

- **Repository GitHub:** [https://github.com/truongtrieumen01-a11y/Interval-Scheduling](https://github.com/truongtrieumen01-a11y/Interval-Scheduling)
- **Nhánh `main` (mốc cuối Tuần 2):** [`2b9865d`](https://github.com/truongtrieumen01-a11y/Interval-Scheduling/commit/2b9865da702d0bf18e2835df0e7a70321bec05e6) — `Merge pull request #2 from truongtrieumen01-a11y/feat/gap-study`
- **Nhánh `feat/gap-study` (Mến - `25110041`, đã merge lên `main`):**
  - Commit [`ef3b87b`](https://github.com/truongtrieumen01-a11y/Interval-Scheduling/commit/ef3b87bf25f0a2379d40567f8600ddeb09876eac) — `docs(w3): restore README/AI_USAGE_LOG, add Week 2 report and Mến's Week 3 final draft` *(lúc `2026-12-25 20:05:18 +0700`, `5 files changed, 474 insertions(+)`: `AI_USAGE_LOG.md`, `README.md`, `data/app_results.csv`, `report/week2_report.md`, `report/week3_men_final_draft.md`)*
  - **PR #3 (đã hợp nhất vào `main`):** [`d43ef59`](https://github.com/truongtrieumen01-a11y/Interval-Scheduling/commit/d43ef59d34e222a5392217fa05d6be061ae56ee5) — `Merge pull request #3 from truongtrieumen01-a11y/feat/gap-study` *(lúc `2026-12-25 20:11:08 +0700`)*
- **Nhánh `feat/research-and-app` (Khang):** Mã và CSV Experiment C, ứng dụng FOSDEM, script tạo biểu đồ và nhật ký AI đã có trên nhánh. Ba cặp hình và bản nháp đã chỉnh được bổ sung cùng bản cập nhật này. Nhánh còn chờ review và hợp nhất vào `main`.

---

## 2. Công việc Tuần 3 và phản hồi của GVHD

| Thành viên | Công việc hoàn thành | File chính | Trạng thái theo phản hồi của GVHD |
| :--- | :--- | :--- | :--- |
| **Mến (`25110041`)** | Đồng bộ `main` sau PR #1 & #2; chạy kiểm thử hồi quy toàn bộ `verify_all.ps1`, `--gap-study`, `--scaling`, `research_verify`, `app_scheduler`; khôi phục & cập nhật `README.md`, `AI_USAGE_LOG.md`; đưa `data/app_results.csv` lên `main`; hoàn thành dự thảo phần Lý thuyết, Complexity, Gap Study & Self-Explanation. | `README.md`, `AI_USAGE_LOG.md`, `data/app_results.csv`, `report/week2_report.md`, `report/week3_men_final_draft.md` | Thầy xác nhận đã khôi phục `README.md`, `AI_USAGE_LOG.md`, bổ sung `data/app_results.csv` và hợp nhất vào `main` trong hạn. |
| **Khang (`25110028`)** | Đóng lỗ hổng Generator bằng Experiment C (`900` mẫu trên `src/generator.cpp`); tách `greedy_eft_nlogn` (`O(n log n)`) và thêm DP traceback cho FOSDEM 2026; in thống kê lọc XML (`554 -> 553`); vẽ `3` cặp biểu đồ `.png`/`.svg`; hoàn thành dự thảo Research, Application & Self-Explanation; cập nhật `AI_USAGE_LOG.md` & `README.md`. | `src/research_verify.cpp`, `src/app_scheduler.cpp`, `scripts/prepare_fosdem.py`, `scripts/plot_research_app.py`, `scripts/render_research_app_png.ps1`, `data/erlebach_verify_main_gen.csv`, `data/app_fosdem_selected_summary.txt`, `report/figures/*`, `report/week3_khang_final_draft.md` | Thầy xác nhận số liệu WJISP, WIS và FOSDEM đã có trên kho. Experiment C, 3 cặp biểu đồ và dự thảo của Khang đã có trên nhánh `feat/research-and-app`, chờ thầy kiểm tra lại. |

---

Thầy duyệt tiến độ **tuần 3/4** và xác nhận việc khôi phục các tệp bắt buộc đã hoàn thành trong hạn. Hai mốc `20:05` và `20:11` nằm trong cùng một buổi tối, nên chưa đạt yêu cầu rải đều công việc của tuần 2. Hai thời điểm trong mục 1 là mốc Git đã ghi nhận.

## 3. Kết quả kiểm chứng & thực nghiệm bổ sung Tuần 3

### 3.1. Kết quả kiểm thử lõi được ghi nhận ngày 25/12/2026
- **Brute-Force Verifier (`--verify 1500 20261211`):** `1.500` trials Weighted (`n <= 20`) + `500` trials Unweighted (`n <= 20`) đạt **`0 mismatches`** (`544.48 ms`).
- **3 Phản ví dụ Greedy thất bại:** EFT (`6` vs `105`), Max-Weight (`10` vs `12`), Max-Density (`10` vs `18`).
- **Minimum Test Cases & Benchmark:** `tests/hand_traceable.csv` khớp bảng DP (`weight = 8, count = 3, ids = [1, 3, 5]`); Pass `4` edge cases (`Empty`, `Single`, `All-duplicate`, `Nested n=18`); `Nested Worst-Case n = 10.000` cho `DP O(n log n) = 0.275 ms` vs `DP O(n^2) = 11.050 ms`.

GVHD xác nhận ba phản ví dụ và ví dụ truy vết tay với trọng số `8`, `3` phiên, mã `[1, 3, 5]`. CLI và dữ liệu kiểm thử có trên nhánh này. Kết quả benchmark ở trên là số liệu được ghi nhận trên `main`.

### 3.2. Kiểm chứng chéo Erlebach & Spieksma (2003) (`src/research_verify.cpp`, `2.040` mẫu)
- **Experiment A (`WJISP`, `600` mẫu, `data/erlebach_verify_wjisp.csv`):** `unit_jisp` max `1.3333 <= 2.0`; `arb_wjisp` max `1.6275 <= 8.0` (**`0` vi phạm**).
- **Experiment B (`WIS` stress lognormal + spike `x10`, `540` mẫu, `data/erlebach_verify_wis.csv`):** `GREEDY_0` max vọt lên **`7.7458`** (`clustered`), trong khi `GREEDY_0.5` giữ max **`1.3864 <= 4.0`** (**`0` vi phạm**).
- **Experiment C (đã có trên nhánh `feat/research-and-app`, chờ GVHD chạy lại, generator chính thức `src/generator.cpp`, `900` mẫu, `BASE_SEED = 20261225`, `data/erlebach_verify_main_gen.csv`):**
  - `GREEDY_0` (không preemption) max `OPT/ALG = 1.7211` (`clustered`).
  - `GREEDY_0.5` (preemptive) max `OPT/ALG = 1.2177 <= 4.0` (`clustered`), **`0 / 900` vi phạm**.
- **Biểu đồ đã xuất:** `report/figures/erlebach_wis_ratios.png`, `report/figures/erlebach_wjisp_bounds.png` (kèm bản `.svg`).

### 3.3. Phân tích traceback ứng dụng thực tế `FOSDEM 2026` (`554` thô → `553` hợp lệ, `src/app_scheduler.cpp`)
- **Mô hình hóa:** `553` phiên Day 1 trên `37` phòng, biên độ `570` phút (`09:30–19:00`), mô hình **1 tài nguyên (single-attendee / single-livestream)**.
- **Giải thích định lượng qua traceback (`data/app_fosdem_selected_summary.txt`):**
  - Kịch bản `weight_duration_min`: `Weighted_DP_OPT` ghép khít `19` phiên đạt trần khả dụng **`560` phút**; `GREEDY_0.5` đạt `550` phút (`31` phiên, `gap = 0.0182`); `Greedy_MaxWeight` chọn đúng **`3` phiên (`530` phút)** vì chộp workshop `id=9699` dài `480` phút (`10:30–18:30`); `Greedy_EFT` nhặt `52` phiên ngắn nhưng chỉ đạt `490` phút (`gap = 0.1429`).
  - Kịch bản `weight_num_speakers`: `Weighted_DP_OPT` chọn `39` phiên đạt **`97` lượt diễn giả cộng theo phiên**, vượt `Greedy_EFT` (`52` phiên, `84` lượt, `gap = 0.1548`).
- **Biểu đồ đã xuất:** `report/figures/fosdem_count_vs_weight.png` (kèm bản `.svg`).

---

## 4. Công cụ AI, số giờ và thông tin nhóm

- **Công cụ AI:** Nhật ký `AI_USAGE_LOG.md` ghi `Antigravity (AI Assistant)` cho hỗ trợ tuần 3, gồm rà soát mã, thực nghiệm, biểu đồ và bản nháp. `Codex` hỗ trợ đối chiếu bản local với phản hồi của GVHD và chỉnh hồ sơ tuần 3. Nhóm cần đối chiếu tên công cụ với bản khai trên hệ thống và rà lại các nội dung đã chỉnh trước khi nộp.
- **Số giờ thực tế:** Mến **5 giờ**, Khang **4 giờ**.
- **Thông tin nhóm và phần kế thừa vòng 1:** Nhóm thực hiện thực tế gồm **Mến (`25110041`)** và **Khang (`25110028`)**. Toàn bộ mã nguồn và tài liệu trong repo do hai thành viên tự thiết kế và xây dựng từ đầu (không kế thừa hay sao chép mã nguồn từ hai MSSV `25110024`, `25110016` ghi trong đề). Mốc nền đầu tiên trong repo là commit [`f4b0b7a`](https://github.com/truongtrieumen01-a11y/Interval-Scheduling/commit/f4b0b7adf26dc57ec9ff56fb967cbb1dee4e400a). *(Kính nhờ GVHD xác nhận cập nhật lại MSSV nhóm trên hệ thống.)*

## 5. Kế hoạch Tuần 4 (Hoàn tất hợp nhất, Chốt báo cáo cuối kỳ & Oral Defense)

- **Bước 1 — Hợp nhất PR Tuần 3 lên `main` (Ngày 1–2):**
  - **Khang (`25110028`):** Biên dịch và chạy kiểm tra theo `README.md`, sau đó mở PR từ `feat/research-and-app` vào `main`.
  - **Mến (`25110041`):** Review PR, merge vào `main` và chạy lại kiểm thử toàn diện trên bản `main` hợp nhất.
- **Bước 2 — Ghép Báo cáo cuối kỳ thống nhất (Ngày 3–4):**
  - Hợp nhất `report/week3_men_final_draft.md` và `report/week3_khang_final_draft.md` thành báo cáo cuối kỳ hoàn chỉnh (`report/final_report.md` và bản PDF nếu cần nộp), đảm bảo đủ `6` cặp biểu đồ và liên kết bảng số liệu đồng nhất.
- **Bước 3 — Rà soát Rubric & Academic Integrity (Ngày 5):**
  - Kiểm tra lại toàn bộ mục bắt buộc: *Problem Restatement*, *Design & First-round Continuation*, *Exchange Argument Proof*, *Weighted DP & 3 Counterexamples*, *Gap Study (CSV + seeds)*, *Brute-force Verifier (0 mismatches)*, *Research References (CLRS/TAOCP + Erlebach & Spieksma 2003)*, *FOSDEM 2026 Application*, *Complexity Analysis*, *Minimum Test Cases*, *Self-Explanation* cho cả 2 thành viên và *AI_USAGE_LOG.md*.
  - Rà soát & giải trình rõ thông tin MSSV nhóm (`25110041`, `25110028` so với mốc vòng 1 ghi trong đề `25110024, 25110016`) trong phần *Continuation Summary*.
- **Bước 4 — Tập dượt bảo vệ vấn đáp / Oral Defense (Ngày 6–7):**
  - Hai thành viên tự hỏi–đáp chéo phần **Self-Explanation** của nhau (Exchange Argument, tại sao dùng DP đơn vị cho `unweighted_gap`, `GREEDY_alpha`, `FOSDEM 2026` traceback, `O(n log n)` vs `O(n^2)`), chốt gói sản phẩm nộp đúng hạn.
