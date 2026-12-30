# Chương trình Quản lý thư viện (C++)

- **Môn học:** Đồ án Tin học – HK I (2026-2027)
- **Giảng viên hướng dẫn:** Lương An Vinh
- **Sinh viên thực hiện:**
  - Trần Đức Minh – MSSV: DH52400646
  - Phạm Đăng Lưu – MSSV: DH52400635

Chương trình console quản lý sách, độc giả, mượn–trả, thống kê và gợi ý sách.
Dữ liệu lưu bằng file, không dùng hệ quản trị CSDL.

## Biên dịch và chạy

Yêu cầu g++ hỗ trợ C++11 (hoặc Visual Studio 2022 với `QuanLiThuVien/QuanLiThuVien.sln`).

```
make                    # tạo build/quanlythuvien
make test               # chạy unit test và test tích hợp
build/quanlythuvien     # chạy từ thư mục gốc dự án
```

Cách dùng chi tiết: [docs/HUONG_DAN_SU_DUNG.md](docs/HUONG_DAN_SU_DUNG.md)

## Cấu trúc dữ liệu sử dụng

| CTDL | Dùng ở đâu | Lý do chọn | Độ phức tạp chính |
|---|---|---|---|
| Cây AVL | Quản lý sách theo ISBN (`AVL.cpp`, `Sach.cpp`) | Luôn cân bằng | Tìm, thêm, xóa O(log n) |
| Cây BST | In danh mục sách theo tên (`BST.cpp`) | In-order cho danh sách theo tên | TB O(log n), xấu nhất O(n) |
| Bảng băm, separate chaining | Độc giả theo CMND (`hashtable.cpp`, `docgiathaotac.cpp`) | Tra cứu nhanh | TB O(1 + α) |
| Danh sách liên kết đơn | Phiếu mượn (`PhieuMuon.cpp`) | Thêm cuối không phải dịch phần tử | Thêm O(1), tìm O(n) |
| Mảng động | Lịch sử giao dịch (`giaodich.cpp`) | Thêm cuối, duyệt tuần tự | Thêm O(1) trung bình |
| Đồ thị danh sách kề | Gợi ý sách cùng thể loại (`dothi.cpp`) | Đồ thị thưa; BFS/DFS | O(V + E) |
| **Trie** (tự tìm hiểu) | Tìm sách theo tiền tố tên (`Trie.cpp`, demo `demotrie.cpp`) | Không phải duyệt mọi tên sách | O(m + k) |
| File nhị phân | Lưu toàn bộ dữ liệu (`FileBinary.cpp`) | Ghi file tạm rồi đổi tên để tránh hỏng | O(N) |

*m: độ dài tiền tố, k: số node của nhánh kết quả.*

Số liệu so sánh hiệu năng: [docs/bang_so_sanh.txt](docs/bang_so_sanh.txt)

## Cấu trúc thư mục

```
include/         header (thuvien.h, Trie.h)
src/             mã nguồn .cpp
data/            dữ liệu mẫu (.dat)
docs/            SRS, thiết kế, hướng dẫn sử dụng, bảng so sánh
tests/           test case
QuanLiThuVien/   solution Visual Studio
Makefile
```

## Checklist tiến độ

### Tuần 1
- [x] Repo Git
- [x] SRS.pdf – [docs/SRS.pdf](docs/SRS.pdf)
- [x] Cấu trúc thư mục

### Tuần 2
- [x] Design.pdf – [docs/Design.pdf](docs/Design.pdf)
- [x] Sơ đồ lớp / module
- [x] Định nghĩa struct

### Tuần 3
- [x] AVL
- [x] BST
- [x] Test quản lý sách

### Tuần 4
- [x] Hash Table
- [x] Test quản lý độc giả

### Tuần 5
- [x] LinkedList
- [x] Dynamic Array
- [x] File I/O

### Tuần 6
- [x] Mượn sách
- [x] Trả sách
- [x] Tính phạt

### Tuần 7
- [x] Graph
- [x] BFS/DFS
- [x] Thống kê top 10

### Tuần 8
- [x] CTDL mới (Trie, cài từ đầu)
- [x] Tích hợp (menu 1 → 5: autocomplete tên sách)
- [x] Demo (menu 9)

### Tuần 9
- [x] Unit test (`make test`)
- [x] Bảng so sánh
- [x] User manual

### Tuần 10
- [ ] Báo cáo
- [ ] Video
- [ ] Slide
- [ ] Nộp + ký
