# BÁO CÁO CUỐI KỲ (DỰ THẢO TUẦN 3 - PHẦN MẾN `25110041`)

- **Môn học:** Cấu trúc dữ liệu & Giải thuật (`DASA240179E_01FIE`)
- **Đề tài:** Interval Scheduling and Activity Selection (Greedy Algorithms & Weighted DP)
- **GVHD:** Huỳnh Xuân Phụng
- **Nhóm thực hiện:** Mến (`25110041`) & Khang (`25110028`)
- **Repository:** [https://github.com/truongtrieumen01-a11y/Interval-Scheduling](https://github.com/truongtrieumen01-a11y/Interval-Scheduling)
- **Mốc mã nguồn kiểm thử:** `main` tại [`2b9865d`](https://github.com/truongtrieumen01-a11y/Interval-Scheduling/commit/2b9865da702d0bf18e2835df0e7a70321bec05e6) (đã hợp nhất PR #1 của Khang & PR #2 của Mến)

---

## 1. Phát biểu bài toán (Problem Restatement)

Cho tập `S = {a_1, a_2, ..., a_n}` gồm `n` hoạt động (khoảng thời gian nửa mở `[s_i, f_i)` với `s_i < f_i`). Hai hoạt động `a_i` và `a_j` được gọi là **tương thích (không xung đột)** khi và chỉ khi `f_i <= s_j` hoặc `f_j <= s_i` (đầu mút chạm nhau vẫn hợp lệ).

- **Bài toán không trọng số (Unweighted Activity Selection):** Chọn tập con `A` thuộc `S` gồm các hoạt động đôi một tương thích sao cho số lượng `|A|` lớn nhất.
- **Bài toán có trọng số (Weighted Interval Scheduling):** Mỗi hoạt động `a_i` gắn thêm trọng số `w_i > 0`. Chọn tập con `A` thuộc `S` đôi một tương thích sao cho tổng trọng số `sum(w_i với a_i thuộc A)` lớn nhất.

Toàn bộ mã nguồn, bộ kiểm chứng, thực nghiệm và tài liệu trong đồ án đều do hai thành viên (`25110041`, `25110028`) tự thiết kế và xây dựng từ đầu.

---

## 2. Thiết kế hệ thống & Tóm tắt tiến độ qua các tuần

| Module | Vai trò | File chính |
| :--- | :--- | :--- |
| **Core Algorithms** | Cài đặt Unweighted Greedy EFT (`O(n log n)`), 3 Weighted Greedy heuristics (`EFT`, `Max-Weight`, `Max-Density`), Weighted DP (`O(n log n)` dùng `upper_bound` + traceback và `O(n^2)` để đối chiếu), Bitmask Brute-Force (`2^n`, hỗ trợ `n <= 30`). | `src/interval.hpp`, `src/algorithms.hpp`, `src/algorithms.cpp` |
| **Generator & Benchmarks** | Sinh dữ liệu tất định (`std::mt19937_64`) theo 3 chế độ (`uniform`, `clustered`, `long_tail`); chạy full Gap Study (`n = 50..500`, `100` trials/điểm = `3.000` mẫu, tính độc lập DP đơn vị) và Runtime Scaling (`n = 500..20.000`). | `src/generator.hpp`, `src/generator.cpp`, `src/main.cpp` |
| **Research Verification** *(Khang)* | Kiểm chứng `GREEDY_alpha` của Erlebach & Spieksma (2003) trên `WIS` (`540` mẫu) và `WJISP` (`600` mẫu). | `src/research_verify.cpp` |
| **Real-World Application** *(Khang)* | Làm sạch & giải bài toán lập lịch hội nghị thật `FOSDEM 2026` (`553` phiên). | `scripts/prepare_fosdem.py`, `src/app_scheduler.cpp` |

---

## 3. Chứng minh tính đúng đắn (Proof of Optimality)

### 3.1. Thuật toán Tham lam không trọng số (EFT - Exchange Argument)

Thuật toán **Earliest Finish Time (EFT)** sắp xếp `S` theo thời điểm kết thúc tăng dần (`f_1 <= f_2 <= ... <= f_n`), chọn `a_1`, rồi lần lượt xét các hoạt động tiếp theo và nhận nếu `s_i >= f_last`.

**Bước 1 - Tính chất lựa chọn tham lam (Greedy-Choice Property):**  
> *Bổ đề:* Với mọi tập `S` khác rỗng, luôn tồn tại ít nhất một lời giải tối ưu chứa hoạt động kết thúc sớm nhất `a_1` (với `f_1 = min(f_k với a_k thuộc S)`).

*Chứng minh (lập luận hoán đổi - Exchange Argument):*  
Giả sử `O` (tập con của `S`) là một lời giải tối ưu bất kỳ. Gọi `o_1` là hoạt động kết thúc sớm nhất trong `O` (`f_{o_1} <= f_x` với mọi `x` thuộc `O`).
- **Trường hợp 1:** Nếu `o_1 = a_1`, lời giải `O` đã chứa sẵn `a_1`.
- **Trường hợp 2:** Nếu `o_1 != a_1`, ta thay `o_1` bằng `a_1` để tạo tập mới:
  ```text
  O' = (O \ {o_1}) U {a_1}
  ```
  1. **Tính hợp lệ (không xung đột):** Do `a_1` kết thúc sớm nhất trong toàn `S`, ta có `f_{a_1} <= f_{o_1}`. Mọi hoạt động `x` thuộc `O \ {o_1}` đều tương thích với `o_1` và nằm sau `o_1`, nên `s_x >= f_{o_1}`. Suy ra:
     ```text
     s_x >= f_{o_1} >= f_{a_1}
     ```
     Vậy `a_1` không xung đột với bất kỳ hoạt động nào còn lại trong `O \ {o_1}`, tức `O'` là lịch trình hợp lệ.
  2. **Kích thước tối ưu:** Nếu `a_1` đã thuộc `O`, do `f_{a_1} <= f_{o_1}` ta có thể chọn lại `o_1 = a_1` (quay về Trường hợp 1). Nếu `a_1` không thuộc `O`, việc bỏ đúng 1 phần tử `o_1` và thêm đúng 1 phần tử `a_1` cho `|O'| = |O|`.

Do đó `O'` vừa hợp lệ vừa có cùng kích thước cực đại với `O`, và có chứa `a_1`.

**Bước 2 - Cấu trúc con tối ưu (Optimal Substructure) & Quy nạp:**  
Sau khi chọn `a_1`, tập các hoạt động còn khả dụng là `S_1 = {a_i thuộc S : s_i >= f_1}`. Phần còn lại `O' \ {a_1}` bắt buộc phải là lời giải tối ưu của `S_1` (phản chứng: nếu tồn tại tập hợp lệ `B` thuộc `S_1` có `|B| > |O' \ {a_1}|`, thì `B U {a_1}` hợp lệ trên `S` và có kích thước lớn hơn `|O'|`, mâu thuẫn với tính tối ưu của `O'`).

Quy nạp theo `|S|` (trường hợp cơ sở `S` rỗng cho tập rỗng tối ưu): ở mọi bước, EFT chọn phần tử kết thúc sớm nhất rồi giải bài toán con tương ứng, nên kết quả luôn đạt kích thước cực đại `|A| = |OPT|`.

### 3.2. Tính đúng đắn của Weighted DP & Lý do Greedy thất bại

Trong bài toán có trọng số, phép hoán đổi `o_1 -> a_1` **không còn đảm bảo tính tối ưu** vì `a_1` có thể có trọng số rất nhỏ nhưng chặn một khoảng nặng hơn nhiều (xem 3 phản ví dụ ở Mục 6.2).

Sắp xếp `S` theo `f_1 <= f_2 <= ... <= f_n`. Với mỗi `i` từ `1..n`, gọi `p(i)` là chỉ số `j < i` lớn nhất sao cho `f_j <= s_i` (quy ước `p(i) = 0` nếu không tồn tại). Gọi `OPT(i)` là tổng trọng số tối ưu trên tiền tố `{1..i}`, với `OPT(0) = 0`:
1. **Bỏ `i`:** Giá trị tối ưu là `OPT(i - 1)`.
2. **Lấy `i`:** Mọi hoạt động thuộc `(p(i), i - 1]` đều xung đột với `i` nên bị loại; giá trị tối ưu là `w_i + OPT(p(i))`.

Từ đó thu được công thức truy hồi:
```text
OPT(i) = max( OPT(i - 1),  w_i + OPT(p(i)) )
```

---

## 4. Phân tích độ phức tạp (Complexity Analysis)

### 4.1. Đánh giá lý thuyết
- **Unweighted Greedy EFT (`greedy_unweighted`):**
  - Sắp xếp theo `finish`: `O(n log n)` (`std::sort`).
  - Duyệt tuyến tính một lượt, so sánh `s_i >= last_finish` trong `O(1)`: `O(n)`.
  - **Tổng:** **`O(n log n)` thời gian**, **`O(n)` bộ nhớ**. *(Nếu dữ liệu đã sắp sẵn theo `finish`, chỉ mất `O(n)`).*
- **Weighted DP bản `O(n^2)` (`dp_weighted_n2`):**
  - Sắp xếp: `O(n log n)`.
  - Tìm `p(i)` bằng vòng lặp quét ngược từ `i - 1` về `0`: trường hợp xấu nhất (mọi cặp chồng lấn) tốn `n*(n - 1)/2 = Theta(n^2)`.
  - **Tổng:** **`O(n^2)` thời gian**, **`O(n)` bộ nhớ**.
- **Weighted DP bản `O(n log n)` (`dp_weighted_nlogn`):**
  - Sắp xếp theo `finish`: `O(n log n)`.
  - Vì mảng `finishes[0..i-1]` tăng không giảm, tìm `p(i)` bằng `std::upper_bound` trong `O(log i)` -> tổng `O(n log n)`.
  - Tính bảng `dp` và traceback: `O(n)`.
  - **Tổng:** **`O(n log n)` thời gian**, **`O(n)` bộ nhớ**.
- **Bitmask Brute-Force Verifier (`bruteforce_weighted` / `bruteforce_unweighted`):**
  - Với `n <= 20`: tiền tính bit xung đột mất `O(n^2)`, dùng DP bitmask tách bit bật thấp nhất `lsb = mask & -mask`, kiểm tra tính hợp lệ mỗi mask trong `O(1)` -> **`O(n^2 + 2^n)` thời gian**, **`O(2^n)` bộ nhớ**.
  - Với `21 <= n <= 30`: duyệt trực tiếp từng mask không cấp phát mảng `2^n` -> **`O(n * 2^n)` thời gian**, **`O(n)` bộ nhớ**.

### 4.2. Thực nghiệm Runtime Scaling (`data/complexity_scaling.csv`)

Biên dịch bằng `g++ -std=c++17 -O2`, lấy trung bình 5 lần chạy mỗi điểm `n`:

| Kịch bản | `n` | Greedy `O(n log n)` (ms) | DP `O(n log n)` (ms) | DP `O(n^2)` (ms) | Tỷ số `DP_n2 / DP_nlogn` |
| :--- | ---: | ---: | ---: | ---: | ---: |
| `uniform` | 500 | 0.0185 | 0.0282 | 0.0228 | 0.8x |
| `uniform` | 2,000 | 0.1009 | 0.1955 | 0.1743 | 0.9x |
| `uniform` | 5,000 | 0.2772 | 0.5280 | 0.5565 | 1.1x |
| `uniform` | 10,000 | 0.5884 | 1.0335 | 1.2276 | 1.2x |
| `uniform` | 20,000 | 1.3723 | 2.3343 | 3.8476 | 1.6x |
| `nested_worst` | 500 | 0.0042 | 0.0071 | 0.0363 | 5.1x |
| `nested_worst` | 1,000 | 0.0082 | 0.0150 | 0.1645 | 11.0x |
| `nested_worst` | 2,000 | 0.0445 | 0.0611 | 0.6916 | 11.3x |
| `nested_worst` | 5,000 | 0.1289 | 0.1485 | 4.0651 | 27.4x |
| `nested_worst` | 10,000 | 0.1505 | 0.2879 | 12.5158 | 43.5x |
| `nested_worst` | 20,000 | 0.3064 | 0.5680 | **47.8792** | **84.3x** |

![Empirical Runtime Scaling](figures/complexity_scaling.png)

- Trên `uniform`, mật độ chồng lấn thưa nên vòng lặp quét ngược của `dp_weighted_n2` dừng sớm (chỉ chậm hơn `1.6x` tại `n = 20.000`).
- Trên `nested_worst` (mọi cặp đều chồng lấn), khi tăng gấp đôi `n` (`5.000 -> 10.000 -> 20.000`), thời gian `dp_weighted_n2` tăng `3.1x -> 3.8x` (tiến sát `4x` của `Theta(n^2)`), còn `dp_weighted_nlogn` chỉ tăng `~2x` và **nhanh hơn `84.3` lần tại `n = 20.000`**.

---

## 5. Nghiên cứu khoảng cách tối ưu (Gap Study: `n = 50..500`, 3 regimes)

### 5.1. Thiết lập thực nghiệm & Tính trung thực
- **Phạm vi:** `n` từ `50` đến `500` (bước `50`), `100` trials ngẫu nhiên mỗi cặp `(regime, n)` -> tổng cộng **`3.000` instances**, sinh từ `base_seed = 20261219` (tất cả `seed` 64-bit lưu tại `data/gap_study_raw.csv`).
- **3 chế độ (trong `src/generator.cpp`):**
  1. `uniform`: `start` đều `[0, 9999]`, `duration` đều `[10, 500]`, `weight` đều `[1, 100]`.
  2. `clustered`: `start` tập trung quanh 3 đỉnh giờ cao điểm (`1500, 5000, 8500`, `std = 350`), `duration` `[20, 400]`, `weight` `[1, 100]`.
  3. `long_tail`: `start` đều `[0, 9999]`, `duration` theo Pareto (`scale = 20`, `alpha = 1.3`, kẹp `[10, 5000]`), `weight` `[1, 100]`.
- **Công thức:** `gap = optimal / greedy - 1`. Riêng biến thể không trọng số (`unweighted`), giá trị tối ưu được tính độc lập bằng **DP có trọng số đơn vị (`w_i = 1`)** chứ không gán cứng `0.0`.

### 5.2. Biểu đồ `median` và `max` theo `n` và `regime`

![Median Optimality Gap](figures/gap_median_vs_n.png)

![Maximum Optimality Gap](figures/gap_max_vs_n.png)

### 5.3. Bảng tổng hợp (`data/gap_study_summary.csv`)

**A. Uniform Times (`100` trials / điểm `n`)**

| `n` | Unw Max | EFT Med | EFT Max | MaxW Med | MaxW Max | Dens Med | Dens Max |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 50 | 0.0000 | 0.1821 | 0.4703 | 0.0280 | 0.1837 | 0.0612 | 0.1795 |
| 100 | 0.0000 | 0.2179 | 0.5858 | 0.0687 | 0.2042 | 0.0878 | 0.2116 |
| 150 | 0.0000 | 0.2352 | 0.5899 | 0.1192 | 0.3235 | 0.0860 | 0.1647 |
| 200 | 0.0000 | 0.2436 | 0.4566 | 0.1547 | 0.3284 | 0.0829 | 0.1975 |
| 250 | 0.0000 | 0.2340 | 0.4907 | 0.1814 | 0.4268 | 0.0916 | 0.2162 |
| 300 | 0.0000 | 0.2600 | 0.4798 | 0.1991 | 0.4218 | 0.0901 | 0.1699 |
| 350 | 0.0000 | 0.2398 | 0.4917 | 0.2375 | 0.5276 | 0.0912 | 0.2317 |
| 400 | 0.0000 | 0.2636 | 0.5006 | 0.2657 | 0.4603 | 0.0913 | 0.1906 |
| 450 | 0.0000 | 0.2531 | 0.4653 | 0.2906 | 0.5711 | 0.0925 | 0.1781 |
| 500 | 0.0000 | 0.2479 | 0.4439 | 0.3114 | 0.6073 | 0.0910 | 0.1877 |

**B. Clustered Times (`100` trials / điểm `n`)**

| `n` | Unw Max | EFT Med | EFT Max | MaxW Med | MaxW Max | Dens Med | Dens Max |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 50 | 0.0000 | 0.1844 | **0.8264** | 0.0785 | 0.2816 | 0.0763 | **0.2347** |
| 100 | 0.0000 | 0.2137 | 0.5605 | 0.1171 | 0.4146 | 0.0752 | 0.2096 |
| 150 | 0.0000 | 0.2651 | 0.5301 | 0.1756 | 0.4147 | 0.0843 | 0.1814 |
| 200 | 0.0000 | 0.2423 | 0.5899 | 0.2267 | 0.4997 | 0.0734 | 0.2095 |
| 250 | 0.0000 | 0.2550 | 0.5640 | 0.2416 | 0.6192 | 0.0894 | 0.2129 |
| 300 | 0.0000 | 0.2643 | 0.5448 | 0.2659 | 0.8670 | 0.0849 | 0.1714 |
| 350 | 0.0000 | 0.2801 | 0.4960 | 0.2644 | 0.5654 | 0.0860 | 0.1736 |
| 400 | 0.0000 | 0.2790 | 0.5478 | 0.3009 | 0.7866 | 0.0815 | 0.1728 |
| 450 | 0.0000 | 0.2655 | 0.5235 | 0.3314 | 0.5365 | 0.0847 | 0.2273 |
| 500 | 0.0000 | 0.2700 | 0.4840 | 0.3543 | 0.7534 | 0.0821 | 0.1796 |

**C. Long-Tail Durations - Pareto (`100` trials / điểm `n`)**

| `n` | Unw Max | EFT Med | EFT Max | MaxW Med | MaxW Max | Dens Med | Dens Max |
| ---: | ---: | ---: | ---: | ---: | ---: | ---: | ---: |
| 50 | 0.0000 | 0.0678 | 0.1979 | 0.0000 | 0.3454 | 0.0193 | 0.0686 |
| 100 | 0.0000 | 0.0990 | 0.2022 | 0.0166 | 0.2326 | 0.0291 | 0.0866 |
| 150 | 0.0000 | 0.1182 | 0.2813 | 0.0218 | 0.4184 | 0.0275 | 0.0689 |
| 200 | 0.0000 | 0.1471 | 0.2638 | 0.0388 | **1.0894** | 0.0349 | 0.0856 |
| 250 | 0.0000 | 0.1707 | 0.2531 | 0.0476 | 0.8834 | 0.0353 | 0.0661 |
| 300 | 0.0000 | 0.1776 | 0.3113 | 0.0552 | 0.2041 | 0.0402 | 0.0886 |
| 350 | 0.0000 | 0.1870 | 0.3151 | 0.0599 | 0.3170 | 0.0421 | 0.0772 |
| 400 | 0.0000 | 0.2103 | 0.3039 | 0.0784 | 0.4568 | 0.0406 | 0.0794 |
| 450 | 0.0000 | 0.2148 | 0.3365 | 0.0780 | 0.7994 | 0.0450 | 0.0841 |
| 500 | 0.0000 | 0.2270 | 0.3405 | 0.0954 | 0.4294 | 0.0482 | 0.0796 |

### 5.4. Nhận xét & Worst case của Unweighted Greedy
1. **Worst case của Unweighted Greedy:** **`0 / 3.000`** mẫu có sai lệch (`median = 0.000000`, `max = 0.000000`). Thực nghiệm khẳng định hoàn toàn định lý Exchange Argument: **unweighted greedy luôn tối ưu trong mọi trường hợp.**
2. **Weighted Greedy heuristics (không bị chặn bởi hằng số):**
   - **Max-Density** ổn định nhất (`median < 0.093`, `max = 0.2347` tại `clustered, n = 50`, `seed = 14763064906034138124`).
   - **Weighted EFT** có `median` quanh `0.24 - 0.28` (`uniform`/`clustered`), `max = 0.8264` tại `clustered, n = 50` (`seed = 13102718210810409300`).
   - **Max-Weight** tăng dần `median` theo `n` ở `uniform`/`clustered` (`0.3114` / `0.3543` tại `n = 500`). Ở **`long_tail`**, `median` rất thấp (`0.000 - 0.095`) do phần lớn khoảng ngắn ít giao nhau, nhưng **`max` vọt lên `1.0894`** tại `n = 200` (`seed = 13044882453510970670`, DP hơn gấp đôi) khi xuất hiện một khoảng rất dài mang trọng số lớn chặn cả cụm khoảng ngắn.

---

## 6. Bằng chứng kiểm thử (Test Evidence - chạy lại ngày `2026-12-25` trên `main` `2b9865d`)

### 6.1. Nâng cấp Brute-Force Verifier (`--verify 1500 20261211`)
- **Weighted (`n <= 20`):** **`1.500` trials — `0 mismatches`** (đối chiếu chéo Brute-Force bitmask, DP `O(n log n)` và DP `O(n^2)`).
- **Unweighted (`n <= 20`):** **`500` trials — `0 mismatches`** (đối chiếu Brute-Force bitmask vs Greedy EFT).
- Tổng thời gian chạy: **`775.08 ms`**.

### 6.2. 3 Phản ví dụ nhỏ nơi Greedy thất bại trước Weighted DP (`--counterexamples`)

| Phản ví dụ | Heuristic bị đánh bại | Kết quả Greedy | Tối ưu (DP & BF) |
| :--- | :--- | :--- | :--- |
| `tests/counterexample_1_eft.csv` (`n = 3`) | Greedy EFT | `weight = 6`, `ids = [1, 3]` | **`weight = 105`**, `ids = [2, 3]` |
| `tests/counterexample_2_maxw.csv` (`n = 3`) | Greedy Max-Weight | `weight = 10`, `ids = [3]` | **`weight = 12`**, `ids = [1, 2]` |
| `tests/counterexample_3_density.csv` (`n = 3`) | Greedy Max-Density | `weight = 10`, `ids = [1]` | **`weight = 18`**, `ids = [2, 3]` |

### 6.3. Minimum Test Cases (`--min-tests`)
- **Ví dụ nhỏ tính tay (`tests/hand_traceable.csv`, `n = 6`):** Bảng `p(i)` và `dp[i]` xuất từ chương trình khớp tuyệt đối:
  - `idx=0, id=1, [0,3), w=2, p=-1, dp=2, YES`
  - `idx=1, id=2, [1,5), w=4, p=-1, dp=4, YES`
  - `idx=2, id=3, [4,6), w=4, p=0, dp=6, YES`
  - `idx=3, id=4, [2,8), w=7, p=-1, dp=7, YES`
  - `idx=4, id=5, [7,10), w=2, p=2, dp=8, YES`
  - `idx=5, id=6, [8,11), w=1, p=3, dp=8, NO`
  - **Kết quả DP = BF:** `weight = 8, count = 3, ids = [1, 3, 5]`.
- **Edge cases:** `Empty (n=0)` -> `0`, `Single [5,12) w=42` -> `42`, `All-duplicate (10 bản sao [3,9) w=15)` -> `15`, `Nested adversarial (n=18)` -> `DP = 180 == BF = 180` (**tất cả PASS**).
- **Kiểm thử hồi quy chéo toàn bộ tích hợp `main` (`2b9865d`):**
  - `--gap-study 100 20261219`: tái lập đúng `3.000` instances, `Unweighted nonzero gaps: 0`.
  - `research_verify.exe`: `WJISP` Unit max `1.33333 <= 2.0`, Arb max `1.62749 <= 8.0`, `0` violations; `WIS` `GREEDY_0` max `7.74583`, `GREEDY_0.5` max `1.38636 <= 4.0`, `0` violations.
  - `app_scheduler.exe` (`FOSDEM 2026`, `n = 553`): `unweighted_count` all `52`; `weight_duration_min` DP `560 (count=19)` vs `EFT 490 (count=52)`; `weight_num_speakers` DP `97 (count=39)` vs `EFT 84 (count=52)`.

---

## 7. Self-Explanation (Mến `25110041` - Sẵn sàng Oral/Live Defense)

1. **Proof (Exchange Argument):** Chọn *bắt đầu sớm nhất* sai vì có thể gặp khoảng rất dài; chọn *ngắn nhất* sai vì khoảng ngắn có thể nằm vắt ngang giữa 2 khoảng khác (`[2, 4]` chặn `[0, 3]` và `[3, 6]`). Chọn *kết thúc sớm nhất* (`a_1`) giải phóng tài nguyên sớm nhất, đảm bảo `f_{a_1} <= f_{o_1} <= s_x` với mọi phần tử còn lại của lời giải tối ưu `O`, nên phép thế không tạo xung đột và giữ nguyên số lượng.
2. **Weighted DP (`O(n log n)`) & 3 phản ví dụ:** Mảng `finishes[0..i-1]` đã sắp tăng dần nên `std::upper_bound` tìm vị trí đầu tiên `> start[i]`, lùi lại 1 để lấy `p(i)` trong `O(log n)`. Ba phản ví dụ đánh vào 3 heuristic phổ biến (EFT bị khoảng ngắn nhẹ lừa, Max-Weight bị khoảng nặng ở giữa chặn 2 khoảng hai bên, Max-Density bị khoảng cực ngắn mật độ cao chặn 2 khoảng hai bên).
3. **Bitmask Brute-Force Verifier (`n <= 20`):** Tận dụng mảng `conflict[k]` tiền tính và kỹ thuật DP bitmask (`prev = mask ^ lsb`) để tránh duyệt `O(n^2)` trong từng mask, giúp chạy `1.500` trials Weighted + `500` trials Unweighted chỉ trong `~0.8s` với `0 mismatches`.
4. **Gap Study & Worst Case:** Không gán cứng `unweighted_gap = 0`, mà đo thật bằng unit-weight DP để tránh ngụy biện vòng tròn. Đồng thời giải thích rõ sự phân hóa trong `long_tail` (`median` thấp do đa số khoảng ngắn, `max = 1.0894` do cá biệt khoảng rất dài mang trọng số cao).
5. **Complexity Analysis:** Giải thích rõ vì sao `uniform` không làm lộ rõ `O(n^2)` (`1.6x` tại `n = 20.000`), còn `nested_worst` bộc lộ trọn vẹn khoảng cách `Theta(n^2)` vs `O(n log n)` (`84.3x` tại `n = 20.000`).

---
