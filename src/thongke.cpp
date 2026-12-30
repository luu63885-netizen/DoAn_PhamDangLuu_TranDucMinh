#include "../include/thuvien.h"

// ============================================================
// HAM PHU
// ============================================================

// Luot MUON con hieu luc: la giao dich MUON va khong bi huy.
// Phieu bi xoa khi chua tra se co giao dich HUY, luot MUON cua no bi loai.
static bool laLuotMuonHopLe(const MangGiaoDich& m, int i, const vector<bool>& biHuy) {
    return m.data[i].loaiGiaoDich == "MUON" && !biHuy[i];
}

// Sap giam dan theo so luot; cung so luot thi sap tang dan theo khoa (ket qua on dinh)
static bool soSanhLuotMuon(const pair<string, int>& a, const pair<string, int>& b) {
    if (a.second != b.second) return a.second > b.second;
    return a.first < b.first;
}
// Danh dau cac giao dich MUON da bi HUY (khong tinh vao thong ke).
// Moi HUY chi huy MUON gan nhat dung truoc no, chua bi huy truoc do.
vector<bool> danhDauLuotBiHuy(MangGiaoDich& m) {
    vector<bool> biHuy(m.soLuong, false);

    for (int i = 0; i < m.soLuong; i++) {
        if (m.data[i].loaiGiaoDich != "HUY") continue;

        for (int j = i - 1; j >= 0; j--) {
            if (!biHuy[j] &&
                m.data[j].loaiGiaoDich == "MUON" &&
                m.data[j].maPhieu == m.data[i].maPhieu) {
                biHuy[j] = true;
                break;
            }
        }
    }
    return biHuy;
}

// ============================================================
// THONG KE THEO THANG
// ============================================================
void thongKeTheoThang(DuLieu& dl) {
    vector<bool> biHuy = danhDauLuotBiHuy(dl.giaoDich);
    map<pair<int, int>, int> dem;   // khoa (nam, thang): sap xep dung thu tu thoi gian

    for (int i = 0; i < dl.giaoDich.soLuong; i++) {
        if (!laLuotMuonHopLe(dl.giaoDich, i, biHuy)) continue;

        int d, m, y;
        if (sscanf(dl.giaoDich.data[i].ngayGiaoDich.c_str(), "%d/%d/%d", &d, &m, &y) != 3)
            continue;
        if (m < 1 || m > 12) continue;

        dem[make_pair(y, m)]++;
    }

    cout << "\n===== LUOT MUON THEO THANG =====\n";
    if (dem.empty()) {
        cout << "Chua co du lieu!\n";
        return;
    }
    for (map<pair<int, int>, int>::const_iterator it = dem.begin(); it != dem.end(); ++it)
        cout << "Thang " << it->first.second << "/" << it->first.first
        << ": " << it->second << " luot\n";
}

// ============================================================
// THONG KE THEO THE LOAI
// ============================================================
void thongKeTheoTheLoai(DuLieu& dl) {
    vector<bool> biHuy = danhDauLuotBiHuy(dl.giaoDich);
    map<string, int> dem;

    for (int i = 0; i < dl.giaoDich.soLuong; i++) {
        if (!laLuotMuonHopLe(dl.giaoDich, i, biHuy)) continue;

        const Sach* s = dl.sach.timThongTin(dl.giaoDich.data[i].ISBN);
        if (s == NULL) continue;
        dem[s->theLoai]++;
    }

    cout << "\n===== LUOT MUON THEO THE LOAI =====\n";
    if (dem.empty()) {
        cout << "Chua co du lieu!\n";
        return;
    }
    for (map<string, int>::const_iterator it = dem.begin(); it != dem.end(); ++it)
        cout << it->first << ": " << it->second << " luot\n";
}

// ============================================================
// THONG KE THEO DOC GIA (liet ke tat ca doc gia co luot muon)
// ============================================================
void thongKeTheoDocGia(DuLieu& dl) {
    vector<bool> biHuy = danhDauLuotBiHuy(dl.giaoDich);
    map<string, int> dem;

    for (int i = 0; i < dl.giaoDich.soLuong; i++) {
        if (laLuotMuonHopLe(dl.giaoDich, i, biHuy))
            dem[dl.giaoDich.data[i].CMND]++;
    }

    vector<pair<string, int> > ds(dem.begin(), dem.end());
    sort(ds.begin(), ds.end(), soSanhLuotMuon);

    cout << "\n===== LUOT MUON THEO DOC GIA =====\n";
    if (ds.empty()) {
        cout << "Chua co du lieu!\n";
        return;
    }
    for (size_t i = 0; i < ds.size(); i++) {
        NodeDocGia* dg = timDocGia(dl.docGia, ds[i].first);
        string ten = (dg != NULL) ? dg->data.hoten : "(da xoa)";
        cout << ten << " | CMND: " << ds[i].first
            << " | " << ds[i].second << " luot\n";
    }
}

// ============================================================
// TOP 10 SACH
// ============================================================
void hienThiTop10Sach(DuLieu& dl) {
    vector<bool> biHuy = danhDauLuotBiHuy(dl.giaoDich);
    map<string, int> dem;

    for (int i = 0; i < dl.giaoDich.soLuong; i++) {
        if (laLuotMuonHopLe(dl.giaoDich, i, biHuy))
            dem[dl.giaoDich.data[i].ISBN]++;
    }

    vector<pair<string, int> > ds(dem.begin(), dem.end());
    sort(ds.begin(), ds.end(), soSanhLuotMuon);

    cout << "\n===== TOP 10 SACH DUOC MUON NHIEU NHAT =====\n";
    if (ds.empty()) {
        cout << "Chua co du lieu!\n";
        return;
    }

    int n = min((int)ds.size(), 10);
    for (int i = 0; i < n; i++) {
        const Sach* s = dl.sach.timThongTin(ds[i].first);
        string ten = (s != NULL) ? s->tenSach : "(da xoa)";
        cout << i + 1 << ". " << ten
            << " | ISBN: " << ds[i].first
            << " | Luot muon: " << ds[i].second << "\n";
    }
}

// ============================================================
// TOP 10 DOC GIA
// ============================================================
void hienThiTop10DocGia(DuLieu& dl) {
    vector<bool> biHuy = danhDauLuotBiHuy(dl.giaoDich);
    map<string, int> dem;

    for (int i = 0; i < dl.giaoDich.soLuong; i++) {
        if (laLuotMuonHopLe(dl.giaoDich, i, biHuy))
            dem[dl.giaoDich.data[i].CMND]++;
    }

    vector<pair<string, int> > ds(dem.begin(), dem.end());
    sort(ds.begin(), ds.end(), soSanhLuotMuon);

    cout << "\n===== TOP 10 DOC GIA MUON NHIEU NHAT =====\n";
    if (ds.empty()) {
        cout << "Chua co du lieu!\n";
        return;
    }

    int n = min((int)ds.size(), 10);
    for (int i = 0; i < n; i++) {
        NodeDocGia* dg = timDocGia(dl.docGia, ds[i].first);
        string ten = (dg != NULL) ? dg->data.hoten : "(da xoa)";
        cout << i + 1 << ". " << ten
            << " | CMND: " << ds[i].first
            << " | Luot muon: " << ds[i].second << "\n";
    }
}

// ============================================================
// XUAT BAO CAO
// ============================================================
void xuatBaoCaoRaFile(DuLieu& dl, const string& tenFile) {
    ofstream f(tenFile.c_str());
    if (!f.is_open()) {
        cout << "Khong mo duoc file " << tenFile << "!\n";
        return;
    }

    vector<bool> biHuy = danhDauLuotBiHuy(dl.giaoDich);
    map<pair<int, int>, int> demThang;
    map<string, int> demLoai;
    map<string, int> demDocGia;

    for (int i = 0; i < dl.giaoDich.soLuong; i++) {
        if (!laLuotMuonHopLe(dl.giaoDich, i, biHuy)) continue;

        const Giaodich& g = dl.giaoDich.data[i];
        demDocGia[g.CMND]++;

        int d, m, y;
        if (sscanf(g.ngayGiaoDich.c_str(), "%d/%d/%d", &d, &m, &y) == 3 && m >= 1 && m <= 12) {
            demThang[make_pair(y, m)]++;
        }

        const Sach* s = dl.sach.timThongTin(g.ISBN);
        if (s != NULL) demLoai[s->theLoai]++;
    }

    f << "========== BAO CAO THU VIEN ==========\n\n";

    f << "--- Luot muon theo thang ---\n";
    for (map<pair<int, int>, int>::const_iterator it = demThang.begin(); it != demThang.end(); ++it)
        f << "Thang " << it->first.second << "/" << it->first.first
        << ": " << it->second << "\n";

    f << "\n--- Luot muon theo the loai ---\n";
    for (map<string, int>::const_iterator it = demLoai.begin(); it != demLoai.end(); ++it)
        f << it->first << ": " << it->second << "\n";

    f << "\n--- Luot muon theo doc gia ---\n";
    for (map<string, int>::const_iterator it = demDocGia.begin(); it != demDocGia.end(); ++it) {
        NodeDocGia* dg = timDocGia(dl.docGia, it->first);
        f << (dg != NULL ? dg->data.hoten : string("(da xoa)"))
            << " (CMND " << it->first << "): " << it->second << "\n";
    }

    f << "\nTong so phieu muon: " << dl.phieuMuon.soLuong << "\n";
    f << "Tong so giao dich: " << dl.giaoDich.soLuong << "\n";

    f.close();
    cout << "Da xuat bao cao ra file " << tenFile << ".\n";
}