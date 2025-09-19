#include <stdio.h>
#include <stdlib.h>
typedef struct {
    int matris[100][100];
    int dugumSayisi;
} Graf;
void grafOlustur(Graf *graf, int dugumSayisi); //graf olusturma fonksiyonu
void kenarEkle(Graf *graf, int kaynak, int hedef); //kenar ekleme fonksiyonu (yönsüz - iki taraflý)
int grafBoyama(Graf *graf, int renkSayisi, int renkler[], int dugum); //graf boyama fonksiyonu
void renkleriAta(Graf *graf, char *renkler[], int renkSayisi); // çözüm bulunmasý-bulunamamasý durumlarý için fonksiyon
int uygunMu(Graf *graf, int dugum, int renk, int renkler[]); // renklerin birbirine bagini inceleme fonksiyonu

void grafOlustur(Graf *graf, int dugumSayisi) {
    graf->dugumSayisi = dugumSayisi;
    int i = 0;
	for (i; i < dugumSayisi; i++) {
        int j = 0;
		for (j; j < dugumSayisi; j++) {
            graf->matris[i][j] = 0;
        }
    }
}

void kenarEkle(Graf *graf, int kaynak, int hedef) {
    if (kaynak >= 0 && kaynak < graf->dugumSayisi && hedef >= 0 && hedef < graf->dugumSayisi) {
        graf->matris[kaynak][hedef] = 1;
        graf->matris[hedef][kaynak] = 1;
    }
}

int uygunMu(Graf *graf, int dugum, int renk, int renkler[]) { 
    int i = 0;
	for (i; i < graf->dugumSayisi; i++) {
        if (graf->matris[dugum][i] == 1 && renkler[i] == renk) {
            return 0; 
        }
    }
    return 1;
}

int grafBoyama(Graf *graf, int renkSayisi, int renkler[], int dugum) {
    if (dugum == graf->dugumSayisi) {
        return 1; // sonuç baþarýlý bir sekilde renklendirildi.
    }
	int renk = 0;
    for (renk; renk < renkSayisi; renk++) {
        if (uygunMu(graf, dugum, renk, renkler)) {
            renkler[dugum] = renk; // dugumu boyama
            if (grafBoyama(graf, renkSayisi, renkler, dugum + 1)) {
                return 1; 
            }
            renkler[dugum] = -1; // sonuc kurallara uygun degilse geri don
        }
    }
    return 0; // sonuç basarýlý bir sekilde renklendirelemedi.
}

void renkleriAta(Graf *graf, char *renkler[], int renkSayisi) {
    int renkAtamalari[100];
    int i = 0;
	for (i; i < graf->dugumSayisi; i++) {
        renkAtamalari[i] = -1; 
    }
    if (!grafBoyama(graf, renkSayisi, renkAtamalari, 0)) {
        printf("Graf %d renk ile boyanamaz.\n", renkSayisi);
        return;
    }
    for (i=0; i < graf->dugumSayisi; i++) {
        printf("%d: %s\n", i, renkler[renkAtamalari[i]]);
    }
}

int main() {
    Graf graf;
    grafOlustur(&graf, 9);
    kenarEkle(&graf, 0, 1);
    kenarEkle(&graf, 0, 3);
    kenarEkle(&graf, 1, 2);
    kenarEkle(&graf, 1, 3);
    kenarEkle(&graf, 1, 5);
    kenarEkle(&graf, 2, 5);
    kenarEkle(&graf, 1, 4);
    kenarEkle(&graf, 4, 5);
    kenarEkle(&graf, 3, 6);
    kenarEkle(&graf, 4, 6);
    kenarEkle(&graf, 4, 7);
    kenarEkle(&graf, 4, 8);
    kenarEkle(&graf, 5, 8);
    kenarEkle(&graf, 7, 8);

    int renkSayisi;
    printf("renkSayisi : ");
    scanf("%d", &renkSayisi);

    char* renkler[renkSayisi];
    printf("renkler :\n");
    
	int i = 0;
	for (i; i < renkSayisi; i++) {
        renkler[i] = (char*)malloc(20 * sizeof(char)); 
        scanf("%s", renkler[i]); 
    }
    renkleriAta(&graf, renkler, renkSayisi);
	for (i; i < renkSayisi; i++) {
        free(renkler[i]); 
    }
    return 0;
}
