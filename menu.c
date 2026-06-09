#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

long long mod_pow(long long base, long long expoente, long long modulo) {
    long long resultado = 1;
    base = base % modulo;

    while (expoente > 0) {
        if (expoente % 2 == 1) {
            resultado = (resultado * base) % modulo;
        }
        base = (base * base) % modulo;
        expoente = expoente / 2;
    }
    return resultado;
}
long long encontrarD(long long e, long long p, long long q) {
    long long phi;
    long long d = 1;
    phi = (p - 1) * (q - 1);

    while ((d * e) % phi != 1) {
        d++;
    }
    return d;
}
int gerarChavePub(long long p, long long q, long long e) {

    for (int i = 2; i <= sqrt(p); i++) {
        if (p % i == 0) {
            return 1;
        }
    }
    for (int i = 2; i <= sqrt(q); i++) {
        if (q % i == 0) {
            return 2;
        }
    }

    long long n = p * q;
    long long phi = (p - 1) * (q - 1);

    for (int i = 2; i <= sqrt(phi); i++) {
        if (phi % i == 0 && e % i == 0) {
            return 3;
        }
    }

    FILE *arquivo = fopen("chavepub.txt", "w");
    if (arquivo == NULL) {
        return 4;
    }

    fprintf(arquivo, "n= %lld\ne= %lld", n, e);
    fclose(arquivo);

    return 0;
}

void encriptar(char *mensagem, long long mensagemencriptada[], long long n, long long e) {
    int i = 0;
    while (mensagem[i] != '\0') {
        int ascii_val = (int)mensagem[i];

        if (ascii_val < 32 || ascii_val > 126) {
            ascii_val = 32;
        }
        mensagemencriptada[i] = mod_pow((long long)ascii_val, e, n);
        i++;
    }
}

int encriptarMenu(char *mensagem, long long n, long long e) {
    size_t len = strlen(mensagem);
  
    if (len > 0 && mensagem[len - 1] == '\n') {
        mensagem[len - 1] = '\0';
        len--;
    }
    if (len == 0) return 1;

    long long *resultado = malloc(len * sizeof(long long));
    if (resultado == NULL) return 1;

    encriptar(mensagem, resultado, n, e);

    FILE *arq = fopen("textEncript.txt", "w");
    if (arq == NULL) {
        free(resultado);
        return 1;
    }
    for (size_t i = 0; i < len; i++) {
        fprintf(arq, "%lld", resultado[i]);
        if (i < len - 1) {
            fprintf(arq, " ");
        }
    }

    fclose(arq);
    free(resultado);
    
    return 0;
}
void descriptografar(long long mensagemencriptada[], int tamanho, long long d, long long n) {
    char mensagem[100];
    int i = 0;

    while (i < tamanho) {
        long long m = mod_pow(mensagemencriptada[i], d, n);
        mensagem[i] = (char)m;
        i++;
    }
    mensagem[tamanho] = '\0';

    FILE *arquivo = fopen("textDencript.txt", "w");
    if (arquivo == NULL) {
        return;
    }

    fprintf(arquivo, "%s", mensagem);
    printf("%s\n", mensagem);

    fclose(arquivo);
}

int desencriptarMenu(long long p, long long q, int e) {
    long long n, d;
    FILE *arquivo;
    long long criptografada[100], numero;
    int tamanho = 0;

    n = p * q;
    d = encontrarD(e, p, q);
    
    arquivo = fopen("textEncript.txt", "r");
    if (arquivo == NULL) {
        return 0;
    }

    while (fscanf(arquivo, "%lld", &numero) == 1) {
        criptografada[tamanho] = numero;
        tamanho++;
    }
    fclose(arquivo);

    descriptografar(criptografada, tamanho, d, n);

    return 1;
}
