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

// Xoa ISBN khoi khoa, sau do cat cac node khong con dung den (tu la nguoc len goc)
void Trie::xoa(const string& khoa, const string& isbn) {
    vector<NodeTrie*> duongDi(1, goc);
    for (size_t i = 0; i < khoa.size(); i++) {
        NodeTrie* con = timCon(duongDi.back(), khoa[i]);
        if (con == NULL) return;
        duongDi.push_back(con);
    }
    NodeTrie* p = duongDi.back();
    for (size_t j = 0; j < p->danhSachISBN.size(); j++) {
        if (p->danhSachISBN[j] == isbn) {
            p->danhSachISBN.erase(p->danhSachISBN.begin() + j);
            break;
        }
    }
    if (p->danhSachISBN.empty()) p->laKetThuc = false;

    for (size_t i = duongDi.size() - 1; i > 0; i--) {
        NodeTrie* node = duongDi[i];
        if (node->laKetThuc || node->conDauTien != NULL) break;
        NodeTrie** lienKet = &duongDi[i - 1]->conDauTien;
        while (*lienKet != node) lienKet = &(*lienKet)->anhEm;
        *lienKet = node->anhEm;
        delete node;
    }
}

size_t Trie::demCon(const NodeTrie* p) const {
    size_t dem = 0;
    for (const NodeTrie* c = p->conDauTien; c != NULL; c = c->anhEm)
        dem += 1 + demCon(c);
    return dem;
}

size_t Trie::demNode() const {
    return demCon(goc);
}

// Moi dong la 1 ky tu, thut le theo do sau; dau * la node ket thuc 1 ten sach
void Trie::inNhanh(const NodeTrie* p, int doSau, ostream& os) const {
    for (const NodeTrie* c = p->conDauTien; c != NULL; c = c->anhEm) {
        os << string(2 * doSau + 2, ' ');
        if (c->kyTu == ' ') os << "' '";
        else os << c->kyTu;
        if (c->laKetThuc) {
            os << "  *";
            for (size_t i = 0; i < c->danhSachISBN.size(); i++)
                os << " " << c->danhSachISBN[i];
        }
        os << "\n";
        inNhanh(c, doSau + 1, os);
    }
}

void Trie::inCay(ostream& os) const {
    os << "(goc)\n";
    inNhanh(goc, 0, os);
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