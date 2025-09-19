#include <stdio.h>
#include <stdlib.h>
#include <locale.h>

typedef int YiginVeriTipi;

typedef struct Dugum {
    YiginVeriTipi veri;
    struct Dugum *sonraki;
} Dugum;

typedef struct Yigin {
    Dugum *bas;
} Yigin;

void ekle(Yigin *yigin, YiginVeriTipi yeni);
YiginVeriTipi cikar(Yigin *yigin);
int bosmu(Yigin *yigin);
void listele(Yigin *yigin);
void enust(Yigin *yigin);

void ekle(Yigin *yigin, YiginVeriTipi yeni) {
    Dugum *yenidugum = (Dugum*)malloc(sizeof(Dugum));
    yenidugum->veri = yeni;
    yenidugum->sonraki = yigin->bas;
    yigin->bas = yenidugum;
    printf("%d yýðýna eklendi\n", yeni);
}

YiginVeriTipi cikar(Yigin *yigin) {
    if (bosmu(yigin)) {
        printf("Yýðýn yetersiz\n");
        return -1;
    }
    Dugum *ustdugum = yigin->bas;
    YiginVeriTipi gecici = ustdugum->veri;
    yigin->bas = yigin->bas->sonraki;
    free(ustdugum);
    return gecici;
}

int bosmu(Yigin *yigin) {
    return yigin->bas == NULL;
}

void listele(Yigin *yigin) {
    Dugum *p = yigin->bas;
    while (p) {
        printf("%d\n", p->veri);
        p = p->sonraki;
    }
}

void enust(Yigin *yigin) {
    if (bosmu(yigin)) {
        printf("Yýðýn boþ\n");
    } else {
        printf("Yýðýnýn en üstündeki eleman: %d\n", yigin->bas->veri);
    }
}

int main() {
    setlocale(LC_ALL, "Turkish");
    Yigin yigin;
    yigin.bas = NULL;
    int secim, yigin_elemani;
    while (1) {
        printf("Yýðýn Ýþlemi (Linked List)\n");
        printf("[1] Push(Ekle) iþlemi\n");
        printf("[2] Pop(Çýkar) iþlemi\n");
        printf("[3] Yýðýnda En üstteki eleman iþlemi\n");
        printf("[4] Yýðýn Gezme Ýþlemi\n");
        printf("[5] Cýkýþ\n");
        printf("Seçiminiz : ");
        scanf("%d", &secim);
        switch (secim) {
            case 1:
                printf("Bir Sayý giriniz : ");
                scanf("%d", &yigin_elemani);
                ekle(&yigin, yigin_elemani);
                break;
            case 2:
                yigin_elemani = cikar(&yigin);
                if (yigin_elemani != -1) {
                    printf("Yýðýndaki son eleman: %d\n", yigin_elemani);
                }
                break;
            case 3:
                enust(&yigin);
                break;
            case 4:
                listele(&yigin);
                break;
            case 5:
                return 0;
            default:
                printf("Lütfen doðru bir seçim girin : ");
        }
    }
    return 0;
}
