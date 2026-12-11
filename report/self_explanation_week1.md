# Self-Explanation & Oral Defense Readiness (Bản nháp Tuần 1)

Tài liệu này giúp cả hai thành viên **Mến (`25110041`)** và **Khang (`25110028`)** tự diễn giải bằng lời của mình cho các yêu cầu đã hoàn thành trong Tuần 1 và sẵn sàng trả lời vấn đáp trực tiếp.

---

## 1. Self-Explanation: Chứng minh Greedy (Unweighted)
- **Vì sao chọn hoạt động kết thúc sớm nhất (EFT) luôn tốt nhất, thay vì chọn hoạt động bắt đầu sớm nhất hoặc ngắn nhất?**
  - Nếu chọn *bắt đầu sớm nhất*, một hoạt động bắt đầu lúc 7:00 nhưng kéo dài đến 17:00 sẽ chặn toàn bộ các hoạt động ngắn trong ngày.
  - Nếu chọn *ngắn nhất*, một hoạt động ngắn nằm ngay ranh giới giữa hai hoạt động khác có thể làm mất cả hai hoạt động hai bên (ví dụ `[2, 4]` chặn `[0, 3]` và `[3, 6]`).
  - Chọn *kết thúc sớm nhất* (`f_1`) giúp **giải phóng tài nguyên sớm nhất có thể**, tối đa hóa phần thời gian còn lại `[f_1, +inf)` cho các hoạt động tiếp theo. Về mặt toán học, mọi lời giải tối ưu `O` có phần tử đầu `o_1` đều thay thế được bởi `a_1` vì `f_{a_1} <= f_{o_1} <= s_{o_2}`, nên không tạo ra xung đột mới và giữ nguyên số lượng phần tử.

## 2. Self-Explanation: Weighted Interval Scheduling (DP) & 3 Phản ví dụ
- **Tại sao không dùng Greedy cho bài có trọng số?**
  - Khi có trọng số, một khoảng kết thúc muộn hơn có thể mang trọng số lớn gấp nhiều lần khoảng kết thúc sớm. Quyết định ở bước hiện tại phụ thuộc vào tổng trọng số tích lũy tương thích trước nó, không thể ra quyết định cục bộ một chiều.
- **Ý nghĩa của `p(i)` và cách tính `O(n log n)`:**
  - Sau khi sắp xếp các khoảng theo `finish` tăng dần, `p(i)` là khoảng gần nhất phía trước `i` không giao với `i` (`finish[p(i)] <= start[i]`). Nhờ mảng `finish` đã tăng dần, ta dùng `std::upper_bound` trên đoạn `[0, i)` để tìm phần tử đầu tiên `> start[i]`, rồi lùi lại 1 vị trí để lấy `p(i)` trong `O(log n)`.
  - Công thức `dp[i] = max(dp[i - 1], w_i + dp[p(i)])` xét đủ hai lựa chọn: bỏ `i` (giữ kết quả tốt nhất đến `i - 1`) hoặc lấy `i` (cộng `w_i` với kết quả tốt nhất trước khi `i` bắt đầu).
- **3 phản ví dụ đã kiểm chứng (`--counterexamples`):**
  1. `counterexample_1_eft.csv`: EFT chọn `[0, 2)` (w=1) và `[10, 12)` (w=5) = `6`, bỏ lỡ `[1, 10)` (w=100) + `[10, 12)` = `105`.
  2. `counterexample_2_maxw.csv`: Max-Weight chọn `[2, 8)` (w=10) = `10`, bỏ lỡ `[0, 5)` (w=6) + `[5, 10)` (w=6) = `12`.
  3. `counterexample_3_density.csv`: Max-Density chọn `[2, 4)` (w=10, len=2, density=5.0) = `10`, bỏ lỡ `[0, 3)` (w=9, density=3.0) + `[3, 6)` (w=9, density=3.0) = `18`.

## 3. Self-Explanation: Bộ kiểm chứng Bitmask Brute-Force (`--verify`)
- **Cách hoạt động:** Mỗi tập con trong `2^n` tập con được biểu diễn bằng một số nguyên `mask` n-bit. Bit thứ `k` bật nghĩa là chọn khoảng `k`.
- **Tối ưu tốc độ cho `n <= 20`:** Thay vì duyệt `O(n^2)` cho mỗi `mask`, ta tính trước `conflict[k]` (bitmask các khoảng giao với `k`). Khi duyệt `mask` tăng dần từ `1` đến `2^n - 1`, ta tách bit bật thấp nhất `lsb = mask & -mask`, phần còn lại là `prev = mask ^ lsb`. Tập `mask` hợp lệ khi và chỉ khi `valid[prev]` đúng và `(prev & conflict[bit]) == 0`. Nhờ đó **1.500 trials Weighted (`n <= 20`) + 500 trials Unweighted** chỉ chạy hết **`473.77 ms`** với **`0 mismatches`**.

---

## 4. Checklist Cross-Review Tuần 1 (Sẵn sàng Vấn đáp)
- [x] Mến (`25110041`) đã hiểu và chạy thành công bộ kiểm chứng Brute-Force + Generator 3 regimes do Khang phụ trách.
- [x] Khang (`25110028`) đã đọc hiểu hàm `dp_weighted_nlogn` (đặc biệt chỉ số `upper_bound` trên `[0, i)`), 3 phản ví dụ và tự trình bày lại được chứng minh Exchange Argument.
- [ ] **Việc cần chốt đầu Tuần 2:** Thu thập dữ liệu thực tế >= 100 bản ghi cho phần Application và chạy full Gap Study (`n = 50..500`, 3 regimes).
