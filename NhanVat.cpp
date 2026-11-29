#include "NhanVat.h"
#include <iostream>
#include <algorithm>

using namespace std;

NhanVat::NhanVat() {
    ten="Knight";
    capDo=1;
    hp=100;
    maxHP=100;
    satThuong=20;
    vang=0;
    mau=2;
    exp=0;
    x=0;
    y=0;
}

void NhanVat::hienThi() const {
    cout<<"\n===== CHARACTER INFORMATION =====\n";
    cout<<"Name: "<<ten<<'\n';
    cout<<"Level: "<<capDo<<'\n';
    cout<<"HP: "<<hp<<"/"<<maxHP<<'\n';
    cout<<"Attack: "<<satThuong<<'\n';
    cout<<"Gold: "<<vang<<'\n';
    cout<<"Potions: "<<mau<<'\n';
    cout<<"EXP: "<<exp<<'\n';
    cout<<"Position: ("<<x<<", "<<y<<")\n";
}

void NhanVat::lenCap() {
    while (exp >= capDo * 100) {
        exp -= capDo * 100;
        capDo++;
        maxHP += 20;
        satThuong += 5;
        hp=maxHP;

        cout<<"\nCONGRATULATIONS! YOU HAVE REACHED LEVEL "<<capDo<<"!\n";
        cout<<"Max HP +20, Attack +5.\n";
    }
}

void NhanVat::dungBinhMau() {
    if (mau <= 0) {
        cout<<"You have no potions left!\n";
        return;
    }

    if (hp >= maxHP) {
        cout<<"Your HP is already full!\n";
        return;
    }

    int hpCu=hp;
    hp=min(maxHP, hp + 30);
    mau--;

    cout<<"You have restored "<<hp - hpCu<<" HP.\n";
    cout<<"Current HP: "<<hp<<"/"<<maxHP<<'\n';
}
