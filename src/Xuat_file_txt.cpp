#include "../include/thuvien.h"
#include <fstream>
#include <iomanip>

void xuatTatCaRaTXT(DuLieu& dl) {
    // 1. Xuat danh sach SACH
    ofstream fs("data/sach.txt");
    if (fs.is_open()) {
        fs << "================ DANH SACH SACH ================\n";
        fs << left << setw(15) << "ISBN"
            << setw(30) << "Ten Sach"
            << setw(20) << "Tac Gia"
            << setw(20) << "The Loai"
            << setw(10) << "Nam XB"
            << "So Luong\n";
        fs << string(100, '-') << "\n";

        vector<Sach> ds;
        dl.sach.layDanhSach(ds);
        for (size_t i = 0; i < ds.size(); i++) {
            fs << left << setw(15) << ds[i].ISBN
                << setw(30) << ds[i].tenSach
                << setw(20) << ds[i].tacGia
                << setw(20) << ds[i].theLoai
                << setw(10) << ds[i].namXuatBan
                << ds[i].soLuong << "\n";
        }
        fs.close();
    }

    // 2. Xuat danh sach DOC GIA
    ofstream fd("data/docgia.txt");
    if (fd.is_open()) {
        fd << "================ DANH SACH DOC GIA ================\n";
        fd << left << setw(15) << "CMND"
            << setw(25) << "Ho Ten"
            << setw(25) << "Email"
            << setw(15) << "SDT"
            << "Loai The\n";
        fd << string(90, '-') << "\n";

        for (int i = 0; i < KICH_THUOC_BANG_BAM; i++) {
            for (NodeDocGia* p = dl.docGia.buckets[i]; p != NULL; p = p->next) {
                fd << left << setw(15) << p->data.CMND
                    << setw(25) << p->data.hoten
                    << setw(25) << p->data.email
                    << setw(15) << p->data.sdt
                    << p->data.loaithe << "\n";
            }
        }
        fd.close();
    }

    // 3. Xuat danh sach PHIEU MUON
    ofstream fp("data/phieumuon.txt");
    if (fp.is_open()) {
        fp << "================ DANH SACH PHIEU MUON ================\n";
        fp << left << setw(10) << "Ma Phieu"
            << setw(15) << "CMND"
            << setw(15) << "ISBN"
            << setw(15) << "Ngay Muon"
            << setw(15) << "Han Tra"
            << setw(15) << "Ngay Tra"
            << "Trang Thai\n";
        fp << string(100, '-') << "\n";

        for (NodePhieumuon* p = dl.phieuMuon.head; p != NULL; p = p->next) {
            fp << left << setw(10) << p->data.maPhieu
                << setw(15) << p->data.CMND
                << setw(15) << p->data.ISBN
                << setw(15) << p->data.ngayMuon
                << setw(15) << p->data.ngayHentra
                << setw(15) << (p->data.daTra ? p->data.ngayTra : "---")
                << (p->data.daTra ? "Da Tra" : "Chua Tra") << "\n";
        }
        fp.close();
    }

    // 4. Xuat LICH SU GIAO DICH
    ofstream fg("data/giaodich.txt");
    if (fg.is_open()) {
        fg << "================ LICH SU GIAO DICH ================\n";
        fg << left << setw(10) << "STT"
            << setw(15) << "Ma Phieu"
            << setw(15) << "CMND"
            << setw(15) << "ISBN"
            << setw(15) << "Ngay GD"
            << "Loai GD\n";
        fg << string(85, '-') << "\n";

        for (int i = 0; i < dl.giaoDich.soLuong; i++) {
            fg << left << setw(10) << (i + 1)
                << setw(15) << dl.giaoDich.data[i].maPhieu
                << setw(15) << dl.giaoDich.data[i].CMND
                << setw(15) << dl.giaoDich.data[i].ISBN
                << setw(15) << dl.giaoDich.data[i].ngayGiaoDich
                << dl.giaoDich.data[i].loaiGiaoDich << "\n";
        }
        fg.close();
    }

    cout << "\n=> Da xuat thanh cong 4 file .txt vao thu muc data/ (sach.txt, docgia.txt, phieumuon.txt, giaodich.txt)\n";
}