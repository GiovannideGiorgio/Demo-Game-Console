#ifndef QUAI_VAT_H
#define QUAI_VAT_H

#include <string>
using namespace std;

class QuaiVat {
public:
    string ten;
    int hp;
    int maxHP;
    int satThuong;
    int vangThuong;
    int expThuong;
    int tiLeDanhTrung;

    QuaiVat();
    void hienThi() const;
    bool conSong() const;
};

QuaiVat taoQuaiVatNgauNhien();

#endif
