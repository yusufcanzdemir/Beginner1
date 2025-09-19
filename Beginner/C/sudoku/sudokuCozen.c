#include <stdio.h>
#include <stdbool.h>
int sudoku[9][9] = {
    {0, 0, 9, 0, 2, 0, 7, 0, 8},
    {5, 0, 4, 0, 0, 0, 0, 0, 0},
    {7, 0, 0, 8, 0, 1, 0, 0, 0},
    {0, 2, 0, 0, 8, 6, 0, 9, 0},
    {0, 0, 5, 0, 3, 0, 8, 0, 0},
    {0, 4, 0, 2, 7, 0, 0, 5, 0},
    {0, 0, 0, 9, 0, 8, 0, 0, 1},
    {0, 0, 0, 0, 0, 0, 6, 0, 7},
    {4, 0, 8, 0, 6, 0, 5, 0, 0}
};//29 deðiþken

void sudokuYazdir() {
    int satir, sutun;
    for (satir = 0; satir < 9; satir++) {
        for (sutun = 0; sutun < 9; sutun++) {
            printf("%d ", sudoku[satir][sutun]);
        }
        printf("\n");
    }
}

bool sayiGecerliMi(int satir, int sutun, int sayi) {
    int i, baslangicSatir, baslangicSutun;
    for (i = 0; i < 9; i++) {
        if (sudoku[satir][i] == sayi) {
            return false;
        }
    }
    for (i = 0; i < 9; i++) {
        if (sudoku[i][sutun] == sayi) {
            return false;
        }
    }
    baslangicSatir = (satir / 3) * 3;
    baslangicSutun = (sutun / 3) * 3;
    for (i = 0; i < 3; i++) {
        int j;
        for (j = 0; j < 3; j++) {
            if (sudoku[baslangicSatir + i][baslangicSutun + j] == sayi) {
                return false;
            }
        }
    }
    return true;
}

bool sudokuCoz() {
    int satir, sutun, sayi;
    for (satir = 0; satir < 9; satir++) {
        for (sutun = 0; sutun < 9; sutun++) {
            if (sudoku[satir][sutun] == 0) {
                for (sayi = 1; sayi <= 9; sayi++) {
                    if (sayiGecerliMi(satir, sutun, sayi)) {
                        sudoku[satir][sutun] = sayi;
                        if (sudokuCoz()) {
                            return true;
                        }
                        // Geri izleme yap
                        sudoku[satir][sutun] = 0;
                    }
                }
                return false;
            }
        }
    }
    return true;
}

int main() {
    printf("Orijinal:\n");
    sudokuYazdir();
    if (sudokuCoz()) {
        printf("Cozulmus:\n");
        sudokuYazdir();
    } else {
        printf("Sudoku cozulemedi.\n");
    }
    return 0;
}
