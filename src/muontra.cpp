#include "../include/thuvien.h"
#include <ctime>
#include <cstdio>

// ============================================================
// XU LY NGAY THANG
// ============================================================

static bool tachNgay(const string& ngay, tm& ketQua) {
    int ngaySo, thangSo, namSo;
    if (sscanf(ngay.c_str(), "%d/%d/%d", &ngaySo, &thangSo, &namSo) != 3)
        return false;

    ketQua = {};
    ketQua.tm_mday = ngaySo;
    ketQua.tm_mon = thangSo - 1;
    ketQua.tm_year = namSo - 1900;
    ketQua.tm_hour = 12;
    ketQua.tm_isdst = -1;

    time_t thoiGian = mktime(&ketQua);
    if (thoiGian == (time_t)-1) return false;

    tm* ngayChuan = localtime(&thoiGian);
    if (ngayChuan == NULL) return false;

    return ngayChuan->tm_mday == ngaySo &&
        ngayChuan->tm_mon == thangSo - 1 &&
        ngayChuan->tm_year == namSo - 1900;
}

string homNay() {
    time_t bayGio = time(NULL);
    tm* ngay = localtime(&bayGio);
    char chuoiNgay[20];
    if (ngay == NULL) return "";
    strftime(chuoiNgay, sizeof(chuoiNgay), "%d/%m/%Y", ngay);
    return chuoiNgay;
}

long ngayThanhSo(const string& ngay) {
    tm t = {};
    if (!tachNgay(ngay, t)) return -1;
    return (t.tm_year + 1900) * 10000L + (t.tm_mon + 1) * 100 + t.tm_mday;
}

long soNgayQuaHan(const string& ngayHenTra, const string& ngayTra) {
    tm ngayHen = {}, ngayThucTra = {};
    if (!tachNgay(ngayHenTra, ngayHen) || !tachNgay(ngayTra, ngayThucTra))
        return 0;

    time_t mocHen = mktime(&ngayHen);
    time_t mocTra = mktime(&ngayThucTra);
    if (mocTra <= mocHen) return 0;

    return (long)(difftime(mocTra, mocHen) / 86400 + 0.5);
}

long tinhTienPhat(long soNgay) {
    if (soNgay <= 0) return 0;
    return soNgay * TIEN_PHAT_MOI_NGAY;
}

long tienPhatPhieu(const Phieumuon& pm) {
    if (!pm.daTra) return 0;
    return tinhTienPhat(soNgayQuaHan(pm.ngayHentra, pm.ngayTra));
}

// ============================================================
// GIOI HAN VA DEM
// ============================================================

int gioiHanMuon(const string& loaiThe) {
    if (chuanHoaTheLoai(loaiThe) == "vip") return GIOI_HAN_MUON_VIP;
    return GIOI_HAN_MUON_THUONG;
}

int demPhieuChuaTra(DanhSachPhieuMuon& ds, const string& CMND) {
    int dem = 0;
    for (NodePhieumuon* p = ds.head; p != NULL; p = p->next) {
        if (p->data.CMND == CMND && !p->data.daTra) dem++;
    }
    return dem;
}

// ============================================================
// KIEM TRA DIEU KIEN MUON
// ============================================================

// Rang buoc chi phu thuoc doc gia: gioi han so cuon va sach qua han
bool kiemTraDocGiaDuocMuon(DuLieu& dl, const string& CMND, string& lyDo) {
    lyDo = "";

    NodeDocGia* docGia = timDocGia(dl.docGia, CMND);
    if (docGia == NULL) {
        lyDo = "Khong tim thay doc gia!";
        return false;
    }
    if (demPhieuChuaTra(dl.phieuMuon, CMND) >= gioiHanMuon(docGia->data.loaithe)) {
        lyDo = "Doc gia da dat gioi han muon sach!";
        return false;
    }
    for (NodePhieumuon* p = dl.phieuMuon.head; p != NULL; p = p->next) {
        if (p->data.CMND == CMND && !p->data.daTra &&
            soNgayQuaHan(p->data.ngayHentra, homNay()) > 0) {
            lyDo = "Doc gia con sach qua han chua tra!";
            return false;
        }
    }
    return true;
}

bool kiemTraDieuKienMuon(DuLieu& dl, const Phieumuon& pm, string& lyDo) {
    lyDo = "";

    if (pm.maPhieu.empty() || pm.CMND.empty() || pm.ISBN.empty()) {
        lyDo = "Thong tin phieu muon chua day du!";
        return false;
    }
    if (timPhieuMuon(dl.phieuMuon, pm.maPhieu) != NULL) {
        lyDo = "Ma phieu da ton tai!";
        return false;
    }

    if (timDocGia(dl.docGia, pm.CMND) == NULL) {
        lyDo = "Khong tim thay doc gia!";
        return false;
    }

    const Sach* sach = dl.sach.timThongTin(pm.ISBN);
    if (sach == NULL) {
        lyDo = "Khong tim thay sach!";
        return false;
    }
    if (sach->soLuong <= 0) {
        lyDo = "Sach da duoc muon het!";
        return false;
    }

    if (!laNgayHopLe(pm.ngayMuon) || !laNgayHopLe(pm.ngayHentra)) {
        lyDo = "Ngay muon hoac ngay hen tra khong hop le!";
        return false;
    }
    if (ngayThanhSo(pm.ngayHentra) < ngayThanhSo(pm.ngayMuon)) {
        lyDo = "Ngay hen tra phai sau ngay muon!";
        return false;
    }
    if (ngayThanhSo(pm.ngayMuon) > ngayThanhSo(homNay())) {
        lyDo = "Ngay muon khong duoc o tuong lai!";
        return false;
    }

    if (!kiemTraDocGiaDuocMuon(dl, pm.CMND, lyDo)) return false;

    for (NodePhieumuon* p = dl.phieuMuon.head; p != NULL; p = p->next) {
        if (p->data.CMND == pm.CMND && !p->data.daTra && p->data.ISBN == pm.ISBN) {
            lyDo = "Doc gia dang muon sach nay!";
            return false;
        }
    }
    return true;
}

// ============================================================
// THUC HIEN MUON
// ============================================================

bool thucHienMuon(DuLieu& dl, const Phieumuon& pm) {
    string lyDo;
    if (!kiemTraDieuKienMuon(dl, pm, lyDo)) {
        cout << "Khong the muon sach: " << lyDo << endl;
        return false;
    }

    if (!dl.sach.doiSoLuong(pm.ISBN, -1)) {
        cout << "Khong cap nhat duoc so luong sach!" << endl;
        return false;
    }
    if (!themPhieuMuon(dl.phieuMuon, pm)) {
        dl.sach.doiSoLuong(pm.ISBN, 1);
        cout << "Khong them duoc phieu muon!" << endl;
        return false;
    }

    Giaodich gd;
    gd.maPhieu = pm.maPhieu;
    gd.CMND = pm.CMND;
    gd.ISBN = pm.ISBN;
    gd.ngayGiaoDich = pm.ngayMuon;
    gd.loaiGiaoDich = "MUON";
    themGiaoDich(dl.giaoDich, gd);

    luuTatCa(dl);
    cout << "Lap phieu muon thanh cong!" << endl;
    return true;
}

// ============================================================
// THUC HIEN TRA
// ============================================================

bool traSach(DuLieu& dl, const string& maPhieu, const string& ngayTra) {
    NodePhieumuon* p = timPhieuMuon(dl.phieuMuon, maPhieu);
    if (p == NULL) {
        cout << "Khong tim thay phieu muon!\n";
        return false;
    }
    if (p->data.daTra) {
        cout << "Phieu nay da duoc tra truoc do!\n";
        return false;
    }
    if (!laNgayHopLe(ngayTra)) {
        cout << "Ngay tra khong hop le!\n";
        return false;
    }
    if (ngayThanhSo(ngayTra) < ngayThanhSo(p->data.ngayMuon)) {
        cout << "Ngay tra phai sau ngay muon!\n";
        return false;
    }
    // MOI: khong cho ghi ngay tra o tuong lai
    if (ngayThanhSo(ngayTra) > ngayThanhSo(homNay())) {
        cout << "Ngay tra khong duoc o tuong lai!\n";
        return false;
    }

    long soNgayTre = soNgayQuaHan(p->data.ngayHentra, ngayTra);
    long tienPhat = tinhTienPhat(soNgayTre);

    p->data.daTra = true;
    p->data.ngayTra = ngayTra;

    dl.sach.doiSoLuong(p->data.ISBN, 1);

    Giaodich gd;
    gd.maPhieu = p->data.maPhieu;
    gd.CMND = p->data.CMND;
    gd.ISBN = p->data.ISBN;
    gd.ngayGiaoDich = ngayTra;
    gd.loaiGiaoDich = "TRA";
    themGiaoDich(dl.giaoDich, gd);

    luuTatCa(dl);

    cout << "Tra sach thanh cong!\n";
    if (soNgayTre > 0)
        cout << "Qua han " << soNgayTre << " ngay. Tien phat: " << tienPhat << " VND\n";
    else
        cout << "Tra dung han, khong phat.\n";
    return true;
}

// ============================================================
// TIM PHIEU MUON THEO CMND
// ============================================================

// Duyet danh sach lien ket, O(n) voi n la so phieu muon.
// Van liet ke phieu cu neu doc gia da bi xoa.
void hienThiPhieuTheoCMND(DuLieu& dl, const string& CMND) {
    NodeDocGia* dg = timDocGia(dl.docGia, CMND);
    if (dg != NULL) {
        cout << "Doc gia: " << dg->data.hoten
            << " | The: " << dg->data.loaithe
            << " | Dang muon: " << demPhieuChuaTra(dl.phieuMuon, CMND)
            << "/" << gioiHanMuon(dg->data.loaithe) << " cuon\n";
    }
    else {
        cout << "Khong co doc gia nao mang CMND nay.\n";
    }

    string hn = homNay();
    int dem = 0;
    for (NodePhieumuon* p = dl.phieuMuon.head; p != NULL; p = p->next) {
        const Phieumuon& pm = p->data;
        if (pm.CMND != CMND) continue;

        const Sach* s = dl.sach.timThongTin(pm.ISBN);
        inMotPhieuMuon(pm);
        cout << "    Sach: " << (s != NULL ? s->tenSach : string("(da xoa)"));

        long soNgay = pm.daTra ? 0 : soNgayQuaHan(pm.ngayHentra, hn);
        if (soNgay > 0)
            cout << " | QUA HAN " << soNgay << " ngay, phat du kien: "
            << tinhTienPhat(soNgay) << " VND";
        else if (tienPhatPhieu(pm) > 0)
            cout << " | Tien phat khi tra: " << tienPhatPhieu(pm) << " VND";
        cout << "\n";
        dem++;
    }

    if (dem == 0) cout << "Chua co phieu muon nao.\n";
    else cout << "Tong: " << dem << " phieu.\n";
}

// ============================================================
// MUON LAI SACH DA TRA (giu nguyen ma phieu, doc gia, sach)
// Phieu cu duoc thay bang phieu moi; lich su giao dich van giu ca 2 luot.
// ============================================================

bool muonLaiSach(DuLieu& dl, const string& maPhieu, const string& ngayMuon, const string& ngayHentra) {
    NodePhieumuon* p = timPhieuMuon(dl.phieuMuon, maPhieu);
    if (p == NULL || !p->data.daTra) {
        cout << "Chi muon lai duoc phieu da tra!\n";
        return false;
    }
    if (laNgayHopLe(ngayMuon) && ngayThanhSo(ngayMuon) < ngayThanhSo(p->data.ngayTra)) {
        cout << "Ngay muon lai khong duoc truoc ngay tra!\n";
        return false;
    }

    Phieumuon cu = p->data;
    Phieumuon moi = cu;
    moi.ngayMuon = ngayMuon;
    moi.ngayHentra = ngayHentra;
    moi.ngayTra = "";
    moi.daTra = false;

    // Bo phieu cu de thucHienMuon khong bao trung ma; that bai thi tra lai
    xoaPhieuMuon(dl.phieuMuon, maPhieu);
    if (!thucHienMuon(dl, moi)) {
        themPhieuMuon(dl.phieuMuon, cu);
        return false;
    }
    return true;
}

// ============================================================
// HIEN THI QUA HAN
// ============================================================

void hienThiQuaHan(DuLieu& dl) {
    string hn = homNay();
    long mocHomNay = ngayThanhSo(hn);
    int dem = 0;

    cout << "\n===== PHIEU QUA HAN =====\n";
    for (NodePhieumuon* p = dl.phieuMuon.head; p != NULL; p = p->next) {
        if (p->data.daTra) continue;

        long mocHen = ngayThanhSo(p->data.ngayHentra);
        if (mocHen < 0 || mocHen >= mocHomNay) continue;

        long soNgay = soNgayQuaHan(p->data.ngayHentra, hn);
        cout << "Phieu: " << p->data.maPhieu
            << " | CMND: " << p->data.CMND
            << " | ISBN: " << p->data.ISBN
            << " | Han tra: " << p->data.ngayHentra
            << " | Tre: " << soNgay << " ngay"
            << " | Phat du kien: " << tinhTienPhat(soNgay) << " VND\n";
        dem++;
    }

    if (dem == 0) cout << "Khong co phieu qua han.\n";
    else cout << "Tong: " << dem << " phieu qua han.\n";
}