# Báo cáo cuối kỳ — Interval Scheduling and Activity Selection

**Môn học** Cấu trúc dữ liệu và Giải thuật (`DASA240179E_01FIE`)\
**GVHD** Huỳnh Xuân Phụng\
**Nhóm thực hiện** Mến (`25110041`) và Khang (`25110028`)

## 1. Phát biểu bài toán và phạm vi kế thừa

Mỗi hoạt động chiếm một tài nguyên trong khoảng nửa mở `[sᵢ, fᵢ)` với `sᵢ < fᵢ`. Hai khoảng tương thích nếu khoảng trước kết thúc trước hoặc đúng lúc khoảng sau bắt đầu. Phiên bản không trọng số tối đa hóa **số hoạt động** được chọn. Phiên bản trọng số dương tối đa hóa **tổng trọng số** của các hoạt động được chọn.

Đề bài mô tả điểm xuất phát của vòng 1 gồm EFT và bộ kiểm chứng vét cạn bitmask cho `n ≤ 30`. Mốc sớm trong lịch sử repo là [bộ mã nền ở tuần 1](https://github.com/truongtrieumen01-a11y/Interval-Scheduling/commit/f4b0b7adf26dc57ec9ff56fb967cbb1dee4e400a). Phần cuối kỳ bổ sung chứng minh hoán đổi, DP có trọng số và truy vết, kiểm chứng trọng số, phân tích gap, thí nghiệm bài báo và ứng dụng thực tế.

Đề bài ghi MSSV vòng 1 là `25110024`, `25110016`. Nhóm thực hiện thực tế hiện tại gồm **Mến (`25110041`)** và **Khang (`25110028`)**. Toàn bộ mã nguồn (`src/`), bộ kiểm chứng vét cạn (`n <= 30` và `n <= 20`), bộ sinh dữ liệu, Gap Study, kiểm chứng bài báo và ứng dụng `FOSDEM 2026` trong repo này đều do **Mến (`25110041`) và Khang (`25110028`) tự thiết kế và cài đặt lại từ đầu**, **không sử dụng hay sao chép mã nguồn từ hai MSSV `25110024`, `25110016`**. Mốc nền vòng 1 trong lịch sử repo là commit [`f4b0b7a`](https://github.com/truongtrieumen01-a11y/Interval-Scheduling/commit/f4b0b7adf26dc57ec9ff56fb967cbb1dee4e400a) (`2026-12-11`). *(Nhóm kính nhờ GVHD xác nhận cập nhật lại MSSV trên danh sách đề tài; nếu có lý do hành chính bổ sung như đổi nhóm/đề tài, nhóm ghi nhận: `[điền lý do hành chính nếu cần]`.)*

| Thành phần | Vai trò |
| --- | --- |
| [Thuật toán lõi](../src/algorithms.cpp) | EFT, các heuristic trọng số, hai phiên bản DP và verifier bitmask |
| [CLI](../src/main.cpp) và [bộ sinh](../src/generator.cpp) | Chạy kiểm thử, sinh dữ liệu theo seed, đo gap và thời gian |
| [Kiểm chứng bài báo](../src/research_verify.cpp) | So sánh `GREEDY_α` với nghiệm chính xác trên WJISP và WIS |
| [Ứng dụng](../src/app_scheduler.cpp) | Lập lịch một người tham dự FOSDEM, xuất kết quả và lịch chọn |

## 2. Chứng minh EFT tối ưu cho bài toán không trọng số

Gọi `g` là khoảng kết thúc sớm nhất trong tập khác rỗng. Xét một lịch tối ưu `O` và gọi `o` là khoảng đầu tiên của lịch đó. Nếu `o = g` thì `O` đã chứa lựa chọn của EFT. Trong trường hợp còn lại, thay `o` bằng `g`. Mọi khoảng `x` sau `o` đều có `sₓ ≥ fₒ ≥ f_g`. Vì vậy `g` tương thích với mọi khoảng được giữ, và lịch mới vẫn có đúng `|O|` hoạt động. Nếu có nhiều khoảng đồng hạng về giờ kết thúc, bất kỳ khoảng nào kết thúc sớm nhất cũng thỏa cùng bất đẳng thức.

Sau khi chọn `g`, phần còn lại chỉ xét những khoảng có `sᵢ ≥ f_g`. Phần sau `g` trong lịch tối ưu vừa dựng phải tối ưu trên tập đó. Nếu tìm được lịch con lớn hơn, ghép nó với `g` sẽ tăng kích thước lịch tối ưu ban đầu. Tập rỗng có nghiệm rỗng. Quy nạp theo số khoảng cho thấy mỗi lần chọn EFT giữ lại khả năng đạt tối ưu, nên toàn bộ lịch EFT đạt số hoạt động cực đại. [CLRS, ấn bản 3, mục 16.1](https://mitpress.mit.edu/9780262533058/introduction-to-algorithms/)

## 3. Weighted DP và ba phản ví dụ

Sắp xếp theo thời điểm kết thúc. Với mỗi khoảng `i`, tìm `p(i)` là chỉ số lớn nhất nhỏ hơn `i` có `fₚ₍ᵢ₎ ≤ sᵢ`, hoặc `0` nếu không có. Gọi `D[i]` là trọng số tốt nhất trong `i` khoảng đầu, với `D[0] = 0`. Lịch tối ưu hoặc bỏ `i`, lấy giá trị `D[i−1]`, hoặc chọn `i` và lấy thêm nghiệm tối ưu trong tiền tố kết thúc ở `p(i)`.

```text
D[i] = max(D[i−1], w[i] + D[p(i)])
```

Khi truy vết, nếu bước hiện tại chọn `i`, thêm ID vào lịch và nhảy về `p(i)`. Nếu bỏ, lùi một ô. Hai phiên bản DP dùng cùng truy hồi và khác cách tìm `p(i)`. Phép thay khoảng kết thúc sớm nhất như trong bài toán đếm có thể làm giảm tổng trọng số.

| Dữ liệu | Quy tắc bị bác bỏ | Nghiệm Greedy | DP và vét cạn |
| --- | --- | --- | --- |
| [EFT](../tests/counterexample_1_eft.csv) | Kết thúc sớm nhất | `6`, ID `[1, 3]` | `105`, ID `[2, 3]` |
| [Max-Weight](../tests/counterexample_2_maxw.csv) | Trọng số lớn nhất | `10`, ID `[3]` | `12`, ID `[1, 2]` |
| [Max-Density](../tests/counterexample_3_density.csv) | Trọng số chia thời lượng lớn nhất | `10`, ID `[1]` | `18`, ID `[2, 3]` |

## 4. Độ phức tạp và đo hiệu năng

| Thuật toán | Thời gian | Lý do và bộ nhớ |
| --- | --- | --- |
| EFT | `O(n log n)` | Sắp xếp rồi quét `O(n)`, dùng `O(n)` cho bản sao và lịch. Nếu bỏ bước sắp xếp với đầu vào đã sắp sẵn, bản thân phép quét là `O(n)`. |
| Weighted DP nhanh | `O(n log n)` | Sắp xếp, rồi tìm `p(i)` bằng `upper_bound` trên tiền tố và truy vết tuyến tính. Bộ nhớ `O(n)`. |
| Weighted DP quét ngược | `O(n²)` | Khi tất cả khoảng chồng lấn, truy vấn tiền nhiệm phải thử `n(n−1)/2` cặp. Bộ nhớ `O(n)`. |
| Max-Weight, Max-Density và `GREEDY_α` đang cài | `O(n²)` | Có thể quét qua tập đã chọn ở mỗi bước. Tính chất `O(n log n)` của EFT dùng thứ tự giờ kết thúc và một mốc `last_finish`. |
| Verifier bitmask | `O(n² + 2ⁿ)` với `n ≤ 20` | Tiền tính bit xung đột cho mọi cặp, mỗi mask bỏ bit thấp nhất để xét thêm một khoảng. Dùng `O(2ⁿ)` bộ nhớ. Với `21 ≤ n ≤ 30`, duyệt trực tiếp, tệ nhất `O(n·2ⁿ)` thời gian và `O(n)` bộ nhớ phụ. |

[CSV đo thời gian](../data/complexity_scaling.csv) ghi 5 lần lặp mỗi điểm, với `n = 500, 1000, 2000, 5000, 10000, 20000`. Tại `n = 20000`, phép đo lưu trong repo cho DP nhanh và DP quét ngược lần lượt là `2.3343 ms` và `3.8476 ms` trên `uniform`, `0.5680 ms` và `47.8792 ms` trên `nested_worst`. Dữ liệu lồng nhau buộc DP quét lùi đi hết tiền tố. Lần chạy lại tuần 4 vẫn khớp nghiệm tối ưu ở cả 12 điểm đo. Thời gian của lần chạy lại được ghi riêng trong [bằng chứng kiểm thử](week4_verification.md).

![So sánh thời gian trên uniform và nested_worst](figures/complexity_scaling.png)

## 5. Gap Study

Bộ sinh dùng `n = 50, 100, …, 500`, ba chế độ và 100 mẫu cho mỗi cặp `(regime, n)`. Tổng cộng có **3.000 mẫu**, seed gốc `20261219` và seed riêng 64-bit cho từng mẫu. Chế độ `uniform` lấy giờ bắt đầu đều, `clustered` gom quanh ba tâm giờ, còn `long_tail` dùng thời lượng Pareto `α = 1.3` có giới hạn trên. Trọng số lấy đều từ 1 đến 100. [Dữ liệu thô và seed](../data/gap_study_raw.csv) · [Median, max và seed đạt max theo từng nhóm](../data/gap_study_summary.csv)

Gap được tính bằng `OPT / Greedy − 1`. Với bài toán không trọng số, đặt mọi trọng số bằng 1 rồi dùng DP làm nghiệm chuẩn đối chiếu với số hoạt động EFT. Với bài toán có trọng số, so tổng trọng số của từng heuristic với Weighted DP.

| Chế độ tại `n = 500` | Unweighted median / max | EFT median / max | Max-Weight median / max | Max-Density median / max |
| --- | ---: | ---: | ---: | ---: |
| uniform | 0.0000 / 0.0000 | 0.2479 / 0.4439 | 0.3114 / 0.6073 | 0.0910 / 0.1877 |
| clustered | 0.0000 / 0.0000 | 0.2700 / 0.4840 | 0.3543 / 0.7534 | 0.0821 / 0.1796 |
| long_tail | 0.0000 / 0.0000 | 0.2270 / 0.3405 | 0.0954 / 0.4294 | 0.0482 / 0.0796 |

| Heuristic | Chế độ có max quan sát | `n` | Gap lớn nhất | Seed |
| --- | --- | ---: | ---: | --- |
| EFT | clustered | 50 | 0.826430 | `13102718210810409300` |
| Max-Weight | long_tail | 200 | 1.089391 | `13044882453510970670` |
| Max-Density | clustered | 50 | 0.234657 | `14763064906034138124` |

Trong 3.000 mẫu, gap không trọng số có median và max bằng **0** ở cả 30 nhóm. Kết quả này phù hợp với chứng minh mục 2, vốn bảo đảm worst-case gap bằng **0** cho mọi đầu vào hợp lệ khác rỗng. Các max trọng số là cực đại quan sát trong mẫu. Max-Weight ở `long_tail` có thể chọn một khoảng dài và bỏ lỡ nhiều khoảng ngắn, dù median của chế độ này thấp hơn các nhóm clustered tương ứng.

![Gap median theo n và chế độ sinh](figures/gap_median_vs_n.png)

![Gap lớn nhất theo n và chế độ sinh](figures/gap_max_vs_n.png)

## 6. Kiểm chứng và minimum test cases

Verifier biểu diễn mỗi tập hoạt động bằng một bitmask. Bỏ bit thấp nhất của mask cho tập con đã xét. Một tập hợp lệ khi tập con hợp lệ và phần tử thêm vào không có bit xung đột với tập con. Giá trị tốt nhất qua các tập hợp lệ là nghiệm vét cạn. Với seed `20261211`, kết quả chạy lại là **0/1.500 sai lệch trọng số** giữa vét cạn và hai DP, **0/500 sai lệch không trọng số** giữa vét cạn và EFT. Mọi mẫu đều có `n ≤ 20`.

Với [ca tính tay](../tests/hand_traceable.csv), bảng theo thứ tự kết thúc dưới đây dùng chỉ số tiền nhiệm từ 1. Giá trị tiền nhiệm `0` biểu thị tiền tố rỗng.

| ID | Khoảng | Trọng số | `p(i)` | Chọn `i` | Bỏ `i` | `D[i]` |
| --- | --- | ---: | ---: | ---: | ---: | ---: |
| 1 | `[0,3)` | 2 | 0 | 2 | 0 | 2 |
| 2 | `[1,5)` | 4 | 0 | 4 | 2 | 4 |
| 3 | `[4,6)` | 4 | 1 | 6 | 4 | 6 |
| 4 | `[2,8)` | 7 | 0 | 7 | 6 | 7 |
| 5 | `[7,10)` | 2 | 3 | 8 | 7 | 8 |
| 6 | `[8,11)` | 1 | 4 | 8 | 8 | 8 |

Khi hòa ở dòng cuối, mã giữ nghiệm bỏ ID 6. Truy vết cho lịch `[1, 3, 5]` gồm 3 phiên và trọng số 8, khớp vét cạn. Các ca biên gồm tập rỗng (0), một khoảng (42), mười khoảng trùng (15) và 18 khoảng lồng nhau (DP và vét cạn cùng 180). Ca lớn tới 20.000 khoảng nằm trong mục 4. [Bằng chứng kiểm thử và lệnh tái lập](week4_verification.md)

## 7. Kiểm chứng bài báo

Erlebach và Spieksma xét WJISP, trong đó mỗi job có một hoặc nhiều khoảng ứng viên và chỉ được chọn tối đa một khoảng của job đó. Với một máy và một khoảng cho mỗi job, mô hình trở về WIS. `GREEDY_α` duyệt theo giờ kết thúc, giữ khoảng mới nếu tổng trọng số các khoảng phải loại không vượt `α` lần trọng số khoảng mới. Khi có một máy, các khoảng phải loại gồm giao theo thời gian hoặc cùng job. [Bài báo](https://doi.org/10.1016/S0196-6774(02)00291-2)

Theorem 3 cho cận 2 ở JISP trọng số đơn vị. Theorem 2 và Corollary 4 cho cận 8 ở WJISP trọng số tùy ý với `α = 1/2`. Trong WIS mỗi job chỉ có một khoảng, phần tính phí do cùng job trong chứng minh biến mất, cho cận `1/[α(1−α)] = 4`. Bảng ghi max quan sát và số lần vượt các cận này.

| Thí nghiệm | Mẫu | Max `OPT / ALG` | Cận | Vượt |
| --- | ---: | ---: | ---: | ---: |
| WJISP đơn vị, `GREEDY_0` | 300 | 1.33333 | 2 | 0 |
| WJISP tùy ý, `GREEDY_0.5` | 300 | 1.62749 | 8 | 0 |
| WIS tải nặng, `GREEDY_0.5` | 540 | 1.38636 | 4 | 0 |
| WIS trên bộ sinh chính, `GREEDY_0.5` | 900 | 1.21773 | 4 | 0 |

Thí nghiệm 900 mẫu gọi trực tiếp `generate_intervals()` với seed gốc `20261225`. Hai bộ sinh WIS khác nhau về khung thời gian, phân bố độ dài và trọng số. Max của `GREEDY_0` lần lượt là `7.74583` và `1.72107`, mô tả hai cấu hình thí nghiệm. Việc không vượt cận trong phép thử là bằng chứng thực nghiệm trên các cấu hình đó. [CSV WJISP](../data/erlebach_verify_wjisp.csv) · [CSV WIS tải nặng](../data/erlebach_verify_wis.csv) · [CSV bộ sinh chính](../data/erlebach_verify_main_gen.csv)

![Cận và tỉ số quan sát cho WJISP](figures/erlebach_wjisp_bounds.png)

![Tỉ số OPT trên nghiệm Greedy của thí nghiệm WIS tải nặng](figures/erlebach_wis_ratios.png)

## 8. Ứng dụng FOSDEM 2026

Lịch chính thức ngày 1 có 554 phiên trên 37 phòng. Sau khi lọc một phiên thiếu thông tin diễn giả, dữ liệu còn **553 phiên**. Mô hình lập lịch cho một người, với thời gian chuyển phòng bằng 0, nên người đó chỉ có thể chọn một phiên tại mỗi thời điểm. Trọng số diễn giả cộng theo phiên, vì vậy một người xuất hiện ở hai phiên có thể được tính hai lượt. [Nguồn lịch chính thức](https://fosdem.org/2026/schedule/xml) · [CSV đã lọc](../data/app_fosdem2026.csv)

| Mục tiêu | EFT | Max-Weight | Max-Density | `GREEDY_0.5` | Weighted DP |
| --- | --- | --- | --- | --- | --- |
| Đếm phiên | 52 phiên | 52 phiên | 52 phiên | 52 phiên | 52 phiên |
| Số phút | 52 phiên / 490 | 3 phiên / 530 | 52 phiên / 470 | 31 phiên / 550 | 19 phiên / 560 |
| Lượt diễn giả | 52 phiên / 84 | 32 phiên / 91 | 48 phiên / 88 | 43 phiên / 89 | 39 phiên / 97 |

Khung ngày có 570 phút, trong đó 09:50–10:00 không có phiên. DP đạt 560 phút với 19 phiên. Trong lịch EFT, hai phiên ID 9746 và 9998 kết thúc trước ID 7886, nên được nhận trước và chặn phiên ID 7886 dài 50 phút. Khi đổi mục tiêu sang lượt diễn giả, DP đổi 13 phiên lấy 13 lượt diễn giả nhiều hơn EFT. [Kết quả đầy đủ và gap](../data/app_results.csv) · [Chi tiết truy vết](../data/app_fosdem_selected_summary.txt)

![Đánh đổi giữa số phiên và tổng trọng số tại FOSDEM](figures/fosdem_count_vs_weight.png)

Danh mục SVG tương ứng với sáu hình trong báo cáo gồm [scaling](figures/complexity_scaling.svg), [median gap](figures/gap_median_vs_n.svg), [max gap](figures/gap_max_vs_n.svg), [WJISP](figures/erlebach_wjisp_bounds.svg), [WIS](figures/erlebach_wis_ratios.svg) và [FOSDEM](figures/fosdem_count_vs_weight.svg).

## 9. Self-Explanation

Các nội dung sau được tổng hợp từ hai bản nháp tuần 3. Mỗi thành viên rà lại cách diễn đạt và tự giải thích bằng ví dụ lúc bảo vệ. [Bản nháp Mến](week3_men_final_draft.md) · [Bản nháp Khang](week3_khang_final_draft.md)

| Yêu cầu | Mến | Khang |
| --- | --- | --- |
| Chứng minh EFT | Giải thích vì sao thay khoảng đầu trong lịch tối ưu giữ nguyên số lượng và vì sao cần bước quy nạp. | Dùng điều kiện `sₓ ≥ fₒ ≥ f_g` để kiểm tra lịch mới, kể cả khi hai khoảng chỉ chạm đầu mút. |
| Weighted DP và phản ví dụ | Tự lập bảng `p(i)`, chỉ ra bước tìm nhị phân và giải thích vì sao Max-Weight có thể thua hai khoảng tương thích. | Chỉ ra trong ca EFT, hai lịch cùng có hai hoạt động nhưng tổng trọng số khác nhau và đối chiếu DP với vét cạn. |
| Gap Study | Giải thích lý do tính DP với trọng số 1 và cách đọc hai thống kê median/max. | Phân biệt bộ sinh chính với bộ sinh tải nặng, chỉ ra seed có thể dùng để tái lập một mẫu cực trị. |
| Verifier trọng số | Giải thích cách kiểm tra bit xung đột với tiền tố mask, cùng giới hạn bộ nhớ `n ≤ 20`. | Tách một mask bằng bit thấp nhất, cộng trọng số và giải thích ý nghĩa của 0 sai lệch trên 1.500 mẫu. |
| Nghiên cứu | Đối chiếu chứng minh EFT trong CLRS với kiểm chứng cận của bài báo và phân biệt định lý với kết quả lấy mẫu. | Nêu khác biệt WIS/WJISP, tập xung đột của `GREEDY_0.5` và vì sao chạy Experiment C trên generator chính. |
| Ứng dụng | Giải thích vì sao lịch đạt tối đa số phiên có thể kém về tổng thời lượng. | Tìm ID 7886 trong truy vết và giải thích mô hình một người, giả định chuyển phòng và cách tính lượt diễn giả. |

## 10. Công cụ AI, Số giờ thực tế & Giải trình tiến độ Git

### 10.1. Công cụ AI đã sử dụng (đồng bộ với `AI_USAGE_LOG.md`)
- **Antigravity (AI Assistant):** Hỗ trợ lập kế hoạch, rà soát khung cài đặt C++17 (Greedy, Weighted DP, Bitmask Verifier, Generator 3 regimes, `research_verify.cpp`, `prepare_fosdem.py`, `app_scheduler.cpp`), script vẽ biểu đồ SVG/PNG, dàn ý chứng minh Exchange Argument và dự thảo các báo cáo Tuần 1–4.
- **Codex:** Hỗ trợ đối chiếu bản local với phản hồi GVHD tuần 3, ghép báo cáo cuối kỳ, kiểm chứng lại số liệu và soạn kịch bản bảo vệ.
- **Kiểm chứng của sinh viên & Lưu ý khai báo:** Cả hai thành viên tự biên dịch bằng `g++ -std=c++17 -O2 -Wall -Wextra`, chạy lại toàn bộ kiểm thử, tự tính tay ví dụ `hand_traceable.csv` và 3 phản ví dụ, đối chiếu trực quan 6 cặp biểu đồ và tự diễn giải trong mục 9. *(Lưu ý: hai thành viên kiểm tra lại tên công cụ trong mục này và trong [AI_USAGE_LOG.md](../AI_USAGE_LOG.md) để **thống nhất hoàn toàn** với bản khai bên hệ thống nộp bài.)* Chi tiết từng ngày (bao gồm dòng Tuần 2 của Khang được giữ nguyên) xem tại [AI_USAGE_LOG.md](../AI_USAGE_LOG.md).

### 10.2. Số giờ thực hiện (`04/12/2026 – 01/01/2027`)

| Tuần | Thời gian | Mến (`25110041`) | Khang (`25110028`) | Nội dung chính |
| :--- | :--- | :---: | :---: | :--- |
| Tuần 1 | `04/12 – 11/12` | `~6 giờ` *(ước tính)* | `~6 giờ` *(ước tính)* | Thiết kế & cài đặt baseline `f4b0b7a`, 3 phản ví dụ, proof, verifier, tìm bài báo |
| Tuần 2 | `12/12 – 19/12` | `~7 giờ` *(ước tính)* | `~7 giờ` *(ước tính)* | Gap Study `3.000` mẫu, scaling, biểu đồ, `GREEDY_alpha`, `FOSDEM 2026`, PR #1 & #2 |
| Tuần 3 | `20/12 – 26/12` | **5 giờ** *(đã ghi nhận)* | **4 giờ** *(đã ghi nhận)* | Kiểm thử hồi quy, Experiment C `900` mẫu, 3 cặp biểu đồ, khôi phục tài liệu, PR #3 |
| Tuần 4 | `27/12 – 01/01` | `~4 giờ` *(ước tính)* | `~4 giờ` *(ước tính)* | Xử lý phản hồi GVHD, chạy kiểm thử cuối kỳ, hoàn thiện báo cáo & chuẩn bị vấn đáp |
| **Tổng** | **`04/12 – 01/01`** | **`~22 giờ`** | **`~21 giờ`** | **Tổng cả nhóm: `~43 giờ`** |

*(Ghi chú trung thực: Tuần 3 giữ nguyên số giờ đã báo cáo trong [báo cáo tuần 3](week3_report.md). Các tuần 1, 2, 4 là mức **ước tính** theo khối lượng công việc thực tế của từng tuần — hai thành viên rà lại và điều chỉnh cho đúng thực tế của mình trước khi nộp.)*

### 10.3. Giải trình tiến độ commit & Trạng thái hợp nhất GitHub
- **Giải trình góp ý dồn commit (Tuần 3):** Hai mốc [`ef3b87b`](https://github.com/truongtrieumen01-a11y/Interval-Scheduling/commit/ef3b87bf25f0a2379d4056fb967cbb1dee4e400a) (`25/12 20:05`) và PR #3 [`d43ef59`](https://github.com/truongtrieumen01-a11y/Interval-Scheduling/commit/d43ef59d34e222a5392217fa05d6be061ae56ee5) (`25/12 20:11`) dồn vào cùng một buổi tối vì Mến hoàn thiện và chạy kiểm thử hồi quy cục bộ xong mới đẩy chung một lần (và chuyển từ nhánh tạm `feat/w3-report-docs` về `feat/gap-study`). Nhóm nghiêm túc ghi nhận góp ý chưa đạt yêu cầu rải đều trong tuần của GVHD, giữ nguyên lịch sử Git trung thực (không sửa lùi ngày commit) và rút kinh nghiệm chia nhỏ, đẩy đều hơn.
- **Trạng thái hợp nhất trên `origin/main`:** Khang đã đưa toàn bộ kết quả Tuần 3 (Experiment C `900` mẫu `seed = 20261225`, 3 cặp biểu đồ, bản nháp) lên `feat/research-and-app` và hợp nhất vào `main` qua PR #5 [`7fb2595`](https://github.com/truongtrieumen01-a11y/Interval-Scheduling/commit/7fb2595) (`2027-01-01 18:12:17 +0700`).

## 11. Tài liệu và hồ sơ đi kèm

- Cormen, Leiserson, Rivest và Stein. *Introduction to Algorithms*, ấn bản 3, MIT Press, 2009, mục 16.1. [Nhà xuất bản](https://mitpress.mit.edu/9780262533058/introduction-to-algorithms/)
- Knuth, D. E. *The Art of Computer Programming* (tham chiếu lập luận hoán đổi / scheduling nêu trong đề bài).
- Erlebach và Spieksma. *Interval selection: Applications, algorithms, and lower bounds*. *Journal of Algorithms*, 46(1), 27–53, 2003. [DOI](https://doi.org/10.1016/S0196-6774(02)00291-2)
- [Hướng dẫn build/run](../README.md) · [Nhật ký AI](../AI_USAGE_LOG.md) · [Bằng chứng tuần 4](week4_verification.md) · [Chuẩn bị bảo vệ](oral_defense.md)
