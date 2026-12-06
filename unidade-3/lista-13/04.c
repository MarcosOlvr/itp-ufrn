/*
 a union guarda o int ou o float no mesmo espaço de memória e não sabe qual dos dois foi gravado. 
 se um int for gravado e lido como float, os mesmos 4 bytes são interpretados de outra forma e o resultado não faz sentido. 
 O campo tipo registra o que foi gravado, e quem lê a union consulta "tipo" antes.

 sensor (int) = 4, tipo (enum) = 4 e valor (union) = 4, porque int e float tem 4 bytes cada e a union 
 ocupa o tamanho do maior campo.
 4 + 4 + 4 = 12.
 */

#include <stdio.h>
#include <stdlib.h>

typedef enum {
    CONTAGEM,
    TEMPERATURA
} Tipo;

typedef struct {
    int sensor;
    Tipo tipo;
    union {
        int contagem;
        float temperatura;
    } valor;
} Leitura;

Leitura *ler_leituras(int n);
void imprimir(const Leitura *l);

int main(void)
{
    int n, i;
    int pessoas = 0, qtd_temperatura = 0;
    double soma_temperatura = 0.0;
    Leitura *v;

    if (scanf("%d", &n) != 1 || n < 0) {
        printf("entrada invalida\n");
        return 1;
    }

    if (n == 0) {
        printf("nenhuma leitura\n");
        return 0;
    }

    v = ler_leituras(n);
    if (v == NULL) {
        printf("entrada invalida\n");
        return 1;
    }

    for (i = 0; i < n; i++) {
        imprimir(&v[i]);

        switch (v[i].tipo) {
            case CONTAGEM:
                pessoas += v[i].valor.contagem;
                break;
            case TEMPERATURA:
                soma_temperatura += v[i].valor.temperatura;
                qtd_temperatura++;
                break;
        }
    }

    printf("pessoas: %d\n", pessoas);
    if (qtd_temperatura == 0) {
        printf("sem temperatura\n");
    } else {
        printf("temperatura media: %.1f\n", soma_temperatura / qtd_temperatura);
    }

    free(v);
    return 0;
}

Leitura *ler_leituras(int n)
{
    Leitura *v;
    char letra;

    v = (Leitura *) malloc(n * sizeof(Leitura));
    if (v == NULL) {
        return NULL;
    }

    for (int i = 0; i < n; i++) {
        if (scanf("%d %c", &v[i].sensor, &letra) != 2) {
            free(v);
            return NULL;
        }

        if (letra == 'C') {
            if (scanf("%d", &v[i].valor.contagem) != 1) {
                free(v);
                return NULL;
            }
            v[i].tipo = CONTAGEM;
        } else if (letra == 'T') {
            if (scanf("%f", &v[i].valor.temperatura) != 1) {
                free(v);
                return NULL;
            }
            v[i].tipo = TEMPERATURA;
        } else {
            free(v);
            return NULL;
        }
    }

    return v;
}

void imprimir(const Leitura *l)
{
    switch (l->tipo) {
        case CONTAGEM:
            printf("sensor %d: %d pessoas\n", l->sensor, l->valor.contagem);
            break;
        case TEMPERATURA:
            printf("sensor %d: %.1f graus\n", l->sensor, l->valor.temperatura);
            break;
    }
}