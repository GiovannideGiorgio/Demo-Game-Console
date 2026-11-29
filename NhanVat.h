#ifndef NHANVAT_H
#define NHANVAT_H

#include <string>
using namespace std;

class NhanVat {
public:
    string ten;
    int capDo;
    int hp;
    int maxHP;
    int satThuong;
    int vang;
    int mau;
    int exp;
    int x;
    int y;

    NhanVat();

    void hienThi() const;
    void lenCap();
    void dungBinhMau();
};

#endif
