# Hướng dẫn sử dụng

Chạy: `build/quanlythuvien`. Nhập số tương ứng rồi Enter. Số 0 là quay lại / thoát.

## Menu chính
1. **Quản lý sách** – thêm, xóa, sửa, tìm theo ISBN, tìm theo tiền tố tên (autocomplete, dùng Trie), in danh sách theo ISBN hoặc theo tên, nhập/xuất file txt.
2. **Quản lý độc giả** – thêm, xóa (không xóa được nếu còn sách chưa trả), sửa, tìm theo CMND, hiển thị danh sách, thống kê theo loại thẻ.
3. **Mượn – trả sách** – lập phiếu mượn, trả sách (tự tính tiền phạt), xem phiếu mượn, xem phiếu quá hạn, xem lịch sử giao dịch, hủy phiếu nhập nhầm.
4. **Thống kê – báo cáo** – lượt mượn theo tháng, theo thể loại và theo độc giả, top 10 sách, top 10 độc giả, xuất báo cáo ra file.
5. **Gợi ý sách** – BFS/DFS theo thể loại, hoặc gợi ý theo lịch sử mượn.
6. **Lưu trữ và sao lưu** – lưu ngay, sao lưu theo ngày (`data/backup_YYYYMMDD`), xuất file txt để xem.
7. **Đo hiệu năng CTDL** – so sánh AVL/BST, Hash/tìm tuần tự, Trie/tìm thường.
8. **Thêm dữ liệu mẫu** – thêm 50 sách, 25 độc giả, 30 phiếu mượn (không xóa dữ liệu cũ).

## Quy định mượn trả
- Thẻ **Thường** mượn tối đa 3 cuốn, thẻ **VIP** tối đa 5 cuốn.
- Không mượn khi sách đã hết, khi độc giả đang mượn cùng sách, hoặc khi còn sách quá hạn chưa trả.
- Phạt quá hạn: 5.000 VND mỗi ngày.

## Định dạng nhập
- **Sách** (file txt, mỗi thông tin một dòng): ISBN, tên, tác giả, thể loại, năm XB, số lượng.
- Bản ghi sai hoặc trùng khóa sẽ bị bỏ qua và chương trình báo số lượng đã bỏ qua.

## File dữ liệu
- `data/*.dat` – dữ liệu chính (nhị phân). Đọc tự động khi khởi động, ghi khi có thay đổi và khi thoát.
- Nếu file bị hỏng, chương trình đổi tên thành `<tên>.loi` và giữ dữ liệu đang có trong bộ nhớ.
- `data/backup_YYYYMMDD/` – bản sao lưu theo ngày (menu 6 → 2).
- `data/*.txt` – bản xuất để xem bằng mắt, không nhập lại.