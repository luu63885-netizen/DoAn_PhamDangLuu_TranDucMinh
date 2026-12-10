// tests/test_tichhop.cpp - Kiem thu tich hop: muon/tra, rang buoc, luu/doc file, Trie - tuan 6/9
// CHAY TU THU MUC tests/sandbox/ de khong ghi de data/ that
#include "../include/thuvien.h"
#include <sstream>
#include <ctime>

static int soPass = 0;
static int soFail = 0;

#define CHECK(dieuKien, moTa) do { \
    if (dieuKien) soPass++; \
    else { soFail++; cerr << "[FAIL] " << moTa << " (dong " << __LINE__ << ")\n"; } \
} while (0)

// Ngay cach hom nay n ngay (dd/mm/yyyy). Test khong phu thuoc vao ngay chay.
static string ngayCachHomNay(int soNgay) {
    time_t t = time(NULL) + (time_t)soNgay * 86400;
    tm* lt = localtime(&t);
    char buf[16];
    strftime(buf, sizeof(buf), "%d/%m/%Y", lt);
    return buf;
}

static Sach taoSach(const string& isbn, int soLuong) {
    Sach s;
    s.ISBN = isbn;
    s.tenSach = "Sach " + isbn;
    s.tacGia = "TG";
    s.theLoai = "Kinh te";
    s.namXuatBan = 2020;
    s.soLuong = soLuong;
    return s;
}

static docGia taoDocGia(const string& cmnd, const string& loaiThe) {
    docGia dg;
    dg.CMND = cmnd;
    dg.hoten = "Doc gia " + cmnd;
    dg.email = "a@b.com";
    dg.sdt = "0901234567";
    dg.loaithe = loaiThe;
    return dg;
}

static Phieumuon taoPhieu(const string& ma, const string& cmnd, const string& isbn,
    const string& ngayMuon, const string& ngayHen) {
    Phieumuon pm;
    pm.maPhieu = ma;
    pm.CMND = cmnd;
    pm.ISBN = isbn;
    pm.ngayMuon = ngayMuon;
    pm.ngayHentra = ngayHen;
    pm.ngayTra = "";
    pm.daTra = false;
    return pm;
}

// ------------------------------------------------------------
// Muon, tra va cac rang buoc
// ------------------------------------------------------------
static void testMuonTra(DuLieu& dl) {
    dl.sach.themSach(taoSach("S1", 2));
    dl.sach.themSach(taoSach("S2", 0));          // het sach
    dl.sach.themSach(taoSach("S3", 1));
    dl.sach.themSach(taoSach("S4", 1));
    dl.sach.themSach(taoSach("S5", 1));
    dl.sach.themSach(taoSach("S6", 1));
    themDocGia(dl.docGia, taoDocGia("111111111", "Thuong"));
    themDocGia(dl.docGia, taoDocGia("222222222", "Thuong"));
    themDocGia(dl.docGia, taoDocGia("333333333", "VIP"));

    string muonHomQua = ngayCachHomNay(-1), henMai = ngayCachHomNay(13);

    // Muon binh thuong
    CHECK(thucHienMuon(dl, taoPhieu("PM1", "111111111", "S1", muonHomQua, henMai)), "muon thanh cong");
    CHECK(dl.sach.timThongTin("S1")->soLuong == 1, "muon xong kho giam 1");
    CHECK(!thucHienMuon(dl, taoPhieu("PM1", "111111111", "S3", muonHomQua, henMai)), "trung ma phieu bi chan");
    CHECK(!thucHienMuon(dl, taoPhieu("PM2", "111111111", "S2", muonHomQua, henMai)), "sach het bi chan");
    CHECK(!thucHienMuon(dl, taoPhieu("PM3", "111111111", "S1", muonHomQua, henMai)), "dang muon cung sach bi chan");

    // Gioi han 3 cuon cho the Thuong
    CHECK(thucHienMuon(dl, taoPhieu("PM4", "111111111", "S3", muonHomQua, henMai)), "cuon thu 2 thanh cong");
    CHECK(thucHienMuon(dl, taoPhieu("PM5", "111111111", "S4", muonHomQua, henMai)), "cuon thu 3 thanh cong");
    CHECK(!thucHienMuon(dl, taoPhieu("PM6", "111111111", "S5", muonHomQua, henMai)), "cuon thu 4 bi chan (gioi han 3)");
    CHECK(gioiHanMuon("Thuong") == 3 && gioiHanMuon("VIP") == 5, "gioi han theo loai the");

    // Doc gia co phieu qua han thi bi chan muon them
    CHECK(thucHienMuon(dl, taoPhieu("PM7", "222222222", "S5", ngayCachHomNay(-30), ngayCachHomNay(-16))),
        "tao phieu qua han cho doc gia 222");
    CHECK(!thucHienMuon(dl, taoPhieu("PM8", "222222222", "S6", muonHomQua, henMai)),
        "doc gia con sach qua han bi chan muon");

    // Tra sach
    CHECK(!traSach(dl, "PM1", ngayCachHomNay(3)), "tra sach trong tuong lai bi chan");
    CHECK(traSach(dl, "PM1", ngayCachHomNay(0)), "tra dung han thanh cong");
    CHECK(dl.sach.timThongTin("S1")->soLuong == 2, "tra xong kho tang 1");
    CHECK(!traSach(dl, "PM1", ngayCachHomNay(0)), "tra lai phieu da tra bi chan");

    // Tra tre va tinh phat
    CHECK(thucHienMuon(dl, taoPhieu("PM9", "333333333", "S6", ngayCachHomNay(-10), ngayCachHomNay(-2))),
        "muon cho phieu tra tre");
    CHECK(traSach(dl, "PM9", ngayCachHomNay(0)), "tra tre thanh cong");
    CHECK(soNgayQuaHan(ngayCachHomNay(-2), ngayCachHomNay(0)) == 2, "tre 2 ngay");
    CHECK(tinhTienPhat(2) == 2 * TIEN_PHAT_MOI_NGAY, "phat 2 ngay");
}

// ------------------------------------------------------------
// Ham thuan tuy (khong can DuLieu)
// ------------------------------------------------------------
static void testHamPhu() {
    CHECK(!laNgayHopLe("29/02/2026"), "2026 khong nhuan, 29/02 khong hop le");
    CHECK(laNgayHopLe("29/02/2028"), "2028 nhuan, 29/02 hop le");
    CHECK(!laNgayHopLe("31/04/2026"), "thang 4 co 30 ngay, 31/04 khong hop le");
    CHECK(soNgayQuaHan("01/01/2026", "11/01/2026") == 10, "10 ngay giua hai ngay");
    CHECK(soNgayQuaHan("11/01/2026", "01/01/2026") == 0, "tra som khong bi phat");
    CHECK(tinhTienPhat(0) == 0, "khong tre khong phat");
}

// ------------------------------------------------------------
// Luu file roi doc lai, kiem tra Trie duoc nap lai
// ------------------------------------------------------------
static void testLuuDoc(DuLieu& dl) {
    CHECK(luuTatCa(dl), "luu tat ca thanh cong");

    DuLieu dl2;
    docTatCa(dl2);

    CHECK(dl2.sach.kiemTraISBN("S1"), "doc lai sach");
    CHECK(dl2.phieuMuon.soLuong == dl.phieuMuon.soLuong, "doc lai so phieu muon");
    CHECK(dl2.giaoDich.soLuong == dl.giaoDich.soLuong, "doc lai so giao dich");
    CHECK(dl2.sach.timTheoTienTo("sach s").size() == dl.sach.timTheoTienTo("sach s").size(),
        "Trie duoc nap lai dung sau khi doc file");
}

int main() {
    stringstream nhatKy;
    streambuf* goc = cout.rdbuf(nhatKy.rdbuf());

    DuLieu dl;
    testMuonTra(dl);
    testHamPhu();
    testLuuDoc(dl);

    cout.rdbuf(goc);
    cout << "Test tich hop: " << soPass << " dat, " << soFail << " loi\n";
    return soFail == 0 ? 0 : 1;
}