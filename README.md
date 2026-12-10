# Quản lý thư viện (C++)

Đồ án Tin học – HK I 2026-2027. Chương trình console quản lý sách, độc giả, mượn–trả, thống kê, gợi ý sách. Dữ liệu lưu bằng file nhị phân, không dùng CSDL.

## Cấu trúc
```
include/   header (thuvien.h, Trie.h)
src/       mã nguồn .cpp
data/      dữ liệu (.dat nhị phân, .txt để xem)
tests/     test: test_tuan3_7, test_tichhop, test_trie, test_sach, test_docgia, run_sach_docgia
docs/      hướng dẫn sử dụng, bảng so sánh hiệu năng
Makefile
```

## Biên dịch và chạy
Yêu cầu: g++ hỗ trợ C++11.
```
make              # tạo build/quanlythuvien
make test         # chạy unit test
build/quanlythuvien
```
Chạy từ thư mục gốc dự án để chương trình tìm thấy thư mục `data/`.

## Cấu trúc dữ liệu sử dụng
| CTDL | Dùng ở đâu | Lý do | Độ phức tạp chính |
|---|---|---|---|
| Cây AVL | Quản lý sách theo ISBN (`Sach.cpp`, `AVL.cpp`) | Tìm/thêm/xóa luôn cân bằng | Tìm, thêm, xóa O(log n) |
| Cây BST | In danh mục sách theo tên (`BST.cpp`) | In-order cho ra danh sách theo tên | Thêm/tìm TB O(log n), xấu nhất O(n) |
| Bảng băm, separate chaining | Độc giả theo CMND (`hashtable.cpp`, `docgiathaotac.cpp`) | Tra cứu nhanh | Tìm TB O(1 + α) |
| Danh sách liên kết đơn | Phiếu mượn (`PhieuMuon.cpp`) | Thêm cuối O(1), xóa theo mã | Tìm O(n) |
| Mảng động | Lịch sử giao dịch (`giaodich.cpp`) | Truy cập theo chỉ số, nhân đôi khi đầy | Thêm cuối trung bình O(1) |
| Đồ thị (danh sách kề) | Gợi ý sách cùng thể loại (`dothi.cpp`) | Đỉnh sách nối đỉnh thể loại; BFS/DFS | O(V + E) |
| **Trie** (tự tìm hiểu) | Tìm sách theo tiền tố tên (`Trie.cpp`) | Tìm theo tiền tố không cần duyệt toàn bộ | Theo độ dài tiền tố + số kết quả |
| File nhị phân | Lưu toàn bộ dữ liệu (`FileBinary.cpp`) | Ghi tạm rồi đổi tên để không hỏng file | O(N) |

Hiệu năng đo thực tế: xem `docs/bang_so_sanh.txt`.
