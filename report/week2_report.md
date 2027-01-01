# BÁO CÁO TIẾN ĐỘ TUẦN 2 & KẾ HOẠCH TUẦN 3 - ĐỒ ÁN CUỐI KỲ CTDL (`DASA240179E_01FIE`)
- **Đề tài:** Interval Scheduling and Activity Selection (Greedy Algorithms & Weighted DP)
- **GVHD:** Huỳnh Xuân Phụng
- **Nhóm thực hiện:** Mến (`25110041`) & Khang (`25110028`)

---

## 1. Thông tin GitHub & Quy trình Branch / Commit Tuần 2

- **Repository GitHub:** [https://github.com/truongtrieumen01-a11y/Interval-Scheduling](https://github.com/truongtrieumen01-a11y/Interval-Scheduling)
- **Nhánh `main` (mốc Tuần 1):** [`f4b0b7a`](https://github.com/truongtrieumen01-a11y/Interval-Scheduling/commit/f4b0b7adf26dc57ec9ff56fb967cbb1dee4e400a) — `feat: complete Week 1 baseline (Greedy, Weighted DP, Verifier, Proofs)`
- **Nhánh `feat/research-and-app` (Khang - `25110028`, tác giả GitHub `Kainn77 <thatleloi@gmail.com>`):**
  - Commit [`20aacda`](https://github.com/truongtrieumen01-a11y/Interval-Scheduling/commit/20aacdaba7f95d330d3ea88481a2ade7dfaa90ca) — `verifying and example data` *(lúc `2026-12-19 21:43:26 +0700`, `4 files changed, 46879 insertions(+)`: `data/app_fosdem2026.csv`, `data/erlebach_verify_wis.csv`, `data/erlebach_verify_wjisp.csv`, `data/raw_fosdem2026_schedule.xml`)*
  - Commit [`7f04f2f`](https://github.com/truongtrieumen01-a11y/Interval-Scheduling/commit/7f04f2f6e1689a629a83f6a905229c482a931f1f) — `adjusting data` *(lúc `2026-12-19 21:44:15 +0700`, `1 file changed, 84 insertions(+)`: `scripts/prepare_fosdem.py`)*
  - Commit [`26e3129`](https://github.com/truongtrieumen01-a11y/Interval-Scheduling/commit/26e31294327d066fdb8bd785514f744686501d71) — `source code week 2` *(lúc `2026-12-19 21:44:46 +0700`, `2 files changed, 473 insertions(+)`: `src/app_scheduler.cpp`, `src/research_verify.cpp`)*
- **Nhánh `feat/gap-study` (Mến - `25110041`, tác giả GitHub `truongtrieumen01-a11y <truongtrieumen01@gmail.com>`):**
  - Commit [`f891d2d`](https://github.com/truongtrieumen01-a11y/Interval-Scheduling/commit/f891d2db894acc3d2fe536034e03ac70b5c57619) — `feat(gap-study): complete Week 2 Gap Study, scaling, plots and clean report folder` *(lúc `2026-12-19 22:00:46 +0700`, `21 files changed, 4497 insertions(+), 220 deletions(-)`)*
  - Commit [`eab9781`](https://github.com/truongtrieumen01-a11y/Interval-Scheduling/commit/eab9781320b6686a0d9cbf39e30025945d1c36d9) — `chore: remove README.md and AI_USAGE_LOG.md` *(lúc `2026-12-19 22:01:51 +0700`, `2 files changed, 105 deletions(-)`)*
- **Hợp nhất vào `main` qua Pull Request (đã hoàn tất trên GitHub):**
  - PR #1 [`de6500b`](https://github.com/truongtrieumen01-a11y/Interval-Scheduling/commit/de6500b50fd3540af412ffa1eec057a921b15d1f) — `Merge pull request #1` *(merge `feat/research-and-app`, lúc `2026-12-19 21:51:50 +0700`)*
  - PR #2 [`2b9865d`](https://github.com/truongtrieumen01-a11y/Interval-Scheduling/commit/2b9865da702d0bf18e2835df0e7a70321bec05e6) — `Merge pull request #2 from truongtrieumen01-a11y/feat/gap-study` *(merge `feat/gap-study`, lúc `2026-12-19 22:02:26 +0700`)*

---

## 2. Các hạng mục đã hoàn thành trong Tuần 2

| Thành viên | Công việc hoàn thành | File chính |
| :--- | :--- | :--- |
| **Mến (`25110041`)** | Mở rộng CLI thêm `--gap-study` (chạy `3.000` mẫu, tính `opt_unweighted_dp` độc lập thay vì gán cứng `0`) và `--scaling` (`n = 500..20.000`); xuất đầy đủ CSV kèm `seed`; vẽ 3 cặp biểu đồ `.png`/`.svg` (`median`, `max`, `runtime scaling`); kiểm tra hồi quy toàn bộ test Tuần 1. | `src/generator.hpp`, `src/generator.cpp`, `src/main.cpp`, `data/gap_study_raw.csv`, `data/gap_study_summary.csv`, `data/complexity_scaling.csv`, `scripts/plot_gap_study.py`, `scripts/render_charts_png.ps1`, `report/figures/*` |
| **Khang (`25110028`)** | Cài đặt thuật toán `GREEDY_alpha` của Erlebach & Spieksma (2003) và kiểm chứng trên cả `WIS` (`540` mẫu) lẫn `WJISP` (`600` mẫu); thu thập, làm sạch dữ liệu thật `FOSDEM 2026` (`553` phiên sự kiện) và chạy đối chiếu `Greedy` vs `GREEDY_0.5` vs `Weighted DP`. | `src/research_verify.cpp`, `src/app_scheduler.cpp`, `scripts/prepare_fosdem.py`, `data/raw_fosdem2026_schedule.xml`, `data/app_fosdem2026.csv`, `data/app_results.csv`, `data/erlebach_verify_wis.csv`, `data/erlebach_verify_wjisp.csv` |

---

## 3. Kết quả thực nghiệm nổi bật Tuần 2

### 3.1. Gap Study (`n = 50..500`, 3 regimes, `100` trials/điểm = `3.000` mẫu, `base_seed = 20261219`)
- **Unweighted EFT Greedy (so với unit-weight DP):** **`0 / 3.000`** mẫu sai khác (`median = 0.0000`, `max = 0.0000`). Kết quả khẳng định thực nghiệm rằng trường hợp xấu nhất của unweighted greedy có gap bằng `0`.
- **Weighted Greedy heuristics (`optimal / greedy - 1`):**
  - **Max-Density** ổn định nhất (`median < 0.093`, `max = 0.2347` tại `clustered, n = 50`, `seed = 14763064906034138124`).
  - **Weighted EFT** có độ lệch cao (`median` vùng `0.24 - 0.28` ở `uniform`/`clustered`, `max = 0.8264` tại `clustered, n = 50`, `seed = 13102718210810409300`).
  - **Max-Weight** tệ dần khi `n` tăng ở `uniform`/`clustered` và vọt cao nhất ở `long_tail`: **`max = 1.0894`** tại `n = 200` (`seed = 13044882453510970670`, DP hơn gấp đôi).
- **Biểu đồ đã xuất:** `report/figures/gap_median_vs_n.png`, `report/figures/gap_max_vs_n.png`, `report/figures/complexity_scaling.png` (kèm bản `.svg`).

### 3.2. Đo đạc tốc độ thực tế (`data/complexity_scaling.csv`, `g++ -std=c++17 -O2`, trung bình 5 lần)
- Tại `n = 20.000` trên chế độ `uniform`: Greedy `O(n log n)` mất `1.3723 ms`, DP `O(n log n)` mất `2.3343 ms`, DP `O(n^2)` mất `3.8476 ms`.
- Tại `n = 20.000` trên trường hợp xấu nhất `nested_worst` (mọi cặp chồng lấn): DP `O(n log n)` mất **`0.5680 ms`**, trong khi DP `O(n^2)` mất **`47.8792 ms`** (DP `O(n log n)` nhanh hơn **`84.3` lần**).

### 3.3. Kiểm chứng bài báo khoa học Erlebach & Spieksma (2003) (`src/research_verify.cpp`)
- **Biến thể `WIS` (`540` instances, `data/erlebach_verify_wis.csv`):** **`540 / 540`** đạt cận lý thuyết (`GREEDY_alpha=0.5` có `max ratio = 1.3864 <= 4.0`; trong khi greedy không preemption đạt `max ratio = 7.7458`).
- **Biến thể `WJISP` (`600` instances, `data/erlebach_verify_wjisp.csv`):**
  - `unit_jisp`: **`300 / 300`** đạt (`max ratio = 1.3333 <= 2.0`).
  - `arb_wjisp`: **`300 / 300`** đạt (`max ratio = 1.6275 <= 8.0`).

### 3.4. Ứng dụng thực tế: Lập lịch hội nghị `FOSDEM 2026` (`n = 553` phiên thật, `src/app_scheduler.cpp`)

| Kịch bản trọng số | Greedy EFT | Greedy MaxW | Greedy Density | `GREEDY_0.5` | Weighted DP (OPT) |
| :--- | :--- | :--- | :--- | :--- | :--- |
| `unweighted_count` | `count=52, w=52` | `count=52, w=52` | `count=52, w=52` | `count=52, w=52` | **`count=52, w=52`** |
| `weight_duration_min` | `count=52, w=490` (`gap=0.1429`) | `count=3, w=530` (`gap=0.0566`) | `count=52, w=470` (`gap=0.1915`) | `count=31, w=550` (`gap=0.0182`) | **`count=19, w=560`** |
| `weight_num_speakers` | `count=52, w=84` (`gap=0.1548`) | `count=32, w=91` (`gap=0.0659`) | `count=48, w=88` (`gap=0.1023`) | `count=43, w=89` (`gap=0.0899`) | **`count=39, w=97`** |

---

## 4. Kế hoạch Tuần 3 (Tích hợp, Bổ sung thực nghiệm & Dự thảo báo cáo cuối kỳ)

*(Tuần 4 sẽ dành cho rà soát cuối cùng, chỉnh sửa theo góp ý của GVHD, hoàn tất hồ sơ nộp và tập dượt bảo vệ vấn đáp / Oral Defense.)*

- **Mến (`25110041`) — Đồng bộ `main` & Dự thảo báo cáo lý thuyết - thực nghiệm:**
  - Kéo bản `main` đã hợp nhất PR #1 & PR #2 về máy, chạy kiểm thử hồi quy toàn bộ chương trình (`verify_all.ps1`, `--gap-study`, `--scaling`, `research_verify`, `app_scheduler`) để xác nhận không có lỗi tích hợp.
  - Viết bản nháp hoàn chỉnh các phần **Phát biểu bài toán**, **Chứng minh Exchange Argument**, **Phân tích độ phức tạp `O(n log n)` / `O(n^2)`** và **Phân tích kết quả Gap Study** (kèm bảng số liệu và biểu đồ `median`/`max`).
  - Khôi phục và cập nhật `README.md` (hướng dẫn build/run thống nhất cho cả 3 chương trình C++ và scripts vẽ biểu đồ) cùng `AI_USAGE_LOG.md` cho đến hết Tuần 3.
- **Khang (`25110028`) — Hoàn thiện phần Nghiên cứu, Ứng dụng & Biểu đồ bổ trợ:**
  - Rà soát tính tái lập (seed, script) của `src/research_verify.cpp` và `src/app_scheduler.cpp`, bổ sung file kết quả `data/app_results.csv` lên `main`.
  - Vẽ thêm biểu đồ minh họa cho phần **kiểm chứng bài báo Erlebach & Spieksma (2003)** (`WIS` & `WJISP`) và biểu đồ so sánh `count` vs `total_weight` của bài toán **lập lịch thực tế `FOSDEM 2026` (`553` phiên)**.
  - Viết bản nháp mục **Research References**, **Application Analysis** và dự thảo **Self-Explanation** cho các hạng mục mình phụ trách.
- **Định hướng nhanh sang Tuần 4 (Chốt nộp & Vấn đáp):**
  - Chỉnh sửa báo cáo cuối kỳ theo nhận xét Tuần 3, đối chiếu lại toàn bộ tiêu chí rubric (`Self-Explanation`, `AI_USAGE_LOG.md`, CSV + seeds, test evidence), đóng gói sản phẩm nộp và tập dượt bảo vệ trực tiếp (**Oral/Live Defense**).
