#include "../include/thuvien.h"
#include <cstdlib>

// Het du lieu dau vao (EOF, vd: chay bang pipe hoac Ctrl+Z): thoat, khong lap vo han
static void ketThucDauVao() {
    cout << "\nKhong con du lieu dau vao. Thoat chuong trinh.\n";
    exit(0);
}

string catKhoangTrang(const string& s) {
    size_t dau = s.find_first_not_of(" \t\r\n");
    if (dau == string::npos) return "";
    size_t cuoi = s.find_last_not_of(" \t\r\n");
    return s.substr(dau, cuoi - dau + 1);
}

string chuanHoaTheLoai(const string& s) {
    string r = catKhoangTrang(s);
    for (size_t i = 0; i < r.size(); i++)
        if (r[i] >= 'A' && r[i] <= 'Z') r[i] += 32;
    return r;
}

// Bang chu co dau tieng Viet (UTF-8) -> chu cai khong dau (chu thuong)
struct ChuCoDau {
    const char* utf8;
    char khongDau;
};

static const ChuCoDau BANG_CHU_CO_DAU[] = {
    {"À", 'a'},
    {"Á", 'a'},
    {"Â", 'a'},
    {"Ã", 'a'},
    {"Ä", 'a'},
    {"Å", 'a'},
    {"Ç", 'c'},
    {"È", 'e'},
    {"É", 'e'},
    {"Ê", 'e'},
    {"Ë", 'e'},
    {"Ì", 'i'},
    {"Í", 'i'},
    {"Î", 'i'},
    {"Ï", 'i'},
    {"Ñ", 'n'},
    {"Ò", 'o'},
    {"Ó", 'o'},
    {"Ô", 'o'},
    {"Õ", 'o'},
    {"Ö", 'o'},
    {"Ù", 'u'},
    {"Ú", 'u'},
    {"Û", 'u'},
    {"Ü", 'u'},
    {"Ý", 'y'},
    {"à", 'a'},
    {"á", 'a'},
    {"â", 'a'},
    {"ã", 'a'},
    {"ä", 'a'},
    {"å", 'a'},
    {"ç", 'c'},
    {"è", 'e'},
    {"é", 'e'},
    {"ê", 'e'},
    {"ë", 'e'},
    {"ì", 'i'},
    {"í", 'i'},
    {"î", 'i'},
    {"ï", 'i'},
    {"ñ", 'n'},
    {"ò", 'o'},
    {"ó", 'o'},
    {"ô", 'o'},
    {"õ", 'o'},
    {"ö", 'o'},
    {"ù", 'u'},
    {"ú", 'u'},
    {"û", 'u'},
    {"ü", 'u'},
    {"ý", 'y'},
    {"ÿ", 'y'},
    {"Ā", 'a'},
    {"ā", 'a'},
    {"Ă", 'a'},
    {"ă", 'a'},
    {"Ą", 'a'},
    {"ą", 'a'},
    {"Ć", 'c'},
    {"ć", 'c'},
    {"Ĉ", 'c'},
    {"ĉ", 'c'},
    {"Ċ", 'c'},
    {"ċ", 'c'},
    {"Č", 'c'},
    {"č", 'c'},
    {"Ď", 'd'},
    {"ď", 'd'},
    {"Ē", 'e'},
    {"ē", 'e'},
    {"Ĕ", 'e'},
    {"ĕ", 'e'},
    {"Ė", 'e'},
    {"ė", 'e'},
    {"Ę", 'e'},
    {"ę", 'e'},
    {"Ě", 'e'},
    {"ě", 'e'},
    {"Ĝ", 'g'},
    {"ĝ", 'g'},
    {"Ğ", 'g'},
    {"ğ", 'g'},
    {"Ġ", 'g'},
    {"ġ", 'g'},
    {"Ģ", 'g'},
    {"ģ", 'g'},
    {"Ĥ", 'h'},
    {"ĥ", 'h'},
    {"Ĩ", 'i'},
    {"ĩ", 'i'},
    {"Ī", 'i'},
    {"ī", 'i'},
    {"Ĭ", 'i'},
    {"ĭ", 'i'},
    {"Į", 'i'},
    {"į", 'i'},
    {"İ", 'i'},
    {"Ĵ", 'j'},
    {"ĵ", 'j'},
    {"Ķ", 'k'},
    {"ķ", 'k'},
    {"Ĺ", 'l'},
    {"ĺ", 'l'},
    {"Ļ", 'l'},
    {"ļ", 'l'},
    {"Ľ", 'l'},
    {"ľ", 'l'},
    {"Ń", 'n'},
    {"ń", 'n'},
    {"Ņ", 'n'},
    {"ņ", 'n'},
    {"Ň", 'n'},
    {"ň", 'n'},
    {"Ō", 'o'},
    {"ō", 'o'},
    {"Ŏ", 'o'},
    {"ŏ", 'o'},
    {"Ő", 'o'},
    {"ő", 'o'},
    {"Ŕ", 'r'},
    {"ŕ", 'r'},
    {"Ŗ", 'r'},
    {"ŗ", 'r'},
    {"Ř", 'r'},
    {"ř", 'r'},
    {"Ś", 's'},
    {"ś", 's'},
    {"Ŝ", 's'},
    {"ŝ", 's'},
    {"Ş", 's'},
    {"ş", 's'},
    {"Š", 's'},
    {"š", 's'},
    {"Ţ", 't'},
    {"ţ", 't'},
    {"Ť", 't'},
    {"ť", 't'},
    {"Ũ", 'u'},
    {"ũ", 'u'},
    {"Ū", 'u'},
    {"ū", 'u'},
    {"Ŭ", 'u'},
    {"ŭ", 'u'},
    {"Ů", 'u'},
    {"ů", 'u'},
    {"Ű", 'u'},
    {"ű", 'u'},
    {"Ų", 'u'},
    {"ų", 'u'},
    {"Ŵ", 'w'},
    {"ŵ", 'w'},
    {"Ŷ", 'y'},
    {"ŷ", 'y'},
    {"Ÿ", 'y'},
    {"Ź", 'z'},
    {"ź", 'z'},
    {"Ż", 'z'},
    {"ż", 'z'},
    {"Ž", 'z'},
    {"ž", 'z'},
    {"Ơ", 'o'},
    {"ơ", 'o'},
    {"Ư", 'u'},
    {"ư", 'u'},
    {"Ǎ", 'a'},
    {"ǎ", 'a'},
    {"Ǐ", 'i'},
    {"ǐ", 'i'},
    {"Ǒ", 'o'},
    {"ǒ", 'o'},
    {"Ǔ", 'u'},
    {"ǔ", 'u'},
    {"Ǖ", 'u'},
    {"ǖ", 'u'},
    {"Ǘ", 'u'},
    {"ǘ", 'u'},
    {"Ǚ", 'u'},
    {"ǚ", 'u'},
    {"Ǜ", 'u'},
    {"ǜ", 'u'},
    {"Ǟ", 'a'},
    {"ǟ", 'a'},
    {"Ǡ", 'a'},
    {"ǡ", 'a'},
    {"Ǧ", 'g'},
    {"ǧ", 'g'},
    {"Ǩ", 'k'},
    {"ǩ", 'k'},
    {"Ǫ", 'o'},
    {"ǫ", 'o'},
    {"Ǭ", 'o'},
    {"ǭ", 'o'},
    {"ǰ", 'j'},
    {"Ǵ", 'g'},
    {"ǵ", 'g'},
    {"Ǹ", 'n'},
    {"ǹ", 'n'},
    {"Ǻ", 'a'},
    {"ǻ", 'a'},
    {"Ȁ", 'a'},
    {"ȁ", 'a'},
    {"Ȃ", 'a'},
    {"ȃ", 'a'},
    {"Ȅ", 'e'},
    {"ȅ", 'e'},
    {"Ȇ", 'e'},
    {"ȇ", 'e'},
    {"Ȉ", 'i'},
    {"ȉ", 'i'},
    {"Ȋ", 'i'},
    {"ȋ", 'i'},
    {"Ȍ", 'o'},
    {"ȍ", 'o'},
    {"Ȏ", 'o'},
    {"ȏ", 'o'},
    {"Ȑ", 'r'},
    {"ȑ", 'r'},
    {"Ȓ", 'r'},
    {"ȓ", 'r'},
    {"Ȕ", 'u'},
    {"ȕ", 'u'},
    {"Ȗ", 'u'},
    {"ȗ", 'u'},
    {"Ș", 's'},
    {"ș", 's'},
    {"Ț", 't'},
    {"ț", 't'},
    {"Ȟ", 'h'},
    {"ȟ", 'h'},
    {"Ȧ", 'a'},
    {"ȧ", 'a'},
    {"Ȩ", 'e'},
    {"ȩ", 'e'},
    {"Ȫ", 'o'},
    {"ȫ", 'o'},
    {"Ȭ", 'o'},
    {"ȭ", 'o'},
    {"Ȯ", 'o'},
    {"ȯ", 'o'},
    {"Ȱ", 'o'},
    {"ȱ", 'o'},
    {"Ȳ", 'y'},
    {"ȳ", 'y'},
    {"Ḁ", 'a'},
    {"ḁ", 'a'},
    {"Ḃ", 'b'},
    {"ḃ", 'b'},
    {"Ḅ", 'b'},
    {"ḅ", 'b'},
    {"Ḇ", 'b'},
    {"ḇ", 'b'},
    {"Ḉ", 'c'},
    {"ḉ", 'c'},
    {"Ḋ", 'd'},
    {"ḋ", 'd'},
    {"Ḍ", 'd'},
    {"ḍ", 'd'},
    {"Ḏ", 'd'},
    {"ḏ", 'd'},
    {"Ḑ", 'd'},
    {"ḑ", 'd'},
    {"Ḓ", 'd'},
    {"ḓ", 'd'},
    {"Ḕ", 'e'},
    {"ḕ", 'e'},
    {"Ḗ", 'e'},
    {"ḗ", 'e'},
    {"Ḙ", 'e'},
    {"ḙ", 'e'},
    {"Ḛ", 'e'},
    {"ḛ", 'e'},
    {"Ḝ", 'e'},
    {"ḝ", 'e'},
    {"Ḟ", 'f'},
    {"ḟ", 'f'},
    {"Ḡ", 'g'},
    {"ḡ", 'g'},
    {"Ḣ", 'h'},
    {"ḣ", 'h'},
    {"Ḥ", 'h'},
    {"ḥ", 'h'},
    {"Ḧ", 'h'},
    {"ḧ", 'h'},
    {"Ḩ", 'h'},
    {"ḩ", 'h'},
    {"Ḫ", 'h'},
    {"ḫ", 'h'},
    {"Ḭ", 'i'},
    {"ḭ", 'i'},
    {"Ḯ", 'i'},
    {"ḯ", 'i'},
    {"Ḱ", 'k'},
    {"ḱ", 'k'},
    {"Ḳ", 'k'},
    {"ḳ", 'k'},
    {"Ḵ", 'k'},
    {"ḵ", 'k'},
    {"Ḷ", 'l'},
    {"ḷ", 'l'},
    {"Ḹ", 'l'},
    {"ḹ", 'l'},
    {"Ḻ", 'l'},
    {"ḻ", 'l'},
    {"Ḽ", 'l'},
    {"ḽ", 'l'},
    {"Ḿ", 'm'},
    {"ḿ", 'm'},
    {"Ṁ", 'm'},
    {"ṁ", 'm'},
    {"Ṃ", 'm'},
    {"ṃ", 'm'},
    {"Ṅ", 'n'},
    {"ṅ", 'n'},
    {"Ṇ", 'n'},
    {"ṇ", 'n'},
    {"Ṉ", 'n'},
    {"ṉ", 'n'},
    {"Ṋ", 'n'},
    {"ṋ", 'n'},
    {"Ṍ", 'o'},
    {"ṍ", 'o'},
    {"Ṏ", 'o'},
    {"ṏ", 'o'},
    {"Ṑ", 'o'},
    {"ṑ", 'o'},
    {"Ṓ", 'o'},
    {"ṓ", 'o'},
    {"Ṕ", 'p'},
    {"ṕ", 'p'},
    {"Ṗ", 'p'},
    {"ṗ", 'p'},
    {"Ṙ", 'r'},
    {"ṙ", 'r'},
    {"Ṛ", 'r'},
    {"ṛ", 'r'},
    {"Ṝ", 'r'},
    {"ṝ", 'r'},
    {"Ṟ", 'r'},
    {"ṟ", 'r'},
    {"Ṡ", 's'},
    {"ṡ", 's'},
    {"Ṣ", 's'},
    {"ṣ", 's'},
    {"Ṥ", 's'},
    {"ṥ", 's'},
    {"Ṧ", 's'},
    {"ṧ", 's'},
    {"Ṩ", 's'},
    {"ṩ", 's'},
    {"Ṫ", 't'},
    {"ṫ", 't'},
    {"Ṭ", 't'},
    {"ṭ", 't'},
    {"Ṯ", 't'},
    {"ṯ", 't'},
    {"Ṱ", 't'},
    {"ṱ", 't'},
    {"Ṳ", 'u'},
    {"ṳ", 'u'},
    {"Ṵ", 'u'},
    {"ṵ", 'u'},
    {"Ṷ", 'u'},
    {"ṷ", 'u'},
    {"Ṹ", 'u'},
    {"ṹ", 'u'},
    {"Ṻ", 'u'},
    {"ṻ", 'u'},
    {"Ṽ", 'v'},
    {"ṽ", 'v'},
    {"Ṿ", 'v'},
    {"ṿ", 'v'},
    {"Ẁ", 'w'},
    {"ẁ", 'w'},
    {"Ẃ", 'w'},
    {"ẃ", 'w'},
    {"Ẅ", 'w'},
    {"ẅ", 'w'},
    {"Ẇ", 'w'},
    {"ẇ", 'w'},
    {"Ẉ", 'w'},
    {"ẉ", 'w'},
    {"Ẋ", 'x'},
    {"ẋ", 'x'},
    {"Ẍ", 'x'},
    {"ẍ", 'x'},
    {"Ẏ", 'y'},
    {"ẏ", 'y'},
    {"Ẑ", 'z'},
    {"ẑ", 'z'},
    {"Ẓ", 'z'},
    {"ẓ", 'z'},
    {"Ẕ", 'z'},
    {"ẕ", 'z'},
    {"ẖ", 'h'},
    {"ẗ", 't'},
    {"ẘ", 'w'},
    {"ẙ", 'y'},
    {"Ạ", 'a'},
    {"ạ", 'a'},
    {"Ả", 'a'},
    {"ả", 'a'},
    {"Ấ", 'a'},
    {"ấ", 'a'},
    {"Ầ", 'a'},
    {"ầ", 'a'},
    {"Ẩ", 'a'},
    {"ẩ", 'a'},
    {"Ẫ", 'a'},
    {"ẫ", 'a'},
    {"Ậ", 'a'},
    {"ậ", 'a'},
    {"Ắ", 'a'},
    {"ắ", 'a'},
    {"Ằ", 'a'},
    {"ằ", 'a'},
    {"Ẳ", 'a'},
    {"ẳ", 'a'},
    {"Ẵ", 'a'},
    {"ẵ", 'a'},
    {"Ặ", 'a'},
    {"ặ", 'a'},
    {"Ẹ", 'e'},
    {"ẹ", 'e'},
    {"Ẻ", 'e'},
    {"ẻ", 'e'},
    {"Ẽ", 'e'},
    {"ẽ", 'e'},
    {"Ế", 'e'},
    {"ế", 'e'},
    {"Ề", 'e'},
    {"ề", 'e'},
    {"Ể", 'e'},
    {"ể", 'e'},
    {"Ễ", 'e'},
    {"ễ", 'e'},
    {"Ệ", 'e'},
    {"ệ", 'e'},
    {"Ỉ", 'i'},
    {"ỉ", 'i'},
    {"Ị", 'i'},
    {"ị", 'i'},
    {"Ọ", 'o'},
    {"ọ", 'o'},
    {"Ỏ", 'o'},
    {"ỏ", 'o'},
    {"Ố", 'o'},
    {"ố", 'o'},
    {"Ồ", 'o'},
    {"ồ", 'o'},
    {"Ổ", 'o'},
    {"ổ", 'o'},
    {"Ỗ", 'o'},
    {"ỗ", 'o'},
    {"Ộ", 'o'},
    {"ộ", 'o'},
    {"Ớ", 'o'},
    {"ớ", 'o'},
    {"Ờ", 'o'},
    {"ờ", 'o'},
    {"Ở", 'o'},
    {"ở", 'o'},
    {"Ỡ", 'o'},
    {"ỡ", 'o'},
    {"Ợ", 'o'},
    {"ợ", 'o'},
    {"Ụ", 'u'},
    {"ụ", 'u'},
    {"Ủ", 'u'},
    {"ủ", 'u'},
    {"Ứ", 'u'},
    {"ứ", 'u'},
    {"Ừ", 'u'},
    {"ừ", 'u'},
    {"Ử", 'u'},
    {"ử", 'u'},
    {"Ữ", 'u'},
    {"ữ", 'u'},
    {"Ự", 'u'},
    {"ự", 'u'},
    {"Ỳ", 'y'},
    {"ỳ", 'y'},
    {"Ỵ", 'y'},
    {"ỵ", 'y'},
    {"Ỷ", 'y'},
    {"ỷ", 'y'},
    {"Ỹ", 'y'},
    {"ỹ", 'y'},
    {"đ", 'd'},
    {"Đ", 'd'},
};

// Lay ky tu UTF-8 tai vi tri i, cap nhat do dai (1-4 byte)
static string kyTuUTF8(const string& s, size_t i, size_t& doDai) {
    unsigned char c = (unsigned char)s[i];
    if (c < 0x80) doDai = 1;
    else if ((c & 0xE0) == 0xC0) doDai = 2;
    else if ((c & 0xF0) == 0xE0) doDai = 3;
    else doDai = 4;
    return s.substr(i, doDai);
}

// Bang tra ky tu co dau, dung 1 lan: tim O(log n) thay vi duyet ca bang
static const map<string, char>& bangTra() {
    static map<string, char> bang;
    if (bang.empty())
        for (size_t k = 0; k < sizeof(BANG_CHU_CO_DAU) / sizeof(BANG_CHU_CO_DAU[0]); k++)
            bang[BANG_CHU_CO_DAU[k].utf8] = BANG_CHU_CO_DAU[k].khongDau;
    return bang;
}

// Ham chuan hoa ten sach de so sanh va tim kiem:
// cat khoang trang, bo dau tieng Viet, dua ve chu thuong
string khoaSoSanh(const string& s) {
    string r = catKhoangTrang(s);
    string kq;
    size_t i = 0;
    while (i < r.size()) {
        size_t doDai = 1;
        string ky = kyTuUTF8(r, i, doDai);
        i += doDai;

        if (doDai == 1) {
            char c = ky[0];
            if (c >= 'A' && c <= 'Z') c += 32;
            kq += c;
            continue;
        }

        map<string, char>::const_iterator it = bangTra().find(ky);
        if (it != bangTra().end()) kq += it->second;
        else kq += ky;   // ky tu khac (vd: chu Han, bieu tuong): giu nguyen
    }
    return kq;
}

int namHienTai() {
    time_t t = time(NULL);
    tm* now = localtime(&t);
    return now->tm_year + 1900;
}

bool docSoNguyen(const string& s, int& kq) {
    string r = catKhoangTrang(s);
    if (r.empty() || r.size() > 9) return false;
    for (size_t i = 0; i < r.size(); i++)
        if (r[i] < '0' || r[i] > '9') return false;
    kq = atoi(r.c_str());
    return true;
}

bool laCMNDHopLe(const string& s) {
    if (s.size() != 9 && s.size() != 12) return false;
    for (size_t i = 0; i < s.size(); i++)
        if (s[i] < '0' || s[i] > '9') return false;
    return true;
}

bool laEmailHopLe(const string& s) {
    size_t at = s.find('@');
    if (at == string::npos || at == 0) return false;
    size_t dot = s.find('.', at);
    if (dot == string::npos || dot == s.size() - 1) return false;
    return true;
}

bool laSDTHopLe(const string& s) {
    if (s.size() < 9 || s.size() > 11) return false;
    for (size_t i = 0; i < s.size(); i++)
        if (s[i] < '0' || s[i] > '9') return false;
    return true;
}

// Chap nhan "thuong", "VIP", "Vip"... (khong phan biet hoa thuong), tra ve dang chuan
string chuanHoaLoaiThe(const string& s) {
    string r = chuanHoaTheLoai(s);   // cat khoang trang + chu thuong
    if (r == "thuong") return "Thuong";
    if (r == "vip") return "VIP";
    return "";
}

bool laLoaiTheHopLe(const string& s) {
    return !chuanHoaLoaiThe(s).empty();
}

bool laNgayHopLe(const string& s) {
    // Bat buoc dung dang dd/mm/yyyy (10 ky tu)
    if (s.size() != 10 || s[2] != '/' || s[5] != '/') return false;
    for (size_t i = 0; i < s.size(); i++)
        if (i != 2 && i != 5 && (s[i] < '0' || s[i] > '9')) return false;

    int d, m, y;
    if (sscanf(s.c_str(), "%d/%d/%d", &d, &m, &y) != 3) return false;
    if (y < 1900 || y > 2100) return false;
    if (m < 1 || m > 12) return false;
    if (d < 1 || d > 31) return false;

    int ngayTrongThang[] = { 0,31,28,31,30,31,30,31,31,30,31,30,31 };
    bool nhuan = (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
    if (nhuan) ngayTrongThang[2] = 29;
    return d <= ngayTrongThang[m];
}

int nhapLuaChon() {
    int x;
    if (!(cin >> x)) {
        if (cin.eof()) ketThucDauVao();
        cin.clear();
        cin.ignore(10000, '\n');
        return -1;
    }
    cin.ignore(10000, '\n');
    return x;
}

string nhapChuoi(const string& loiNhac) {
    cout << loiNhac;
    string s;
    if (!getline(cin, s)) ketThucDauVao();
    return catKhoangTrang(s);
}

// Lap lai den khi nguoi dung nhap noi dung (khong de trong)
string nhapChuoiKhongRong(const string& loiNhac) {
    while (true) {
        string s = nhapChuoi(loiNhac);
        if (!s.empty()) return s;
        cout << "Khong duoc de trong!\n";
    }
}

int nhapSo(const string& loiNhac, int nhoNhat, int lonNhat) {
    while (true) {
        cout << loiNhac;
        int x;
        if (!(cin >> x)) {
            if (cin.eof()) ketThucDauVao();
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "Nhap sai, vui long nhap lai!\n";
            continue;
        }
        cin.ignore(10000, '\n');
        if (x < nhoNhat || x > lonNhat) {
            cout << "Gia tri phai trong [" << nhoNhat << ", " << lonNhat << "]!\n";
            continue;
        }
        return x;
    }
}

string nhapCMND(const string& loiNhac) {
    while (true) {
        string s = nhapChuoi(loiNhac);
        if (laCMNDHopLe(s)) return s;
        cout << "CMND phai la 9 hoac 12 chu so!\n";
    }
}

string nhapEmail(const string& loiNhac) {
    while (true) {
        string s = nhapChuoi(loiNhac);
        if (laEmailHopLe(s)) return s;
        cout << "Email khong hop le!\n";
    }
}

string nhapSDT(const string& loiNhac) {
    while (true) {
        string s = nhapChuoi(loiNhac);
        if (laSDTHopLe(s)) return s;
        cout << "So dien thoai phai la 9-11 chu so!\n";
    }
}

string nhapLoaiThe(const string& loiNhac) {
    while (true) {
        string s = nhapChuoi(loiNhac);
        string chuan = chuanHoaLoaiThe(s);
        if (!chuan.empty()) return chuan;
        cout << "Loai the chi duoc la 'Thuong' hoac 'VIP'!\n";
    }
}

string nhapNgay(const string& loiNhac) {
    while (true) {
        string s = nhapChuoi(loiNhac);
        if (laNgayHopLe(s)) return s;
        cout << "Ngay phai co dang dd/mm/yyyy va hop le!\n";
    }
}