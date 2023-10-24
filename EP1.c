#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static char alfabeto[3] = "ab";

typedef struct Transicao {
  char valor[11];
  char a[11];
  char b[11];
} Transicao;

void constroi(Transicao sigma[], char estados[][11], char palavra[11]){
    // constroi o autômato
    int i;
    for (i = 0; i <= strlen(palavra)+1; i++) {
        
        strcpy(sigma[i].valor, estados[i]);

        if (i == 0){
            if (estados[1][0] == alfabeto[0]){
                strcpy(sigma[0].a, estados[1]);
                strcpy(sigma[0].b, estados[0]);
            }
            else{
                strcpy(sigma[0].a, estados[0]);
                strcpy(sigma[0].b, estados[1]);
            }
            continue;
        }

        if (strcmp(estados[i], palavra) == 0){
            strcpy(sigma[i].a, estados[i]);
            strcpy(sigma[i].b, estados[i]);
            break;
        }

        char proxima[11];
        memset (&proxima, 0, sizeof (proxima) );
        strcpy(proxima, estados[i]);
        proxima[i] = alfabeto[0];

        if (strcmp(estados[i+1], proxima) == 0){
            strcpy(sigma[i].a, estados[i+1]);

            if (alfabeto[1] == estados[1][0]){
                strcpy(sigma[i].b, estados[1]);
            }
            else{
                strcpy(sigma[i].b, estados[0]);
            }
        }
        else{
            strcpy(sigma[i].b, estados[i+1]);

            if (alfabeto[0] == estados[1][0]){
                strcpy(sigma[i].a, estados[1]);
            }
            else{
                strcpy(sigma[i].a, estados[0]);
            }
        }
    }
}

char* percorre(Transicao sigma[11], char estadoAtual[11],char caractere){
    int i;
    for (i = 0; i < 11; i++){
        if (strcmp(sigma[i].valor, estadoAtual) == 0){
            if (caractere == 'a'){
                return sigma[i].a;
            }
            else{
                return sigma[i].b;
            }
        }
    }
}

int main(){
    char palavra[11];
    int nTestes;
    char estadoAtual[11] = "eps";
    
    int i;
    int j;

    printf("\nDigite uma palavra: ");
    scanf("%s", palavra);
    // printf("%s\n ", palavra);

    printf("Numero de testes: ");
    scanf("%d", &nTestes);
    if (nTestes > 1000 || nTestes <= 0){
        printf("Insira um numero valido!");
        return 1;
    }

    char testes[nTestes][201];
    for (i = 0; i < nTestes; i++){
        memset (&testes[i], 0, sizeof (testes[i]) );
        printf("\nTeste %d: ", i+1);
        scanf("%s", testes[i]);
    }

    char estados[strlen(palavra)+1][11];
    strcpy(estados[0], "eps");
    
    char estado[11];
    for (i = 1; i <= strlen(palavra); i++) {
        memset (&estado, 0, sizeof (estado) );
        memset (&estados[i], 0, sizeof (estados[i]) );
        estado[0] = palavra[0];
        for (j = 1; j < i; j++){
            estado[j] = palavra[j];
        }
        estado[j] = '\0';
        strcpy(estados[i], estado);
    }

    Transicao sigma[strlen(palavra)+1];
    constroi(sigma, estados, palavra);
    strcpy(sigma[0].valor, "eps");

    for (i = 0; i <= strlen(palavra); i++) {
        printf("%s %s %s\n", sigma[i].valor, sigma[i].a, sigma[i].b);
    }

    int valid;
    for (i = 0; i < nTestes; i++) {
        valid = 1;
        strcpy(estadoAtual, "eps");

        for (j = 0; j < strlen(testes[i]); j++){
            if (testes[i][j] != 'a' && testes[i][j] != 'b'){
                valid = 0;
                break;
            }
            strcpy(estadoAtual, percorre(sigma, estadoAtual, testes[i][j]));
        }
        if (strcmp(estadoAtual, palavra) == 0 && valid == 1){
            printf("1\n");
        }
        else{
            printf("0\n");
        }
    }

    return 0;
}