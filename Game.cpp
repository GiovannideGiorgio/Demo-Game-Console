#include "Game.h"
#include "SaveLoad.h"

#include <iostream>
#include <limits>
#include <string>
#include <cctype>

using namespace std;

void Game::menuBatDau() {
    int luaChon;

    while (true) {
        cout<<"\n========== DUNGEON KNIGHT ==========\n";
        cout<<"1. New Game\n";
        cout<<"2. Continue (Load game)\n";
        cout<<"0. Exit\n";
        cout<<"Lua chon: ";

        if (!(cin>>luaChon)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout<<"Please enter a valid option!\n";
            continue;
        }

        if (luaChon == 1) {
            choiMoi();
            menuGame();
        } else if (luaChon == 2) {
            choiTiep();
        } else if (luaChon == 0) {
            cout<<"Thank you for playing the game!\n";
            return;
        } else {
            cout<<"Please enter a valid option!\n";
        }
    }
}

void Game::choiMoi() {
    hamNguc=HamNguc();

    cin.ignore(numeric_limits<streamsize>::max(), '\n');

    cout<<"Enter character name: ";
    getline(cin, hamNguc.nguoiChoi.ten);

    if (hamNguc.nguoiChoi.ten.empty()) {
        hamNguc.nguoiChoi.ten="Hiep Si";
    }

    cout<<"\nWelcome "<<hamNguc.nguoiChoi.ten<<"!\n";
    cout<<"Go to the coordinates ("
        <<HamNguc::MAX_X - 1<<", "
        <<HamNguc::MAX_Y - 1<<") to complete the dungeon.\n";
}

void Game::choiTiep() {
    if (loadGame(hamNguc)) {
        cout<<"\nWelcome back, "
            <<hamNguc.nguoiChoi.ten<<"!\n";
        hamNguc.hienThiToaDo();
        menuGame();
    } else {
        cout<<"Cannot load game. Please start a new game!\n";
    }
}

void Game::menuGame() {
    int luaChon;

    while (hamNguc.nguoiChoi.hp > 0) {
        if (hamNguc.kiemTraDich(
                hamNguc.nguoiChoi.x,
                hamNguc.nguoiChoi.y)) {
            cout<<"\nYou have completed the dungeon!\n";
            return;
        }

        cout<<"\n========== GAME MENU ==========\n";
        cout<<"1. View character information\n";
        cout<<"2. Explore the dungeon\n";
        cout<<"3. Save game\n";
        cout<<"0. Return to main menu\n";
        cout<<"Option: ";

        if (!(cin>>luaChon)) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout<<"Please enter a valid option!\n";
            continue;
        }

        switch (luaChon) {
            case 1:
                hamNguc.nguoiChoi.hienThi();
                break;
            case 2:
                khamPhaHamNguc();
                break;
            case 3:
                if (saveGame(hamNguc)) {
                    cout<<"Game saved successfully!\n";
                } else {
                    cout<<"Failed to save game!\n";
                }
                break;
            case 0:
                return;
            default:
                cout<<"Invalid option!\n";
        }
    }

    cout<<"\nCharacter has run out of HP. Game over!\n";
}

void Game::khamPhaHamNguc() {
    char huong;

    while (hamNguc.nguoiChoi.hp > 0) {
        if (hamNguc.kiemTraDich(
                hamNguc.nguoiChoi.x,
                hamNguc.nguoiChoi.y)) {
            cout<<"You have completed the dungeon!\n";
            return;
        }

        hamNguc.hienThiToaDo();

        cout<<"Enter direction to move (W/A/S/D), Q to return: ";
        cin>>huong;

        if (tolower(static_cast<unsigned char>(huong)) == 'q') {
            return;
        }

        hamNguc.movement(huong);

        if (hamNguc.kiemTraDich(
                hamNguc.nguoiChoi.x,
                hamNguc.nguoiChoi.y)) {
            return;
        }
    }
}
