# BÁO CÁO CUỐI KỲ (DỰ THẢO TUẦN 3 - PHẦN KHANG `25110028`)

- **Môn học:** Cấu trúc dữ liệu & Giải thuật (`DASA240179E_01FIE`)
- **Đề tài:** Interval Scheduling and Activity Selection (Greedy Algorithms & Weighted DP)
- **GVHD:** Huỳnh Xuân Phụng
- **Nhóm thực hiện:** Mến (`25110041`) & Khang (`25110028`)
- **Repository:** [https://github.com/truongtrieumen01-a11y/Interval-Scheduling](https://github.com/truongtrieumen01-a11y/Interval-Scheduling)
- **Tài liệu song song:** Phần Proof, Complexity Analysis, Gap Study và Test Evidence lõi nằm tại `report/week3_men_final_draft.md`. Bản nháp này trình bày tài liệu nghiên cứu, kiểm chứng thực nghiệm, ứng dụng FOSDEM 2026 và Self-Explanation của Khang.

---

## 1. Tài liệu nghiên cứu & Kiểm chứng thực nghiệm (Research References & Claim Verification)

### 1.1. Trích dẫn tài liệu chuẩn & bài báo khoa học
1. **Tài liệu phân tích tham lam kinh điển (Standard Greedy-Analysis Literature):**
   - **CLRS (Section 16.1):** Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. *Introduction to Algorithms* (3rd ed., 2009), Chapter 16: *Greedy Algorithms*, Section 16.1 (*An activity-selection problem*). Tài liệu thiết lập bài toán lựa chọn hoạt động không trọng số, chứng minh tính chất lựa chọn tham lam (*Theorem 16.1*) bằng phép hoán đổi (*exchange argument*) và dẫn xuất thuật toán lặp chọn hoạt động kết thúc sớm nhất (EFT).
   - **TAOCP:** Knuth, D. E., *The Art of Computer Programming* (phần xử lý bài toán lập lịch và lập luận hoán đổi trong tối ưu hóa tổ hợp — nguồn tham chiếu nền tảng cho hướng dẫn đề tài).
2. **Bài báo khoa học về Scheduling được chọn (Peer-Reviewed Scheduling Paper):**
   - **Erlebach, T., & Spieksma, F. C. R. (2003).** *Interval selection: Applications, algorithms, and lower bounds*. **Journal of Algorithms**, 46(1), 27–53. DOI: `10.1016/S0196-6774(02)00291-2`. (Phiên bản trước đó tại *ISAAC 2000*, LNCS 1969).
   - *Tài liệu liên quan cùng hướng Local-Ratio / Preemption:* Bar-Noy, A., Bar-Yehuda, R., Freund, A., Naor, J., & Schieber, B. (2001). *A unified approach to approximating resource allocation and scheduling*. **Journal of the ACM**, 48(5), 1069–1090.

### 1.2. Cơ chế thuật toán `GREEDY_alpha` & Luận điểm kiểm chứng
Erlebach & Spieksma (2003) nghiên cứu bài toán **Weighted Job Interval Selection Problem (WJISP)**: mỗi công việc (*job*) có `k >= 1` khoảng ứng viên (chỉ được chọn tối đa 1 khoảng cho mỗi job), thực thi trên `m` máy song song. Khi `m = 1` và `k = 1`, bài toán thu gọn về đúng **Weighted Interval Scheduling (WIS)** của đồ án này.

- **Vì sao tham lam thuần túy (*myopic / non-preemptive*) thất bại trên trọng số tùy ý?**\
  Thuật toán `GREEDY_0` (tức EFT không hoàn tác) khi đã chọn một khoảng nhẹ nằm chắn ngang sẽ từ chối các khoảng nặng đến sau, khiến tỷ lệ xấp xỉ `OPT / ALG` **không bị chặn** (có thể lớn tùy ý khi tỷ trọng trọng số tăng).
- **Cơ chế preemption có ngưỡng (`GREEDY_alpha`):**\
  Duyệt các khoảng theo thời điểm kết thúc tăng dần (`f_i`). Khi xét khoảng `i`, gọi `C_i` là tập các khoảng đang được giữ trong lời giải tạm nhưng **xung đột** với `i` (giao nhau về thời gian hoặc trùng `job_id`). `GREEDY_alpha` **chấp nhận `i` và loại bỏ toàn bộ `C_i`** khi và chỉ khi:
  ```text
  w(C_i) <= alpha * w(i)     (với alpha = 1/2: 2 * w(C_i) <= w(i))
  ```
- **Các cận lý thuyết được kiểm chứng trên `m = 1` máy:**
  1. **Claim 1 (WIS, `k = 1`, trọng số tùy ý):** `GREEDY_0` không bị chặn, còn `GREEDY_0.5` đảm bảo `OPT / ALG <= 4.0`. Cận này là trường hợp riêng của lập luận trong Theorem 2. Khi mỗi job chỉ có một khoảng, phần tính phí do xung đột cùng job biến mất, để lại cận `1 / (alpha * (1 - alpha))`.
  2. **Claim 2 (WJISP, `k >= 2`, trọng số đơn vị `w = 1`):** `GREEDY_0` đảm bảo `OPT / ALG <= 2.0` (Theorem 3).
  3. **Claim 3 (WJISP, `k >= 2`, trọng số tùy ý):** `GREEDY_0.5` đảm bảo `OPT / ALG <= 8.0` (Theorem 2 và Corollary 4).

### 1.3. Kết quả kiểm chứng trên `src/research_verify.cpp`

Nhóm thực hiện **3 thí nghiệm** với tổng cộng **`2.040` bộ test tất định**:

1. **Experiment A — Đúng chuẩn WJISP (`600` trials, `data/erlebach_verify_wjisp.csv`):**\
   `num_jobs = 8`, `k` luân phiên `2` và `3` khoảng/job, đối chiếu với bộ giải chính xác nhánh-cận (`WjispSolver`).

| Biến thể | Thuật toán | Regime (`100` trials/regime) | Median `OPT/ALG` | Max `OPT/ALG` | Cận lý thuyết | Vi phạm |
| :--- | :--- | :--- | ---: | ---: | ---: | ---: |
| `unit_jisp` | `GREEDY_0` | `uniform` | 1.0000 | 1.3333 | `<= 2.0` | `0` |
| `unit_jisp` | `GREEDY_0` | `clustered` | 1.0000 | 1.3333 | `<= 2.0` | `0` |
| `unit_jisp` | `GREEDY_0` | `long_tail` | 1.0000 | 1.1429 | `<= 2.0` | `0` |
| `arb_wjisp` | `GREEDY_0.5` | `uniform` | 1.0458 | 1.5140 | `<= 8.0` | `0` |
| `arb_wjisp` | `GREEDY_0.5` | `clustered` | 1.0295 | **1.6275** | `<= 8.0` | `0` |
| `arb_wjisp` | `GREEDY_0.5` | `long_tail` | 1.0291 | 1.2500 | `<= 8.0` | `0` |

![Erlebach WJISP Bounds](figures/erlebach_wjisp_bounds.png)

2. **Experiment B — WIS tải nặng có đột biến trọng số (`540` trials, `data/erlebach_verify_wis.csv`):**\
   `n` từ `50..500`, `horizon = 1000`, `max_weight = 200` kèm `5%` spike `x10` và `long_tail` lognormal để tạo áp lực xung đột mạnh, đối chiếu `GREEDY_0` vs `GREEDY_0.5` với DP chính xác:

| Regime (`180` trials) | `GREEDY_0` Med | `GREEDY_0` Max | `GREEDY_0.5` Med | `GREEDY_0.5` Max | Cận `<= 4.0` | Vi phạm |
| :--- | ---: | ---: | ---: | ---: | :---: | ---: |
| `uniform` | 2.4948 | 4.9250 | 1.0512 | 1.2614 | Đạt | `0` |
| `clustered` | 2.5362 | **7.7458** | 1.0375 | **1.3864** | Đạt | `0` |
| `long_tail` | 1.6462 | 2.8622 | 1.0330 | 1.1846 | Đạt | `0` |

![Erlebach WIS Ratios](figures/erlebach_wis_ratios.png)

3. **Experiment C — Kiểm chứng chéo trực tiếp trên Generator chính thức của nhóm (`900` trials, `data/erlebach_verify_main_gen.csv`):**\
   Gọi trực tiếp `generate_intervals()` trong `src/generator.cpp` (`Pareto alpha = 1.3`, `horizon = 10000`, `max_weight = 100`) và `dp_weighted_nlogn()` trong `src/algorithms.cpp` qua `n = 50..500` (bước `50`, `30` trials/điểm, `BASE_SEED = 20261225`):

| Regime (`300` trials) | `GREEDY_0` Med | `GREEDY_0` Max | `GREEDY_0.5` Med | `GREEDY_0.5` Max | Cận `<= 4.0` | Vi phạm |
| :--- | ---: | ---: | ---: | ---: | :---: | ---: |
| `uniform` | 1.2420 | 1.5332 | 1.0717 | 1.1846 | Đạt | `0` |
| `clustered` | 1.2601 | **1.7211** | 1.0748 | **1.2177** | Đạt | `0` |
| `long_tail` | 1.1759 | 1.3192 | 1.0459 | 1.1052 | Đạt | `0` |

**Kết quả quan sát:** Trong `2.040` mẫu, không có mẫu nào vượt cận áp dụng cho biến thể đang kiểm tra. Max của `GREEDY_0` là `7.7458` ở bộ sinh tải nặng và `1.7211` ở bộ sinh chính. Hai bộ sinh khác nhau về khung thời gian, phân bố độ dài và phân bố trọng số, nên chênh lệch này mô tả hai cấu hình thí nghiệm. Cận `4.0` ở các thí nghiệm WIS áp dụng cho `GREEDY_0.5`.

---

## 2. Phân tích Ứng dụng Thực tế: Lập lịch Hội nghị FOSDEM 2026 (`n = 553`)

### 2.1. Mô hình hóa & Quy trình làm sạch dữ liệu
- **Nguồn dữ liệu thực:** Lịch chính thức của hội nghị mã nguồn mở **FOSDEM 2026** (`https://fosdem.org/2026/schedule/xml`, lưu cục bộ tại `data/raw_fosdem2026_schedule.xml`, SHA-256: `a6538096da9c1113b57ecfce851eea6b58a79ab5b2bcef09074433a79e40ccdc`).
- **Tiền xử lý (`scripts/prepare_fosdem.py`):**
  - Trích xuất toàn bộ sự kiện thuộc **Day 1** trên tất cả `37` phòng và `37` tracks: tổng cộng **`554`** bản ghi thô.
  - Lọc các bản ghi thiếu thời gian/thời lượng `<= 0` (`0` bản ghi) và thiếu thông tin diễn giả `num_speakers <= 0` (`1` bản ghi) → thu được **`553` phiên sự kiện hợp lệ** (`data/app_fosdem2026.csv`), vượt xa ngưỡng tối thiểu `100+` bản ghi của đề bài.
- **Giả định mô hình 1 tài nguyên (Single-Attendee / Single-Livestream Curation):**\
  Dù hội nghị diễn ra song song trên `37` phòng (ví dụ có tới `25` sự kiện cùng bắt đầu lúc `10:30` và `25` sự kiện lúc `17:00`), bài toán đặt ra là **lựa chọn lịch trình cho 1 người tham dự duy nhất (hoặc 1 kênh phát sóng chính)** chỉ có thể chọn tối đa 1 sự kiện tại một thời điểm. Khung thời gian ngày hội nghị trải từ `09:30` (`570`) đến `19:00` (`1140`), tổng biên độ **`570` phút**.
  - Thời lượng các phiên: `min = 5` phút, `max = 480` phút (workshop 8 giờ), trung bình `27.33` phút.
  - Số diễn giả mỗi phiên: `min = 1`, `max = 12`, trung bình `1.42` người.

### 2.2. Kết quả đối chiếu 5 thuật toán trên 3 kịch bản (`data/app_results.csv`, sinh khi chạy ứng dụng)

| Kịch bản trọng số | Greedy EFT | Greedy Max-Weight | Greedy Max-Density | `GREEDY_0.5` | Weighted DP (OPT) |
| :--- | :--- | :--- | :--- | :--- | :--- |
| **`unweighted_count`** (`w = 1`) | `count=52, w=52` (`gap=0`) | `count=52, w=52` (`gap=0`) | `count=52, w=52` (`gap=0`) | `count=52, w=52` (`gap=0`) | **`count=52, w=52`** |
| **`weight_duration_min`** (`w = dur`) | `count=52, w=490` (`gap=0.1429`) | `count=3, w=530` (`gap=0.0566`) | `count=52, w=470` (`gap=0.1915`) | `count=31, w=550` (`gap=0.0182`) | **`count=19, w=560`** |
| **`weight_num_speakers`** (`w = spk`) | `count=52, w=84` (`gap=0.1548`) | `count=32, w=91` (`gap=0.0659`) | `count=48, w=88` (`gap=0.1023`) | `count=43, w=89` (`gap=0.0899`) | **`count=39, w=97`** |

![FOSDEM 2026 Count vs Total Weight](figures/fosdem_count_vs_weight.png)

### 2.3. Phân tích chuyên sâu từ lịch chọn thực tế (`data/app_fosdem_selected_summary.txt`)
1. **Sự đánh đổi giữa số lượng (`count`) và tổng giá trị (`total_weight`):**
   - Ở kịch bản `weight_duration_min` (tối đa hóa tổng thời gian nghe hội nghị): cả ngày có biên độ `570` phút (`09:30–19:00`), nhưng sau phiên khai mạc `id=8376` (`09:30–09:50`) không có phiên nào bắt đầu trước `10:00` (`id=7886` `10:00–10:50`). Do đó trần lý thuyết cao nhất có thể lấp đầy là **`560` phút**. **`Weighted_DP_OPT`** đạt chính xác **`560` phút** (phủ kín `100%` phần thời gian khả dụng) bằng **`19` phiên** nối tiếp khít đầu mút.
   - **`Greedy_EFT`** chọn **`52` phiên**, tổng `490` phút (`gap = 14.29%`). Sau khai mạc kết thúc lúc `09:50`, EFT chọn `9746` (`10:30–10:35`) và `9998` (`10:35–10:45`) vì chúng kết thúc trước `7886` (`10:00–10:50`). Khi xét `7886`, nó đã xung đột với hai phiên được chọn.
   - **`Greedy_MaxWeight`** thể hiện đúng điểm mù cực đoan của tham lam theo trọng số: nó chộp ngay workshop `id=9699` (`10:30–18:30`, **`480` phút** — *RVPC RISC-V retro computer Soldering workshop*), cộng thêm 2 phiên đầu/cuối ngày (`09:30–09:50` và `18:30–19:00`) thành chỉ **`3` phiên**, đạt `530` phút (`gap = 5.66%`) vì hở khe `10:00–10:30`.
   - **`GREEDY_0.5`** có thể thay các phiên đang giữ khi tổng trọng số xung đột không vượt một nửa trọng số phiên mới. Khi xét `7886` (`10:00–10:50`, `w=50`), ngưỡng là `25`. Lịch cuối có `7886` và đạt **`31` phiên / `550` phút** (`gap = 1.82%`).
2. **Ở kịch bản `weight_num_speakers` (tối đa hóa tổng số diễn giả tiếp cận):**
   - `Weighted_DP_OPT` chọn **`39` phiên, `97` lượt diễn giả cộng theo phiên**. `Greedy_EFT` chọn **`52` phiên, `84` lượt**. DP tăng `13` lượt, tương đương `15.48%`. Trọng số là số diễn giả của từng phiên và có thể tính lặp người xuất hiện ở nhiều phiên.

---

## 3. Self-Explanation (Khang `25110028` — Sẵn sàng Oral/Live Defense)

1. **Bộ kiểm chứng Bitmask Brute-Force (`n <= 20`) & Generator 3 regimes (`src/generator.cpp`, `src/algorithms.cpp`):**
   - Em chọn biểu diễn tập con bằng bitmask `uint32_t` vì với `n <= 20`, toàn bộ không gian `2^n <= 1,048,576` trạng thái nằm gọn trong bộ nhớ và xử lý dưới `1` giây. Thay vì kiểm tra `O(n^2)` cặp trong mỗi mask, ta tiền tính mảng `conflict_mask[k]` rồi dùng kỹ thuật DP bitmask tách bit thấp nhất `lsb = mask & -mask`: một `mask` hợp lệ khi và chỉ khi `mask ^ lsb` hợp lệ và phần tử ứng với `lsb` không xung đột với `mask ^ lsb`. Qua `1.500` trials Weighted + `500` trials Unweighted (`0 mismatches`), ta có bằng chứng xác suất mạnh rằng cả `dp_weighted_nlogn` và `dp_weighted_n2` đều khớp lời giải chính xác tuyệt đối.
   - Ba chế độ sinh dữ liệu (`uniform`, `clustered`, `long_tail`) được thiết kế để phản ánh 3 kịch bản lập lịch thật: phân bố đều, giờ cao điểm 3 cụm (`15%`, `50%`, `85%` horizon) và đuôi dài Pareto (`alpha = 1.3`) nơi một vài khoảng cực dài làm các heuristic ngây thơ thất bại nặng.
2. **Thuật toán `GREEDY_alpha` của Erlebach & Spieksma (2003) (`src/research_verify.cpp`):**
   - Khác với `Greedy_EFT` truyền thống chỉ nhận khoảng không xung đột với các khoảng đã chọn, `GREEDY_alpha` duyệt theo `finish` tăng dần và cho phép *preemption* (loại bỏ tập xung đột `C_i`) nếu trọng số khoảng mới đủ lớn để bù đắp ít nhất `1 / alpha` lần tổng trọng số bị loại (`w(C_i) <= alpha * w(i)`).
   - Khi `alpha = 0` (`GREEDY_0`), điều kiện trở thành `w(C_i) <= 0`, tức không bao giờ preemption — đúng cho `unit_jisp` (cận `2.0`) nhưng không bị chặn trên trọng số tùy ý (`max = 7.7458` ở Experiment B). Khi `alpha = 0.5`, mỗi lần loại đều làm tổng trọng số tăng ròng tối thiểu bằng `w(C_i)`, giúp chặn tỷ lệ xấp xỉ tại `4.0` (WIS) và `8.0` (WJISP), đã được kiểm chứng với `0` vi phạm trên cả `2.040` mẫu (bao gồm `900` mẫu chạy trực tiếp trên `generate_intervals()` của nhóm).
3. **Ứng dụng lập lịch hội nghị thật `FOSDEM 2026` (`scripts/prepare_fosdem.py`, `src/app_scheduler.cpp`):**
   - Em chọn tách dữ liệu từ XML chính thức của FOSDEM Day 1 thay vì tự tạo dữ liệu giả, giữ nguyên được tính chồng lấn thực tế (tối đa `25` sự kiện cùng giờ bắt đầu). Việc đưa vào `3` hàm trọng số khác nhau trên cùng `553` sự kiện chứng minh trực quan rằng: Unweighted Greedy hoàn toàn đủ cho mục tiêu "nghe nhiều phiên nhất" (`52` phiên), nhưng ngay khi chuyển sang tối ưu thời lượng hay số diễn giả, Greedy thuần túy bị hụt `14.3%–19.1%` và chỉ Weighted DP mới đạt tối ưu toàn cục (`560` phút / `97` lượt diễn giả cộng theo phiên).
4. **Tính trung thực về độ phức tạp trong mã nguồn phụ trách:**
   - Trong `src/app_scheduler.cpp`, riêng `greedy_eft_nlogn()` đạt `O(n log n)` nhờ kiểm tra `e.start >= last_finish` (hợp lệ vì danh sách đã sắp xếp tăng dần theo `finish`), còn `greedy_non_preemptive()` (cho `Max-Weight`, `Max-Density`) và `greedy_alpha_half()` / `greedy_alpha_m1()` đang duyệt tuyến tính qua tập đã chọn nên có độ phức tạp **`O(n^2)`**. Em phân biệt rõ điều này với `dp_weighted_nlogn()` (`O(n log n)` dùng `std::upper_bound`) để trình bày chính xác khi vấn đáp.
