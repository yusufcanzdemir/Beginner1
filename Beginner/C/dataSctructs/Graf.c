#include <stdio.h>
#include <stdlib.h>

typedef struct dugum {
    int bDugum;              
    struct dugum* next;       
} dugum;


typedef struct graf {
    int topDugum;         
    dugum** adjLists;       
} graf;

graf* grafOlustur(int toplamDugum) {
    graf* yeniGraf = malloc(sizeof(graf));
    yeniGraf->topDugum = toplamDugum;
    yeniGraf->adjLists = malloc(toplamDugum * sizeof(dugum*));
    int i = 0;
	for (i; i < toplamDugum; i++) {
        yeniGraf->adjLists[i] = NULL; 
    }
    return yeniGraf;
}

void baglantiEkle(graf* g, int kaynak, int hedef) {
    dugum* yeniDugum = malloc(sizeof(dugum));
    yeniDugum->bDugum = hedef;
    yeniDugum->next = g->adjLists[kaynak];
    g->adjLists[kaynak] = yeniDugum;
    yeniDugum = malloc(sizeof(dugum));
    yeniDugum->bDugum = kaynak;
    yeniDugum->next = g->adjLists[hedef];
    g->adjLists[hedef] = yeniDugum;
}

void grafiYazdir(graf* g) {
    int i = 0;
	for (i; i < g->topDugum; i++) {
        dugum* temp = g->adjLists[i];
        printf("Dugum %d:", i);
        while (temp) {
            printf(" -> %d", temp->bDugum);
            temp = temp->next;
        }
        printf("\n");
    }
}

int main(){
	graf* g = grafOlustur(5);

    baglantiEkle(g, 0, 1);
    baglantiEkle(g, 0, 4);
    baglantiEkle(g, 1, 2);
    baglantiEkle(g, 1, 3);
    baglantiEkle(g, 1, 4);
    baglantiEkle(g, 2, 3);
    baglantiEkle(g, 3, 4);

    grafiYazdir(g);

    return 0;
}
