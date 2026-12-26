# Ứng dụng phương pháp Chia để trị để giải một số bài toán

Báo cáo thực tập đồ án cơ sở ngành – Công nghệ thông tin  
Trường Kỹ thuật và Công nghệ – Khoa Công nghệ thông tin, Trường Đại học Trà Vinh (Vĩnh Long, năm 2026)

## 1. Thông tin thực hiện & Liên hệ
- **Sinh viên thực hiện:** Nguyễn Tuấn Đạt
- **MSSV:** 110124028
- **Lớp:** DA24TTB
- **Email:** 110124028@st.tvu.edu.vn
- **Số điện thoại:** 0817477139
- **Giảng viên hướng dẫn:** ThS. Lê Minh Tự

## 2. Giới thiệu đồ án
Đề tài nghiên cứu nguyên lý, thiết kế thuật toán và hiện thực hóa phương pháp **Chia để trị (Divide and Conquer)** bằng ngôn ngữ C (chuẩn C99) qua 4 bài toán:
1. **Tìm phần tử nhỏ nhất và lớn nhất trong dãy** — O(n) (độ sâu đệ quy O(log n), mảng `long long`, 1 ≤ n ≤ 100.000)
2. **Nhân hai số nguyên lớn (Karatsuba)** — O(n^log₂3) ≈ O(n^1,585) (chuỗi có dấu, tối đa 2.000 chữ số/toán hạng không tính dấu, ngưỡng `NGUONG_KARATSUBA = 32`)
3. **Tính lũy thừa nhanh** — O(log |n|) (hỗ trợ số mũ dương, âm, quy ước 0⁰ = 1, từ chối 0 mũ âm)
4. **Nhân ma trận vuông nhanh (Strassen)** — O(n^log₂7) ≈ O(n^2,807) (cấp 1–128, tự đệm `0` lên lũy thừa của 2)

## 3. Poster đồ án
![Poster đồ án](thesis/abs/Poster.png)

## 4. Cấu trúc repository
- `README.md`: Tổng quan đồ án, thông tin liên hệ và hướng dẫn sử dụng.
- `scr/`: Mã nguồn `chia_de_tri.c` và dữ liệu thử nghiệm.
- `thesis/`:
  - `doc/`: `CSN_NgTuanDat.docx`
  - `pdf/`: `CSN_NgTuanDat.pdf`
  - `abs/`: `slide.pptx`, `Poster.png`
  - `refs/`: Tài liệu tham khảo:
    - `TAI LIEU GIANG DAY (CTDLGT1).pdf`
    - `TAI LIEU GIANG DAY (CTDLGT2).pdf`
    - `C5_KY THUAT THIET KE GIAI THUAT.pptx`

## 5. Môi trường & Hướng dẫn biên dịch / chạy
- **Môi trường:** Dev-C++ (GCC/MinGW) hỗ trợ chuẩn **C99**.
- **Biên dịch:**
  ```bash```
  gcc -std=c99 -Wall -Wextra -pedantic -O2 chia_de_tri.c -o chia_de_tri

  ## 6. Tài liệu tham khảo
- Tài liệu đính kèm trong `thesis/refs/`:
  - `TAI LIEU GIANG DAY (CTDLGT1).pdf` — Tài liệu giảng dạy môn Cấu trúc dữ liệu và giải thuật 1 (Trường Đại học Trà Vinh).
  - `TAI LIEU GIANG DAY (CTDLGT2).pdf` — Tài liệu giảng dạy môn Cấu trúc dữ liệu và giải thuật 2 (Trường Đại học Trà Vinh).
  - `C5_KY THUAT THIET KE GIAI THUAT.pptx` — Bài giảng Kỹ thuật thiết kế giải thuật.
- Nguồn tham khảo trực tuyến:
  - [4] VNOI Wiki, *"Chia để trị (Divide and Conquer)"*: https://wiki.vnoi.info/algo/basic/divide-and-conquer
  - [5] Vicente García Díaz, *"4. Divide and Conquer"* (learnalgorithms.dev): https://learnalgorithms.dev/concepts/divide-and-conquer
  - [6] *"Strassen's Matrix Multiplication"*, Design, Analysis, and Implementation of Algorithms (DAIADS): https://cusack.hope.edu/DAIADS/Content/Algorithms/Divide-and-Conquer/Strassen.html
