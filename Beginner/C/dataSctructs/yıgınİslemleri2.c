#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX 100

// Yýðýn (stack) yapýsýný tanýmlýyoruz
int stack[MAX];
int top = -1;

// Yýðýna öðe ekleme (push) fonksiyonu
void push(int value) {
    if (top < MAX - 1) {
        stack[++top] = value;
    } else {
        printf("Yýðýn dolu!\n");
    }
}

// Yýðýndan öðe çýkarma (pop) fonksiyonu
int pop() {
    if (top >= 0) {
        return stack[top--];
    } else {
        printf("Yýðýn boþ!\n");
        return 0;
    }
}

// Postfix ifadeyi hesaplama fonksiyonu
int evaluatePostfix(char* expression) {
    int i = 0;
	for (i = 0; expression[i] != '\0'; i++) {
        char ch = expression[i];
        
        // Eðer boþluksa atla
        if (ch == ' ') continue;

        // Eðer operandsa (sayýysa) yýðýna ekle
        if (isdigit(ch)) {
            int num = 0;
            
            // Çok basamaklý sayýlarý okumak için
            while (isdigit(expression[i])) {
                num = num * 10 + (expression[i] - '0');
                i++;
            }
            i--; // Bir sonraki karaktere gitmek için indeks azalt
            
            push(num);
        }
        // Ýþlemci durumunda
        else {
            int val2 = pop();
            int val1 = pop();
            
            switch (ch) {
                case '+':
                    push(val1 + val2);
                    break;
                case '-':
                    push(val1 - val2);
                    break;
                case '*':
                    push(val1 * val2);
                    break;
                case '/':
                    if (val2 != 0)
                        push(val1 / val2);
                    else {
                        printf("Sýfýra bölme hatasý!\n");
                        return 0;
                    }
                    break;
                default:
                    printf("Geçersiz iþlemci: %c\n", ch);
                    return 0;
            }
        }
    }

    return pop(); // Yýðýndaki son deðer sonucu verir
}

int main() {
    char expression[MAX];
    printf("Postfix ifadeyi giriniz: ");
    fgets(expression, MAX, stdin);

    int result = evaluatePostfix(expression);
    printf("Sonuç: %d\n", result);

    return 0;
}

