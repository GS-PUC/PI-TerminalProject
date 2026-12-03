#include <stdio.h>

int verificarConfig(void) {

    FILE *arquivo = fopen("userpass.txt", "a");

    if (arquivo == NULL) {
        printf("Erro ao acessar o arquivo de configuracao.\n");
        return 0;
    }

    fclose(arquivo);

    return 1;
}
