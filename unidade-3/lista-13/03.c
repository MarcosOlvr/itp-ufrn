#include <stdio.h>

typedef struct {
    int dia;
    int mes;
    int ano;
} Data;

typedef enum {
    ROTINA,
    PRIORITARIA,
    URGENTE
} Prioridade;

typedef struct {
    char nome[50];
    Data data;
    Prioridade prioridade;
} Consulta;

int antes(Data a, Data b);
int vem_antes(Consulta a, Consulta b);
void ordenar(Consulta v[], int n);
const char *nome_prioridade(Prioridade p);

int main(void)
{
    Consulta agenda[50];
    int n, i, p;
    int rotina = 0, prioritaria = 0, urgente = 0;

    if (scanf("%d", &n) != 1 || n < 1 || n > 50) {
        return 1;
    }

    for (i = 0; i < n; i++) {
        if (scanf("%49s %d %d %d %d", agenda[i].nome,
                  &agenda[i].data.dia, &agenda[i].data.mes,
                  &agenda[i].data.ano, &p) != 5 || p < 0 || p > 2) {
            return 1;
        }
        agenda[i].prioridade = (Prioridade) p;
    }

    ordenar(agenda, n);

    for (i = 0; i < n; i++) {
        printf("%02d/%02d/%04d %s (%s)\n",
               agenda[i].data.dia, agenda[i].data.mes, agenda[i].data.ano,
               agenda[i].nome, nome_prioridade(agenda[i].prioridade));

        switch (agenda[i].prioridade) {
            case ROTINA:      
                rotina++;      
                break;
            case PRIORITARIA: 
                prioritaria++; 
                break;
            case URGENTE:     
                urgente++;     
                break;
        }
    }

    printf("rotina: %d\n", rotina);
    printf("prioritaria: %d\n", prioritaria);
    printf("urgente: %d\n", urgente);

    return 0;
}

int antes(Data a, Data b)
{
    if (a.ano != b.ano) {
        return a.ano < b.ano;
    }
    if (a.mes != b.mes) {
        return a.mes < b.mes;
    }
    return a.dia < b.dia;
}

int vem_antes(Consulta a, Consulta b)
{
    if (antes(a.data, b.data)) {
        return 1;
    }
    if (antes(b.data, a.data)) {
        return 0;
    }
    return a.prioridade > b.prioridade;
}

void ordenar(Consulta v[], int n)
{
    int i, j;
    Consulta chave;

    for (i = 1; i < n; i++) {
        chave = v[i];
        j = i - 1;
        while (j >= 0 && vem_antes(chave, v[j])) {
            v[j + 1] = v[j];
            j--;
        }
        v[j + 1] = chave;
    }
}

const char *nome_prioridade(Prioridade p)
{
    switch (p) {
        case ROTINA:      
            return "rotina";
        case PRIORITARIA: 
            return "prioritaria";
        case URGENTE:     
            return "urgente";
    }
    return "";
}