#include "../include/thuvien.h"

// ============================================================
// DEMO CAY TRIE (CTDL tu tim hieu)
// Dung du lieu rieng, khong doc / ghi du lieu cua thu vien.
// ============================================================

// Tim thuong: so tien to voi tung ten sach, tra ve ISBN khop
static vector<string> timTuanTuTheoTienTo(const vector<pair<string, string> >& ds,
    const string& tienTo) {
    vector<string> kq;
    for (size_t i = 0; i < ds.size(); i++)
        if (ds[i].second.compare(0, tienTo.size(), tienTo) == 0)
            kq.push_back(ds[i].first);
    return kq;
}

static void inDanhSachISBN(vector<string> ds) {
    sort(ds.begin(), ds.end());
    if (ds.empty()) cout << " (khong co)";
    for (size_t i = 0; i < ds.size(); i++) cout << " " << ds[i];
    cout << "\n";
}

void demoTrie() {
    const char* mau[][2] = {
        { "S1", "Lap trinh" },
        { "S2", "Lap trinh C" },
        { "S3", "Lap luan" },
        { "S4", "Giai tich" },
        { "S5", "Giai thuat" }
    };
    const int SO_SACH = sizeof(mau) / sizeof(mau[0]);

    Trie trie;
    vector<pair<string, string> > ds;   // (ISBN, ten da chuan hoa)
    size_t tongKyTu = 0;

    cout << "\n===== DEMO CAY TRIE =====\n";
    cout << "\n[1] Them 5 ten sach (da bo dau, chu thuong):\n";
    for (int i = 0; i < SO_SACH; i++) {
        string khoa = khoaSoSanh(mau[i][1]);
        trie.them(khoa, mau[i][0]);
        ds.push_back(make_pair(string(mau[i][0]), khoa));
        tongKyTu += khoa.size();
        cout << "    " << mau[i][0] << " \"" << khoa << "\"\n";
    }

    cout << "\n[2] Cau truc cay (* = ket thuc mot ten):\n";
    trie.inCay(cout);
    cout << "Tong so ky tu cua 5 ten: " << tongKyTu
        << " | So node Trie: " << trie.demNode()
        << " (tien to chung chi luu 1 lan)\n";

    const string tienTo = "lap t";
    cout << "\n[3] Autocomplete \"" << tienTo << "\": di xuong tung ky tu\n";
    for (size_t i = 1; i <= tienTo.size(); i++) {
        string phan = tienTo.substr(0, i);
        cout << "    \"" << phan << "\" -> con "
            << trie.timTheoTienTo(phan).size() << " sach\n";
    }
    cout << "    Ket qua Trie    :";
    inDanhSachISBN(trie.timTheoTienTo(tienTo));
    cout << "    Ket qua tim thuong:";
    inDanhSachISBN(timTuanTuTheoTienTo(ds, tienTo));
    cout << "    Trie chi di " << tienTo.size() << " buoc roi gom nhanh con;"
        << " tim thuong phai so ca " << ds.size() << " ten.\n";

    cout << "\n[4] Tien to khong ton tai \"toan\": Trie dung ngay o ky tu dau:";
    inDanhSachISBN(trie.timTheoTienTo("toan"));

    size_t truoc = trie.demNode();
    trie.xoa("lap luan", "S3");
    cout << "\n[5] Xoa S3 \"lap luan\": cat cac node thua, " << truoc
        << " -> " << trie.demNode() << " node\n";
    trie.inCay(cout);

    cout << "\nDo phuc tap (m = do dai tien to, k = so node cua nhanh, n = so sach):\n";
    cout << "    Trie       : O(m + k)\n";
    cout << "    Tim thuong : O(n * m)\n";
    cout << "So sanh thoi gian tren du lieu lon: menu 7.\n";
}