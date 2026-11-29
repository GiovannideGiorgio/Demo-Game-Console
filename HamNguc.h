#ifndef HAMNGUC_H
#define HAMNGUC_H

#include "NhanVat.h"

class HamNguc {
public:
    static const int MAX_X=10;
    static const int MAX_Y=15;

    // 0: o chua di qua, 1: o da di qua
    int hamNguc[MAX_X][MAX_Y];

    NhanVat nguoiChoi;
    int soBuoc;

    HamNguc();

    void khoiTaoHamNguc();
    void movement(char huong);

    bool kiemTraBien(int x, int y) const;
    bool kiemTraDich(int x, int y) const;

    void hienThiToaDo() const;
};

#endif
