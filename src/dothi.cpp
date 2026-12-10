#include "../include/thuvien.h"
#include <algorithm>

// Khoi tao do thi
void khoiTaoDoThi(DoThi& g) {
    g.dinh = NULL;
    g.soDinh = 0;
    g.soSach = 0;
}

// Giai phong do thi
void giaiPhongDoThi(DoThi& g) {
    if (g.dinh != NULL) {
        for (int i = 0; i < g.soDinh; i++) {
            NodeKe* p = g.dinh[i].ke;

            while (p != NULL) {
                NodeKe* xoa = p;
                p = p->next;
                delete xoa;
            }
        }

        delete[] g.dinh;
    }

    khoiTaoDoThi(g);
}

// Them canh giua hai dinh
static void themCanh(DoThi& g, int u, int v) {
    NodeKe* a = new NodeKe;
    a->dinh = v;
    a->next = g.dinh[u].ke;
    g.dinh[u].ke = a;

    NodeKe* b = new NodeKe;
    b->dinh = u;
    b->next = g.dinh[v].ke;
    g.dinh[v].ke = b;
}

// Xay dung do thi tu danh sach sach
void xayDungDoThi(DoThi& g, const vector<Sach>& ds) {
    giaiPhongDoThi(g);

    int n = (int)ds.size();

    if (n == 0)
        return;

    g.dinh = new DinhDoThi[2 * n];
    g.soSach = n;
    g.soDinh = n;

    // Tao cac dinh sach
    for (int i = 0; i < n; i++) {
        g.dinh[i].ten = ds[i].ISBN;
        g.dinh[i].khoa = "";
        g.dinh[i].laSach = true;
        g.dinh[i].ke = NULL;
    }

    // Tao dinh the loai va noi cac sach cung the loai
    for (int i = 0; i < n; i++) {
        string theLoai = chuanHoaTheLoai(ds[i].theLoai);
        int dinhTheLoai = -1;

        for (int j = n; j < g.soDinh; j++) {
            if (g.dinh[j].khoa == theLoai) {
                dinhTheLoai = j;
                break;
            }
        }

        if (dinhTheLoai == -1) {
            dinhTheLoai = g.soDinh;

            g.dinh[dinhTheLoai].ten = ds[i].theLoai;
            g.dinh[dinhTheLoai].khoa = theLoai;
            g.dinh[dinhTheLoai].laSach = false;
            g.dinh[dinhTheLoai].ke = NULL;

            g.soDinh++;
        }

        themCanh(g, i, dinhTheLoai);
    }
}

// Tim vi tri dinh sach theo ISBN
int timDinhSach(const DoThi& g, const string& ISBN) {
    for (int i = 0; i < g.soSach; i++) {
        if (g.dinh[i].ten == ISBN)
            return i;
    }

    return -1;
}

// BFS - Duyet do thi theo chieu rong
void bfsGoiY(const DoThi& g, int batDau,
    int toiDa, vector<int>& ketQua) {

    ketQua.clear();

    if (batDau < 0 || batDau >= g.soSach || toiDa <= 0)
        return;

    vector<bool> daTham(g.soDinh, false);
    vector<int> hangDoi;

    int dau = 0;

    hangDoi.push_back(batDau);
    daTham[batDau] = true;

    while (dau < (int)hangDoi.size() &&
        (int)ketQua.size() < toiDa) {

        int u = hangDoi[dau++];

        if (u != batDau && u < g.soSach)
            ketQua.push_back(u);

        NodeKe* p = g.dinh[u].ke;

        while (p != NULL) {
            int v = p->dinh;

            if (!daTham[v]) {
                daTham[v] = true;
                hangDoi.push_back(v);
            }

            p = p->next;
        }
    }
}

// DFS - Duyet do thi theo chieu sau
static void duyetDFS(const DoThi& g, int u,
    int batDau, int toiDa,
    vector<bool>& daTham, vector<int>& ketQua) {

    daTham[u] = true;

    if (u != batDau && u < g.soSach) {
        ketQua.push_back(u);

        if ((int)ketQua.size() >= toiDa)
            return;
    }

    NodeKe* p = g.dinh[u].ke;

    while (p != NULL && (int)ketQua.size() < toiDa) {
        int v = p->dinh;

        if (!daTham[v]) {
            duyetDFS(g, v, batDau, toiDa,
                daTham, ketQua);
        }

        p = p->next;
    }
}

// Goi DFS
void dfsGoiY(const DoThi& g, int batDau,
    int toiDa, vector<int>& ketQua) {

    ketQua.clear();

    if (batDau < 0 || batDau >= g.soSach || toiDa <= 0)
        return;

    vector<bool> daTham(g.soDinh, false);

    duyetDFS(g, batDau, batDau, toiDa,
        daTham, ketQua);
}

// Goi y sach cung the loai
void goiYSachCungTheLoai(DuLieu& dl,
    const string& ISBN, int toiDa, bool dungBFS) {

    vector<Sach> dsSach;

    dl.sach.layDanhSach(dsSach);

    DoThi g;
    khoiTaoDoThi(g);

    xayDungDoThi(g, dsSach);

    int batDau = timDinhSach(g, ISBN);

    if (batDau == -1) {
        cout << "Khong tim thay sach!" << endl;
        giaiPhongDoThi(g);
        return;
    }

    vector<int> ketQua;

    if (dungBFS)
        bfsGoiY(g, batDau, toiDa, ketQua);
    else
        dfsGoiY(g, batDau, toiDa, ketQua);

    cout << "\n===== GOI Y SACH CUNG THE LOAI - "
        << (dungBFS ? "BFS" : "DFS")
        << " =====\n";

    cout << "Sach dang chon: "
        << dsSach[batDau].tenSach << endl;

    if (ketQua.empty()) {
        cout << "Khong co sach cung the loai!" << endl;
    }
    else {
        for (size_t i = 0; i < ketQua.size(); i++) {
            const Sach& s = dsSach[ketQua[i]];

            cout << i + 1 << ". " << s.tenSach
                << " | Tac gia: " << s.tacGia
                << " | The loai: " << s.theLoai
                << " | ISBN: " << s.ISBN
                << " | So luong: " << s.soLuong
                << endl;
        }
    }

    giaiPhongDoThi(g);
}

// Kiem tra phieu da bi huy chua
static bool phieuDaBiHuy(MangGiaoDich& m,
    const string& maPhieu) {

    for (int i = 0; i < m.soLuong; i++) {
        if (m.data[i].maPhieu == maPhieu &&
            m.data[i].loaiGiaoDich == "HUY")
            return true;
    }

    return false;
}

// Kiem tra gia tri da co trong danh sach chua
static bool daCoTrongDanhSach(
    const vector<string>& ds, const string& giaTri) {

    for (size_t i = 0; i < ds.size(); i++) {
        if (ds[i] == giaTri)
            return true;
    }

    return false;
}

// So sanh diem goi y
static bool soSanhDiem(
    const pair<string, int>& a,
    const pair<string, int>& b) {

    if (a.second != b.second)
        return a.second > b.second;

    return a.first < b.first;
}

// Goi y sach dua tren lich su muon
void goiYTheoLichSuMuon(DuLieu& dl,
    const string& ISBN, int toiDa) {

    if (dl.sach.timThongTin(ISBN) == NULL) {
        cout << "Khong tim thay sach!" << endl;
        return;
    }

    if (toiDa <= 0)
        return;

    vector<string> docGiaDaMuon;

    // Tim doc gia da muon sach dang chon
    for (int i = 0; i < dl.giaoDich.soLuong; i++) {
        Giaodich& gd = dl.giaoDich.data[i];

        if (gd.loaiGiaoDich == "MUON" &&
            gd.ISBN == ISBN &&
            !phieuDaBiHuy(dl.giaoDich, gd.maPhieu) &&
            !daCoTrongDanhSach(docGiaDaMuon, gd.CMND)) {

            docGiaDaMuon.push_back(gd.CMND);
        }
    }

    map<string, int> diem;

    // Dem sach ma nhung doc gia nay da muon
    for (size_t i = 0; i < docGiaDaMuon.size(); i++) {
        vector<string> sachDaTinh;

        for (int j = 0; j < dl.giaoDich.soLuong; j++) {
            Giaodich& gd = dl.giaoDich.data[j];

            if (gd.CMND == docGiaDaMuon[i] &&
                gd.loaiGiaoDich == "MUON" &&
                gd.ISBN != ISBN &&
                !phieuDaBiHuy(dl.giaoDich, gd.maPhieu) &&
                !daCoTrongDanhSach(sachDaTinh, gd.ISBN)) {

                sachDaTinh.push_back(gd.ISBN);
                diem[gd.ISBN]++;
            }
        }
    }

    vector<pair<string, int> > ketQua;

    map<string, int>::iterator it;

    for (it = diem.begin(); it != diem.end(); ++it)
        ketQua.push_back(*it);

    sort(ketQua.begin(), ketQua.end(), soSanhDiem);

    cout << "\n===== GOI Y SACH THEO LICH SU MUON =====\n";

    if (ketQua.empty()) {
        cout << "Chua co du lich su lien quan de goi y!" << endl;
        return;
    }

    int dem = 0;

    for (size_t i = 0;
        i < ketQua.size() && dem < toiDa; i++) {

        const Sach* s = dl.sach.timThongTin(ketQua[i].first);

        if (s == NULL)
            continue;

        dem++;

        cout << dem << ". " << s->tenSach
            << " | ISBN: " << s->ISBN
            << " | So doc gia cung muon: "
            << ketQua[i].second << endl;
    }
}
