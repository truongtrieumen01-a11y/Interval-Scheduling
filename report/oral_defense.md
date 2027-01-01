
# Chuẩn bị vấn đáp và demo

Hai thành viên tập đổi vai hỏi–đáp. Bắt đầu bằng một ca tính tay nhỏ, sau đó trình bày kết quả đã lưu trên GitHub.

## Trình tự demo

| Khoảng thời gian | Việc cần làm | Kết quả cần thấy |
| --- | --- | --- |
| 2 phút | Giải thích hai mục tiêu từ cùng mô hình khoảng nửa mở. Vẽ hai khoảng chạm đầu mút và chỉ ra chúng tương thích. | Phân biệt tối đa số phiên và tối đa tổng trọng số. |
| 3 phút | Tự tính `p(i)` và vài ô `D[i]` cho [ca tính tay](../tests/hand_traceable.csv). Chạy `.\build\scheduler.exe --solve tests/hand_traceable.csv`. | DP đạt trọng số 8, ID `[1, 3, 5]`. |
| 2 phút | Chạy `.\build\scheduler.exe --counterexamples` rồi chỉ một ca Greedy thua. | Nối được thứ tự chọn với giá trị DP/vét cạn. |
| 2 phút | Mở [gap max](figures/gap_max_vs_n.png), [scaling](figures/complexity_scaling.png) và [FOSDEM](figures/fosdem_count_vs_weight.png). | Giải thích gap bằng 0 trong bản đếm, chênh lệch hiệu năng ở nested, và đánh đổi số phiên với tổng phút. |

Các lệnh build và phép kiểm thử đầy đủ nằm trong [README](../README.md) và [bằng chứng tuần 4](week4_verification.md).

## Câu hỏi để hai thành viên hỏi chéo

1. **Vì sao chọn kết thúc sớm nhất là an toàn?** Thay khoảng đầu của một lịch tối ưu bằng `g`, dùng `f_g ≤ f_o ≤ s_x`, rồi chứng minh phần sau `g` tối ưu trên bài toán con. Thử giải thích trường hợp đồng hạng thời điểm kết thúc.
2. **Vì sao Weighted DP tìm được nghiệm tốt hơn EFT?** Từ phản ví dụ EFT, chỉ ra hai lịch đều có hai khoảng nhưng tổng khác nhau. Giải thích nhánh lấy khoảng `i` và nhánh bỏ `i` trong truy hồi.
3. **Tìm `p(i)` như thế nào?** `upper_bound` tìm mốc đầu tiên lớn hơn giờ bắt đầu, lùi một vị trí để lấy tiền nhiệm. Giải thích vì sao chỉ tìm trong tiền tố đã sắp.
4. **Bitmask kiểm tra một tập như thế nào?** Chọn một mask 3 bit, bỏ bit thấp nhất, kiểm tra xung đột với mask còn lại rồi cộng trọng số. Nêu vì sao 0 sai lệch trên mẫu chưa thay thế chứng minh.
5. **Gap bằng 0 nói lên điều gì?** DP đơn vị là bộ đối chiếu. Max 0 trong dữ liệu là kết quả thực nghiệm; max 0 trên mọi trường hợp không trọng số đến từ chứng minh hoán đổi.
6. **Tại sao nested làm DP quét ngược chậm?** Mọi cặp giao nhau. Mỗi bước quét hết tiền tố nên số lần kiểm tra là `n(n−1)/2`.
7. **Thí nghiệm nào chạy đúng trên generator chính?** Experiment C, 900 mẫu, seed gốc `20261225`. Phân biệt cận 4 của WIS, cận 8 của WJISP trọng số bất kỳ, và tỷ số thực tế quan sát.
8. **FOSDEM dùng trọng số nào và bỏ qua yếu tố nào?** Nêu mục tiêu phút hoặc lượt diễn giả, một tài nguyên và giả định không mất thời gian chuyển phòng. Dùng ID 7886 để minh họa truy vết EFT và DP.
9. **Phần nào kế thừa và AI hỗ trợ gì?** Tự nói phần đã triển khai, kiểm chứng và bằng chứng Git. Khi trình bày thông tin nhóm, dùng nội dung MSSV đã được xác nhận. Đối chiếu tên công cụ với [nhật ký AI](../AI_USAGE_LOG.md) và bản khai.

Chuẩn bị sẵn ba ca phản ví dụ, một ca biên và seed của Gap Study trước khi tập. Hai thành viên tự ghi lại câu trả lời nào còn thiếu hoặc cần rõ hơn sau mỗi lượt hỏi chéo.
