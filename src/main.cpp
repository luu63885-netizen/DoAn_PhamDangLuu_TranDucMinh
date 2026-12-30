#include "../include/thuvien.h"
#ifdef _WIN32
#include <direct.h>
#else
#include <sys/stat.h>
#endif

// ============================================================
// TIEN ICH
// ============================================================
static void taoThuMucData() {
#ifdef _WIN32
    _mkdir("data");
#else
    mkdir("data", 0755);
#endif
}

static bool sachConPhieuChuaTra(DanhSachPhieuMuon& ds, const string& isbn) {
    for (NodePhieumuon* p = ds.head; p != NULL; p = p->next) {
        if (!p->data.daTra && p->data.ISBN == isbn) return true;
    }
    return false;
}

// So cuon cua 1 sach dang duoc muon (phieu chua tra)
static int demSachDangMuon(DanhSachPhieuMuon& ds, const string& isbn) {
    int dem = 0;
    for (NodePhieumuon* p = ds.head; p != NULL; p = p->next)
        if (!p->data.daTra && p->data.ISBN == isbn) dem++;
    return dem;
}

static void timTheoTienToVaIn(QuanLySach& ql) {
    string tienTo = nhapChuoi("Nhap tien to ten sach: ");
    if (tienTo.empty()) return;

    vector<Sach> ketQua = ql.timTheoTienTo(tienTo);
    for (size_t i = 0; i < ketQua.size(); i++) {
        cout << ketQua[i].ISBN << " | " << ketQua[i].tenSach
            << " | " << ketQua[i].tacGia
            << " | The loai: " << ketQua[i].theLoai
            << " | SL: " << ketQua[i].soLuong << "\n";
    }
    if (ketQua.empty()) cout << "Khong tim thay sach nao!\n";
    else cout << "Tim thay " << ketQua.size() << " sach.\n";
}

// ============================================================
// 1. QUAN LY SACH
// ============================================================
void xuLyQuanLySach(DuLieu& dl) {
    QuanLySach& ql = dl.sach;
    int chon;

    do {
        menuQuanLySach();
        chon = nhapLuaChon();

        switch (chon) {
        case 1: {
            cout << "\n========== THEM SACH ==========\n";
            Sach s;
            s.ISBN = nhapChuoi("Nhap ISBN: ");
            if (s.ISBN.empty()) break;
            if (ql.kiemTraISBN(s.ISBN)) {
                cout << "ISBN da ton tai!\n";
                break;
            }
            s.tenSach = nhapChuoiKhongRong("Nhap ten sach: ");
            if (s.tenSach.empty()) { cout << "Da huy.\n"; break; }
            s.tacGia = nhapChuoiKhongRong("Nhap tac gia: ");
            if (s.tacGia.empty()) { cout << "Da huy.\n"; break; }
            s.theLoai = nhapChuoiKhongRong("Nhap the loai: ");
            if (s.theLoai.empty()) { cout << "Da huy.\n"; break; }
            s.namXuatBan = nhapSo("Nhap nam xuat ban: ", 1, namHienTai());
            if (s.namXuatBan < 0) { cout << "Da huy.\n"; break; }
            s.soLuong = nhapSo("Nhap so luong: ", 0, 1000000);
            if (s.soLuong < 0) { cout << "Da huy.\n"; break; }

            ql.themSach(s);
            luuSach(dl);
            break;
        }
        case 2: {
            cout << "\n========== XOA SACH ==========\n";
            string isbn = nhapChuoi("Nhap ISBN can xoa: ");
            if (isbn.empty()) break;

            if (sachConPhieuChuaTra(dl.phieuMuon, isbn)) {
                cout << "Khong the xoa: sach dang duoc muon!\n";
                break;
            }
            ql.xoaSach(isbn);
            luuSach(dl);
            break;
        }
        case 3: {
            cout << "\n========== SUA THONG TIN SACH ==========\n";
            string isbn = nhapChuoi("Nhap ISBN can sua: ");
            if (isbn.empty()) break;
            if (!ql.kiemTraISBN(isbn)) {
                cout << "Khong tim thay sach!\n";
                break;
            }

            Sach moi;
            moi.ISBN = isbn;
            moi.tenSach = nhapChuoiKhongRong("Nhap ten sach moi: ");
            if (moi.tenSach.empty()) { cout << "Da huy.\n"; break; }
            moi.tacGia = nhapChuoiKhongRong("Nhap tac gia moi: ");
            if (moi.tacGia.empty()) { cout << "Da huy.\n"; break; }
            moi.theLoai = nhapChuoiKhongRong("Nhap the loai moi: ");
            if (moi.theLoai.empty()) { cout << "Da huy.\n"; break; }
            moi.namXuatBan = nhapSo("Nhap nam xuat ban moi: ", 1, namHienTai());
            if (moi.namXuatBan < 0) { cout << "Da huy.\n"; break; }

            // soLuong trong Sach la so cuon con trong kho. Nhap tong so cuon,
            // tong phai >= so cuon dang muon (tranh kho am va sai so voi phieu muon).
            int dangMuon = demSachDangMuon(dl.phieuMuon, isbn);
            int tong;
            while (true) {
                tong = nhapSo("Nhap tong so luong moi: ", 0, 1000000);
                if (tong < 0 || tong >= dangMuon) break;
                cout << "Tong so luong phai >= " << dangMuon << " (so cuon dang muon)!\n";
            }
            if (tong < 0) { cout << "Da huy.\n"; break; }
            moi.soLuong = tong - dangMuon;

            ql.suaSach(isbn, moi);
            cout << "Sua sach thanh cong!\n";
            luuSach(dl);
            break;
        }
        case 4: {
            cout << "\n========== TIM SACH ==========\n";
            string isbn = nhapChuoi("Nhap ISBN can tim: ");
            if (!isbn.empty()) ql.timSach(isbn);
            break;
        }
        case 5:
            cout << "\n========== TIM THEO TIEN TO TEN ==========\n";
            timTheoTienToVaIn(ql);
            break;
        case 6:
            cout << "\n========== DANH SACH THEO ISBN ==========\n";
            ql.inTheoISBN();
            break;
        case 7:
            cout << "\n========== DANH SACH THEO TEN ==========\n";
            ql.inTheoTen();
            break;
        case 8: {
            cout << "\n========== NHAP SACH TU FILE ==========\n";
            string tenFile = nhapChuoi("Nhap ten file (vd: data/sach_nhap.txt): ");
            if (tenFile.empty()) break;

            ifstream f(tenFile.c_str());
            if (!f.is_open()) {
                cout << "Khong mo duoc file " << tenFile << "!\n";
                break;
            }

            int them = 0, trung = 0, sai = 0;
            while (true) {
                Sach s;
                if (!getline(f, s.ISBN)) break;
                s.ISBN = catKhoangTrang(s.ISBN);
                if (s.ISBN.empty()) continue;

                string tenStr, tgStr, tlStr;
                if (!getline(f, tenStr) ||
                    !getline(f, tgStr) ||
                    !getline(f, tlStr)) {
                    sai++; break;
                }
                // File Windows (CRLF) co the con \r cuoi dong: cat khoang trang
                s.tenSach = catKhoangTrang(tenStr);
                s.tacGia = catKhoangTrang(tgStr);
                s.theLoai = catKhoangTrang(tlStr);

                string namStr, slStr;
                if (!getline(f, namStr) || !getline(f, slStr)) { sai++; break; }

                if (!docSoNguyen(namStr, s.namXuatBan) || !docSoNguyen(slStr, s.soLuong)) {
                    sai++;
                    continue;
                }

                if (s.tenSach.empty() || s.tacGia.empty() || s.theLoai.empty() ||
                    s.namXuatBan < 1 || s.namXuatBan > namHienTai() || s.soLuong < 0) {
                    sai++;
                    continue;
                }
                if (ql.kiemTraISBN(s.ISBN)) { trung++; continue; }

                ql.themSach(s);
                them++;
            }
            f.close();

            cout << "Da them " << them << " sach";
            if (trung > 0) cout << ", bo qua " << trung << " trung ISBN";
            if (sai > 0) cout << ", bo qua " << sai << " ban ghi sai";
            cout << ".\n";

            luuSach(dl);
            break;
        }
        case 9: {
            cout << "\n========== XUAT SACH RA FILE ==========\n";
            string tenFile = nhapChuoi("Nhap ten file (vd: data/sach_xuat.txt): ");
            if (tenFile.empty()) break;

            ofstream f(tenFile.c_str());
            if (!f.is_open()) {
                cout << "Khong mo duoc file " << tenFile << "!\n";
                break;
            }

            vector<Sach> ds;
            ql.layDanhSach(ds);
            for (size_t i = 0; i < ds.size(); i++) {
                f << ds[i].ISBN << "\n"
                    << ds[i].tenSach << "\n"
                    << ds[i].tacGia << "\n"
                    << ds[i].theLoai << "\n"
                    << ds[i].namXuatBan << "\n"
                    << ds[i].soLuong << "\n";
            }
            f.close();
            cout << "Da xuat " << ds.size() << " sach ra " << tenFile << ".\n";
            break;
        }
        case 0:
            break;
        default:
            cout << "Lua chon khong hop le!\n";
        }

    } while (chon != 0);
}

// ============================================================
// 2. QUAN LY DOC GIA
// ============================================================
void xuLyQuanLyDocGia(DuLieu& dl) {
    HashTable& ht = dl.docGia;
    int chon;

    do {
        menuQuanLyDocGia();
        chon = nhapLuaChon();

        switch (chon) {
        case 1: {
            cout << "\n========== THEM DOC GIA ==========\n";
            docGia dg;
            dg.CMND = nhapCMND("Nhap CMND (9 hoac 12 so): ");
            if (dg.CMND.empty()) { cout << "Da huy.\n"; break; }
            if (timDocGia(ht, dg.CMND) != NULL) {
                cout << "CMND da ton tai!\n";
                break;
            }
            dg.hoten = nhapChuoiKhongRong("Nhap ho ten: ");
            if (dg.hoten.empty()) { cout << "Da huy.\n"; break; }
            dg.email = nhapEmail("Nhap email: ");
            if (dg.email.empty()) { cout << "Da huy.\n"; break; }
            dg.sdt = nhapSDT("Nhap so dien thoai: ");
            if (dg.sdt.empty()) { cout << "Da huy.\n"; break; }
            dg.loaithe = nhapLoaiThe("Nhap loai the (Thuong/VIP): ");
            if (dg.loaithe.empty()) { cout << "Da huy.\n"; break; }

            themDocGia(ht, dg);
            cout << "Them doc gia thanh cong!\n";
            luuDocGia(dl);
            break;
        }
        case 2: {
            cout << "\n========== XOA DOC GIA ==========\n";
            string cmnd = nhapCMND("Nhap CMND can xoa: ");
            if (cmnd.empty()) { cout << "Da huy.\n"; break; }
            if (demPhieuChuaTra(dl.phieuMuon, cmnd) > 0) {
                cout << "Khong the xoa: doc gia con sach chua tra!\n";
                break;
            }
            if (xoaDocGia(ht, cmnd)) {
                cout << "Xoa doc gia thanh cong!\n";
                luuDocGia(dl);
            }
            else {
                cout << "Khong tim thay doc gia!\n";
            }
            break;
        }
        case 3: {
            cout << "\n========== SUA DOC GIA ==========\n";
            string cmnd = nhapCMND("Nhap CMND can sua: ");
            if (cmnd.empty()) { cout << "Da huy.\n"; break; }
            if (timDocGia(ht, cmnd) == NULL) {
                cout << "Khong tim thay doc gia!\n";
                break;
            }
            docGia moi;
            moi.hoten = nhapChuoiKhongRong("Nhap ho ten moi: ");
            if (moi.hoten.empty()) { cout << "Da huy.\n"; break; }
            moi.email = nhapEmail("Nhap email moi: ");
            if (moi.email.empty()) { cout << "Da huy.\n"; break; }
            moi.sdt = nhapSDT("Nhap so dien thoai moi: ");
            if (moi.sdt.empty()) { cout << "Da huy.\n"; break; }
            moi.loaithe = nhapLoaiThe("Nhap loai the moi (Thuong/VIP): ");
            if (moi.loaithe.empty()) { cout << "Da huy.\n"; break; }

            suaDocGia(ht, cmnd, moi);
            cout << "Sua doc gia thanh cong!\n";
            luuDocGia(dl);
            break;
        }
        case 4: {
            cout << "\n========== TIM DOC GIA ==========\n";
            string cmnd = nhapCMND("Nhap CMND can tim: ");
            if (cmnd.empty()) { cout << "Da huy.\n"; break; }
            NodeDocGia* p = timDocGia(ht, cmnd);
            if (p == NULL) cout << "Khong tim thay doc gia!\n";
            else { inMotDocGia(p->data); cout << endl; }
            break;
        }
        case 5:
            hienThiDocGia(ht);
            break;
        case 6:
            thongKeDocGia(ht);
            break;
        case 0:
            break;
        default:
            cout << "Lua chon khong hop le!\n";
        }

    } while (chon != 0);
}

// ============================================================
// 3. MUON - TRA SACH
// ============================================================
void xuLyMuonTra(DuLieu& dl) {
    int chon;

    do {
        menuMuonTraSach();
        chon = nhapLuaChon();

        switch (chon) {
        case 1: {
            cout << "\n========== LAP PHIEU MUON ==========\n";
            Phieumuon pm;
            pm.maPhieu = nhapChuoi("Nhap ma phieu: ");
            if (pm.maPhieu.empty()) break;
            if (timPhieuMuon(dl.phieuMuon, pm.maPhieu) != NULL) {
                cout << "Ma phieu da ton tai!\n";
                break;
            }

            pm.CMND = nhapCMND("Nhap CMND doc gia: ");
            if (pm.CMND.empty()) { cout << "Da huy.\n"; break; }
            if (timDocGia(dl.docGia, pm.CMND) == NULL) {
                cout << "Khong tim thay doc gia!\n";
                break;
            }
            // Bao loi som, khong bat nhap het roi moi tu choi
            string lyDo;
            if (!kiemTraDocGiaDuocMuon(dl, pm.CMND, lyDo)) {
                cout << "Khong the muon sach: " << lyDo << "\n";
                break;
            }

            pm.ISBN = nhapChuoi("Nhap ISBN sach: ");
            if (!dl.sach.kiemTraISBN(pm.ISBN)) {
                cout << "Khong tim thay sach!\n";
                break;
            }
            if (dl.sach.timThongTin(pm.ISBN)->soLuong <= 0) {
                cout << "Khong the muon sach: Sach da duoc muon het!\n";
                break;
            }

            pm.ngayMuon = nhapNgay("Nhap ngay muon (dd/mm/yyyy): ");
            if (pm.ngayMuon.empty()) { cout << "Da huy.\n"; break; }
            pm.ngayHentra = nhapNgay("Nhap ngay hen tra (dd/mm/yyyy): ");
            if (pm.ngayHentra.empty()) { cout << "Da huy.\n"; break; }
            pm.ngayTra = "";
            pm.daTra = false;

            thucHienMuon(dl, pm);
            break;
        }
        case 2: {
            cout << "\n========== TRA SACH ==========\n";
            string ma = nhapChuoi("Nhap ma phieu can tra: ");
            if (ma.empty()) break;

            NodePhieumuon* p = timPhieuMuon(dl.phieuMuon, ma);
            if (p == NULL) {
                cout << "Khong tim thay phieu muon!\n";
                break;
            }
            if (p->data.daTra) {
                cout << "Phieu nay da duoc tra truoc do!\n";
                break;
            }
            inMotPhieuMuon(p->data);

            string ngayTra = nhapNgay("Nhap ngay tra (dd/mm/yyyy): ");
            if (ngayTra.empty()) { cout << "Da huy.\n"; break; }
            traSach(dl, ma, ngayTra);
            break;
        }
        case 3:
            hienThiPhieuMuon(dl.phieuMuon);
            break;
        case 4:
            hienThiQuaHan(dl);
            break;
        case 5:
            hienThiGiaoDich(dl.giaoDich);
            break;
        case 6: {
            cout << "\n========== HUY PHIEU MUON ==========\n";
            string ma = nhapChuoi("Nhap ma phieu can huy: ");
            if (ma.empty()) break;

            NodePhieumuon* p = timPhieuMuon(dl.phieuMuon, ma);
            if (p == NULL) {
                cout << "Khong tim thay phieu muon!\n";
                break;
            }

            bool chuaTra = !p->data.daTra;
            string isbn = p->data.ISBN;
            string cmnd = p->data.CMND;

            xoaPhieuMuon(dl.phieuMuon, ma);
            cout << "Huy phieu muon thanh cong!\n";

            if (chuaTra) {
                dl.sach.doiSoLuong(isbn, 1);
                cout << "Da hoan lai 1 cuon vao kho.\n";

                Giaodich gd;
                gd.maPhieu = ma;
                gd.CMND = cmnd;
                gd.ISBN = isbn;
                gd.ngayGiaoDich = homNay();
                gd.loaiGiaoDich = "HUY";
                themGiaoDich(dl.giaoDich, gd);

                luuGiaoDich(dl);
                luuSach(dl);
            }
            luuPhieuMuon(dl);
            break;
        }
        case 7: {
            cout << "\n========== TIM PHIEU MUON THEO CMND ==========\n";
            string cmnd = nhapCMND("Nhap CMND doc gia: ");
            if (cmnd.empty()) break;
            hienThiPhieuTheoCMND(dl, cmnd);
            break;
        }
        case 8: {
            cout << "\n========== MUON LAI SACH DA TRA ==========\n";
            string ma = nhapChuoi("Nhap ma phieu da tra: ");
            if (ma.empty()) break;

            NodePhieumuon* p = timPhieuMuon(dl.phieuMuon, ma);
            if (p == NULL) {
                cout << "Khong tim thay phieu muon!\n";
                break;
            }
            if (!p->data.daTra) {
                cout << "Phieu nay chua tra, khong muon lai duoc!\n";
                break;
            }
            inMotPhieuMuon(p->data);

            string ngayMuon = nhapNgay("Nhap ngay muon (dd/mm/yyyy): ");
            if (ngayMuon.empty()) { cout << "Da huy.\n"; break; }
            string ngayHen = nhapNgay("Nhap ngay hen tra (dd/mm/yyyy): ");
            if (ngayHen.empty()) { cout << "Da huy.\n"; break; }

            muonLaiSach(dl, ma, ngayMuon, ngayHen);
            break;
        }
        case 0:
            break;
        default:
            cout << "Lua chon khong hop le!\n";
        }

    } while (chon != 0);
}

// ============================================================
// 4. THONG KE - BAO CAO
// ============================================================
void xuLyThongKe(DuLieu& dl) {
    int chon;

    do {
        menuThongKeBaoCao();
        chon = nhapLuaChon();

        switch (chon) {
        case 1: thongKeTheoThang(dl);   break;
        case 2: thongKeTheoTheLoai(dl); break;
        case 3: thongKeTheoDocGia(dl);  break;
        case 4: hienThiTop10Sach(dl);   break;
        case 5: hienThiTop10DocGia(dl); break;
        case 6: {
            string tenFile = nhapChuoi("Nhap ten file bao cao (vd: baocao.txt): ");
            if (!tenFile.empty()) xuatBaoCaoRaFile(dl, tenFile);
            break;
        }
        case 0:
            break;
        default:
            cout << "Lua chon khong hop le!\n";
        }

    } while (chon != 0);
}

// ============================================================
// 5. GOI Y SACH
// ============================================================
void xuLyGoiYSach(DuLieu& dl) {
    int chon;

    do {
        menuGoiYSach();
        chon = nhapLuaChon();

        if (chon >= 1 && chon <= 3) {
            string isbn = nhapChuoi("Nhap ISBN sach dang xem: ");
            if (isbn.empty()) continue;
            if (!dl.sach.kiemTraISBN(isbn)) {
                cout << "Khong tim thay sach!\n";
                continue;
            }

            int toiDa = nhapSo("Muon goi y toi da bao nhieu sach (1-50): ", 1, 50);
            if (toiDa < 0) continue;

            if (chon == 3) goiYTheoLichSuMuon(dl, isbn, toiDa);
            else goiYSachCungTheLoai(dl, isbn, toiDa, chon == 1);
        }
        else if (chon != 0) {
            cout << "Lua chon khong hop le!\n";
        }

    } while (chon != 0);
}

// ============================================================
// 6. LUU TRU VA SAO LUU
// ============================================================
static void saoLuuDuLieu(DuLieu& dl) {
    time_t t = time(NULL);
    tm* now = localtime(&t);
    char thuMuc[64];
    snprintf(thuMuc, sizeof(thuMuc), "data/backup_%04d%02d%02d",
        now->tm_year + 1900, now->tm_mon + 1, now->tm_mday);

#ifdef _WIN32
    _mkdir(thuMuc);
#else
    mkdir(thuMuc, 0755);
#endif

    string sachFile = string(thuMuc) + "/sach.dat";
    string docGiaFile = string(thuMuc) + "/docgia.dat";
    string phieuFile = string(thuMuc) + "/phieumuon.dat";
    string giaoDichFile = string(thuMuc) + "/giaodich.dat";

    bool a = dl.sach.luuNhiPhan(sachFile);
    bool b = luuNhiPhanDocGia(dl.docGia, docGiaFile);
    bool c = luuNhiPhanPhieuMuon(dl.phieuMuon, phieuFile);
    bool d = luuNhiPhanGiaoDich(dl.giaoDich, giaoDichFile);

    if (a && b && c && d)
        cout << "Da sao luu du lieu vao " << thuMuc << "/\n";
    else
        cout << "Sao luu that bai (kiem tra quyen ghi thu muc data/).\n";
}

void xuLyLuuTru(DuLieu& dl) {
    int chon;

    do {
        menuLuuTru();
        chon = nhapLuaChon();

        switch (chon) {
        case 1:
            if (luuTatCa(dl)) cout << "Da luu tat ca du lieu.\n";
            break;
        case 2:
            saoLuuDuLieu(dl);
            break;
        case 3:
            xuatTatCaRaTXT(dl);
            break;
        case 0:
            break;
        default:
            cout << "Lua chon khong hop le!\n";
        }

    } while (chon != 0);
}

// ============================================================
// MAIN
// ============================================================
int main() {
    taoThuMucData();

    DuLieu dl;
    docTatCa(dl);

    int luaChon;
    do {
        menuChinh();
        luaChon = nhapLuaChon();

        switch (luaChon) {
        case 1: xuLyQuanLySach(dl);   break;
        case 2: xuLyQuanLyDocGia(dl); break;
        case 3: xuLyMuonTra(dl);      break;
        case 4: xuLyThongKe(dl);      break;
        case 5: xuLyGoiYSach(dl);     break;
        case 6: xuLyLuuTru(dl);       break;
        case 7:
            doHieuNang();
            break;
        case 8: {
            cout << "\nSe them 50 sach + 25 doc gia + 30 phieu muon mau.\n";
            cout << "(Khong xoa du lieu cu; ISBN / CMND / ma phieu da ton tai se bi bo qua.)\n";
            cout << "Tiep tuc? (1 = Co, 0 = Khong): ";
            int xacNhan = nhapLuaChon();
            if (xacNhan == 1) taoDuLieuMau(dl);
            break;
        }
        case 9:
            demoTrie();
            break;
        case 0:
            cout << "Dang luu du lieu...\n";
            luuTatCa(dl);
            cout << "Da thoat chuong trinh!\n";
            break;
        default:
            cout << "Lua chon khong hop le! Vui long nhap lai.\n";
        }

    } while (luaChon != 0);

    return 0;
}