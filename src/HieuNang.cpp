#include "../include/thuvien.h"
#include <sstream>

// ============================================================
// BST KHONG CAN BANG theo ISBN, chi dung de so sanh voi AVL
// ============================================================
struct NodeBSTThuong {
    string khoa;
    NodeBSTThuong* trai;
    NodeBSTThuong* phai;
};

// Ban lap (khong de quy): cay suy bien co the sau 5000 tang, de quy se tran stack
static NodeBSTThuong* themBSTThuong(NodeBSTThuong* goc, const string& khoa) {
    NodeBSTThuong** cur = &goc;
    while (*cur != NULL) {
        if (khoa < (*cur)->khoa)      cur = &(*cur)->trai;
        else if (khoa > (*cur)->khoa) cur = &(*cur)->phai;
        else return goc;               // trung khoa: bo qua
    }
    NodeBSTThuong* moi = new NodeBSTThuong;
    moi->khoa = khoa;
    moi->trai = NULL;
    moi->phai = NULL;
    *cur = moi;
    return goc;
}

static bool timBSTThuong(const NodeBSTThuong* p, const string& khoa) {
    while (p != NULL) {
        if (khoa == p->khoa) return true;
        p = (khoa < p->khoa) ? p->trai : p->phai;
    }
    return false;
}

// Giai phong bang stack tu tao (khong de quy)
static void giaiPhongBSTThuong(NodeBSTThuong* goc) {
    vector<NodeBSTThuong*> ngan;
    if (goc != NULL) ngan.push_back(goc);
    while (!ngan.empty()) {
        NodeBSTThuong* p = ngan.back();
        ngan.pop_back();
        if (p->trai != NULL) ngan.push_back(p->trai);
        if (p->phai != NULL) ngan.push_back(p->phai);
        delete p;
    }
}

// Du lieu mau: ten "lap trinh 12", "cau truc 3", ...
static string tenMau(int i) {
    static const char* tu1[] = { "lap", "cau", "giai", "mang", "co", "he", "tri", "hoc", "toan", "vat" };
    static const char* tu2[] = { "trinh", "truc", "thuat", "may", "so", "dieu", "tue", "hoc", "roi", "ly" };
    char buf[64];
    snprintf(buf, sizeof(buf), "%s %s %d", tu1[i % 10], tu2[(i / 10) % 10], i);
    return buf;
}

static string isbnMau(int i) {
    char buf[32];
    snprintf(buf, sizeof(buf), "ISBN%06d", i);
    return buf;
}

// Dem so sach co tien to ten bang cach duyet toan bo (tim thuong)
static size_t demTuyenTinh(const vector<Sach>& ds, const string& tienTo) {
    string tt = khoaSoSanh(tienTo);
    size_t dem = 0;
    for (size_t i = 0; i < ds.size(); i++) {
        string k = khoaSoSanh(ds[i].tenSach);
        if (k.compare(0, tt.size(), tt) == 0) dem++;
    }
    return dem;
}

// ============================================================
// 1. AVL vs BST khong can bang (khoa ISBN, them theo thu tu tang dan)
// ============================================================
static void soSanhAVLvsBST() {
    const int cacN[] = { 500, 1000, 2000, 5000 };
    const int SO_LAN_LAP = 50;

    printf("\n===== AVL vs BST khong can bang (khoa ISBN, them theo thu tu tang dan) =====\n");
    printf("(thoi gian trung binh 1 lan tim, don vi: micro giay)\n");
    printf("BST khong can bang suy bien thanh danh sach lien ket, nen n duoc gioi han o 5000.\n\n");
    printf("      n |     AVL | BST khong can bang | BST cham hon (lan)\n");
    printf("--------+---------+--------------------+-------------------\n");

    for (int lan = 0; lan < 4; lan++) {
        int n = cacN[lan];
        QuanLySach ql;
        NodeBSTThuong* bst = NULL;
        vector<string> khoa(n);

        // Chan thong bao cua themSach de khong in hang nghin dong
        stringstream nhatKy;
        streambuf* goc = cout.rdbuf(nhatKy.rdbuf());
        for (int i = 0; i < n; i++) {
            Sach s;
            s.ISBN = isbnMau(i);
            s.tenSach = tenMau(i);
            s.tacGia = "Tac gia";
            s.theLoai = "Cong nghe thong tin";
            s.namXuatBan = 2020;
            s.soLuong = 1;
            ql.themSach(s);
            bst = themBSTThuong(bst, s.ISBN);
            khoa[i] = s.ISBN;
        }
        cout.rdbuf(goc);

        // Do thoi gian tim AVL
        clock_t t0 = clock();
        volatile long demTim = 0;   // volatile: tranh compiler bo vong lap do
        for (int lap = 0; lap < SO_LAN_LAP; lap++)
            for (int i = 0; i < n; i++)
                if (ql.timThongTin(khoa[i]) != NULL) demTim++;
        double usAVL = (double)(clock() - t0) * 1e6 / CLOCKS_PER_SEC / (SO_LAN_LAP * n);

        // Do thoi gian tim BST khong can bang
        t0 = clock();
        for (int lap = 0; lap < SO_LAN_LAP; lap++)
            for (int i = 0; i < n; i++)
                if (timBSTThuong(bst, khoa[i])) demTim = demTim + 1;
        double usBST = (double)(clock() - t0) * 1e6 / CLOCKS_PER_SEC / (SO_LAN_LAP * n);

        printf("%7d | %7.3f | %18.3f | %.1f\n",
            n, usAVL, usBST, usAVL > 0 ? usBST / usAVL : 0.0);

        giaiPhongBSTThuong(bst);
    }
}

// ============================================================
// 2. Trie vs tim thuong (tim theo tien to ten sach)
// ============================================================
static void soSanhTrieVsTimThuong() {
    const int cacN[] = { 1000, 5000, 20000 };
    const string tienTo[] = { "lap", "cau", "giai", "mang", "co" };
    const int SO_TIEN_TO = 5;
    const int SO_LAN_TRIE = 500;
    const int SO_LAN_TUYEN_TINH = 20;

    printf("\n===== Trie vs tim thuong (tim theo tien to ten sach) =====\n");
    printf("(thoi gian trung binh 1 truy van, don vi: micro giay)\n\n");
    printf("      n |    Trie | Tim thuong | Tim thuong cham hon (lan)\n");
    printf("--------+---------+------------+--------------------------\n");

    for (int lan = 0; lan < 3; lan++) {
        int n = cacN[lan];
        vector<Sach> ds;
        Trie trie;
        for (int i = 0; i < n; i++) {
            Sach s;
            s.ISBN = isbnMau(i);
            s.tenSach = tenMau(i);
            ds.push_back(s);
            trie.them(khoaSoSanh(s.tenSach), s.ISBN);
        }

        // Kiem tra hai cach cho cung ket qua truoc khi do thoi gian
        bool khop = true;
        for (int p = 0; p < SO_TIEN_TO; p++) {
            if (trie.timTheoTienTo(khoaSoSanh(tienTo[p])).size() != demTuyenTinh(ds, tienTo[p]))
                khop = false;
        }
        if (!khop) printf("CANH BAO: ket qua Trie khong khop tim thuong voi n = %d\n", n);

        long tong = 0;
        clock_t t0 = clock();
        for (int q = 0; q < SO_LAN_TRIE; q++)
            tong += (long)trie.timTheoTienTo(khoaSoSanh(tienTo[q % SO_TIEN_TO])).size();
        double usTrie = (double)(clock() - t0) * 1e6 / CLOCKS_PER_SEC / SO_LAN_TRIE;

        t0 = clock();
        for (int q = 0; q < SO_LAN_TUYEN_TINH; q++)
            tong += (long)demTuyenTinh(ds, tienTo[q % SO_TIEN_TO]);
        double usTuyenTinh = (double)(clock() - t0) * 1e6 / CLOCKS_PER_SEC / SO_LAN_TUYEN_TINH;

        printf("%7d | %7.1f | %10.1f | %.1f\n",
            n, usTrie, usTuyenTinh, usTrie > 0 ? usTuyenTinh / usTrie : 0.0);
    }
}

// ============================================================
//                  Ham goi tu menu chinh
// ============================================================
void doHieuNang() {
    soSanhAVLvsBST();
    soSanhTrieVsTimThuong();
    soSanhHashVaTuanTu();
    cout << "Ket qua tren may co the khac nhau. Nen chay nhieu lan va lay trung binh cho bao cao.\n";
}