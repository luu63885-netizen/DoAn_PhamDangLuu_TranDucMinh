#include "../include/thuvien.h"

// In thong tin mot doc gia
void inMotDocGia(const docGia& dg) {
    cout << "\nCMND: " << dg.CMND;
    cout << "\nHo ten: " << dg.hoten;
    cout << "\nEmail: " << dg.email;
    cout << "\nSo dien thoai: " << dg.sdt;
    cout << "\nLoai the: " << dg.loaithe;
    cout << "\n--------------------------";
}

// Hien thi danh sach doc gia
void hienThiDocGia(HashTable& ht) {
    int dem = 0;

    for (int i = 0; i < KICH_THUOC_BANG_BAM; i++) {
        NodeDocGia* p = ht.buckets[i];

        while (p != NULL) {
            inMotDocGia(p->data);
            dem++;

            p = p->next;
        }
    }

    if (dem == 0)
        cout << "Danh sach doc gia dang rong!" << endl;
    else
        cout << "\nTong cong: " << dem << " doc gia" << endl;
}

// Thong ke doc gia theo loai the
void thongKeDocGia(HashTable& ht) {
    int soThuong = 0;
    int soVIP = 0;

    for (int i = 0; i < KICH_THUOC_BANG_BAM; i++) {
        NodeDocGia* p = ht.buckets[i];

        while (p != NULL) {
            if (p->data.loaithe == "Thuong")
                soThuong++;

            else if (p->data.loaithe == "VIP")
                soVIP++;

            p = p->next;
        }
    }

    cout << "\n===== THONG KE DOC GIA =====" << endl;
    cout << "The Thuong: " << soThuong << endl;
    cout << "The VIP: " << soVIP << endl;
    cout << "Tong so doc gia: "
        << soThuong + soVIP << endl;
}
