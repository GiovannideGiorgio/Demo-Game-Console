#ifndef GAME_H
#define GAME_H

#include "HamNguc.h"

class Game {
private:
    HamNguc hamNguc;

public:
    void menuBatDau();
    void choiMoi();
    void choiTiep();
    void menuGame();
    void khamPhaHamNguc();
};

#endif
