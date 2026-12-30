#ifndef THUVIEN_H
#define THUVIEN_H

#define _CRT_SECURE_NO_WARNINGS

#include <iostream>
#include <string>
#include <fstream>
#include <ctime>
#include <cstdio>
#include <cstdlib>
#include <cstdint>
#include <algorithm>
#include <vector>
#include <map>
#include <utility>
#include "Trie.h"

using namespace std;

// =====================================================
// 1. CAU TRUC DU LIEU
// =====================================================
struct Sach {
    string ISBN;
    string tenSach;
    string tacGia;
    string theLoai;
    int namXuatBan = 0;
    int soLuong = 0;
};

struct docGia {
    string CMND;
    string hoten;
    string email;
    string sdt;
    string loaithe;
};

struct Phieumuon {
    string maPhieu;
    string CMND;
    string ISBN;
    string ngayMuon;
    string ngayHentra;
    string ngayTra;
    bool daTra = false;
};

struct Giaodich {
    string maPhieu;
    string CMND;
    string ISBN;
    string ngayGiaoDich;
    string loaiGiaoDich;
};

enum KetQuaDoc { DOC_OK, DOC_KHONG_CO_FILE, DOC_FILE_LOI };

// =====================================================
// 2. HANG SO
// =====================================================
const long TIEN_PHAT_MOI_NGAY = 5000;
const int GIOI_HAN_MUON_THUONG = 3;
const int GIOI_HAN_MUON_VIP = 5;

// =====================================================
// 3. QUAN LY SACH - AVL + BST + TRIE
// =====================================================
struct NodeAVL {
    Sach data;
    NodeAVL* left;
    NodeAVL* right;
    int height;
};

struct NodeBST {
    Sach data;
    NodeBST* left = NULL;
    NodeBST* right = NULL;
};

class QuanLySach {
private:
    NodeAVL* rootAVL;
    NodeBST* rootBST;
    Trie trieTen;

    int chieuCao(NodeAVL* p);
    int doLech(NodeAVL* p);
    NodeAVL* taoNodeAVL(Sach s);
    NodeAVL* xoayPhai(NodeAVL* p);
    NodeAVL* xoayTrai(NodeAVL* p);
    NodeAVL* canBang(NodeAVL* p);
    NodeAVL* themAVL(NodeAVL* p, Sach s);
    NodeAVL* timMin(NodeAVL* p);
    NodeAVL* xoaAVL(NodeAVL* p, string ISBN);
    NodeAVL* timAVL(NodeAVL* p, string ISBN);
    void duyetISBN(NodeAVL* p);
    void giaiPhongAVL(NodeAVL* p);

    NodeBST* taoNodeBST(Sach s);
    NodeBST* themBST(NodeBST* p, Sach s);
    NodeBST* timMinBST(NodeBST* p);
    NodeBST* xoaBST(NodeBST* p, const Sach& s);
    void duyetTen(NodeBST* p);
    void giaiPhongBST(NodeBST* p);

    int demAVL(NodeAVL* p);
    void ghiAVL(NodeAVL* p, ofstream& f);
    void thuThapAVL(NodeAVL* p, vector<Sach>& ds);

public:
    QuanLySach();
    ~QuanLySach();

    QuanLySach(const QuanLySach&) = delete;
    QuanLySach& operator=(const QuanLySach&) = delete;

    void themSach(Sach s);
    void xoaSach(string ISBN);
    bool suaSach(string ISBN, const Sach& moi);
    void timSach(string ISBN);
    bool kiemTraISBN(string ISBN);

    const Sach* timThongTin(const string& ISBN);
    bool doiSoLuong(string ISBN, int delta);

    void layDanhSach(vector<Sach>& ds);
    vector<Sach> timTheoTienTo(const string& tienTo);

    void inTheoISBN();
    void inTheoTen();

    void xoaHet();

    bool luuNhiPhan(const string& tenFile);
    KetQuaDoc docNhiPhan(const string& tenFile, int& soDoc);
};

// =====================================================
// 4. QUAN LY DOC GIA - HASH TABLE
// =====================================================
struct NodeDocGia {
    docGia data;
    NodeDocGia* next;
};

const int KICH_THUOC_BANG_BAM = 1009;

struct HashTable {
    NodeDocGia* buckets[KICH_THUOC_BANG_BAM];
};

void khoiTaoHashTable(HashTable& ht);
void giaiPhongHashTable(HashTable& ht);
int hamBam(const string& CMND);

bool themDocGia(HashTable& ht, const docGia& dg);
bool xoaDocGia(HashTable& ht, const string& CMND);
bool suaDocGia(HashTable& ht, const string& CMND, const docGia& moi);
NodeDocGia* timDocGia(HashTable& ht, const string& CMND);

void inMotDocGia(const docGia& dg);
void hienThiDocGia(HashTable& ht);
void thongKeDocGia(HashTable& ht);

void nhapFileDocGia(HashTable& ht, const string& tenFile);
void xuatFileDocGia(HashTable& ht, const string& tenFile);

int timTuanTu(docGia* mang, int n, const string& CMND);
void soSanhHashVaTuanTu();

bool luuNhiPhanDocGia(HashTable& ht, const string& tenFile);
KetQuaDoc docNhiPhanDocGia(HashTable& ht, const string& tenFile, int& soDoc);

// =====================================================
// 5. QUAN LY PHIEU MUON - LINKED LIST
// =====================================================
struct NodePhieumuon {
    Phieumuon data;
    NodePhieumuon* next;
};

struct DanhSachPhieuMuon {
    NodePhieumuon* head;
    NodePhieumuon* tail;
    int soLuong;
};

void khoiTaoDSPhieuMuon(DanhSachPhieuMuon& ds);
void giaiPhongDSPhieuMuon(DanhSachPhieuMuon& ds);

bool themPhieuMuon(DanhSachPhieuMuon& ds, const Phieumuon& pm);
NodePhieumuon* timPhieuMuon(DanhSachPhieuMuon& ds, const string& maPhieu);
bool xoaPhieuMuon(DanhSachPhieuMuon& ds, const string& maPhieu);

void inMotPhieuMuon(const Phieumuon& pm);
void hienThiPhieuMuon(DanhSachPhieuMuon& ds);

bool luuNhiPhanPhieuMuon(DanhSachPhieuMuon& ds, const string& tenFile);
KetQuaDoc docNhiPhanPhieuMuon(DanhSachPhieuMuon& ds, const string& tenFile, int& soDoc);

// =====================================================
// 6. QUAN LY GIAO DICH - MANG DONG
// =====================================================
struct MangGiaoDich {
    Giaodich* data;
    int soLuong;
    int sucChua;
};

void khoiTaoMangGD(MangGiaoDich& m);
void giaiPhongMangGD(MangGiaoDich& m);
void themGiaoDich(MangGiaoDich& m, const Giaodich& g);
void hienThiGiaoDich(MangGiaoDich& m);

bool luuNhiPhanGiaoDich(MangGiaoDich& m, const string& tenFile);
KetQuaDoc docNhiPhanGiaoDich(MangGiaoDich& m, const string& tenFile, int& soDoc);

// =====================================================
// 7. QUAN LY TOAN BO DU LIEU
// =====================================================
const string FILE_SACH_DAT = "data/sach.dat";
const string FILE_DOCGIA_DAT = "data/docgia.dat";
const string FILE_PHIEUMUON_DAT = "data/phieumuon.dat";
const string FILE_GIAODICH_DAT = "data/giaodich.dat";

struct DuLieu {
    QuanLySach sach;
    HashTable docGia;
    DanhSachPhieuMuon phieuMuon;
    MangGiaoDich giaoDich;

    DuLieu();
    ~DuLieu();

    DuLieu(const DuLieu&) = delete;
    DuLieu& operator=(const DuLieu&) = delete;
};

bool luuSach(DuLieu& dl);
bool luuDocGia(DuLieu& dl);
bool luuPhieuMuon(DuLieu& dl);
bool luuGiaoDich(DuLieu& dl);
bool luuTatCa(DuLieu& dl);
void docTatCa(DuLieu& dl);

// =====================================================
// 8. MUON - TRA SACH
// =====================================================
string homNay();
long ngayThanhSo(const string& ngay);
long soNgayQuaHan(const string& ngayHenTra, const string& ngayTra);
long tinhTienPhat(long soNgay);
long tienPhatPhieu(const Phieumuon& pm);
int gioiHanMuon(const string& loaiThe);
int demPhieuChuaTra(DanhSachPhieuMuon& ds, const string& CMND);

bool kiemTraDocGiaDuocMuon(DuLieu& dl, const string& CMND, string& lyDo);
bool kiemTraDieuKienMuon(DuLieu& dl, const Phieumuon& pm, string& lyDo);
bool thucHienMuon(DuLieu& dl, const Phieumuon& pm);
bool traSach(DuLieu& dl, const string& maPhieu, const string& ngayTra);
void hienThiQuaHan(DuLieu& dl);
bool muonLaiSach(DuLieu& dl, const string& maPhieu, const string& ngayMuon, const string& ngayHentra);
void hienThiPhieuTheoCMND(DuLieu& dl, const string& CMND);

// =====================================================
// 9. THONG KE - BAO CAO
// =====================================================
void thongKeTheoThang(DuLieu& dl);
void thongKeTheoTheLoai(DuLieu& dl);
void thongKeTheoDocGia(DuLieu& dl);
void hienThiTop10Sach(DuLieu& dl);
void hienThiTop10DocGia(DuLieu& dl);
void xuatBaoCaoRaFile(DuLieu& dl, const string& tenFile);
vector<bool> danhDauLuotBiHuy(MangGiaoDich& m);

// =====================================================
// 10. DO THI GOI Y SACH
// =====================================================
struct NodeKe {
    int dinh;
    NodeKe* next;
};

struct DinhDoThi {
    string ten;
    string khoa;
    bool laSach;
    NodeKe* ke;
};

struct DoThi {
    DinhDoThi* dinh;
    int soDinh;
    int soSach;
};

void khoiTaoDoThi(DoThi& g);
void giaiPhongDoThi(DoThi& g);
void xayDungDoThi(DoThi& g, const vector<Sach>& ds);
int timDinhSach(const DoThi& g, const string& ISBN);
void bfsGoiY(const DoThi& g, int batDau, int toiDa, vector<int>& ketQua);
void dfsGoiY(const DoThi& g, int batDau, int toiDa, vector<int>& ketQua);
void goiYSachCungTheLoai(DuLieu& dl, const string& ISBN, int toiDa, bool dungBFS);
void goiYTheoLichSuMuon(DuLieu& dl, const string& ISBN, int toiDa);

// =====================================================
// 11. NHAP LIEU
// =====================================================
string catKhoangTrang(const string& s);
string chuanHoaTheLoai(const string& s);
string khoaSoSanh(const string& s);

int namHienTai();
bool docSoNguyen(const string& s, int& kq);   // false neu khong phai so nguyen
bool laCMNDHopLe(const string& s);
bool laEmailHopLe(const string& s);
bool laSDTHopLe(const string& s);
string chuanHoaLoaiThe(const string& s);   // "Thuong" / "VIP", hoac "" neu sai
bool laLoaiTheHopLe(const string& s);
bool laNgayHopLe(const string& s);

int nhapLuaChon();
string nhapChuoi(const string& loiNhac);
string nhapChuoiKhongRong(const string& loiNhac);
int nhapSo(const string& loiNhac, int nhoNhat, int lonNhat);
string nhapCMND(const string& loiNhac);
string nhapEmail(const string& loiNhac);
string nhapSDT(const string& loiNhac);
string nhapLoaiThe(const string& loiNhac);
string nhapNgay(const string& loiNhac);

// =====================================================
// 12. MENU CHUONG TRINH
// =====================================================
void menuChinh();
void menuQuanLySach();
void menuQuanLyDocGia();
void menuMuonTraSach();
void menuGoiYSach();
void menuLuuTru();
void menuThongKeBaoCao();

void xuLyQuanLySach(DuLieu& dl);
void xuLyQuanLyDocGia(DuLieu& dl);
void xuLyMuonTra(DuLieu& dl);
void xuLyThongKe(DuLieu& dl);
void xuLyGoiYSach(DuLieu& dl);
void xuLyLuuTru(DuLieu& dl);

// =====================================================
// 13. DU LIEU MAU, XUAT FILE TXT, HIEU NANG
// =====================================================
void taoDuLieuMau(DuLieu& dl);
void xuatTatCaRaTXT(DuLieu& dl);
void doHieuNang();
void demoTrie();

#endif // THUVIEN_H