#include "../include/thuvien.h"

// ============================================================
// KHOI TAO / HUY
// ============================================================

QuanLySach::QuanLySach() {
    rootAVL = NULL;
    rootBST = NULL;
}

QuanLySach::~QuanLySach() {
    xoaHet();
}

// ============================================================
// THEM / XOA / SUA / TIM
// ============================================================

void QuanLySach::themSach(Sach s) {
    if (timAVL(rootAVL, s.ISBN) != NULL) {
        cout << "ISBN da ton tai!\n";
        return;
    }
    rootAVL = themAVL(rootAVL, s);
    rootBST = themBST(rootBST, s);
    trieTen.them(khoaSoSanh(s.tenSach), s.ISBN);
    cout << "Them sach thanh cong!\n";
}

void QuanLySach::xoaSach(string ISBN) {
    NodeAVL* p = timAVL(rootAVL, ISBN);
    if (p == NULL) {
        cout << "Khong tim thay sach!\n";
        return;
    }
    Sach s = p->data;
    rootAVL = xoaAVL(rootAVL, ISBN);
    rootBST = xoaBST(rootBST, s);
    trieTen.xoa(khoaSoSanh(s.tenSach), s.ISBN);
    cout << "Xoa sach thanh cong!\n";
}

bool QuanLySach::suaSach(string ISBN, const Sach& moi) {
    NodeAVL* p = timAVL(rootAVL, ISBN);
    if (p == NULL) return false;

    Sach cu = p->data;
    rootBST = xoaBST(rootBST, cu);                   // xoa node BST theo ten cu
    trieTen.xoa(khoaSoSanh(cu.tenSach), ISBN);       // bo ten cu khoi Trie
    p->data = moi;
    p->data.ISBN = ISBN;                             // giu nguyen ISBN
    rootBST = themBST(rootBST, p->data);
    trieTen.them(khoaSoSanh(p->data.tenSach), ISBN); // them ten moi vao Trie
    return true;
}

void QuanLySach::timSach(string ISBN) {
    NodeAVL* p = timAVL(rootAVL, ISBN);
    if (p == NULL) {
        cout << "Khong tim thay sach!\n";
        return;
    }
    cout << "ISBN: " << p->data.ISBN
        << " | Ten: " << p->data.tenSach
        << " | Tac gia: " << p->data.tacGia
        << " | The loai: " << p->data.theLoai
        << " | Nam XB: " << p->data.namXuatBan
        << " | So luong: " << p->data.soLuong << "\n";
}

bool QuanLySach::kiemTraISBN(string ISBN) {
    return timAVL(rootAVL, ISBN) != NULL;
}

const Sach* QuanLySach::timThongTin(const string& ISBN) {
    NodeAVL* p = timAVL(rootAVL, ISBN);
    if (p == NULL) return NULL;
    return &p->data;
}

bool QuanLySach::doiSoLuong(string ISBN, int delta) {
    NodeAVL* p = timAVL(rootAVL, ISBN);
    if (p == NULL) return false;

    int moi = p->data.soLuong + delta;
    if (moi < 0) return false;
    p->data.soLuong = moi;

    // Dong bo node BST: xoa va them lai
    Sach s = p->data;
    rootBST = xoaBST(rootBST, s);
    rootBST = themBST(rootBST, s);
    return true;
}

// Tim sach theo tien to ten, dung Trie. Ket qua sap theo ISBN.
vector<Sach> QuanLySach::timTheoTienTo(const string& tienTo) {
    vector<string> isbns = trieTen.timTheoTienTo(khoaSoSanh(tienTo));
    sort(isbns.begin(), isbns.end());

    vector<Sach> ketQua;
    for (size_t i = 0; i < isbns.size(); i++) {
        const Sach* s = timThongTin(isbns[i]);
        if (s != NULL) ketQua.push_back(*s);
    }
    return ketQua;
}

// ============================================================
// LAY DANH SACH / IN
// ============================================================

void QuanLySach::thuThapAVL(NodeAVL* p, vector<Sach>& ds) {
    if (p == NULL) return;
    thuThapAVL(p->left, ds);
    ds.push_back(p->data);
    thuThapAVL(p->right, ds);
}

void QuanLySach::layDanhSach(vector<Sach>& ds) {
    ds.clear();
    thuThapAVL(rootAVL, ds);
}

void QuanLySach::inTheoISBN() {
    if (rootAVL == NULL) {
        cout << "Danh sach sach rong!\n";
        return;
    }
    cout << "ISBN\tTen\tTac gia\tThe loai\tNam\tSo luong\n";
    duyetISBN(rootAVL);
}

void QuanLySach::inTheoTen() {
    if (rootBST == NULL) {
        cout << "Danh sach sach rong!\n";
        return;
    }
    cout << "Ten\tISBN\tTac gia\tThe loai\tNam\tSo luong\n";
    duyetTen(rootBST);
}