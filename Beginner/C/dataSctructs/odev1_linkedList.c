#include <stdio.h>
#include <stdlib.h>

struct Node {
    int data;
    struct Node* next;
};

void ekle(struct Node** head_ref, int yeni_data) {
    struct Node* yeni_dugum = (struct Node*)malloc(sizeof(struct Node));
    yeni_dugum->data = yeni_data;
    yeni_dugum->next = (*head_ref);
    (*head_ref) = yeni_dugum;
}

void yazdir(struct Node* node) {
    while (node != NULL) {
        printf("%d ", node->data);
        node = node->next;
    }
    printf("\n");
}

void sil(struct Node** head_ref, int sil_data, int max_deger) {
    struct Node* mevcut = *head_ref;
    struct Node* onceki = NULL;
    int sayac = 0;

    while (mevcut != NULL) {
        if (mevcut->data == sil_data) {
            sayac++;
            if (sayac > max_deger) {
                struct Node* silinecek = mevcut;
                if (onceki != NULL) {
                    onceki->next = mevcut->next;
                } else {
                    *head_ref = mevcut->next;
                }
                mevcut = mevcut->next;
                free(silinecek);
                continue; 
            }
        }
        onceki = mevcut;
        mevcut = mevcut->next;
    }
}

void dugumleri_yerlestir(struct Node** head_ref, struct Node* onceki, struct Node* mevcut, struct Node* ayni_dugum, struct Node* ayni_onceki) {
    if (mevcut == NULL || ayni_dugum == NULL) return;

    if (ayni_onceki != NULL) {
        ayni_onceki->next = ayni_dugum->next;
    }

    ayni_dugum->next = mevcut->next;
    mevcut->next = ayni_dugum;
}

void gruplama(struct Node** head_ref, int max_deger) {
    struct Node* mevcut = *head_ref;

    while (mevcut != NULL) {
        struct Node* onceki = mevcut;
        struct Node* arastir = mevcut->next;
        struct Node* ayni_onceki = mevcut;

        while (arastir != NULL) {
            if (mevcut->data == arastir->data) {
                dugumleri_yerlestir(head_ref, onceki, mevcut, arastir, ayni_onceki);
                break;
            }
            ayni_onceki = arastir;
            arastir = arastir->next;
        }
        mevcut = mevcut->next;
    }

    struct Node* tarama = *head_ref;
    while (tarama != NULL) {
        sil(head_ref, tarama->data, max_deger);
        tarama = tarama->next;
    }
}

int main() {
    struct Node* head = NULL;
	int max_deger = 2;
	int sayi;
    //MANUEL GÝRME
	/*ekle(&head, 4);
    ekle(&head, 4);
    ekle(&head, 0);
    ekle(&head, 1);
    ekle(&head, 0);
    ekle(&head, 3);
    ekle(&head, 3);
    ekle(&head, 3);
    ekle(&head, 2);*/
    
	//KULLANICIDAN GÝRDÝ ALMA
    printf("Elamanlari giriniz (cikmak icin -1 girin):\n");
    while (1) {
        printf("Sayi: ");
        scanf("%d", &sayi);
        if (sayi == -1)  
            break;
        ekle(&head, sayi);  
    }
    
	printf("Gruplama oncesi liste:  ");
    yazdir(head);
	gruplama(&head, max_deger);
    printf("Gruplama sonrasi liste(max_deger = %d): ",max_deger);
    yazdir(head);

    return 0;
}
