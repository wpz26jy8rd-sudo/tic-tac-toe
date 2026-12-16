#include <iostream>
#include <limits>

using namespace std;

char doska[9] = {'1', '2', '3', '4', '5', '6', '7', '8', '9'};
int xHisob = 0, oHisob = 0, durangHisob = 0;

void doskaniChizish(bool aiRejim) {
    cout << "\n========================================\n";
    cout << "          NEXUS TIC-TAC-TOE (C++)       \n";
    cout << "========================================\n";
    cout << " PLAYER X: " << xHisob
         << " | DURANG: " << durangHisob
         << " | " << (aiRejim ? "AI PLAYER: " : "PLAYER O: ") << oHisob << "\n";
    cout << "----------------------------------------\n\n";

    for (int i = 0; i < 9; i += 3) {
        cout << "              " << doska[i] << " | " << doska[i + 1] << " | " << doska[i + 2] << "\n";
        if (i < 6) cout << "             ---|---|---\n";
    }
    cout << "\n";
}

void doskaniTozalash() {
    for (int i = 0; i < 9; i++) {
        doska[i] = '1' + i;
    }
}

bool golibniTekshirish(char belgi) {
    const int yutuqlar[8][3] = {
        {0, 1, 2}, {3, 4, 5}, {6, 7, 8},
        {0, 3, 6}, {1, 4, 7}, {2, 5, 8},
        {0, 4, 8}, {2, 4, 6}
    };

    for (int i = 0; i < 8; i++) {
        if (doska[yutuqlar[i][0]] == belgi &&
            doska[yutuqlar[i][1]] == belgi &&
            doska[yutuqlar[i][2]] == belgi) {
            return true;
        }
    }
    return false;
}

bool boshKatakBormi() {
    for (int i = 0; i < 9; i++) {
        if (doska[i] != 'X' && doska[i] != 'O') return true;
    }
    return false;
}

// Minimax algoritmi (yengilmas NEXUS AI)
int minimax(bool aiNavbati) {
    if (golibniTekshirish('O')) return 10;
    if (golibniTekshirish('X')) return -10;
    if (!boshKatakBormi()) return 0;

    if (aiNavbati) {
        int engYaxshi = -1000;
        for (int i = 0; i < 9; i++) {
            if (doska[i] != 'X' && doska[i] != 'O') {
                char asl = doska[i];
                doska[i] = 'O';
                engYaxshi = max(engYaxshi, minimax(false));
                doska[i] = asl;
            }
        }
        return engYaxshi;
    } else {
        int engYaxshi = 1000;
        for (int i = 0; i < 9; i++) {
            if (doska[i] != 'X' && doska[i] != 'O') {
                char asl = doska[i];
                doska[i] = 'X';
                engYaxshi = min(engYaxshi, minimax(true));
                doska[i] = asl;
            }
        }
        return engYaxshi;
    }
}

int aiYurishi() {
    int engYaxshiBall = -1000;
    int engYaxshiKatak = -1;

    for (int i = 0; i < 9; i++) {
        if (doska[i] != 'X' && doska[i] != 'O') {
            char asl = doska[i];
            doska[i] = 'O';
            int ball = minimax(false);
            doska[i] = asl;

            if (ball > engYaxshiBall) {
                engYaxshiBall = ball;
                engYaxshiKatak = i;
            }
        }
    }
    return engYaxshiKatak;
}

int sonOlish(int minVal, int maxVal) {
    int qiymat;
    while (true) {
        if (cin >> qiymat && qiymat >= minVal && qiymat <= maxVal) {
            return qiymat;
        }
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cout << "Xato! " << minVal << " dan " << maxVal << " gacha son kiriting: ";
    }
}

int main() {
    while (true) {
        cout << "\n=== O'YIN REJIMINI TANLANG ===\n";
        cout << "1. AI ga qarshi (NEXUS AI)\n";
        cout << "2. 2 o'yinchi\n";
        cout << "3. Hisobni tozalash\n";
        cout << "0. Chiqish\n";
        cout << "Tanlovingiz: ";

        int rejim = sonOlish(0, 3);
        if (rejim == 0) break;
        if (rejim == 3) {
            xHisob = oHisob = durangHisob = 0;
            cout << "Hisob tozalandi!\n";
            continue;
        }

        bool aiRejim = (rejim == 1);
        doskaniTozalash();
        char joriyOyinchi = 'X';
        int yurishlar = 0;

        while (true) {
            doskaniChizish(aiRejim);

            if (aiRejim && joriyOyinchi == 'O') {
                int katak = aiYurishi();
                doska[katak] = 'O';
                cout << "NEXUS AI " << (katak + 1) << "-katakni tanladi.\n";
            } else {
                cout << "Sizning navbatingiz — " << joriyOyinchi << " (1-9): ";
                int tanlov = sonOlish(1, 9);
                if (doska[tanlov - 1] == 'X' || doska[tanlov - 1] == 'O') {
                    cout << "Bu katak band! Boshqasini tanlang.\n";
                    continue;
                }
                doska[tanlov - 1] = joriyOyinchi;
            }

            yurishlar++;

            if (golibniTekshirish(joriyOyinchi)) {
                doskaniChizish(aiRejim);
                if (joriyOyinchi == 'X') {
                    xHisob++;
                    cout << "Tabriklaymiz! PLAYER X g'alaba qozondi!\n";
                } else {
                    oHisob++;
                    cout << (aiRejim ? "NEXUS AI g'alaba qozondi!\n" : "PLAYER O g'alaba qozondi!\n");
                }
                break;
            }

            if (yurishlar == 9) {
                doskaniChizish(aiRejim);
                durangHisob++;
                cout << "O'yin durang bilan yakunlandi!\n";
                break;
            }

            joriyOyinchi = (joriyOyinchi == 'X') ? 'O' : 'X';
        }
    }

    return 0;
}
