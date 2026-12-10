// tests/test_trie.cpp - Kiem thu Trie va khoaSoSanh - tuan 8/9
#include "../include/thuvien.h"
#include <sstream>

static int soPass = 0;
static int soFail = 0;

#define CHECK(dieuKien, moTa) do { \
    if (dieuKien) soPass++; \
    else { soFail++; cerr << "[FAIL] " << moTa << " (dong " << __LINE__ << ")\n"; } \
} while (0)

static Sach taoSach(const string& isbn, const string& ten) {
    Sach s;
    s.ISBN = isbn;
    s.tenSach = ten;
    s.tacGia = "TG";
    s.theLoai = "Cong nghe thong tin";
    s.namXuatBan = 2020;
    s.soLuong = 1;
    return s;
}

static void testKhoaSoSanh() {
    CHECK(khoaSoSanh("Lập Trình") == "lap trinh", "bo dau va doi thuong");
    CHECK(khoaSoSanh("ĐẠI SỐ") == "dai so", "chu Dong hoa");
    CHECK(khoaSoSanh("Abc") == "abc", "ASCII doi thuong");
    CHECK(khoaSoSanh("") == "", "chuoi rong");
}

static void testTrieCoBan() {
    Trie t;
    t.them("lap trinh c", "ISBN1");
    t.them("lap trinh c", "ISBN2");     // hai sach cung ten
    t.them("cau truc", "ISBN3");
    t.them("lap", "ISBN4");

    CHECK(t.timTheoTienTo("lap").size() == 3, "tien to 'lap' co 3 ket qua");
    CHECK(t.timTheoTienTo("cau").size() == 1, "tien to 'cau' co 1 ket qua");
    CHECK(t.timTheoTienTo("xyz").empty(), "tien to khong ton tai tra rong");
    CHECK(t.timTheoTienTo("").size() == 4, "tien to rong tra tat ca");
    CHECK(t.timTheoTienTo("lap trinh c").size() == 2, "khoa day du tra dung 2 ket qua");
}

static void testTrieXoa() {
    Trie t;
    t.them("lap trinh c", "ISBN1");
    t.them("lap trinh c", "ISBN2");
    t.them("lap", "ISBN4");

    t.xoa("lap trinh c", "ISBN1");
    CHECK(t.timTheoTienTo("lap").size() == 2, "sau khi xoa ISBN1 con 2 ket qua");

    t.xoa("khong co", "ISBNX");          // khong ton tai, khong crash
    CHECK(t.timTheoTienTo("lap").size() == 2, "xoa khoa khong ton tai khong anh huong");

    t.xoa("lap", "ISBN4");
    CHECK(t.timTheoTienTo("lap").size() == 1, "xoa khoa ket thuc o nut trung gian");

    t.xoaHet();
    CHECK(t.timTheoTienTo("").empty(), "xoaHet lam rong Trie");
}

static void testQuanLySachVoiTrie() {
    QuanLySach ql;
    ql.themSach(taoSach("ISBN1", "Lập trình C++"));
    ql.themSach(taoSach("ISBN2", "Lập trình Python"));
    ql.themSach(taoSach("ISBN3", "Cấu trúc dữ liệu"));
    ql.themSach(taoSach("ISBN4", "Đại số"));

    CHECK(ql.timTheoTienTo("lap").size() == 2, "tim 'lap' co dau tra 2 sach");
    CHECK(ql.timTheoTienTo("LAP TRINH").size() == 2, "tim khong phan biet hoa thuong");
    CHECK(ql.timTheoTienTo("dai").size() == 1, "tim 'dai' khong dau tra 'Đại số'");

    ql.xoaSach("ISBN1");
    CHECK(ql.timTheoTienTo("lap").size() == 1, "xoa sach xong Trie cung cap nhat");

    ql.suaSach("ISBN2", taoSach("ISBN2", "Toán cao cấp"));
    CHECK(ql.timTheoTienTo("lap").empty(), "sua ten xong ten cu khong con trong Trie");
    CHECK(ql.timTheoTienTo("toan").size() == 1, "sua ten xong ten moi co trong Trie");
}

int main() {
    stringstream nhatKy;
    streambuf* goc = cout.rdbuf(nhatKy.rdbuf());

    testKhoaSoSanh();
    testTrieCoBan();
    testTrieXoa();
    testQuanLySachVoiTrie();

    cout.rdbuf(goc);
    cout << "Test Trie: " << soPass << " dat, " << soFail << " loi\n";
    return soFail == 0 ? 0 : 1;
}