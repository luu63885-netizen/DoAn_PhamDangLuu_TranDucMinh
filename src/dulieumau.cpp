#include "../include/thuvien.h"

// Cong them soNgay vao ngay d/m/y, tra ve dd/mm/yyyy.
static string congNgay(int d, int m, int y, int soNgay) {
    tm t = {};
    t.tm_mday = d + soNgay;
    t.tm_mon = m - 1;
    t.tm_year = y - 1900;
    t.tm_hour = 12;
    t.tm_isdst = -1;
    mktime(&t);

    char buf[32];
    snprintf(buf, sizeof(buf), "%02d/%02d/%04d",
        t.tm_mday, t.tm_mon + 1, t.tm_year + 1900);
    return buf;
}

void taoDuLieuMau(DuLieu& dl) {
    cout << "\n===== TAO DU LIEU MAU =====" << endl;

    // ---- 50 SACH ----
    const char* theLoai[] = {
        "Cong nghe thong tin", "Kinh te", "Van hoc", "Lich su",
        "Khoa hoc", "Tam ly", "Thieu nhi", "Ky nang song"
    };
    const char* tenSachMau[] = {
        "Lap trinh C++", "Cau truc du lieu", "Giai thuat", "Co so du lieu",
        "Mang may tinh", "He dieu hanh", "Tri tue nhan tao", "Hoc may",
        "Kinh te vi mo", "Kinh te vi mo", "Quan tri hoc", "Marketing can ban",
        "Tieu thuyet 1", "Tieu thuyet 2", "Tho ca", "Truyen ngan",
        "Lich su Viet Nam", "Lich su the gioi", "Van minh co dai", "Khao co hoc",
        "Vat ly luong tu", "Hoa hoc huu co", "Sinh hoc phan tu", "Toan roi rac",
        "Tam ly hoc toi pham", "Tam ly tre em", "Tri lieu tam ly", "Phan tich hanh vi",
        "Doraemon tap 1", "Conan tap 1", "Songoku tap 1", "Shin tap 1",
        "7 thoi quen hieu qua", "Dam nghi lon", "Ky nang giao tiep", "Quan ly thoi gian",
        "Triet hoc Mac-Lenin", "Kinh te chinh tri", "Phap luat dai cuong", "Lich su Dang",
        "Tieng Anh giao tiep", "Tieng Nhat N5", "Tieng Trung HSK1", "Tieng Han so cap",
        "Nau an", "The thao", "Am nhac", "My thuat", "Du lich", "Nhiep anh"
    };

    int soSachThem = 0;
    for (int i = 0; i < 50; i++) {
        Sach s;
        char isbnBuf[32];
        snprintf(isbnBuf, sizeof(isbnBuf), "ISBN%04d", i + 1);
        s.ISBN = isbnBuf;
        s.tenSach = tenSachMau[i];
        s.tacGia = "Tac gia " + to_string(i + 1);
        s.theLoai = theLoai[i % 8];
        s.namXuatBan = 2000 + (i % 25);
        s.soLuong = 5 + (i % 10);
        if (!dl.sach.kiemTraISBN(s.ISBN)) {
            dl.sach.themSach(s);
            soSachThem++;
        }
    }
    cout << "  + Da them " << soSachThem << " sach" << endl;

    // ---- 25 DOC GIA ----
    const char* ho[] = {
        "Nguyen", "Tran", "Le", "Pham", "Hoang", "Vu", "Dang", "Bui", "Ngo", "Do",
        "Dinh", "Ly", "Mai", "Truong", "Phan", "Cao", "Vo", "Duong", "Huynh", "Lam",
        "Truong", "Phung", "Ngo", "Nguyen", "Tran"
    };
    const char* dem[] = {
        "Van", "Thi", "Van", "Thi", "Van", "Thi", "Van", "Thi", "Van", "Thi",
        "Van", "Thi", "Van", "Thi", "Van", "Thi", "Van", "Thi", "Van", "Thi",
        "Van", "Thi", "Van", "Thi", "Van"
    };
    const char* ten[] = {
        "An", "Binh", "Chi", "Dung", "Em", "Phuong", "Giang", "Hoa", "Hung", "Lan",
        "Minh", "Ngoc", "Phuc", "Quynh", "Son", "Trang", "Tuan", "Uyen", "Vinh", "Xuan",
        "Yen", "Zin", "Mai", "Long", "Khanh"
    };

    int soDocGiaThem = 0;
    for (int i = 0; i < 25; i++) {
        docGia dg;
        char cmndBuf[16];
        snprintf(cmndBuf, sizeof(cmndBuf), "%09d", 123456789 + i);
        dg.CMND = cmndBuf;
        dg.hoten = string(ho[i]) + " " + dem[i] + " " + ten[i];
        dg.email = "user" + to_string(i + 1) + "@gmail.com";
        char sdtBuf[16];
        snprintf(sdtBuf, sizeof(sdtBuf), "09%08d", 10000000 + i);
        dg.sdt = sdtBuf;
        dg.loaithe = (i % 3 == 0) ? "VIP" : "Thuong";
        if (themDocGia(dl.docGia, dg)) soDocGiaThem++;
    }
    cout << "  + Da them " << soDocGiaThem << " doc gia" << endl;

    // ---- 30 PHIEU MUON ----
    int soPhieuThem = 0;
    int soPhieuDaTra = 0;
    for (int i = 0; i < 30; i++) {
        Phieumuon pm;
        char maBuf[16];
        snprintf(maBuf, sizeof(maBuf), "PM%04d", i + 1);
        pm.maPhieu = maBuf;

        char cmndBuf[16];
        snprintf(cmndBuf, sizeof(cmndBuf), "%09d", 123456789 + (i % 25));
        pm.CMND = cmndBuf;

        char isbnBuf[16];
        snprintf(isbnBuf, sizeof(isbnBuf), "ISBN%04d", (i % 50) + 1);
        pm.ISBN = isbnBuf;

        if (i < 15) {
            int d = (i % 28) + 1;
            int m = (i % 12) + 1;
            pm.ngayMuon = congNgay(d, m, 2025, 0);
            pm.ngayHentra = congNgay(d, m, 2025, 14);
            pm.daTra = true;
            pm.ngayTra = congNgay(d, m, 2025, 7 + 2 * (i % 8));
        }
        else if (i < 17) {
            pm.ngayMuon = "05/10/2026";
            pm.ngayHentra = "20/10/2026";
            pm.daTra = false;
            pm.ngayTra = "";
        }
        else {
            int d = i - 14;   // i = 15..29 -> d = 1..15 (tranh d = 0)
            pm.ngayMuon = congNgay(d, 11, 2026, 0);
            pm.ngayHentra = congNgay(d, 12, 2026, 0);
            pm.daTra = false;
            pm.ngayTra = "";
        }

        if (themPhieuMuon(dl.phieuMuon, pm)) {
            dl.sach.doiSoLuong(pm.ISBN, -1);

            Giaodich gd;
            gd.maPhieu = pm.maPhieu;
            gd.CMND = pm.CMND;
            gd.ISBN = pm.ISBN;
            gd.ngayGiaoDich = pm.ngayMuon;
            gd.loaiGiaoDich = "MUON";
            themGiaoDich(dl.giaoDich, gd);

            if (pm.daTra) {
                dl.sach.doiSoLuong(pm.ISBN, 1);
                Giaodich gdTra;
                gdTra.maPhieu = pm.maPhieu;
                gdTra.CMND = pm.CMND;
                gdTra.ISBN = pm.ISBN;
                gdTra.ngayGiaoDich = pm.ngayTra;
                gdTra.loaiGiaoDich = "TRA";
                themGiaoDich(dl.giaoDich, gdTra);
                soPhieuDaTra++;
            }
            soPhieuThem++;
        }
    }
    cout << "  + Da them " << soPhieuThem << " phieu muon ("
        << soPhieuDaTra << " da tra, " << (soPhieuThem - soPhieuDaTra) << " chua tra)" << endl;

    // ---- LUU TAT CA RA FILE ----
    luuTatCa(dl);
    cout << "  + Da luu tat ca ra file .dat" << endl;
    cout << "===== HOAN TAT TAO DU LIEU MAU =====" << endl;
}