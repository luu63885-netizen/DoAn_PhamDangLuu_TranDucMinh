// Kiem thu tu dong cho tuan 3-7 (khong ghi file, khong dung DuLieu)
#include "../include/thuvien.h"
#include <sstream>

static int soLoi = 0;
static int soKiemTra = 0;

// Loi duoc in ra cerr de khong bi TatCout che
#define CHECK(dk)                                                       \
    do {                                                                \
        soKiemTra++;                                                    \
        if (!(dk)) {                                                    \
            soLoi++;                                                    \
            cerr << "  FAIL dong " << __LINE__ << ": " #dk "\n";        \
        }                                                               \
    } while (0)

// Tam chan cout (cac ham AVL/BST in thong bao) de output test gon
struct TatCout {
    ostringstream bo;
    streambuf* goc;
    TatCout() { goc = cout.rdbuf(bo.rdbuf()); }
    ~TatCout() { cout.rdbuf(goc); }
};

static Sach taoSach(const string& isbn, const string& ten, const string& theLoai) {
    Sach s;
    s.ISBN = isbn;
    s.tenSach = ten;
    s.tacGia = "Tac gia test";
    s.theLoai = theLoai;
    s.namXuatBan = 2020;
    s.soLuong = 3;
    return s;
}

// ------------------------------------------------------------
// Tuan 3: AVL (theo ISBN) + BST (theo ten)
// ------------------------------------------------------------
static void testAVL() {
    cout << "[Tuan 3] AVL / BST\n";
    TatCout yen;
    QuanLySach ql;

    // Chen tang dan -> nhieu lan xoay cay de can bang
    for (int i = 1; i <= 100; i++) {
        char isbn[16];
        snprintf(isbn, sizeof isbn, "ISBN%04d", i);
        ql.themSach(taoSach(isbn, "Sach " + to_string(i), "Van hoc"));
    }

    vector<Sach> ds;
    ql.layDanhSach(ds);
    CHECK(ds.size() == 100);

    bool tangDan = true;
    for (size_t i = 1; i < ds.size(); i++)
        if (ds[i - 1].ISBN >= ds[i].ISBN) tangDan = false;
    CHECK(tangDan);

    // Trung ISBN phai bi tu choi
    ql.themSach(taoSach("ISBN0001", "Trung", "Van hoc"));
    ql.layDanhSach(ds);
    CHECK(ds.size() == 100);

    // Xoa va tim
    ql.xoaSach("ISBN0050");
    CHECK(!ql.kiemTraISBN("ISBN0050"));
    CHECK(ql.kiemTraISBN("ISBN0051"));
    ql.layDanhSach(ds);
    CHECK(ds.size() == 99);

    // Sua: BST cung phai cap nhat theo ten moi
    CHECK(ql.suaSach("ISBN0010", taoSach("ISBN0010", "Ten moi", "Kinh te")));
    const Sach* s = ql.timThongTin("ISBN0010");
    CHECK(s != NULL && s->tenSach == "Ten moi");

    // Duyet theo ten (BST) khong duoc lam mat node
    ql.inTheoTen();
    ql.inTheoISBN();
}

// ------------------------------------------------------------
// Tuan 4: Bang bam separate chaining theo CMND
// ------------------------------------------------------------
static void testHash() {
    cout << "[Tuan 4] Bang bam (separate chaining)\n";
    HashTable ht;
    khoiTaoHashTable(ht);

    // 2000 phan tu > 1009 bucket -> chac chan co va cham
    for (int i = 0; i < 2000; i++) {
        docGia dg;
        dg.CMND = to_string(100000000 + i);
        dg.hoten = "Doc gia " + to_string(i);
        CHECK(themDocGia(ht, dg));
    }

    docGia trung;
    trung.CMND = "100000000";
    trung.hoten = "Trung";
    CHECK(!themDocGia(ht, trung));

    CHECK(timDocGia(ht, "100001234") != NULL);
    CHECK(timDocGia(ht, "999999999") == NULL);

    CHECK(xoaDocGia(ht, "100001234"));
    CHECK(timDocGia(ht, "100001234") == NULL);
    CHECK(!xoaDocGia(ht, "100001234"));

    giaiPhongHashTable(ht);
}

// ------------------------------------------------------------
// Tuan 5: Danh sach lien ket (phieu muon) + mang dong (giao dich)
// ------------------------------------------------------------
static void testDanhSachVaMang() {
    cout << "[Tuan 5] Danh sach lien ket va mang dong\n";

    DanhSachPhieuMuon ds;
    khoiTaoDSPhieuMuon(ds);

    Phieumuon pm;
    pm.maPhieu = "PM0001";
    pm.CMND = "123456789";
    pm.ISBN = "ISBN0001";
    pm.ngayMuon = "01/01/2026";
    pm.ngayHentra = "15/01/2026";

    CHECK(themPhieuMuon(ds, pm));
    CHECK(!themPhieuMuon(ds, pm));          // trung ma phieu
    CHECK(ds.soLuong == 1);
    CHECK(timPhieuMuon(ds, "PM0001") != NULL);
    CHECK(xoaPhieuMuon(ds, "PM0001"));
    CHECK(ds.soLuong == 0 && ds.head == NULL && ds.tail == NULL);
    giaiPhongDSPhieuMuon(ds);

    MangGiaoDich m;
    khoiTaoMangGD(m);
    for (int i = 0; i < 10; i++) {          // vuot suc chua ban dau (4) -> cap phat lai
        Giaodich g;
        g.maPhieu = to_string(i);
        g.loaiGiaoDich = "MUON";
        themGiaoDich(m, g);
    }
    CHECK(m.soLuong == 10);
    CHECK(m.sucChua >= 10);
    CHECK(m.data[9].maPhieu == "9");
    giaiPhongMangGD(m);
}

// ------------------------------------------------------------
// Tuan 6: Ngay thang, tien phat, gioi han muon
// ------------------------------------------------------------
static void testMuonTra() {
    cout << "[Tuan 6] Ngay, tien phat, gioi han muon\n";

    CHECK(soNgayQuaHan("01/01/2026", "05/01/2026") == 4);
    CHECK(soNgayQuaHan("01/01/2026", "01/01/2026") == 0);
    CHECK(soNgayQuaHan("05/01/2026", "01/01/2026") == 0);

    CHECK(tinhTienPhat(4) == 4 * TIEN_PHAT_MOI_NGAY);
    CHECK(tinhTienPhat(0) == 0);

    CHECK(gioiHanMuon("VIP") == GIOI_HAN_MUON_VIP);
    CHECK(gioiHanMuon("Thuong") == GIOI_HAN_MUON_THUONG);

    CHECK(laNgayHopLe("29/02/2024"));       // nam nhuan
    CHECK(!laNgayHopLe("29/02/2026"));
}

// ------------------------------------------------------------
// Tuan 7: Do thi (danh sach ke) + BFS/DFS
// ------------------------------------------------------------
static void testDoThi() {
    cout << "[Tuan 7] Do thi goi y (BFS/DFS)\n";

    // Sach 0, 1, 3 cung "Kinh te"; sach 2 thuoc "Van hoc"
    vector<Sach> ds;
    ds.push_back(taoSach("A1", "x", "Kinh te"));
    ds.push_back(taoSach("A2", "y", "Kinh te"));
    ds.push_back(taoSach("A3", "z", "Van hoc"));
    ds.push_back(taoSach("A4", "w", "Kinh te"));

    DoThi g;
    khoiTaoDoThi(g);
    xayDungDoThi(g, ds);

    int b = timDinhSach(g, "A1");
    CHECK(b == 0);
    CHECK(timDinhSach(g, "KHONG_CO") == -1);

    // BFS: thu tu dinh phu thuoc danh sach ke nen sap xep truoc khi so sanh
    vector<int> kq;
    bfsGoiY(g, b, 10, kq);
    sort(kq.begin(), kq.end());
    CHECK(kq.size() == 2);
    CHECK(kq.size() == 2 && kq[0] == 1 && kq[1] == 3);

    // DFS cung phai tim duoc 2 sach cung the loai
    vector<int> kqDfs;
    dfsGoiY(g, b, 10, kqDfs);
    sort(kqDfs.begin(), kqDfs.end());
    CHECK(kqDfs.size() == 2 && kqDfs[0] == 1 && kqDfs[1] == 3);

    // Gioi han so luong goi y
    vector<int> mot;
    bfsGoiY(g, b, 1, mot);
    CHECK(mot.size() == 1);

    giaiPhongDoThi(g);
}
// ------------------------------------------------------------
// Tuan 7: Loai bo luot muon da huy khoi thong ke
// ------------------------------------------------------------
static void testThongKeHuy() {
    cout << "[Tuan 7] Loai luot muon bi huy\n";

    MangGiaoDich m;
    khoiTaoMangGD(m);

    Giaodich g;
    g.maPhieu = "PM1"; g.loaiGiaoDich = "MUON"; themGiaoDich(m, g);  // 0
    g.maPhieu = "PM2"; g.loaiGiaoDich = "MUON"; themGiaoDich(m, g);  // 1
    g.maPhieu = "PM1"; g.loaiGiaoDich = "HUY";  themGiaoDich(m, g);  // 2

    vector<bool> bh = danhDauLuotBiHuy(m);
    CHECK(bh.size() == 3);
    CHECK(bh[0] && !bh[1] && !bh[2]);

    // Tai su dung ma phieu: MUON moi khong bi huy theo HUY cu
    g.maPhieu = "PM1"; g.loaiGiaoDich = "MUON"; themGiaoDich(m, g);  // 3
    bh = danhDauLuotBiHuy(m);
    CHECK(bh.size() == 4);
    CHECK(bh[0] && !bh[3]);

    giaiPhongMangGD(m);
}
int main() {
    testAVL();
    testHash();
    testDanhSachVaMang();
    testMuonTra();
    testDoThi();
    testThongKeHuy();

    cout << "\n=== Ket qua: " << (soKiemTra - soLoi) << "/" << soKiemTra
        << " kiem tra dat ===\n";
    return soLoi == 0 ? 0 : 1;
}