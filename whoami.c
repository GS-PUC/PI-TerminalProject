#include <stdio.h>

#ifndef TAM_USUARIO
#define TAM_USUARIO 64
#endif

extern char
usuario_logado[TAM_USUARIO];

void whoami(void) {

    if (usuario_logado[0] == '\0') {
        printf("Nenhum usuario está conectado.\n");
        return;
    }

    printf("Usuário conectado: %s\n", usuario_logado);
}