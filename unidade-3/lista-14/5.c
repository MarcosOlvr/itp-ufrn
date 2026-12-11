#include <stdio.h>

int soma_digitos(int n);
void binario(int n);

int main(void)
{
    int n;

    if (scanf("%d", &n) != 1 || n < 0) {
        return 1;
    }

    printf("soma dos digitos: %d\n", soma_digitos(n));
    printf("binario: ");
    binario(n);
    printf("\n");

    return 0;
}

int soma_digitos(int n)
{
    if (n == 0) {
        return 0;
    }
    return n % 10 + soma_digitos(n/10);
}

void binario(int n)
{
    if (n > 1) {
        binario(n/2);
    }
    printf("%d", n % 2);
}