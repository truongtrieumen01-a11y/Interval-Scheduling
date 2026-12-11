# Chứng minh tính đúng đắn & Phân tích độ phức tạp (Bản hoàn chỉnh Tuần 1)

**Phụ trách chính:** Mến (`25110041`) - Đã kiểm tra chéo cùng Khang (`25110028`)

---

## 1. Phát biểu bài toán

Cho tập `S = {a_1, a_2, ..., a_n}` gồm `n` hoạt động (khoảng thời gian), trong đó hoạt động `a_i` có thời điểm bắt đầu `s_i`, thời điểm kết thúc `f_i` (`s_i < f_i`), và (trong biến thể có trọng số) trọng số `w_i > 0`. Hai hoạt động `a_i` và `a_j` được gọi là **tương thích (không xung đột)** nếu `f_i <= s_j` hoặc `f_j <= s_i`.

- **Biến thể không trọng số (Unweighted Activity Selection):** Tìm tập con `A` thuộc `S` gồm các hoạt động đôi một tương thích sao cho số lượng phần tử `|A|` lớn nhất.
- **Biến thể có trọng số (Weighted Interval Scheduling):** Tìm tập con `A` thuộc `S` đôi một tương thích sao cho tổng trọng số `sum(w_i với a_i thuộc A)` lớn nhất.

---

## 2. Chứng minh tính đúng đắn của thuật toán Tham lam (Unweighted)

Thuật toán tham lam chuẩn (**Earliest Finish Time - EFT**): sắp xếp các hoạt động theo thời điểm kết thúc tăng dần (`f_1 <= f_2 <= ... <= f_n`), luôn chọn hoạt động đầu tiên `a_1`, sau đó lần lượt xét các hoạt động tiếp theo và chọn nếu nó không xung đột với hoạt động vừa được chọn trước đó (`s_i >= f_last`).

Ta chứng minh EFT luôn trả về tập con có kích thước cực đại thông qua hai bước kinh điển (diễn đạt lại theo văn phong của nhóm dựa trên lập luận CLRS mục 16.1 và TAOCP):

### Bước 1: Tính chất lựa chọn tham lam (Greedy-Choice Property)
> **Bổ đề 1:** Với mọi tập hoạt động khác rỗng `S`, luôn tồn tại ít nhất một lời giải tối ưu chứa hoạt động có thời điểm kết thúc sớm nhất `a_1` (với `f_1 = min(f_k với a_k thuộc S)`).

**Chứng minh (bằng lập luận hoán đổi - Exchange Argument):**  
Giả sử `O` (là tập con của `S`) là một lời giải tối ưu bất kỳ của bài toán. Gọi `o_1` là hoạt động kết thúc sớm nhất trong `O` (tức `f_{o_1} <= f_x` với mọi `x` thuộc `O`).

- **Trường hợp 1:** Nếu `o_1 = a_1`, lời giải tối ưu `O` đã chứa sẵn `a_1`, bổ đề đúng ngay lập tức.
- **Trường hợp 2:** Nếu `o_1 != a_1`, ta tạo một tập mới bằng cách **hoán đổi** `o_1` bằng `a_1`:

```text
O' = (O \ {o_1}) U {a_1}
```

Ta kiểm tra tính hợp lệ và tính tối ưu của `O'`:
1. **Tính tương thích (không xung đột):** Do `a_1` là hoạt động có thời điểm kết thúc sớm nhất trong toàn bộ `S`, nên `f_{a_1} <= f_{o_1}`. Mọi hoạt động khác `x` thuộc `O \ {o_1}` đều tương thích với `o_1` và kết thúc sau `o_1`, tức là `s_x >= f_{o_1}`. Suy ra:

```text
s_x >= f_{o_1} >= f_{a_1}
```

Do đó `a_1` cũng hoàn toàn tương thích với mọi hoạt động còn lại trong `O \ {o_1}`. Tập `O'` là một lịch trình hợp lệ.
2. **Kích thước không đổi:** Vì `a_1` không thuộc `O` (nếu `a_1` đã thuộc `O` thì do `f_{a_1} <= f_{o_1}` ta có thể coi `o_1 = a_1` như Trường hợp 1), việc bỏ đúng 1 phần tử `o_1` và thêm đúng 1 phần tử `a_1` cho ta `|O'| = |O|`.

Vì `O` là lời giải tối ưu và `O'` hợp lệ có cùng kích thước, `O'` cũng là một lời giải tối ưu và có chứa `a_1`.

### Bước 2: Cấu trúc con tối ưu (Optimal Substructure) và Quy nạp
Sau khi chọn `a_1`, mọi hoạt động xung đột với `a_1` đều bị loại bỏ, chỉ còn lại tập con các hoạt động tương thích:

```text
S_1 = { a_i thuộc S : s_i >= f_1 }
```

Nếu `O'` là lời giải tối ưu cho `S` có chứa `a_1`, thì phần còn lại `O' \ {a_1}` bắt buộc phải là lời giải tối ưu cho bài toán con `S_1`. Thật vậy, nếu tồn tại một lời giải hợp lệ `B` thuộc `S_1` có `|B| > |O' \ {a_1}|`, thì `B U {a_1}` sẽ là lời giải hợp lệ cho `S` với kích thước `|B| + 1 > |O'|`, vô lý vì `O'` tối ưu.

Bằng quy nạp theo kích thước tập con `S` (trường hợp cơ sở `S = rỗng` cho lời giải `rỗng` tối ưu): ở mỗi bước, EFT chọn phần tử kết thúc sớm nhất trong tập các hoạt động còn khả dụng, sau đó giải bài toán con tương tự. Do đó tập kết quả `A` mà EFT thu được luôn đạt kích thước tối đa `|A| = |OPT|`.

---

## 3. Tính đúng đắn của Quy hoạch động cho bài toán Có trọng số (Weighted DP)

Với bài toán có trọng số, lập luận hoán đổi ở trên **không còn đúng**, vì hoạt động `a_1` kết thúc sớm nhất có thể mang trọng số rất nhỏ nhưng lại xung đột với một hoạt động có trọng số lớn hơn nhiều (như đã chứng minh trong `tests/counterexample_1_eft.csv`: EFT chọn `[1, 3]` đạt trọng số `6`, trong khi tối ưu `[2, 3]` đạt `105`).

Sắp xếp các hoạt động theo thời điểm kết thúc tăng dần: `f_1 <= f_2 <= ... <= f_n`. Với mỗi `i` từ `1` đến `n`, định nghĩa `p(i)` là chỉ số `j < i` lớn nhất thỏa mãn `f_j <= s_i` (tức khoảng gần nhất trước `i` mà không xung đột với `i`; quy ước `p(i) = 0` nếu không có khoảng nào như vậy).

Gọi `OPT(i)` là tổng trọng số lớn nhất khi chỉ xét các hoạt động trong tiền tố `{1, ..., i}`, với `OPT(0) = 0`. Ở hoạt động thứ `i`, một lời giải tối ưu cho `{1, ..., i}` chỉ có đúng hai khả năng:
1. **Không chọn hoạt động `i`:** Lời giải tối ưu chính là lời giải tối ưu trên `{1, ..., i-1}`, giá trị là `OPT(i-1)`.
2. **Chọn hoạt động `i`:** Mọi hoạt động thuộc đoạn `(p(i), i-1]` đều có `f_j > s_i` (do tính chất sắp xếp và định nghĩa `p(i)`) nên đều xung đột với `i` và không thể chọn. Phần còn lại là bài toán con trên `{1, ..., p(i)}`, cho giá trị tối ưu `w_i + OPT(p(i))`.

Từ đó thu được công thức truy hồi:

```text
OPT(i) = max( OPT(i - 1),  w_i + OPT(p(i)) )
```

---

## 4. Phân tích độ phức tạp (Complexity Analysis)

### 4.1. Thuật toán Unweighted Greedy (EFT)
- **Thời gian:**
  1. Sắp xếp `n` khoảng theo `f_i` tăng dần: `O(n log n)` (dùng `std::sort`).
  2. Duyệt tuyến tính một lần qua `n` phần tử, mỗi phần tử kiểm tra `s_i >= f_last` trong `O(1)`: tổng `O(n)`.
  - **Tổng thời gian:** `O(n log n + n) = O(n log n)`. (Nếu đầu vào đã sắp sẵn theo `f_i`, bước duyệt chỉ mất `O(n)`).
- **Không gian:** `O(n)` để lưu bản sao đã sắp xếp và danh sách ID kết quả.

### 4.2. Thuật toán Weighted DP
- **Phiên bản `O(n^2)` (`dp_weighted_n2`):**
  1. Sắp xếp theo `f_i`: `O(n log n)`.
  2. Tính `p(i)` bằng vòng lặp quét ngược từ `j = i - 1` về `0` cho mỗi `i`: trường hợp xấu nhất (khi mọi khoảng đều giao nhau, ví dụ bộ test lồng nhau `Nested Worst-Case`) cần `0 + 1 + ... + (n - 1) = n*(n - 1)/2 = Theta(n^2)` phép so sánh.
  3. Tính bảng `dp[0..n-1]` và truy vết: `O(n)`.
  - **Tổng thời gian:** `O(n^2)`. **Không gian:** `O(n)`.
- **Phiên bản tối ưu `O(n log n)` (`dp_weighted_nlogn`):**
  1. Sắp xếp theo `f_i`: `O(n log n)`.
  2. Vì mảng `finishes[0..i-1]` đã tăng không giảm, tìm `p(i)` bằng tìm kiếm nhị phân (`std::upper_bound` trên đoạn `[0, i)`) chỉ mất `O(log i)` cho mỗi `i`, tổng cộng `sum(O(log i)) = O(n log n)`.
  3. Tính bảng `dp` và truy vết: `O(n)`.
  - **Tổng thời gian:** `O(n log n)`. **Không gian:** `O(n)`.
  - **Minh chứng thực nghiệm (`--min-tests`):** Tại `n = 10.000` trên bộ test lồng nhau xấu nhất (`Nested Worst-Case`), `dp_weighted_nlogn` chạy trong **`0.263 ms`**, trong khi `dp_weighted_n2` mất **`10.675 ms`** (chậm hơn ~40 lần).

### 4.3. Bộ kiểm chứng Brute-Force Bitmask
- Với `n` khoảng, duyệt toàn bộ `2^n` tập con bằng bitmask: `O(2^n)` (khi dùng mảng DP bitmask `n <= 20` để kiểm tra tính hợp lệ trong `O(1)` mỗi mask) hoặc `O(n * 2^n)` (khi `21 <= n <= 30`). Bộ nhớ `O(2^n)` với `n <= 20` (~9 MB), và `O(n)` với `21 <= n <= 30`.

### 4.4. Nhận xét về trường hợp xấu nhất của Unweighted Greedy (liên hệ Gap Study)
- Đối với **bài toán không trọng số**, như đã chứng minh ở Mục 2 và kiểm chứng trên 500 trials ngẫu nhiên (0 mismatches) cũng như tất cả các dòng trong `data/week1_gap_prototype.csv`, trường hợp xấu nhất của `optimal / greedy - 1` luôn bằng **`0`** (không có khoảng cách tối ưu).
- Ngược lại, khi áp dụng các chiến lược tham lam (EFT, Max-Weight, Max-Density) lên **bài toán có trọng số**, tỷ lệ `optimal / greedy` **không bị chặn bởi bất kỳ hằng số nào** (có thể lớn tùy ý, ví dụ chỉ với 2 khoảng `[0, 2, w=1]` và `[1, 10, w=M]`, tỷ lệ `optimal / greedy_eft = M` với mọi `M > 1`).
