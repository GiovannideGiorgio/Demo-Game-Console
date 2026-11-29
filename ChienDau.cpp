#include "ChienDau.h"
#include "QuaiVat.h"

#include <iostream>
#include <random>
#include <limits>

using namespace std;

static int randomSo(int minValue, int maxValue) {
    static random_device rd;
    static mt19937 gen(rd());
    uniform_int_distribution<int> dist(minValue, maxValue);
    return dist(gen);
}

void chienDau(NhanVat& nv) {
    QuaiVat q=taoQuaiVatNgauNhien();

    cout<<"\n!!! A MONSTER APPEARS !!!\n";
    q.hienThi();

    while (nv.hp > 0 && q.conSong()) {
        cout<<"\n===== YOUR TURN =====\n";
        cout<<"HP: "<<nv.hp<<"/"<<nv.maxHP<<'\n';
        cout<<"1. Attack\n";
        cout<<"2. Use Health Potion\n";
        cout<<"3. Flee\n";
        cout<<"Choose: ";

        int luaChon;
        if (!(cin>>luaChon)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout<<"Vui long nhap so hop le!\n";
            continue;
        }

        if (luaChon == 1) {
            if (randomSo(1, 100) <= 85) {
                q.hp -= nv.satThuong;
                if (q.hp < 0) q.hp=0;
                cout<<"You attack "<<q.ten
                    <<", dealing "<<nv.satThuong<<" damage.\n";
                cout<<"Monster HP: "<<q.hp<<"/"<<q.maxHP<<'\n';
            } else {
                cout<<"You missed!\n";
            }
        } else if (luaChon == 2) {
            nv.dungBinhMau();
        } else if (luaChon == 3) {
            if (randomSo(1, 100) <= 40) {
                cout<<"You fled successfully!\n";
                return;
            }
            cout<<"Failed to flee!\n";
        } else {
            cout<<"Invalid choice!\n";
            continue;
        }

        if (!q.conSong()) break;

        cout<<"\nIt's "<<q.ten<<"'s turn to attack!\n";
        if (randomSo(1, 100) <= q.tiLeDanhTrung) {
            if (randomSo(1, 100) <= 20) {
                cout<<"You are hit by a critical strike!\n";
            } else {
                nv.hp -= q.satThuong;
                if (nv.hp < 0) nv.hp=0;
                cout<<q.ten<<" deals "<<q.satThuong<<" damage.\n";
            }
        } else {
            cout<<q.ten<<" misses!\n";
        }

        cout<<"HP of you: "<<nv.hp<<"/"<<nv.maxHP<<'\n';
    }

    if (nv.hp <= 0) {
        cout<<"\nYou have failed in the battle!\n";
        return;
    }

    if (!q.conSong()) {
        cout<<"\nYou have defeated "<<q.ten<<"!\n";
        nv.vang += q.vangThuong;
        nv.exp += q.expThuong;

        cout<<"You have received "<<q.vangThuong<<" gold and "
            <<q.expThuong<<" EXP.\n";

        nv.lenCap();
    }
}
