# BÁO CÁO TIẾN ĐỘ TUẦN 1 - ĐỒ ÁN CUỐI KỲ CTDL (`DASA240179E_01FIE`)

- **Đề tài:** Interval Scheduling and Activity Selection (Greedy Algorithms & Weighted DP)
- **GVHD:** Huỳnh Xuân Phụng
- **Nhóm thực hiện:** Mến (`25110041`) & Khang (`25110028`)

---

## 1. Thông tin GitHub & Quy trình Commit Tuần 1

- **Repository GitHub:** [https://github.com/truongtrieumen01-a11y/Interval-Scheduling](https://github.com/truongtrieumen01-a11y/Interval-Scheduling)
- **Commit Tuần 1 (nhánh `main`):** [`f4b0b7a`](https://github.com/truongtrieumen01-a11y/Interval-Scheduling/commit/f4b0b7adf26dc57ec9ff56fb967cbb1dee4e400a) — `feat: complete Week 1 baseline (Greedy, Weighted DP, Verifier, Proofs)` *(Tác giả: `truongtrieumen01-a11y`, lúc `2026-12-11 21:19:24 +0700`, `20 files changed, 1434 insertions(+)`)*
- **Giải trình quy trình Git gửi GVHD:** Trong Tuần 1, cả hai thành viên cùng tự thiết kế, cài đặt mã nguồn và viết tài liệu từ đầu, sau đó thống nhất để **Mến (`25110041`)** đại diện commit/push bản baseline dùng chung lên nhánh `main` (nên lịch sử Tuần 1 hiện có 1 người commit). **Sang Tuần 2**, từ mốc `main` này nhóm sẽ **chia thành 2 nhánh riêng** (`feat/gap-study` cho Mến và `feat/research-and-app` cho Khang) để cả hai thành viên cùng trực tiếp commit các thay đổi lên nhánh của mình trước khi merge vào `main`.

---

## 2. Các hạng mục đã hoàn thành trong Tuần 1

| Thành viên | Công việc hoàn thành | File chính trong Repo |
| :--- | :--- | :--- |
| **Mến (`25110041`)** | Cài đặt Unweighted Greedy `O(n log n)`, Weighted Greedy heuristics, Weighted DP (`O(n log n)` dùng `upper_bound` + traceback và `O(n^2)`); thiết kế 3 phản ví dụ, ví dụ tính tay & edge cases; viết chứng minh Exchange Argument và phân tích độ phức tạp. | `src/algorithms.hpp`, `src/algorithms.cpp`, `tests/*.csv`, `report/proof_and_complexity.md` |
| **Khang (`25110028`)** | Nâng cấp Brute-Force bitmask (`2^n`) cho bài toán Weighted (`n <= 20`) & Unweighted; viết bộ sinh 3 chế độ (`uniform`, `clustered`, `long_tail`) kèm `seed` và xuất CSV; đọc CLRS 16.1, TAOCP, bài báo Erlebach & Spieksma (2003); lập kế hoạch ứng dụng `>= 100` bản ghi. | `src/generator.hpp`, `src/generator.cpp`, `data/week1_gap_prototype.csv`, `report/research_notes.md`, `report/application_plan.md` |

---

## 3. Kết quả kiểm chứng thực nghiệm (`scripts/verify_all.ps1`, `g++ -O2`)

- **Brute-Force Verifier (`--verify`):** **1.500 trials Weighted** (`n <= 20`) + **500 trials Unweighted** (`n <= 20`) đều đạt **`0 mismatches`** (tổng thời gian `473.77 ms`).
- **3 Phản ví dụ Greedy thất bại (`--counterexamples`):** EFT (`6` vs tối ưu `105`), Max-Weight (`10` vs tối ưu `12`), Max-Density (`10` vs tối ưu `18`).
- **Test tối thiểu & Benchmark (`--min-tests`):** Ví dụ tính tay khớp bảng DP (`weight = 8`, `ids = [1, 3, 5]`); Pass 4 edge cases (`Empty`, `Single`, `All-duplicate`, `Nested n=18`); với `n = 10.000` (`Nested Worst-Case`), DP `O(n log n)` chạy **`0.263 ms`** so với DP `O(n^2)` là **`10.675 ms`**.
- **Generator mẫu (`base_seed = 42`):** Xuất 180 dòng tại `data/week1_gap_prototype.csv`; xác nhận `unweighted_gap = 0` ở mọi trường hợp, trong khi weighted greedy heuristics xuất hiện độ lệch (`gap_eft` lên tới `0.367` ở mẫu `uniform`).

---

## 4. Chứng minh tính đúng đắn (Greedy Unweighted & Weighted DP)

- **Greedy không trọng số - Tính chất lựa chọn tham lam (Exchange Argument):**  
  Sắp xếp tập `S` theo thời điểm kết thúc tăng dần (`f_1 <= f_2 <= ... <= f_n`), gọi `a_1` là hoạt động kết thúc sớm nhất. Giả sử `O` là một lời giải tối ưu bất kỳ của `S` và `o_1` là hoạt động kết thúc sớm nhất trong `O`. Nếu `o_1 = a_1` thì `O` đã chứa `a_1`. Nếu `o_1 != a_1`, hoán đổi `o_1` bằng `a_1` tạo tập mới `O' = (O \ {o_1}) U {a_1}`. Vì `a_1` kết thúc sớm nhất trong toàn `S` nên `f_{a_1} <= f_{o_1}`; mọi hoạt động `x` còn lại trong `O \ {o_1}` đều có `s_x >= f_{o_1} >= f_{a_1}`, suy ra `O'` vẫn hợp lệ và có kích thước `|O'| = |O|` (tối ưu).
- **Cấu trúc con tối ưu & Độ phức tạp Unweighted Greedy:**  
  Sau khi chọn `a_1`, phần còn lại `O' \ {a_1}` là lời giải tối ưu cho bài toán con `S_1 = {a_i thuộc S : s_i >= f_1}`. Quy nạp theo kích thước `S` chứng tỏ thuật toán EFT luôn tối ưu với độ phức tạp `O(n log n)` do bước sắp xếp.
- **Tính đúng đắn của Weighted DP (và giới hạn của Greedy):**  
  Khi có trọng số, hoán đổi `o_1` bằng `a_1` có thể làm giảm tổng trọng số (như phản ví dụ EFT: `6` vs `105`). Sắp xếp theo `f_i` tăng dần và gọi `p(i)` là chỉ số `j < i` lớn nhất thỏa `f_j <= s_i` (tìm bằng tìm kiếm nhị phân `upper_bound` trong `O(log n)`). Trên tiền tố `{1..i}`, lời giải tối ưu `OPT(i)` chỉ có 2 khả năng: bỏ `i` (giữ `OPT(i - 1)`) hoặc lấy `i` (`w_i + OPT(p(i))`):
  - **Công thức truy hồi:** `OPT(i) = max(OPT(i - 1), w_i + OPT(p(i)))` với `OPT(0) = 0`, tổng độ phức tạp **`O(n log n)`**.

---

## 5. Kế hoạch Tuần 2 (Chia 2 nhánh Git độc lập)

- **Nhánh của Mến (`feat/gap-study`):** Chạy full Gap Study (`n = 50..500`, 3 regimes, nhiều trials kèm CSV & seed), thống kê `median`/`max` và vẽ biểu đồ theo `n` và `regime`.
- **Nhánh của Khang (`feat/research-and-app`):** Kiểm chứng claim của bài báo Erlebach & Spieksma (2003) trên generator; thu thập `>= 100` bản ghi thực tế cho bài toán Application và so sánh Greedy vs DP.
- **Hoàn thiện & Merge vào `main`:** Review chéo Pull Request, cập nhật `AI_USAGE_LOG.md`, hoàn chỉnh báo cáo + Self-Explanation và luyện tập vấn đáp.
