#include <stdio.h>
#include <stdlib.h>

struct dugum {
    int veri;
    struct dugum* sol;
    struct dugum* sag;
};

struct dugum* yeniDugum(int _veri) {
    struct dugum* dugum = (struct dugum*)malloc(sizeof(struct dugum));
    dugum->veri = _veri;
    dugum->sol = NULL;
    dugum->sag = NULL;
    return dugum;
}

int duzeyGetir(struct dugum* root, int hedef) {
    static int duzey = 0; //duzeyi tekrar cagirdigimizda degerini korumasi icin.
    
	int solDuzey,sagDuzey; //eger kok dugum olmazsa kullanýlacak duzey degiskenleri.

    if (root == NULL) { //agac bos mu? veya örnegin özyinemeli fonksiyonda sol cocugu olmayan elemanlar icin fonksiyonu -1 ile dondurme.
        return -1;
    }
    
    if (root->veri == hedef) { //veri ile karsýlastýrma eger esitse duzeyi dondur.(dugmumuz eger kok degilse solduzey veya sagduzeye esitlenir.)
        return duzey;
    }
    
    duzey++; //sol veya sag alt agaca geciceðimiz icin dugum arttýrma.
    
    
/*
solDuzey sürekli bir biçimde sol alta inerek karþýlaþtýrma yapar.Eðer bulunmazsa -1 döneceðinden(sonuna gelince root=NULL olur.)
ve artýk sola gitme iþlemi biter. Eger bulunursa return olarak solDuzey degiskenini verir ve duzey degiskenini 1 azaltir.
*/
	solDuzey = duzeyGetir(root->sol, hedef); 
    if (solDuzey != -1) { 
        duzey--; //duzeyi surekli arttýrmamak icin daha dogrusu koke gelirken sýfýrlamak icin her donuste birer birer azaltýyoruz.
        return solDuzey;
    }
    
	sagDuzey = duzeyGetir(root->sag, hedef);
    if (sagDuzey != -1) {
        duzey--;
        return sagDuzey;
    }
    
	duzey--; 
	/*duzey--; aciklamasi:
	eger solda ve sagda aranan eleman bulunamazsa onceki dugumun diger tarafýna gecicegimiz icin hesaplamalarda yanlislik olmasin diye duzeyi
	azaltip daha sonrasinda islemlerimizi onceki dugumun referansina gore yapmalýyýz.
	*/
    return -1;//agacta olmayan eleman icin calisir.
}
int main() {
    int duzey,i;
	struct dugum* root = yeniDugum(4);
    root->sol = yeniDugum(7);
    root->sag = yeniDugum(9);
    root->sol->sol = yeniDugum(8);
    root->sol->sag = yeniDugum(6);
    root->sag->sag = yeniDugum(2);
    root->sag->sag->sag = yeniDugum(3);
    root->sol->sol->sol = yeniDugum(1);
    root->sol->sol->sag = yeniDugum(10);
    root->sol->sol->sag->sag = yeniDugum(5);
    
	i=7;
    duzey=duzeyGetir(root, i);
    printf("eleman:%d duzey:%d\n",i, duzey);

    i=12;
    duzey=duzeyGetir(root, i);
    printf("eleman:%d duzey:%d\n",i, duzey);

    i=3;
    duzey=duzeyGetir(root, i);
    printf("eleman:%d duzey:%d\n",i, duzey);

    return 0;
}
