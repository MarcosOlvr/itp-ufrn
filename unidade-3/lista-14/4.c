#include <stdio.h>

long long potencia(int base, int exp, int *chamadas);
long long potencia_rapida(int base, int exp, int *chamadas);

int main(void)
{
    int base, exp;
    int chamadas;
    long long r;

    if (scanf("%d %d", &base, &exp) != 2 || exp < 0) {
        return 1;
    }

    chamadas = 0;
    r = potencia(base, exp, &chamadas);
    printf("potencia(%d, %d) = %lld, chamadas: %d\n", base, exp, r, chamadas);

    chamadas = 0;
    r = potencia_rapida(base, exp, &chamadas);
    printf("rapida(%d, %d) = %lld, chamadas: %d\n", base, exp, r, chamadas);

    return 0;
}

long long potencia(int base, int exp, int *chamadas)
{
    (*chamadas)++;
    if (exp == 0) {
        return 1;
    }
    return base * potencia(base, exp - 1, chamadas);
}

long long potencia_rapida(int base, int exp, int *chamadas)
{
    long long metade;

    (*chamadas)++;
    if (exp == 0) {
        return 1;
    }
    metade = potencia_rapida(base, exp / 2, chamadas);
    if (exp % 2 == 0) {
        return metade * metade;
    }
    return metade * metade * base;
}

/*
 rápida poucas chamadas:
 A cada chamada o expoente cai pela metade, e não de 1 em 1. 
 Então o número de chamadas cresce com a quantidade de vezes que dá para dividir o expoente por 2 
 até chegar a 0, mais a chamada final.

 Para um expoente perto de 1000: 1000 -> 500 -> 250 -> 125 -> 62 -> 31
 -> 15 -> 7 -> 3 -> 1 -> 0, ou seja, cerca de 11 chamadas. 
 A versão simples faria 1001.
 */