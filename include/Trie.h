#ifndef TRIE_H
#define TRIE_H

#include <string>
#include <vector>
#include <ostream>

using namespace std;

struct NodeTrie {
    char kyTu;
    bool laKetThuc;
    vector<string> danhSachISBN;
    NodeTrie* conDauTien;
    NodeTrie* anhEm;
};

class Trie {
private:
    NodeTrie* goc;

    NodeTrie* timCon(NodeTrie* cha, char c) const;
    NodeTrie* timNodeTienTo(const string& tienTo) const;
    void thuThapTatCa(NodeTrie* p, vector<string>& ketQua) const;
    void giaiPhong(NodeTrie* p);
    size_t demCon(const NodeTrie* p) const;
    void inNhanh(const NodeTrie* p, int doSau, ostream& os) const;

public:
    Trie();
    ~Trie();

    Trie(const Trie&) = delete;
    Trie& operator=(const Trie&) = delete;

    void them(const string& khoa, const string& isbn);
    void xoa(const string& khoa, const string& isbn);
    vector<string> timTheoTienTo(const string& tienTo) const;
    void xoaHet();

    size_t demNode() const;          // so node, khong tinh goc
    void inCay(ostream& os) const;   // in cay (dung cho demo)
};

#endif