#include <stdio.h>
#include <stdlib.h>
struct dugum {
    int veri;
    int yukseklik;
    struct dugum *sol;
    struct dugum *sag;
};
struct dugum* yeniDugum(int veri) {
    struct dugum* dugum = (struct dugum*)malloc(sizeof(struct dugum));
    dugum->veri = veri;
    dugum->yukseklik = 1;
    dugum->sol = NULL;
    dugum->sag = NULL;
    return dugum;
}
int yukseklik(struct dugum* N) {
    if (N == NULL)
        return 0;
    return N->yukseklik;
}
int max(int a, int b) {
    return (a > b) ? a : b;
}

// Sað dönüþ iþlemi
struct dugum* sagDonus(struct dugum* y) {
    struct dugum* x = y->sol;
    struct dugum* T2 = x->sag;

    // Dönüþ iþlemi
    x->sag = y;
    y->sol = T2;

    // Yükseklikleri güncelle
    y->yukseklik = max(yukseklik(y->sol), yukseklik(y->sag)) + 1;
    x->yukseklik = max(yukseklik(x->sol), yukseklik(x->sag)) + 1;

    return x;
}

// Sol dönüþ iþlemi
struct dugum* solDonus(struct dugum* x) {
    struct dugum* y = x->sag;
    struct dugum* T2 = y->sol;

    // Dönüþ iþlemi
    y->sol = x;
    x->sag = T2;

    // Yükseklikleri güncelle
    x->yukseklik = max(yukseklik(x->sol), yukseklik(x->sag)) + 1;
    y->yukseklik = max(yukseklik(y->sol), yukseklik(y->sag)) + 1;

    return y;
}

int dengeFaktoru(struct dugum* N) {
    if (N == NULL)
        return 0;
    return yukseklik(N->sol) - yukseklik(N->sag);
}

struct dugum* ekle(struct dugum* dugum, int veri) {
    if (dugum == NULL)
        return yeniDugum(veri);

    if (veri < dugum->veri)
        dugum->sol = ekle(dugum->sol, veri);
    else if (veri > dugum->veri)
        dugum->sag = ekle(dugum->sag, veri);
    else 
        return dugum;

    // 2. Düðümün yüksekliðini güncelle
    dugum->yukseklik = 1 + max(yukseklik(dugum->sol), yukseklik(dugum->sag));

    // 3. Denge faktörünü hesapla
    int denge = dengeFaktoru(dugum);

    // 4. Denge faktörüne göre dönüþ iþlemleri

    // Sol-Sol durumu
    if (denge > 1 && veri < dugum->sol->veri)
        return sagDonus(dugum);

    // Sað-Sað durumu
    if (denge < -1 && veri > dugum->sag->veri)
        return solDonus(dugum);

    // Sol-Sað durumu
    if (denge > 1 && veri > dugum->sol->veri) {
        dugum->sol = solDonus(dugum->sol);
        return sagDonus(dugum);
    }

    // Sað-Sol durumu
    if (denge < -1 && veri < dugum->sag->veri) {
        dugum->sag = sagDonus(dugum->sag);
        return solDonus(dugum);
    }

    return dugum;
}

void inorder(struct dugum* root) {
    if (root != NULL) {
        inorder(root->sol);
        printf("%d ", root->veri);
        inorder(root->sag);
    }
}

int main() {
    struct dugum* root = NULL;
    root = ekle(root, 10);
    root = ekle(root, 20);
    root = ekle(root, 30);
    root = ekle(root, 40);
    root = ekle(root, 50);
    root = ekle(root, 25);
    root = ekle(root, 15);
    root = ekle(root, 5);
    root = ekle(root, 35);
    root = ekle(root, 45);

    printf("AVL agacinin sirali(inorder) gorunumu: ");
    inorder(root);
    return 0;
}
