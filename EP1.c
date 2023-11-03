#include <stdio.h>

static char alfabeto[3] = "ab";

typedef struct Transicao {
  char valor[11];
  char a[11];
  char b[11];
} Transicao;

char* strCopy(char copiada[], char copiar[]){
	int i = 0;
	while(copiar[i] != '\0'){
		copiada[i] = copiar[i];
        i++;
	}
    copiada[i] = copiar[i];
	return copiada;
}

int strLen(char string[]){
	int count = 0;
	while(string[count] != '\0'){
		count++;
	}
	return count;
}

void setZero(char string[]){
	int i;
	int size = strLen(string);
	
	for (i = 0; i < size; i++) {
		string[i] = '\0';
	}
}

int strCompare(char comparando[], char comparada[]){
	int i = 0;
	while(comparando[i] != '\0'){
		if (comparando[i] != comparada[i]){
			return 1;
		}
        i++;
	}
    if (comparando[i] != comparada[i]){
			return 1;
    }
	return 0;
}

void constroi(Transicao sigma[], char estados[][11], char palavra[11]){
    int i;
    int j;
    int k;

    for (i = 0; i <= strLen(palavra)+1; i++) {
        
        strCopy(sigma[i].valor, estados[i]);

        if (i == 0){
            if (estados[1][0] == alfabeto[0]){
                strCopy(sigma[0].a, estados[1]);
                strCopy(sigma[0].b, estados[0]);
            }
            else{
                strCopy(sigma[0].a, estados[0]);
                strCopy(sigma[0].b, estados[1]);
            }
            continue;
        }

        if (strCompare(estados[i], palavra) == 0){
            strCopy(sigma[i].a, estados[i]);
            strCopy(sigma[i].b, estados[i]);
            break;
        }

        char proxima[11];
        setZero(proxima);
        strCopy(proxima, estados[i]);
        proxima[i] = alfabeto[0];

        if (strCompare(estados[i+1], proxima) == 0){
            strCopy(sigma[i].a, estados[i+1]);
            
            int encontrado = 0;
            char trecho[11];
            for (j = 0; j <= i; j++){
                for (k = j; k < i; k++){
                    trecho[k-j] = proxima[k];
                }
                trecho[k-j] = alfabeto[1];
                trecho[k-j+1] = '\0';

                for (k = i; k >= 0; k--){
                    if(strCompare(estados[k], trecho) == 0 || (j == i && k == 0)){
                        encontrado = 1;
                        strCopy(sigma[i].b, estados[k]);
                        break;
                    }
                }

                if (encontrado == 1){
                    break;
                }
            }
        }
        else{
            strCopy(sigma[i].b, estados[i+1]);

            int encontrado = 0;
            char trecho[11];
            for (j = 0; j <= i; j++){
                for (k = j; k < i; k++){
                    trecho[k-j] = proxima[k];
                }
                trecho[k-j] = alfabeto[0];
                trecho[k-j+1] = '\0';

                for (k = i; k >= 0; k--){
                    if(strCompare(estados[k], trecho) == 0 || (j == i && k == 0)){
                        encontrado = 1;
                        strCopy(sigma[i].a, estados[k]);
                        break;
                    }
                }

                if (encontrado == 1){
                    break;
                }
            }
        }
    }
}

char* percorre(Transicao sigma[11], char estadoAtual[11],char caractere){
    int i;
    for (i = 0; i < 11; i++){
        if (strCompare(sigma[i].valor, estadoAtual) == 0){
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

    scanf("%s", palavra);
    
    scanf("%d", &nTestes);
    if (nTestes > 1000 || nTestes <= 0){
        printf("Insira um numero valido!");
        return 1;
    }

    char testes[nTestes][201];
    for (i = 0; i < nTestes; i++){
        setZero(testes[i]);
        scanf("%s", testes[i]);
    }

    char estados[strLen(palavra)+1][11];
    strCopy(estados[0], "eps");
    
    char estado[11];
    for (i = 1; i <= strLen(palavra); i++) {
        setZero(estado);
        setZero(estados[i]);
        estado[0] = palavra[0];
        for (j = 1; j < i; j++){
            estado[j] = palavra[j];
        }
        estado[j] = '\0';
        strCopy(estados[i], estado);
    }

    Transicao sigma[strLen(palavra)+1];
    constroi(sigma, estados, palavra);

    for (i = 0; i <= strLen(palavra); i++) {
        printf("%s %s %s\n", sigma[i].valor, sigma[i].a, sigma[i].b);
    }

    int valid;
    for (i = 0; i < nTestes; i++) {
        valid = 1;
        strCopy(estadoAtual, "eps");

        for (j = 0; j < strLen(testes[i]); j++){
            if (testes[i][j] != 'a' && testes[i][j] != 'b'){
                valid = 0;
                break;
            }
            strCopy(estadoAtual, percorre(sigma, estadoAtual, testes[i][j]));
        }
        if (strCompare(estadoAtual, palavra) == 0 && valid == 1){
            printf("1\n");
        }
        else{
            printf("0\n");
        }
    }

    return 0;
}
