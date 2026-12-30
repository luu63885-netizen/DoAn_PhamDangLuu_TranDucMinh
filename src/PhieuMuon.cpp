#include "../include/thuvien.h"

void khoiTaoDSPhieuMuon(DanhSachPhieuMuon& ds) {
    ds.head = NULL;
    ds.tail = NULL;
    ds.soLuong = 0;
}

void giaiPhongDSPhieuMuon(DanhSachPhieuMuon& ds) {
    NodePhieumuon* p = ds.head;
    while (p != NULL) {
        NodePhieumuon* next = p->next;
        delete p;
        p = next;
    }
    ds.head = NULL;
    ds.tail = NULL;
    ds.soLuong = 0;
}

bool themPhieuMuon(DanhSachPhieuMuon& ds, const Phieumuon& pm) {
    if (timPhieuMuon(ds, pm.maPhieu) != NULL) return false;

    NodePhieumuon* node = new NodePhieumuon;
    node->data = pm;
    node->next = NULL;

    if (ds.tail == NULL) {
        ds.head = node;
        ds.tail = node;
    }
    else {
        ds.tail->next = node;
        ds.tail = node;
    }
    ds.soLuong++;
    return true;
}

NodePhieumuon* timPhieuMuon(DanhSachPhieuMuon& ds, const string& maPhieu) {
    for (NodePhieumuon* p = ds.head; p != NULL; p = p->next) {
        if (p->data.maPhieu == maPhieu) return p;
    }
    return NULL;
}

bool xoaPhieuMuon(DanhSachPhieuMuon& ds, const string& maPhieu) {
    NodePhieumuon* p = ds.head;
    NodePhieumuon* truoc = NULL;

    while (p != NULL) {
        if (p->data.maPhieu == maPhieu) {
            if (truoc == NULL) ds.head = p->next;
            else truoc->next = p->next;

            if (p == ds.tail) ds.tail = truoc;

            delete p;
            ds.soLuong--;
            return true;
        }
        truoc = p;
        p = p->next;
    }
    return false;
}

void inMotPhieuMuon(const Phieumuon& pm) {
    cout << "Ma phieu: " << pm.maPhieu
        << " | CMND: " << pm.CMND
        << " | ISBN: " << pm.ISBN
        << " | Muon: " << pm.ngayMuon
        << " | Hen: " << pm.ngayHentra
        << " | Tra: " << (pm.daTra ? pm.ngayTra : "---")
        << " | " << (pm.daTra ? "Da tra" : "Chua tra") << "\n";
}

void hienThiPhieuMuon(DanhSachPhieuMuon& ds) {
    if (ds.soLuong == 0) {
        cout << "Danh sach phieu muon rong!\n";
        return;
    }
    cout << "\n===== DANH SACH PHIEU MUON =====\n";
    for (NodePhieumuon* p = ds.head; p != NULL; p = p->next) {
        inMotPhieuMuon(p->data);
    }
    cout << "Tong: " << ds.soLuong << " phieu.\n";
}