#include <iostream>
#include <vector>
#include <windows.h>
#include <time.h>
using namespace std;

struct Ship {
    int size;
    bool iv;
    bool alive;
    int sx;
    int sy;
};
void oU(vector<vector<char>>& field, bool rships) {
    cout << "  ";
    for (int i = 0; i < 10; i++) {
        cout << i << " ";
    }
    cout << endl;
    for (int i = 0; i < 10; i++) {
        cout << i << " ";
        for (int j = 0; j < 10; j++) {
            if (!rships and field[i][j] == '#') {
                cout << '.' << " ";
            }
            else {
                cout << field[i][j] << " ";
            }
        }
        cout << endl;
    }
}
bool shoot(vector<vector<char>>& field, int x, int y) {
    if (field[x][y] == '#') {
        field[x][y] = 'X';
        return true;
    }
    else if (field[x][y] == '.') {
        field[x][y] = 'O';
        return false;
    }
    return false;
}
bool placecheck(vector<vector<char>>& field, int x, int y) {
    for (int i = -1; i < 2; i++) {
        for (int j = -1; j < 2; j++) {
            if (i == 0 and j == 0) {
                continue;
            }
            if ((x + i >= 0 and x + i <= 9 and y + j >= 0 and y + j <= 9 and field[x + i][y + j] == '#') or (x < 0 or x > 9 or y < 0 or y > 9)) {
                return false;
            }
        }
    }
    return true;
}
bool place(vector<vector<char>>& field, int x, int y, Ship& ship) {
    if (ship.iv) {
        for (int i = 0; i < ship.size; i++) {
            if (x + i >= 10 or field[x + i][y] == '#' or !placecheck(field, x + i, y))
                return false;
        }
        for (int i = 0; i < ship.size; i++) {
            field[x + i][y] = '#';
        }
    }
    else {
        for (int i = 0; i < ship.size; i++) {
            if (y + i >= 10 or field[x][y + i] == '#' or !placecheck(field, x, y + i))
                return false;
        }
        for (int i = 0; i < ship.size; i++) {
            field[x][y + i] = '#';
        }
    }
    ship.alive = true;
    ship.sx = x;
    ship.sy = y;
    return true;
}
bool destships(vector<vector<char>>& field) {
    for (auto& row : field) {
        for (char cell : row) {
            if (cell == '#') {
                return false;
            }
        }
    }
    return true;
}
void placeplayer(vector<vector<char>>& field, vector<Ship>& ships) {
    for (Ship& ship : ships) {
        bool placed = false;
        while (!placed) {
            system("cls");
            cout << "Current Battleship field:" << endl;
            oU(field, true);
            int x, y;
            cout << "Place your ship of size " << ship.size << " (enter x, y and 0 for horizontal or 1 for vertical): ";
            cin >> x >> y >> ship.iv;
            if (x < 0 or x >= 10 or y < 0 or y >= 10 or (ship.iv != 0 and ship.iv != 1)) {
                cout << "Invalid input! Please enter valid coordinates and orientation." << endl;
                Sleep(2000);
                continue;
            }
            if (place(field, x, y, ship)) {
                placed = true;
                cout << "Ship placed!" << endl;
            }
            else {
                cout << "Failed to place the ship. Try again." << endl;
                Sleep(2000);
            }
        }
    }
}
void botplace(vector<vector<char>>& field, vector<Ship>& ships) {
    for (Ship& ship : ships) {
        bool placed = false;
        while (!placed) {
            int x = rand() % 10;
            int y = rand() % 10;
            ship.iv = rand() % 2;
            placed = place(field, x, y, ship);
        }
    }
}
bool validcoords(int x, int y) {
    if (x < 0 or x > 9 or y < 0 or y > 9) {
        return false;
    }
    return true;
}
void sinkship(Ship& ship, vector<vector<char>>& field) {
    if (!ship.alive) {
        return;
    }
    bool sunk = true;
    for (int i = 0; i < ship.size; ++i) {
        int x;
        int y;
        if (ship.iv) {
            x = ship.sx + i;
        }
        else {
                x = ship.sx;
        }
        if (ship.iv) {
            y = ship.sy;
        }
        else {
            y = ship.sy + i;
        }
        if (field[x][y] != 'X') {
            sunk = false;
            break;
        }
    }
    if (sunk) {
        for (int i = 0; i < ship.size; ++i) {
            int x;
            int y;
            if (ship.iv) {
                x = ship.sx + i;
            }
            else {
                x = ship.sx;
            }
            if (ship.iv) {
                y = ship.sy;
            }
            else {
                y = ship.sy + i;
            }
            field[x][y] = '*';
        }
        ship.alive = false;
        cout << "Ship of size " << ship.size << " sunked!" << endl;
        Sleep(1500);
    }
}
int main() {
    srand(time(nullptr));
    vector<vector<char>> playerf(10, vector<char>(10, '.'));
    vector<vector<char>> botf(10, vector<char>(10, '.'));
    vector<Ship> playerShips = { {4, false, true, -1, -1}, {3, false, true, -1, -1}, {3, false, true, -1, -1}, {2, false, true, -1, -1},
                                  {2, false, true, -1, -1}, {2, false, true, -1, -1}, {1, false, true, -1, -1},
                                  {1, false, true, -1, -1}, {1, false, true, -1, -1}, {1, false, true, -1, -1} };
    vector<Ship> botShips = playerShips;
    placeplayer(playerf, playerShips);
    botplace(botf, botShips);
    bool playerTurn = true;
    while (!destships(playerf) and !destships(botf)) {
        system("cls");
        cout << "Your field:" << endl;
        oU(playerf, true);
        cout << endl << "Opponent's field:" << endl;
        oU(botf, false);
        if (playerTurn) {
            cout << "Your turn!" << endl;
            int x;
            int y;
            while (true) {
                cout << "Enter coordinates to shoot (x y): ";
                cin >> x >> y;
                if (!validcoords(x, y)) {
                    cout << "Invalid coordinates! Please enter values between 0 and 9." << endl;
                    Sleep(2000);
                    continue;
                }
                break;
            }
            if (shoot(botf, x, y)) {
                cout << "Hit!" << endl;
                for (auto& ship : botShips) {
                    sinkship(ship, botf);
                }
            }
            else {
                cout << "Miss!" << endl;
                playerTurn = false;
            }
        }
        else {
            cout << "Bot's turn!" << endl;
            int x;
            int y;
            x = rand() % 10;
            y = rand() % 10;
            while (playerf[x][y] == 'X' or playerf[x][y] == 'O' or playerf[x][y] == '*') {
                x = rand() % 10;
                y = rand() % 10;
            }
            cout << "Bot shoots at: " << x << " " << y << endl;
            if (shoot(playerf, x, y)) {
                cout << "Bot hit!" << endl;
                for (auto& ship : playerShips) {
                    sinkship(ship, playerf);
                }
            }
            else {
                cout << "Bot missed!" << endl;
                playerTurn = true;
            }
        }
        Sleep(2000);
    }
    system("cls");
    cout << "Final Results:" << endl;
    cout << "Your field:" << endl;
    oU(playerf, true);
    cout << endl << "Opponent's field:" << endl;
    oU(botf, true);
    if (destships(playerf)) {
        cout << "Bot wins! All your ships are sunk." << endl;
    }
    else {
        cout << "You win! All bot's ships are sunk." << endl;
    }
    return 0;
}