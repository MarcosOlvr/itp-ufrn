#include <stdio.h>
#include <string.h>

int palindrome(const char s[], int inicio, int fim);
int conta(const char *s, char c);

int main(void)
{
    char palavra[100];
    char letra;
    int tamanho;

    if (scanf("%99s %c", palavra, &letra) != 2) {
        return 1;
    }

    tamanho = (int) strlen(palavra);

    printf("palindrome: %s\n", palindrome(palavra, 0, tamanho - 1) ? "sim" : "nao");
    printf("letra %c: %d\n", letra, conta(palavra, letra));

    return 0;
}

int palindrome(const char s[], int inicio, int fim)
{
    if (inicio >= fim) {
        return 1;
    }
    if (s[inicio] != s[fim]) {
        return 0;
    }
    return palindrome(s, inicio + 1, fim - 1);
}

int conta(const char *s, char c)
{
    if (*s == '\0') {
        return 0;
    }
    return (*s == c) + conta(s + 1, c);
}