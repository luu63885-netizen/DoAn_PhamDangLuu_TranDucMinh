// tests/test_sach.cpp - Kiem thu quan ly sach (AVL + BST) - tuan 3
#include "../include/thuvien.h"
#include <sstream>

static int soPass = 0;
static int soFail = 0;

#define CHECK(dieuKien, moTa) do { \
    if (dieuKien) soPass++; \
    else { soFail++; cerr << "[FAIL] " << moTa << " (dong " << __LINE__ << ")\n"; } \
} while (0)

static Sach taoSach(const string& isbn, const string& ten, int soLuong = 3) {
    Sach s;
    s.ISBN = isbn;
    s.tenSach = ten;
    s.tacGia = "Tac gia test";
    s.theLoai = "Cong nghe thong tin";
    s.namXuatBan = 2020;
    s.soLuong = soLuong;
    return s;
}

// Lay danh sach ten theo thu tu duyet BST (cot dau tien cua inTheoTen)
static vector<string> layThuTuTen(QuanLySach& ql) {
    stringstream bo;
    streambuf* cu = cout.rdbuf(bo.rdbuf());
    ql.inTheoTen();
    cout.rdbuf(cu);

    vector<string> ten;
    string dong;
    getline(bo, dong);  // bo dong tieu de (hoac thong bao rong)
    while (getline(bo, dong)) {
        size_t tab = dong.find('\t');
        ten.push_back(dong.substr(0, tab));
    }
    return ten;
}

// Noi cac phan tu bang dau phay de so sanh
static string noi(const vector<string>& v) {
    string kq;
    for (size_t i = 0; i < v.size(); i++) {
        if (i > 0) kq += ",";
        kq += v[i];
    }
    return kq;
}

// ---------- Them / tim / xoa ----------
static void testThemTimXoa() {
    QuanLySach ql;
    ql.themSach(taoSach("ISBN-001", "Lap trinh C++"));
    CHECK(ql.kiemTraISBN("ISBN-001"), "Them sach roi phai tim thay ISBN");
    CHECK(!ql.kiemTraISBN("ISBN-999"), "ISBN khong ton tai phai tra ve false");

    ql.themSach(taoSach("ISBN-001", "Ten khac"));   // trung ISBN
    vector<Sach> ds;
    ql.layDanhSach(ds);
    CHECK(ds.size() == 1, "Them trung ISBN khong duoc tao node moi");
    const Sach* s = ql.timThongTin("ISBN-001");
    CHECK(s != NULL && s->tenSach == "Lap trinh C++", "Them trung ISBN khong duoc ghi de du lieu cu");

    CHECK(ql.timThongTin("ISBN-999") == NULL, "timThongTin ISBN khong ton tai phai tra NULL");

    ql.xoaSach("ISBN-999");   // khong ton tai, khong duoc crash
    ql.xoaSach("ISBN-001");
    CHECK(!ql.kiemTraISBN("ISBN-001"), "Sau khi xoa khong con tim thay");

    ds.clear();
    ql.layDanhSach(ds);
    CHECK(ds.empty(), "Danh sach phai rong sau khi xoa het");
}

// ---------- AVL voi nhieu phan tu ----------
static void testAVLNhieuPhanTu() {
    QuanLySach ql;
    const int N = 1000;
    char buf[32];

    // 397 va 1000 nguyen to cung nhau => (i*397)%1000 la hoan vi cua 0..999
    for (int i = 0; i < N; i++) {
        snprintf(buf, sizeof(buf), "ISBN%04d", (i * 397) % N);
        ql.themSach(taoSach(buf, "Sach " + to_string(i)));
    }

    vector<Sach> ds;
    ql.layDanhSach(ds);
    CHECK((int)ds.size() == N, "AVL phai luu du 1000 sach");

    bool sapXep = true;
    for (size_t i = 1; i < ds.size(); i++)
        if (!(ds[i - 1].ISBN < ds[i].ISBN)) sapXep = false;
    CHECK(sapXep, "Duyet AVL phai ra ISBN tang dan");

    // Xoa tat ca ISBN chan
    for (int i = 0; i < N; i += 2) {
        snprintf(buf, sizeof(buf), "ISBN%04d", i);
        ql.xoaSach(buf);
    }

    ds.clear();
    ql.layDanhSach(ds);
    CHECK((int)ds.size() == N / 2, "Sau khi xoa 500 sach chan con 500 sach");

    bool toanLe = true;
    for (size_t i = 0; i < ds.size(); i++) {
        int so = atoi(ds[i].ISBN.c_str() + 4);
        if (so % 2 == 0) toanLe = false;
    }
    CHECK(toanLe, "Chi con lai ISBN le");

    sapXep = true;
    for (size_t i = 1; i < ds.size(); i++)
        if (!(ds[i - 1].ISBN < ds[i].ISBN)) sapXep = false;
    CHECK(sapXep, "Sau khi xoa, AVL van tang dan theo ISBN");
}

// ---------- So luong ----------
static void testDoiSoLuong() {
    QuanLySach ql;
    ql.themSach(taoSach("ISBN-010", "Mang may tinh", 3));

    CHECK(ql.doiSoLuong("ISBN-010", -1), "Muon 1 cuon phai thanh cong");
    CHECK(ql.timThongTin("ISBN-010")->soLuong == 2, "So luong con 2");
    CHECK(!ql.doiSoLuong("ISBN-010", -5), "Khong duoc giam so luong xuong am");
    CHECK(ql.timThongTin("ISBN-010")->soLuong == 2, "So luong giu nguyen khi that bai");
    CHECK(ql.doiSoLuong("ISBN-010", -2), "Muon het 2 cuon");
    CHECK(ql.timThongTin("ISBN-010")->soLuong == 0, "So luong bang 0");
    CHECK(!ql.doiSoLuong("ISBN-010", -1), "Het sach thi khong muon duoc");
    CHECK(ql.doiSoLuong("ISBN-010", 1), "Tra sach phai tang so luong");
    CHECK(!ql.doiSoLuong("ISBN-XXX", 1), "ISBN khong ton tai tra ve false");
    CHECK(noi(layThuTuTen(ql)) == "Mang may tinh", "BST van con node sau khi doi so luong");
}

// ---------- Sua va BST ----------
static void testSuaSachVaBST() {
    QuanLySach ql;
    ql.themSach(taoSach("ISBN-A", "an"));
    ql.themSach(taoSach("ISBN-B", "bao"));
    ql.themSach(taoSach("ISBN-C", "cong"));
    ql.themSach(taoSach("ISBN-D", "dung"));
    CHECK(noi(layThuTuTen(ql)) == "an,bao,cong,dung", "BST in theo ten phai tang dan");

    CHECK(ql.suaSach("ISBN-A", taoSach("ISBN-X", "zeta")), "Sua sach ton tai phai thanh cong");
    CHECK(ql.timThongTin("ISBN-A") != NULL && ql.timThongTin("ISBN-A")->tenSach == "zeta",
        "Sua sach phai cap nhat ten");
    CHECK(ql.timThongTin("ISBN-X") == NULL, "Sua sach khong duoc doi ISBN");
    CHECK(noi(layThuTuTen(ql)) == "bao,cong,dung,zeta", "Sua ten phai cap nhat thu tu BST");

    CHECK(!ql.suaSach("ISBN-KHONG-CO", taoSach("ISBN-KHONG-CO", "x")),
        "Sua sach khong ton tai phai tra ve false");

    ql.xoaSach("ISBN-C");
    CHECK(noi(layThuTuTen(ql)) == "bao,dung,zeta", "Xoa sach phai xoa khoi BST");
}

int chayTestSach() {
    // Tat log cua chuong trinh (themSach in thong bao) de ket qua test de doc
    streambuf* goc = cout.rdbuf();
    stringstream nhatKy;
    cout.rdbuf(nhatKy.rdbuf());

    testThemTimXoa();
    testAVLNhieuPhanTu();
    testDoiSoLuong();
    testSuaSachVaBST();

    cout.rdbuf(goc);
    cout << "Test quan ly sach: " << soPass << " dat, " << soFail << " loi\n";
    return soFail == 0 ? 0 : 1;
}