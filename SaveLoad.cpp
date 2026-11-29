#include "SaveLoad.h"

#include <fstream>
#include <iostream>
#include <iomanip>

using namespace std;

bool saveGame(const HamNguc& hamNguc) {
    ofstream file("SAVEGAME.txt");

    if (!file.is_open()) {
        cout<<"Khong the mo SAVEGAME.txt de ghi!\n";
        return false;
    }

    file<<"DUNGEON_KNIGHT_V1\n";
    file<<quoted(hamNguc.nguoiChoi.ten)<<'\n';

    file<<hamNguc.nguoiChoi.capDo<<' '
        <<hamNguc.nguoiChoi.hp<<' '
        <<hamNguc.nguoiChoi.maxHP<<' '
        <<hamNguc.nguoiChoi.satThuong<<' '
        <<hamNguc.nguoiChoi.vang<<' '
        <<hamNguc.nguoiChoi.mau<<' '
        <<hamNguc.nguoiChoi.exp<<'\n';

    file<<hamNguc.nguoiChoi.x<<' '
        <<hamNguc.nguoiChoi.y<<'\n';

    file<<hamNguc.soBuoc<<'\n';

    for (int x=0; x < HamNguc::MAX_X; x++) {
        for (int y=0; y < HamNguc::MAX_Y; y++) {
            file<<hamNguc.hamNguc[x][y]<<' ';
        }
        file<<'\n';
    }

    bool success=file.good();
    file.close();

    if (!success) {
        cout<<"Loi khi ghi du lieu save!\n";
        return false;
    }

    return true;
}

bool loadGame(HamNguc& hamNguc) {
    ifstream file("SAVEGAME.txt");

    if (!file.is_open()) {
        cout<<"Cannot open SAVEGAME.txt!\n";
        return false;
    }

    string version;
    NhanVat nv;
    int soBuoc;
    int tempMap[HamNguc::MAX_X][HamNguc::MAX_Y];

    file>>version;
    if (version != "DUNGEON_KNIGHT_V1") {
        cout<<"Invalid save file version!\n";
        return false;
    }

    file>>quoted(nv.ten);

    file>>nv.capDo
        >>nv.hp
        >>nv.maxHP
        >>nv.satThuong
        >>nv.vang
        >>nv.mau
        >>nv.exp;

    file>>nv.x>>nv.y;
    file>>soBuoc;

    for (int x=0; x < HamNguc::MAX_X; x++) {
        for (int y=0; y < HamNguc::MAX_Y; y++) {
            file>>tempMap[x][y];
        }
    }

    if (file.fail()) {
        cout<<"Data in save file is missing or corrupted!\n";
        return false;
    }

    if (nv.ten.empty() ||
        nv.capDo < 1 ||
        nv.hp < 0 || nv.maxHP < 1 || nv.hp > nv.maxHP ||
        nv.satThuong < 0 || nv.vang < 0 ||
        nv.mau < 0 || nv.exp < 0 || soBuoc < 0) {
        cout<<"Invalid character stats in save file!\n";
        return false;
    }

    if (nv.x < 0 || nv.x >= HamNguc::MAX_X ||
        nv.y < 0 || nv.y >= HamNguc::MAX_Y) {
        cout<<"Invalid coordinates in save file!\n";
        return false;
    }

    for (int x=0; x < HamNguc::MAX_X; x++) {
        for (int y=0; y < HamNguc::MAX_Y; y++) {
            if (tempMap[x][y] != 0 && tempMap[x][y] != 1) {
                cout<<"Invalid data in save file!\n";
                return false;
            }
        }
    }

    hamNguc.nguoiChoi=nv;
    hamNguc.soBuoc=soBuoc;

    for (int x=0; x < HamNguc::MAX_X; x++) {
        for (int y=0; y < HamNguc::MAX_Y; y++) {
            hamNguc.hamNguc[x][y]=tempMap[x][y];
        }
    }

    // Dam bao o hien tai duoc danh dau
    hamNguc.hamNguc[nv.x][nv.y]=1;

    return true;
}
