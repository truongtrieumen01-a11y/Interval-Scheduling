# Research Notes & Literature Alignment (Tuần 1)

**Phụ trách chính:** Khang (`25110028`) - Đã rà soát cùng Mến (`25110041`)

---

## 1. Tài liệu chuẩn (Standard Greedy-Analysis References)

1. **CLRS - Section 16.1 ("An activity-selection problem"):**  
   Cormen, T. H., Leiserson, C. E., Rivest, R. L., & Stein, C. *Introduction to Algorithms* (3rd / 4th ed.), Chapter 16: Greedy Algorithms, Section 16.1.  
   - **Nội dung cốt lõi đã đọc & vận dụng:** Thiết lập bài toán lựa chọn hoạt động, xây dựng cấu trúc con tối ưu, chứng minh bổ đề chọn hoạt động kết thúc sớm nhất (Theorem 16.1) bằng phép thế trong tập tối ưu bất kỳ, và dẫn xuất thuật toán tham lam lặp `O(n log n)` (hoặc `O(n)` khi đã sắp xếp).

2. **TAOCP (Donald E. Knuth):**  
   Knuth, D. E., *The Art of Computer Programming*, các phần liên quan đến phân tích thuật toán sắp xếp/lập lịch và lập luận hoán đổi (exchange arguments) trong tối ưu hóa tổ hợp.

---

## 2. Bài báo khoa học về Scheduling được chọn

- **Trích dẫn:**  
  Erlebach, T., & Spieksma, F. C. R. (2003). *Interval selection: Applications, algorithms, and lower bounds*. **Journal of Algorithms**, 46(1), 27-53. (Phiên bản hội nghị trước đó tại *ISAAC 2000*, LNCS 1969: *"Simple Algorithms for a Weighted Interval Selection Problem"*).
- **Tham chiếu bổ sung liên quan đến kỹ thuật Local-Ratio / Scheduling:**  
  Bar-Noy, A., Bar-Yehuda, R., Freund, A., Naor, J., & Schieber, B. (2001). *A Unified Approach to Approximating Resource Allocation and Scheduling*. **Journal of the ACM**, 48(5), 1069-1090 (trình bày tại *STOC 2000*).

### Tóm tắt đóng góp của Erlebach & Spieksma (2003)
Bài báo nghiên cứu bài toán *Weighted Job Interval Selection Problem (WJISP)* / *Interval Selection*: chọn tập con các khoảng thời gian có tổng trọng số lớn nhất trên miền thời gian với dung lượng tài nguyên `m` và mỗi job có thể gồm nhiều khoảng ứng viên (trường hợp cơ sở `m = 1` và mỗi job có `1` khoảng chính là bài toán *Weighted Interval Scheduling* của đồ án này).

Bài báo phân tích họ thuật toán tham lam thiển cận (*myopic greedy algorithms*, không hoàn tác quyết định sau khi chọn/loại khi duyệt theo đầu mút phải tăng dần) và thiết lập cả cận trên lẫn cận dưới cho tỷ lệ xấp xỉ:
- **Trọng số đơn vị (Unit weights):** Thuật toán tham lam dạng `GREEDY_alpha` đạt tỷ lệ xấp xỉ `2` (và chặn dưới tất định cho thuật toán myopic là `2`). Trong trường hợp riêng mỗi job chỉ có đúng 1 khoảng với trọng số bằng 1 (bài toán *Unweighted Interval Scheduling* chuẩn), EFT đạt **chính xác tối ưu (ratio = 1)**.
- **Trọng số tùy ý (Arbitrary weights):** Với bài toán có trọng số tổng quát, các chiến lược tham lam đơn giản không có khả năng hoàn tác (như EFT, Max-Weight hoặc Max-Density thuần túy) có **tỷ lệ xấp xỉ không bị chặn** (fail arbitrarily), đòi hỏi Quy hoạch động (khi mỗi job có 1 khoảng trên 1 máy) hoặc các cơ chế ngưỡng/local-ratio (như `GREEDY_alpha` cho kết quả 8-approximation trên biến thể tổng quát).

---

## 3. Khẳng định (Claim) cần kiểm chứng trên bộ Generator ở Tuần 2

Từ tài liệu lý thuyết và kết quả chạy thử nghiệm Tuần 1 trên `data/week1_gap_prototype.csv` (`base_seed = 42`), nhóm xác định **2 luận điểm cụ thể** để kiểm chứng có hệ thống trên bộ generator ở Tuần 2 (`n = 50 .. 500`, 3 regimes):

1. **Claim 1 (Tính tối ưu tuyệt đối của Unweighted EFT Greedy):**  
   Trên mọi phân phối thời gian (`uniform`, `clustered`, `long_tail`) với trọng số đơn vị (`w_i = 1`), thuật toán EFT Greedy luôn đạt `optimal / greedy - 1 = 0` với xác suất 100% (không phụ thuộc vào độ dài đuôi hay độ tập trung của khoảng thời gian).
2. **Claim 2 (Sự suy giảm của Greedy Heuristic khi có trọng số tùy ý & ảnh hưởng của chế độ thời gian):**  
   Khi trọng số khác nhau (`w_i` trong `[1, 100]`), mọi chiến lược tham lam không có cơ chế hoán đổi/DP (`EFT`, `Max-Weight`, `Max-Density`) đều xuất hiện khoảng cách dương (`optimal / greedy - 1 > 0`). Đặc biệt, trong chế độ **`long_tail` durations** và **`clustered` times**, các khoảng dài mang trọng số vừa/lớn hoặc các cụm chồng lấn dày đặc làm tăng mạnh tỷ lệ sai số cực đại (`max gap`) của các heuristic so với chế độ `uniform`.

### Quan sát bước đầu từ Tuần 1 (`data/week1_gap_prototype.csv`, `n = 50..200` mẫu đầu)
- `unweighted_gap = 0.000000` ở toàn bộ 180 dòng thử nghiệm bước đầu.
- Trên các dòng đầu của `uniform`: `gap_eft` lên đến `0.367377` (ở `n=200, trial=2`), `gap_maxw` lên đến `0.261695`, và `gap_dens` lên đến `0.162490`.
- Sang Tuần 2, nhóm sẽ tăng số trials mỗi điểm `n` (ví dụ 30-50 trials cho mỗi cặp `(regime, n)` với `n` thuộc `{50, 100, 150, ..., 500}`), tính **median** và **max** chính xác và vẽ biểu đồ đối chiếu.
