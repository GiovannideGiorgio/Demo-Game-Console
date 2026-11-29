#include "QuaiVat.h"
#include <iostream>
#include <random>

using namespace std;

QuaiVat::QuaiVat() {
    ten="Slime";
    hp=30;
    maxHP=30;
    satThuong=5;
    vangThuong=10;
    expThuong=30;
    tiLeDanhTrung=80;
}

void QuaiVat::hienThi() const {
    cout<<"\n===== "<<ten<<" =====\n";
    cout<<"HP: "<<hp<<"/"<<maxHP<<'\n';
    cout<<"Damage: "<<satThuong<<'\n';
}

bool QuaiVat::conSong() const {
    return hp > 0;
}

QuaiVat taoQuaiVatNgauNhien() {
    static random_device rd;
    static mt19937 gen(rd());
    uniform_int_distribution<int> dist(1, 4);

    QuaiVat q;

    switch (dist(gen)) {
        case 1:
            q.ten="Slime";
            q.hp=q.maxHP=30;
            q.satThuong=5;
            q.vangThuong=10;
            q.expThuong=30;
            break;
        case 2:
            q.ten="Goblin";
            q.hp=q.maxHP=50;
            q.satThuong=10;
            q.vangThuong=20;
            q.expThuong=50;
            break;
        case 3:
            q.ten="Skeleton";
            q.hp=q.maxHP=70;
            q.satThuong=15;
            q.vangThuong=30;
            q.expThuong=70;
            break;
        default:
            q.ten="Orc";
            q.hp=q.maxHP=100;
            q.satThuong=20;
            q.vangThuong=50;
            q.expThuong=100;
            break;
    }

    return q;
}
