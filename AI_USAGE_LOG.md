# AI Usage Log

Tuân thủ **Academic Integrity & AI Usage Policy** của môn học `DASA240179E_01FIE`. Mọi phần mã nguồn, chứng minh và phân tích được hỗ trợ bởi AI đều được hai thành viên đọc lại, kiểm chứng bằng chạy thực nghiệm/tính tay và tự diễn giải trong mục *Self-Explanation*.

| Ngày | Thành viên phụ trách | Công cụ AI sử dụng | Mục đích & Phạm vi sử dụng | Cách sinh viên kiểm chứng & tự thực hiện |
| :--- | :--- | :--- | :--- | :--- |
| 2026-12-11 | Mến (`25110041`), Khang (`25110028`) | Antigravity (AI Assistant) | Lập kế hoạch Tuần 1, rà soát cấu trúc dự án, gợi ý khung cài đặt C++17 cho Greedy, Weighted DP (`O(n log n)` / `O(n^2)`), Bitmask Verifier và Generator 3 chế độ. | Cả hai thành viên tự biên dịch bằng `g++ -O2`, chạy kiểm chứng 1.500 trials Weighted + 500 trials Unweighted (0 mismatches), tự tính tay bảng `p[i]` và `dp[i]` cho `tests/hand_traceable.csv` và 3 phản ví dụ. |
| 2026-12-11 | Mến (`25110041`) | Antigravity (AI Assistant) | Rà soát dàn ý chứng minh *Greedy-Choice Property* & *Exchange Argument* theo CLRS 16.1 và kiểm tra lập luận độ phức tạp. | Tự viết lại chứng minh bằng tiếng Việt trong `report/proof_and_complexity.md`, tự vẽ lại kịch bản hoán đổi `(a_1, o_1)` và chuẩn bị trả lời vấn đáp. |
| 2026-12-11 | Khang (`25110028`) | Antigravity (AI Assistant) | Tìm kiếm tài liệu bài báo khoa học về Weighted Interval Selection (Erlebach & Spieksma, 2003; Bar-Noy et al., 2001) và thiết kế thí nghiệm kiểm chứng claim trên generator. | Đọc tóm tắt và kết quả chính của bài báo, kiểm tra trích dẫn và đối chiếu thực nghiệm trên bộ sinh dữ liệu của nhóm. |
