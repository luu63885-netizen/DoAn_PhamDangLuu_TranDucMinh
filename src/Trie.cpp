#include "../include/Trie.h"

static NodeTrie* taoNode(char c) {
    NodeTrie* p = new NodeTrie;
    p->kyTu = c;
    p->laKetThuc = false;
    p->conDauTien = NULL;
    p->anhEm = NULL;
    return p;
}

Trie::Trie() {
    goc = taoNode('\0');
}

Trie::~Trie() {
    xoaHet();
    delete goc;
}

void Trie::giaiPhong(NodeTrie* p) {
    if (p == NULL) return;
    giaiPhong(p->conDauTien);
    giaiPhong(p->anhEm);
    delete p;
}

void Trie::xoaHet() {
    giaiPhong(goc->conDauTien);
    goc->conDauTien = NULL;
    goc->laKetThuc = false;
    goc->danhSachISBN.clear();
}

NodeTrie* Trie::timCon(NodeTrie* cha, char c) const {
    for (NodeTrie* p = cha->conDauTien; p != NULL; p = p->anhEm)
        if (p->kyTu == c) return p;
    return NULL;
}

void Trie::them(const string& khoa, const string& isbn) {
    NodeTrie* p = goc;
    for (size_t i = 0; i < khoa.size(); i++) {
        NodeTrie* con = timCon(p, khoa[i]);
        if (con == NULL) {
            con = taoNode(khoa[i]);
            con->anhEm = p->conDauTien;
            p->conDauTien = con;
        }
        p = con;
    }
    p->laKetThuc = true;
    // Kiem tra trung ISBN truoc khi them
    for (size_t i = 0; i < p->danhSachISBN.size(); i++) {
        if (p->danhSachISBN[i] == isbn) return;
    }
    p->danhSachISBN.push_back(isbn);
}

void Trie::xoa(const string& khoa, const string& isbn) {
    NodeTrie* p = goc;
    for (size_t i = 0; i < khoa.size(); i++) {
        p = timCon(p, khoa[i]);
        if (p == NULL) return;
    }
    for (size_t j = 0; j < p->danhSachISBN.size(); j++) {
        if (p->danhSachISBN[j] == isbn) {
            p->danhSachISBN.erase(p->danhSachISBN.begin() + j);
            break;
        }
    }
    if (p->danhSachISBN.empty()) p->laKetThuc = false;
}

NodeTrie* Trie::timNodeTienTo(const string& tienTo) const {
    NodeTrie* p = goc;
    for (size_t i = 0; i < tienTo.size(); i++) {
        p = timCon(p, tienTo[i]);
        if (p == NULL) return NULL;
    }
    return p;
}

void Trie::thuThapTatCa(NodeTrie* p, vector<string>& ketQua) const {
    if (p->laKetThuc)
        ketQua.insert(ketQua.end(), p->danhSachISBN.begin(), p->danhSachISBN.end());
    for (NodeTrie* c = p->conDauTien; c != NULL; c = c->anhEm)
        thuThapTatCa(c, ketQua);
}

vector<string> Trie::timTheoTienTo(const string& tienTo) const {
    vector<string> ketQua;
    NodeTrie* p = timNodeTienTo(tienTo);
    if (p != NULL) thuThapTatCa(p, ketQua);
    return ketQua;
}