# Thiết kế Mô hình hóa Ứng dụng Thực tế (Application Plan cho Tuần 2)

**Phụ trách chính:** Khang (`25110028`) - Hỗ trợ tích hợp dữ liệu: Mến (`25110041`)

---

## 1. Mục tiêu yêu cầu của đề
> *Model one real scheduling scenario (e.g., course-room allocation or an appointment calendar of 100+ real entries); report what the greedy and the DP each produce, with counts.*

## 2. Kịch bản được chọn: Xếp lịch sử dụng 1 Hội trường / Phòng máy đa năng (Single-Resource Course & Event Room Allocation)
- **Nguồn dữ liệu dự kiến (Tuần 2 thu thập & làm sạch):**  
  Lịch các ca học / hội thảo / bảo vệ hoặc lịch sự kiện hội nghị công khai có **>= 100 bản ghi thực tế** (ví dụ: thời khóa biểu các lớp học phần đăng ký phòng máy/hội trường trong 1 tuần học của trường/khoa, hoặc lịch các phiên báo cáo hội nghị thực tế).
- **Quy đổi sang mô hình Interval Scheduling:**
  - `id`: Mã lớp học phần / mã phiên sự kiện.
  - `start`: Thời điểm bắt đầu quy đổi ra phút tính từ mốc mở cửa (ví dụ `07:00` Thứ Hai = `0`, `08:30` Thứ Hai = `90`, ..., cộng thêm offset `1440 * day` nếu trải dài nhiều ngày trong tuần).
  - `finish`: Thời điểm kết thúc (phút), đảm bảo `finish > start`.
  - `weight`: Giá trị/độ ưu tiên thực tế của phiên (ví dụ: **sĩ số sinh viên đăng ký** hoặc **điểm ưu tiên/tín chỉ x quy mô lớp**).
- **Các chỉ số cần báo cáo trong Tuần 2:**
  1. **Unweighted Greedy (EFT):** Số lượng ca tối đa có thể xếp (`count`) và tổng trọng số thu được tình cờ.
  2. **Weighted Greedy Heuristics (EFT / Max-Weight / Max-Density):** Số lượng ca (`count`) và tổng trọng số (`total_weight`).
  3. **Weighted DP (`O(n log n)`):** Số lượng ca (`count`), tổng trọng số tối ưu (`total_weight`), mức cải thiện (%) so với các heuristic, và danh sách lịch cụ thể được chọn.

## 3. Định dạng file CSV chuẩn bị sẵn
File dữ liệu thực tế cho Tuần 2 (`data/real_schedule.csv`) sẽ tuân theo đúng định dạng đầu vào mà CLI `scheduler.exe --solve <file.csv>` đã hỗ trợ:
```csv
id,start,finish,weight
1,420,510,45
2,450,570,60
...
```
(Có thể kèm file metadata gốc `data/real_schedule_raw.csv` chứa tên môn học/sự kiện, giờ bắt đầu-kết thúc dạng `HH:MM`, sĩ số, và nguồn gốc dữ liệu để minh chứng tính xác thực).
