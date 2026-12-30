#include "../include/thuvien.h"

// Ham phu: in 1 dong tieu de dang "===== TEN MENU ====="
static void inTieuDe(const string& ten) {
    cout << "\n========== " << ten << " ==========\n";
}

// Ham phu: in dong cuoi "0. Quay lai" + "Nhap lua chon: "
static void inChanMenu(int doDaiDuongKe) {
    cout << "0. Quay lai\n";
    cout << string(doDaiDuongKe, '=') << "\n";
    cout << "Nhap lua chon: ";
}

// ============================================================
// MENU CHINH
// ============================================================
void menuChinh() {
    cout << "\n";
    cout << "========================================\n";
    cout << "           QUAN LY THU VIEN             \n";
    cout << "========================================\n";
    cout << "1. Quan ly sach\n";
    cout << "2. Quan ly doc gia\n";
    cout << "3. Muon - tra sach\n";
    cout << "4. Thong ke - bao cao\n";
    cout << "5. Goi y sach\n";
    cout << "6. Luu tru va sao luu\n";
    cout << "7. Do hieu nang CTDL (AVL/BST, Hash, Trie)\n";
    cout << "8. Them du lieu mau (50 sach + 25 doc gia + 30 phieu muon)\n";
    cout << "9. Demo cay Trie (CTDL tu tim hieu)\n";
    cout << "0. Thoat chuong trinh\n";
    cout << "========================================\n";
    cout << "Nhap lua chon: ";
}

// ============================================================
// MENU QUAN LY SACH
// ============================================================
void menuQuanLySach() {
    inTieuDe("QUAN LY SACH");
    cout << "1. Them sach\n";
    cout << "2. Xoa sach\n";
    cout << "3. Sua thong tin sach\n";
    cout << "4. Tim sach theo ISBN\n";
    cout << "5. Tim sach theo tien to ten (autocomplete)\n";
    cout << "6. In danh sach sach theo ISBN\n";
    cout << "7. In danh sach sach theo ten\n";
    cout << "8. Nhap danh sach sach tu file\n";
    cout << "9. Xuat danh sach sach ra file\n";
    inChanMenu(34);
}

// ============================================================
// MENU QUAN LY DOC GIA
// ============================================================
void menuQuanLyDocGia() {
    inTieuDe("QUAN LY DOC GIA");
    cout << "1. Them doc gia\n";
    cout << "2. Xoa doc gia\n";
    cout << "3. Sua thong tin doc gia\n";
    cout << "4. Tim doc gia theo CMND\n";
    cout << "5. Hien thi danh sach doc gia\n";
    cout << "6. Thong ke doc gia theo loai the\n";
    inChanMenu(37);
}

// ============================================================
// MENU MUON - TRA SACH
// ============================================================
void menuMuonTraSach() {
    inTieuDe("MUON - TRA SACH");
    cout << "1. Them phieu muon\n";
    cout << "2. Tra sach (tinh tien phat)\n";
    cout << "3. Xem danh sach phieu muon\n";
    cout << "4. Xem phieu qua han\n";
    cout << "5. Xem lich su giao dich\n";
    cout << "6. Huy phieu muon (nhap nham)\n";
    cout << "7. Tim phieu muon theo CMND\n";
    cout << "8. Muon lai sach da tra\n";
    inChanMenu(37);
}

// ============================================================
// MENU GOI Y SACH
// ============================================================
void menuGoiYSach() {
    inTieuDe("GOI Y SACH");
    cout << "1. Goi y sach cung the loai (BFS)\n";
    cout << "2. Goi y sach cung the loai (DFS)\n";
    cout << "3. Goi y sach lien quan theo lich su muon\n";
    inChanMenu(42);
}

// ============================================================
// MENU LUU TRU VA SAO LUU
// ============================================================
void menuLuuTru() {
    inTieuDe("LUU TRU VA SAO LUU");
    cout << "1. Luu tat ca du lieu ra file ngay\n";
    cout << "2. Sao luu du lieu theo ngay (data/backup_YYYYMMDD)\n";
    cout << "3. Xuat du lieu ra data/*.txt (chi de xem)\n";
    inChanMenu(55);
}

// ============================================================
// MENU THONG KE - BAO CAO
// ============================================================
void menuThongKeBaoCao() {
    inTieuDe("THONG KE - BAO CAO");
    cout << "1. Thong ke luot muon theo thang\n";
    cout << "2. Thong ke luot muon theo the loai\n";
    cout << "3. Thong ke luot muon theo doc gia\n";
    cout << "4. Top 10 sach duoc muon nhieu nhat\n";
    cout << "5. Top 10 doc gia muon nhieu nhat\n";
    cout << "6. Xuat bao cao ra file\n";
    inChanMenu(40);
}