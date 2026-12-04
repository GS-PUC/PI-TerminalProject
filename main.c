#include <stdio.h>
#include <stdlib.h>
#include <string.h>

char usuario_logado[64] = "";

#include "cesarcifrar.c"
#include "criar.c"
#include "ec.c"
#include "ajuda.c"
#include "catFunction.c"
#include "xtea.c"
#include "limpar.c"
#include "cesararquivo.c"
#include "config.c"
#include "whoami.c"
#include "register.c"
#include "login.c"
#include "logout.c"

int main() {

    char command[30];
    char input[256];

    if (verificarConfig() == 0){
        return EXIT_FAILURE;
    }
    
    // Loop principal: recebe os comandos e chama suas respectivas funções.
    while (1) {

        printf("\n> ");

        // Recebe o comando digitado pelo usuário.
        if (fgets(input, sizeof(input), stdin) == NULL) {
            printf("\nEncerrando o programa.\n");
            return EXIT_SUCCESS;
        }

        // Remove a quebra de linha.
        input[strcspn(input, "\r\n")] = '\0';

        // Ignora entradas vazias.
        if (input[0] == '\0') {
            continue;
        }

        // Extrai o primeiro comando da entrada.
        if (sscanf(input, "%29s", command) != 1) {
            continue;
        }

        if (usuario_logado[0] == '\0' &&
            strcmp(command, "login") != 0 &&
            strcmp(command, "register") != 0 &&
            strcmp(command, "help") != 0 &&
            strcmp(command, "clear") != 0 &&
            strcmp(command, "cls") != 0 &&
            strcmp(command, "whoami") != 0 &&
            strcmp(command, "exit") != 0) {

            printf("Comando Inválido ou Necessário login.\nUse a funcao register e login para se autenticar.\n");
            continue;
        }
        
        // Verifica qual comando foi utilizado.
        if (strcmp(command, "help") == 0) {

            help();

        } else if (strcmp(command, "exit") == 0) {

            printf("Encerrando o processo.\n");
            return EXIT_SUCCESS;

        } else if (strcmp(command, "ec") == 0) {

            ec();

        } else if (strcmp(command, "create") == 0) {

            criar();

        } else if (strcmp(command, "cat") == 0) {

            catFunction();

        } else if (strcmp(command, "clear") == 0 || strcmp(command, "cls") == 0) {

            limpar();

        } else if (strcmp(command, "caesar-encrypt") == 0) {

            CaesarEncrypt();

        } else if (strcmp(command, "caesar-decrypt") == 0) {

            CaesarDecrypt();

        } else if (strcmp(command, "caesar-encrypt-file") == 0) {

            CaesarEncryptFile();

        } else if (strcmp(command, "caesar-decrypt-file") == 0) {

            CaesarDecryptFile();
        
        } else if (strcmp(command, "register") == 0) {

            registrar();

        } else if (strcmp(command, "login") == 0) {

            login();

        } else if (strcmp(command, "logout") == 0) {

            logout(usuario_logado);

        } else if (strcmp(command, "whoami") == 0) {

            whoami();

        } else if (strcmp(command, "encrypt") == 0) {

            XteaEncrypt();

        } else if (strcmp(command, "decrypt") == 0) {

            XteaDecrypt();

        } else {

            printf("Comando invalido. Digite 'help' para consultar os comandos.\n");

        }
    }

    return EXIT_SUCCESS;
}
