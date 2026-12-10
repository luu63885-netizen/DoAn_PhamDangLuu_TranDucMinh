// tests/test_docgia.cpp - Kiem thu quan ly doc gia (Hash Table, separate chaining) - tuan 4
#include "../include/thuvien.h"
#include <sstream>

static int soPass = 0;
static int soFail = 0;

#define CHECK(dieuKien, moTa) do { \
    if (dieuKien) soPass++; \
    else { soFail++; cerr << "[FAIL] " << moTa << " (dong " << __LINE__ << ")\n"; } \
} while (0)

static docGia taoDocGia(const string& cmnd, const string& ten) {
    docGia dg;
    dg.CMND = cmnd;
    dg.hoten = ten;
    dg.email = "a@b.com";
    dg.sdt = "0901234567";
    dg.loaithe = "Thuong";
    return dg;
}

static string cmndCua(int i) {
    char buf[16];
    snprintf(buf, sizeof(buf), "%09d", 100000000 + i);
    return buf;
}

static int demTatCa(HashTable& ht) {
    int dem = 0;
    for (int i = 0; i < KICH_THUOC_BANG_BAM; i++)
        for (NodeDocGia* p = ht.buckets[i]; p != NULL; p = p->next)
            dem++;
    return dem;
}

// ---------- Them / tim / xoa co ban ----------
static void testThemTimXoa() {
    HashTable ht;
    khoiTaoHashTable(ht);

    CHECK(themDocGia(ht, taoDocGia("123456789", "Nguyen Van An")), "Them doc gia moi phai thanh cong");
    CHECK(!themDocGia(ht, taoDocGia("123456789", "Ten khac")), "Them trung CMND phai that bai");

    NodeDocGia* p = timDocGia(ht, "123456789");
    CHECK(p != NULL && p->data.hoten == "Nguyen Van An", "Tim dung CMND phai ra doc gia cu");
    CHECK(timDocGia(ht, "999999999") == NULL, "CMND khong ton tai phai tra NULL");

    CHECK(!xoaDocGia(ht, "999999999"), "Xoa CMND khong ton tai phai tra false");
    CHECK(xoaDocGia(ht, "123456789"), "Xoa doc gia ton tai phai thanh cong");
    CHECK(timDocGia(ht, "123456789") == NULL, "Sau khi xoa khong tim thay nua");
    CHECK(demTatCa(ht) == 0, "Bang phai rong sau khi xoa het");

    giaiPhongHashTable(ht);
}

// ---------- Sua ----------
static void testSua() {
    HashTable ht;
    khoiTaoHashTable(ht);
    themDocGia(ht, taoDocGia("111111111", "Cu"));

    docGia moi = taoDocGia("111111111", "Moi");
    moi.loaithe = "VIP";
    moi.email = "new@x.com";
    CHECK(suaDocGia(ht, "111111111", moi), "Sua doc gia ton tai phai thanh cong");

    NodeDocGia* p = timDocGia(ht, "111111111");
    CHECK(p != NULL && p->data.hoten == "Moi" && p->data.loaithe == "VIP",
        "Sau khi sua phai cap nhat ho ten va loai the");
    CHECK(!suaDocGia(ht, "000000000", moi), "Sua CMND khong ton tai phai tra false");

    giaiPhongHashTable(ht);
}

// ---------- Nhieu phan tu, va cham (separate chaining) ----------
static void testNhieuDocGiaVaVaCham() {
    HashTable ht;
    khoiTaoHashTable(ht);
    const int N = 5000;   // N lon hon 1009 bucket nen chac chan co va cham

    bool themOK = true;
    for (int i = 0; i < N; i++)
        if (!themDocGia(ht, taoDocGia(cmndCua(i), "Doc gia " + to_string(i))))
            themOK = false;
    CHECK(themOK, "Them 5000 doc gia deu phai thanh cong");
    CHECK(demTatCa(ht) == N, "Tong so node phai la 5000");

    int chuoiDaiNhat = 0;
    for (int i = 0; i < KICH_THUOC_BANG_BAM; i++) {
        int len = 0;
        for (NodeDocGia* p = ht.buckets[i]; p != NULL; p = p->next) len++;
        if (len > chuoiDaiNhat) chuoiDaiNhat = len;
    }
    CHECK(chuoiDaiNhat > 1, "Phai co chuoi dai hon 1 de kiem tra separate chaining");

    bool timDuoc = true;
    for (int i = 0; i < N; i++) {
        NodeDocGia* p = timDocGia(ht, cmndCua(i));
        if (p == NULL || p->data.hoten != "Doc gia " + to_string(i)) timDuoc = false;
    }
    CHECK(timDuoc, "Tim lai ca 5000 doc gia phai ra dung ten");

    // Xoa cac CMND chan
    bool xoaOK = true;
    for (int i = 0; i < N; i += 2)
        if (!xoaDocGia(ht, cmndCua(i))) xoaOK = false;
    CHECK(xoaOK, "Xoa 2500 doc gia o vi tri chan phai thanh cong");
    CHECK(demTatCa(ht) == N / 2, "Sau khi xoa con 2500 node");

    bool dungTrangThai = true;
    for (int i = 0; i < N; i++) {
        bool conTon = timDocGia(ht, cmndCua(i)) != NULL;
        bool phaiCon = (i % 2 == 1);
        if (conTon != phaiCon) dungTrangThai = false;
    }
    CHECK(dungTrangThai, "Chi con lai doc gia o vi tri le, khong bi mat nhau trong chuoi");

    // Them lai doc gia da xoa
    CHECK(themDocGia(ht, taoDocGia(cmndCua(0), "Lai")), "Them lai CMND da xoa phai thanh cong");

    giaiPhongHashTable(ht);
}

// ---------- Ham bam ----------
static void testHamBam() {
    bool hopLe = true;
    for (int i = 0; i < 10000; i++) {
        int b = hamBam(cmndCua(i));
        if (b < 0 || b >= KICH_THUOC_BANG_BAM) hopLe = false;
    }
    CHECK(hopLe, "Chi so bucket phai nam trong [0, KICH_THUOC_BANG_BAM)");
    CHECK(hamBam("123456789") == hamBam("123456789"), "Cung CMND phai cho cung bucket");
}

int chayTestDocGia() {
    // Tat log cua chuong trinh de ket qua test de doc
    streambuf* goc = cout.rdbuf();
    stringstream nhatKy;
    cout.rdbuf(nhatKy.rdbuf());

    testThemTimXoa();
    testSua();
    testNhieuDocGiaVaVaCham();
    testHamBam();

    cout.rdbuf(goc);
    cout << "Test quan ly doc gia: " << soPass << " dat, " << soFail << " loi\n";
    return soFail == 0 ? 0 : 1;
}