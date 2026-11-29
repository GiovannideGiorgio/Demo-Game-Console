#include "HamNguc.h"
#include "ChienDau.h"
#include "SaveLoad.h"

#include <iostream>
#include <random>
#include <cctype>

using namespace std;

HamNguc::HamNguc() {
    soBuoc=0;
    nguoiChoi=NhanVat();
    khoiTaoHamNguc();
}

void HamNguc::khoiTaoHamNguc() {
    for (int x=0; x < MAX_X; x++) {
        for (int y=0; y < MAX_Y; y++) {
            hamNguc[x][y]=0;
        }
    }

    if (kiemTraBien(nguoiChoi.x, nguoiChoi.y)) {
        hamNguc[nguoiChoi.x][nguoiChoi.y]=1;
    }
}

bool HamNguc::kiemTraBien(int x, int y) const {
    return x >= 0 && x < MAX_X && y >= 0 && y < MAX_Y;
}

bool HamNguc::kiemTraDich(int x, int y) const {
    return x == MAX_X - 1 && y == MAX_Y - 1;
}

void HamNguc::hienThiToaDo() const {
    cout<<"\n===== EXPLORE THE DUNGEON =====\n";
    cout<<"Current position: ("<<nguoiChoi.x
        <<", "<<nguoiChoi.y<<")\n";
    cout<<"Starting point: (0, 0)\n";
    cout<<"Destination: ("<<MAX_X - 1
        <<", "<<MAX_Y - 1<<")\n";
    cout<<"Steps taken: "<<soBuoc<<'\n';
    cout<<"W: Up | S: Down | A: Left | D: Right | Q: Quit\n";
}

void HamNguc::movement(char huong) {
    int nx=nguoiChoi.x;
    int ny=nguoiChoi.y;

    huong=static_cast<char>(
        tolower(static_cast<unsigned char>(huong))
    );

    switch (huong) {
        case 'w': nx++; break; // x tang: di len
        case 's': nx--; break; // x giam: di xuong
        case 'a': ny--; break; // y giam: sang trai
        case 'd': ny++; break; // y tang: sang phai
        default:
            cout<<"Phim di chuyen khong hop le!\n";
            return;
    }

    if (!kiemTraBien(nx, ny)) {
        cout<<"Ban da cham gioi han ham nguc!\n";
        return;
    }

    nguoiChoi.x=nx;
    nguoiChoi.y=ny;
    soBuoc++;

    hamNguc[nx][ny]=1;

    hienThiToaDo();

    if (kiemTraDich(nx, ny)) {
        cout<<"\nCONGRATULATIONS! YOU HAVE COMPLETED THE DUNGEON!\n";
        cout<<"Total steps taken: "<<soBuoc<<'\n';

        if (saveGame(*this)) {
            cout<<"Game saved successfully for next play!\n";
        } else {
            cout<<"Failed to save game!\n";
        }
        return;
    }

    // Ty le gap quai vat: 25% sau moi buoc di hop le
    static random_device rd;
    static mt19937 gen(rd());
    uniform_int_distribution<int> dist(1, 100);

    if (dist(gen) <= 25) {
        cout<<"\nYou have encountered an enemy!\n";
        chienDau(nguoiChoi);

        if (nguoiChoi.hp <= 0) {
            cout<<"Character has run out of HP. Game over.\n";
        }
    }
}
