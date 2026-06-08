#include<stdio.h>
#include<stdlib.h>
#include<string.h>
#include<ctype.h>

#define TAHTA_BOYUTU 8

char tahta[TAHTA_BOYUTU][TAHTA_BOYUTU] = {
    {'k', 'a', 'f', 'v', 's', 'f', 'a', 'k'},
    {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {' ', ' ', ' ', ' ', ' ', ' ', ' ', ' '},
    {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
    {'K', 'A', 'F', 'V', 'S', 'F', 'A', 'K'}
};

void tahtaGoster() {
    printf("    a   b   c   d   e   f   g   h\n");
    printf("  +---+---+---+---+---+---+---+---+\n");
    for (int i = 0; i < TAHTA_BOYUTU; i++) {
        printf("%d ", 8 - i);
        for (int j = 0; j < TAHTA_BOYUTU; j++) {
            printf("| %c ", tahta[i][j]);
        }
        printf("| %d\n", 8 - i);
        printf("  +---+---+---+---+---+---+---+---+\n");
    }
    printf("    a   b   c   d   e   f   g   h\n");
}
int beyazSira = 1;
void siraDegistir() {
    beyazSira = ! beyazSira; 
}

int piyonHareketi(int bx, int by, int hx, int hy, char tas) {
    if (tas == 'P') {
        if (bx == 6 && hx == 4 && by == hy && tahta[hx][hy] == ' ') {
            return 1;
        } else if (hx == bx - 1 && by == hy && tahta[hx][hy] == ' ') {
            return 1;
        } else if (hx == bx - 1 && abs(hy - by) == 1 && islower(tahta[hx][hy])) {
            return 1;
        }
    } else if (tas == 'p') {
        if (bx == 1 && hx == 3 && by == hy && tahta[hx][hy] == ' ') {
            return 1;
        } else if (hx == bx + 1 && by == hy && tahta[hx][hy] == ' ') {
            return 1;
        } else if (hx == bx + 1 && abs(hy - by) == 1 && isupper(tahta[hx][hy])) {
            return 1;
        }
    }
    return 0;
}

int kaleHareketi(int bx, int by, int hx, int hy) {
    if (bx == hx) {
        int step = (hy > by) ? 1 : -1;
        for (int y = by + step; y != hy; y += step) {
            if (tahta[bx][y] != ' ') return 0;
        }
        return 1;
    } else if (by == hy) {
        int step = (hx > bx) ? 1 : -1;
        for (int x = bx + step; x != hx; x += step) {
            if (tahta[x][by] != ' ') return 0;
        }
        return 1;
    }
    return 0;
}

int filHareketi(int bx, int by, int hx, int hy) {
    if (abs(hx - bx) == abs(hy - by)) {
        int xStep = (hx > bx) ? 1 : -1;
        int yStep = (hy > by) ? 1 : -1;
        int x = bx + xStep;
        int y = by + yStep;
        while (x != hx && y != hy) {
            if (tahta[x][y] != ' ') return 0;
            x += xStep;
            y += yStep;
        }
        return 1;
    }
    return 0;
}

int vezirHareketi(int bx, int by, int hx, int hy) {
    return kaleHareketi(bx, by, hx, hy) || filHareketi(bx, by, hx, hy);
}

int sahHareketi(int bx, int by, int hx, int hy) {
    return abs(hx - bx) <= 1 && abs(hy - by) <= 1;
}

int atHareketi(int bx, int by, int hx, int hy) {
    int dx = abs(hx - bx);
    int dy = abs(hy - by);
    return (dx == 2 && dy == 1) || (dx == 1 && dy == 2);
}

int tasHareketiGecerli(char tas, int bx, int by, int hx, int hy) {
    if (tas == 'P' || tas == 'p') {
        return piyonHareketi(bx, by, hx, hy, tas);
    } else if (tas == 'K' || tas == 'k') {
        return kaleHareketi(bx, by, hx, hy);
    } else if (tas == 'F' || tas == 'f') {
        return filHareketi(bx, by, hx, hy);
    } else if (tas == 'A' || tas == 'a') {
        return atHareketi(bx, by, hx, hy);
    } else if (tas == 'V' || tas == 'v') {
        return vezirHareketi(bx, by, hx, hy);
    } else if (tas == 'S' || tas == 's') {
        return sahHareketi(bx, by, hx, hy);
    }
    return 0;
}

int sahTehditAltindaMi(char kral) {
    int sx, sy;
    for (int x = 0; x < TAHTA_BOYUTU; x++) {
        for (int y = 0; y < TAHTA_BOYUTU; y++) {
            if (tahta[x][y] == kral) {
                sx = x;
                sy = y;
                break;
            }
        }
    }

    for (int x = 0; x < TAHTA_BOYUTU; x++) {
        for (int y = 0; y < TAHTA_BOYUTU; y++) {
            char tas = tahta[x][y];
            if ((kral == 'S' && islower(tas)) || (kral == 's' && isupper(tas))) {
                if (tasHareketiGecerli(tas, x, y, sx, sy)) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

int sahMatMi(char kral) {
    int sx, sy;
    for (int x = 0; x < TAHTA_BOYUTU; x++) {
        for (int y = 0; y < TAHTA_BOYUTU; y++) {
            if (tahta[x][y] == kral) {
                sx = x;
                sy = y;
                break;
            }
        }
    }

    if (!sahTehditAltindaMi(kral)) {
        return 0;
    }

    for (int dx = -1; dx <= 1; dx++) {
        for (int dy = -1; dy <= 1; dy++) {
            if (dx == 0 && dy == 0) continue;
            int nx = sx + dx;
            int ny = sy + dy;
            if (nx >= 0 && nx < TAHTA_BOYUTU && ny >= 0 && ny < TAHTA_BOYUTU) {
                char orijinal = tahta[nx][ny];
                tahta[sx][sy] = ' ';
                tahta[nx][ny] = kral;
                if (!sahTehditAltindaMi(kral)) {
                    tahta[sx][sy] = kral;
                    tahta[nx][ny] = orijinal;
                    return 0;
                }
                tahta[sx][sy] = kral;
                tahta[nx][ny] = orijinal;
            }
        }
    }

    for (int x = 0; x < TAHTA_BOYUTU; x++) {
        for (int y = 0; y < TAHTA_BOYUTU; y++) {
            char tas = tahta[x][y];
            if ((kral == 'S' && isupper(tas)) || (kral == 's' && islower(tas))) {
                for (int nx = 0; nx < TAHTA_BOYUTU; nx++) {
                    for (int ny = 0; ny < TAHTA_BOYUTU; ny++) {
                        if (tasHareketiGecerli(tas, x, y, nx, ny)) {
                            char orijinal = tahta[nx][ny];
                            tahta[nx][ny] = tas;
                            tahta[x][y] = ' ';
                            if (!sahTehditAltindaMi(kral)) {
                                tahta[x][y] = tas;
                                tahta[nx][ny] = orijinal;
                                return 0;
                            }
                            tahta[x][y] = tas;
                            tahta[nx][ny] = orijinal;
                        }
                    }
                }
            }
        }
    }

    return 1;
}

int gecerliGirdi(char *girdi) {
    return strlen(girdi) == 4 && girdi[0] >= 'a' && girdi[0] <= 'h' && girdi[1] >= '1' && girdi[1] <= '8' &&
           girdi[2] >= 'a' && girdi[2] <= 'h' && girdi[3] >= '1' && girdi[3] <= '8';
}

int tasHareketEt(char *hareket) {
    int baslangicX = 8 - (hareket[1] - '0');
    int baslangicY = hareket[0] - 'a';
    int hedefX = 8 - (hareket[3] - '0');
    int hedefY = hareket[2] - 'a';

    char tas = tahta[baslangicX][baslangicY];

    if (tas == ' ' || !tasHareketiGecerli(tas, baslangicX, baslangicY, hedefX, hedefY)) {
        printf("Gecersiz hamle!\n");
        return 0;
    }

    char hedefTas = tahta[hedefX][hedefY];
    tahta[hedefX][hedefY] = tas;
    tahta[baslangicX][baslangicY] = ' ';

    char kral = isupper(tas) ? 'S' : 's';
    if (sahTehditAltindaMi(kral)) {
        tahta[baslangicX][baslangicY] = tas;
        tahta[hedefX][hedefY] = hedefTas;
        printf("Sah tehdit altinda! Gecersiz hamle.\n");
        return 0;
    }

    if (sahMatMi(kral)) {
        tahta[baslangicX][baslangicY] = tas;
        tahta[hedefX][hedefY] = hedefTas;
        printf("Sah mat durumu! Hamle geçersiz.\n");
        return 0;
    }

    if (hedefTas != ' ') {
        printf("%c tasi yendi!\n", hedefTas);
    }

    return 1;
}

int main() {
    char hareket[5];
    while (1) {
        tahtaGoster();
        printf("Hamlenizi girin (orn: e2e4, cikis yazin): ");
        scanf("%s", hareket);

        if (strcmp(hareket, "cikis") == 0) {
            printf("Oyun sonlandiriliyor. Tesekkurler!\n");
            break;
        }

        if (!gecerliGirdi(hareket)) {
            printf("Gecersiz giris! Lutfen tekrar deneyin.\n");
            continue;
        }
        if ((beyazSira && islower(tahta[8 - (hareket[1] - '0')][hareket[0] - 'a'])) || 
            (!beyazSira && isupper(tahta[8 - (hareket[1] - '0')][hareket[0] - 'a']))) {
                printf("Sira rakipte! Lutfen kendi taslarinizla oynayin.\n");
        continue;
    }

        if ( tasHareketEt(hareket)) {
            siraDegistir();

            if (sahTehditAltindaMi('S')) {
                printf("Beyaz sah tehdit altinda!\n");
                if (sahMatMi('S')) {
                    printf("Siyah kazandi! Sah mat.\n");
                    break;
                }
            }

            if (sahTehditAltindaMi('s')) {
                printf("Siyah sah tehdit altinda!\n");
                if (sahMatMi('s')) {
                    printf ("Beyaz kazandi! Sah mat.\n");
                    break;
                }
            }

            printf("Hamle basariyla yapildi.\n");
        } else {
            printf("Hamle yapilamadi.\n");
        }
    }
    return 0;
}
