#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <stdbool.h>

#define TAHTA_BOYUTU 8

char tahta[TAHTA_BOYUTU][TAHTA_BOYUTU] = {
    {'k', 'a', 'f', 'v', 's', 'f', 'a', 'k'},
    {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'},
    {'.', '.', '.', '.', '.', '.', '.', '.'},
    {'.', '.', '.', '.', '.', '.', '.', '.'},
    {'.', '.', '.', '.', '.', '.', '.', '.'},
    {'.', '.', '.', '.', '.', '.', '.', '.'},
    {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'},
    {'K', 'A', 'F', 'V', 'S', 'F', 'A', 'K'}
};

int tas_puani(char tas);
void tahta_yazdir();
int arada_tas_var_mi(int sx, int sy, int dx, int dy);
int gecerli_hamle(int sx, int sy, int dx, int dy);
void hamle_yap(int sx, int sy, int dx, int dy);
int şah_altında_mı(int sx, int sy);
bool tehdit_eden_tas_korunuyor_mu(int sx, int sy);
int şah_mat_mı();
void yapay_zeka_hamlesi(char *hamle);
void şah_durumunu_kontrol_et();
int şah_hareket_edebilir_mi(int sx, int sy);
int rok_yapabilir_mi(int sx, int sy, int dx, int dy);
void rok_yap(int sx, int sy, int dx, int dy);
void çoban_mat_kontrol();

int tas_puani(char tas) {
    switch (tolower(tas)) {
        case 'p': return 1; 
        case 'a': return 3; 
        case 'f': return 3; 
        case 'k': return 5;
        case 'v': return 9; 
        case 's': return 100; 
        default: return 0;
    }
}

void tahta_yazdir() {
    printf("    a   b   c   d   e   f   g   h  \n");
    printf("  +---+---+---+---+---+---+---+---+\n");
    for (int i = 0; i < TAHTA_BOYUTU; i++) {
        printf("%d |", TAHTA_BOYUTU - i);
        for (int j = 0; j < TAHTA_BOYUTU; j++) {
            printf(" %c |", tahta[i][j]);
        }
        printf(" %d\n", TAHTA_BOYUTU - i);
        printf("  +---+---+---+---+---+---+---+---+\n");
    }
    printf("    a   b   c   d   e   f   g   h  \n");
}

int arada_tas_var_mi(int sx, int sy, int dx, int dy) {
    if (sx == dx) {
        int min_y = sy < dy ? sy : dy;
        int max_y = sy > dy ? sy : dy;
        for (int i = min_y + 1; i < max_y; i++) {
            if (tahta[sx][i] != '.') return 1;
        }
    } else if (sy == dy) {
        int min_x = sx < dx ? sx : dx;
        int max_x = sx > dx ? sx : dx;
        for (int i = min_x + 1; i < max_x; i++) {
            if (tahta[i][sy] != '.') return 1;
        }
    } else if (abs(dx - sx) == abs(dy - sy)) {
        int step_x = (dx > sx) ? 1 : -1;    
        int step_y = (dy > sy) ? 1 : -1;
        for (int i = sx + step_x, j = sy + step_y; i != dx && j != dy; i += step_x, j += step_y) {
            if (tahta[i][j] != '.') return 1;
        }
    }
    return 0;
}

int gecerli_hamle(int sx, int sy, int dx, int dy) {
    if (dx < 0 || dx >= TAHTA_BOYUTU || dy < 0 || dy >= TAHTA_BOYUTU) return 0;
    if (tahta[dx][dy] != '.' && isupper(tahta[sx][sy]) == isupper(tahta[dx][dy])) return 0;
    
    char tas = tahta[sx][sy];
    int dx_abs = abs(dx - sx);
    int dy_abs = abs(dy - sy);
    
    switch (tolower(tas)) {
        case 'p':
            if (islower(tas)) {
                if (sx == 1 && dx == 3 && sy == dy && tahta[dx][dy] == '.') return 1; 
                if (dx == sx + 1 && sy == dy && tahta[dx][dy] == '.') return 1; 
                if (dx == sx + 1 && dy_abs == 1 && isupper(tahta[dx][dy])) return 1; 
            } else {
                if (sx == 6 && dx == 4 && sy == dy && tahta[dx][dy] == '.') return 1; 
                if (dx == sx - 1 && sy == dy && tahta[dx][dy] == '.') return 1; 
                if (dx == sx - 1 && dy_abs == 1 && islower(tahta[dx][dy])) return 1; 
            }
            break;
        case 'k':
            if ((dx_abs <= 1 && dy_abs <= 1) && !(dx == sx && dy == sy)) return 1; 
            break;
        case 'a':
            if ((dx_abs == 2 && dy_abs == 1) || (dx_abs == 1 && dy_abs == 2)) return 1; 
            break;
        case 'f':
            if (dx_abs == dy_abs && !arada_tas_var_mi(sx, sy, dx, dy)) return 1; 
            break;
        case 'v':
            if ((sx == dx || sy == dy) && !arada_tas_var_mi(sx, sy, dx, dy)) return 1; 
            if (dx_abs == dy_abs && !arada_tas_var_mi(sx, sy, dx, dy)) return 1; 
            break;
        case 's':
            if (dx_abs <= 1 && dy_abs <= 1) return 1; 
            break;
    }
    return 0;
}

void hamle_yap(int sx, int sy, int dx, int dy) {
    tahta[dx][dy] = tahta[sx][sy]; 
    tahta[sx][sy] = '.';   
}

int şah_altında_mı(int sx, int sy) {
    char tas = tahta[sx][sy];
    for (int i = 0; i < TAHTA_BOYUTU; i++) {
        for (int j = 0; j < TAHTA_BOYUTU; j++) {
            if (islower(tahta[i][j]) && gecerli_hamle(i, j, sx, sy)) {
                return 1; 
            }
        }
    }
    return 0; 
}

bool tehdit_eden_tas_korunuyor_mu(int sx, int sy) {
    for (int i = 0; i < TAHTA_BOYUTU; i++) {
        for (int j = 0; j < TAHTA_BOYUTU; j++) {
            if (islower(tahta[i][j])) {
                if (gecerli_hamle(i, j, sx, sy)) {
                    return true; 
                }
            }
        }
    }
    return false; 
}

int şah_mat_mı() {
    for (int i = 0; i < TAHTA_BOYUTU; i++) {
        for (int j = 0; j < TAHTA_BOYUTU; j++) {
            if (isupper(tahta[i][j])) { 
                if (şah_altında_mı(i, j)) {
                    for (int x = 0; x < TAHTA_BOYUTU; x++) {
                        for (int y = 0; y < TAHTA_BOYUTU; y++) {
                            if (gecerli_hamle(i, j, x, y)) {
                                return 0; 
                            }
                        }
                    }
                    if (!tehdit_eden_tas_korunuyor_mu(i, j)) {
                        return 1; 
                    }
                }
            }
        }
    }
    return 0; 
}

void yapay_zeka_hamlesi(char *hamle) {
    int en_iyi_skor = -1000;
    int sx, sy, dx, dy;

    if (strcmp(hamle, "e2e4") == 0) {
        printf("Yapay Zeka hamlesi: Ng8f6\n");
        hamle_yap(0, 6, 2, 5); 
        return;
    } else if (strcmp(hamle, "e2e4 e7e5") == 0) {
        printf("Yapay Zeka hamlesi: Ng8f6\n");
        hamle_yap(0, 6, 2, 5); 
        return;
    } else if (strcmp(hamle, "e2e4 c7c5") == 0) {
        printf("Yapay Zeka hamlesi: Ng8f6\n");
        hamle_yap(0, 6, 2, 5); 
        return;
    } else if (strcmp(hamle, "e2e4 e7e6") == 0) {
        printf("Yapay Zeka hamlesi: d2d4\n");
        hamle_yap(6, 3, 4, 3); 
        return;
    }

    for (int i = 0; i < TAHTA_BOYUTU; i++) {
        for (int j = 0; j < TAHTA_BOYUTU; j++) {
            if (islower(tahta[i][j])) { 
                for (int x = 0; x < TAHTA_BOYUTU; x++) {
                    for (int y = 0; y < TAHTA_BOYUTU; y++) {
                        if (gecerli_hamle(i, j, x, y)) {
                            int skor = tas_puani(tahta[x][y]); 
                            
                            if (isupper(tahta[x][y])) {
                                skor += 10; 
                            }
                           
                            if (tehdit_eden_tas_korunuyor_mu(x, y)) {
                                skor -= 5; 
                            }
                            if (skor > en_iyi_skor) {
                                en_iyi_skor = skor;
                                sx = i; sy = j; dx = x; dy = y;
                            }
                        }
                    }
                }
            }
        }
    }
    if (en_iyi_skor > -1000) { 
        hamle_yap(sx, sy, dx, dy);
        printf("Yapay Zeka hamlesi: %c%d%c%d\n", 'a' + sy, TAHTA_BOYUTU - sx, 'a' + dy, TAHTA_BOYUTU - dx);
    }
}

void şah_durumunu_kontrol_et() {
    for (int i = 0; i < TAHTA_BOYUTU; i++) {
        for (int j = 0; j < TAHTA_BOYUTU; j++) {
            if (isupper(tahta[i][j]) && şah_altında_mı(i, j)) {
                if (!şah_hareket_edebilir_mi(i, j) && !tehdit_eden_tas_korunuyor_mu(i, j)) {
                    printf("Şah mat! Oyun bitti.\n");
                    exit(0);
                } else {
                    printf("Şah tehdit altında degil, ancak başka bir hamle yapabilirsiniz.\n");
                }
            }
        }
    }
}

int şah_hareket_edebilir_mi(int sx, int sy) {
    for (int x = sx - 1; x <= sx + 1; x++) {
        for (int y = sy - 1; y <= sy + 1; y++) {
            if (x >= 0 && x < TAHTA_BOYUTU && y >= 0 && y < TAHTA_BOYUTU) {
                if (gecerli_hamle(sx, sy, x, y)) {
                    return 1; 
                }
            }
        }
    }
    return 0; 
}

int rok_yapabilir_mi(int sx, int sy, int dx, int dy) {
    if (tahta[sx][sy] != 'K' && tahta[sx][sy] != 'k') return 0; 
    if (tahta[dx][dy] != 'A' && tahta[dx][dy] != 'a') return 0; 
    if (şah_altında_mı(sx, sy)) return 0; 

    int direction = (dy > sy) ? 1 : -1;
    for (int i = sy + direction; i != dy; i += direction) {
        if (tahta[sx][i] != '.') return 0; 
    }
    int new_king_x = sx;
    int new_king_y = sy + (direction * 2);
    if (şah_altında_mı(new_king_x, new_king_y)) return 0; 
    return 1; 
}

void rok_yap(int sx, int sy, int dx, int dy) {
    int direction = (dy > sy) ? 1 : -1;
    tahta[sx][sy] = '.'; 
    tahta[sx][sy + (direction * 2)] = 'K'; 
    tahta[dx][dy] = '.'; 
    tahta[sx][sy + direction] = 'A'; 
}

void çoban_mat_kontrol() {
    if (tahta[0][4] == 'k' && tahta[1][4] == 'p' && tahta[1][5] == 'p' && tahta[2][5] == 'p' && tahta[0][5] == 'f') {
        printf("Çoban matı! Oyun bitti.\n");
        exit(0);
    }
}

int main() {
    char hamle[6];
    tahta_yazdir();
    while (1) {
        printf("Hamlenizi girin (örn: e2e4 veya 'bitir' yazarak çıkın): ");
        scanf("%s", hamle);
        
        if (strcmp(hamle, "bitir") == 0) {
            printf("Oyun bitti!\n");
            break;
        }

        if (strcmp(hamle, "rok") == 0) {
            int sx, sy, dx, dy;
            if (isupper(tahta[7][4])) { 
                sx = 7; sy = 4;
                if (tahta[7][7] == 'A' && rok_yapabilir_mi(sx, sy, 7, 7)) {
                    rok_yap(sx, sy, 7, 7);
                } else if (tahta[7][0] == 'A' && rok_yapabilir_mi(sx, sy, 7, 0)) {
                    rok_yap(sx, sy, 7, 0);
                } else {
                    printf("Beyaz şah için rok yapamazsınız!\n");
                }
            } else if (islower(tahta[0][4])) { 
                sx = 0; sy = 4;
                if (tahta[0][7] == 'a' && rok_yapabilir_mi(sx, sy, 0, 7)) {
                    rok_yap(sx, sy, 0, 7);
                } else if (tahta[0][0] == 'a' && rok_yapabilir_mi(sx, sy, 0, 0)) {
                    rok_yap(sx, sy, 0, 0);
                } else {
                    printf("Siyah şah için rok yapamazsınız!\n");
                }
            }
            tahta_yazdir();
            continue;
        }

        if (strlen(hamle) == 4) {
            int sx = TAHTA_BOYUTU - (hamle[1] - '0'); 
            int sy = hamle[0] - 'a'; 
            int dx = TAHTA_BOYUTU - (hamle[3] - '0'); 
            int dy = hamle[2] - 'a'; 

            // Taşın şah altında olup olmadığını kontrol et
            if (şah_altında_mı(sx, sy) && isupper(tahta[sx][sy])) {
                printf("Şah tehdit altında olduğu için bu taşı oynayamazsınız!\n");
                continue;
            }
          
            if (gecerli_hamle(sx, sy, dx, dy)) {
                hamle_yap(sx, sy, dx, dy);
                tahta_yazdir();
                şah_durumunu_kontrol_et();
                çoban_mat_kontrol(); 
                if (şah_mat_mı()) {
                    printf("Şah mat! Oyun bitti.\n");
                    break;
                }
                
                // Yapay zeka hamlesi
                yapay_zeka_hamlesi(hamle); 
                tahta_yazdir();
                şah_durumunu_kontrol_et();
                çoban_mat_kontrol(); 
                
                if (şah_mat_mı()) {
                    printf("Yapay zeka şah mat! Oyun bitti.\n");
                    break;
                }
            } else {
                printf("Geçersiz hamle! Tekrar deneyin.\n");
            }
        } else {
            printf("Geçersiz hamle formatı! Lütfen doğru formatta girin.\n");
        }
    }
    return 0;
}