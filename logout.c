#include <stdio.h>

void logout(char usuarioLogado[]) {

    if (usuarioLogado[0] == '\0') {
        printf("Nenhum usuario esta logado.\n");
        return;
    }

    usuarioLogado[0] = '\0';

    printf("Logout realizado com sucesso.\n");
}
