#include <stdio.h>

void verificarConfig(void) {

    FILE *arquivo = fopen("usuarios.txt", "a");

    if (arquivo == NULL) {
        printf("Erro ao acessar o arquivo de configuracao.\n");
        return 0;
    }

    fclose(arquivo);
}
