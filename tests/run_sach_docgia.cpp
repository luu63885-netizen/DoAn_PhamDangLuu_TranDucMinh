#include <iostream>
using namespace std;

int chayTestSach();
int chayTestDocGia();

int main() {
    int ketQuaSach = chayTestSach();
    int ketQuaDocGia = chayTestDocGia();
    return (ketQuaSach != 0 || ketQuaDocGia != 0) ? 1 : 0;
}