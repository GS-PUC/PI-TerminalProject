#include <stdio.h>
#include <string.h>
#include <openssl/sha.h>
#include <openssl/crypto.h>

#ifndef TAM_USUARIO
#define TAM_USUARIO 64
#endif

#ifndef TAM_SENHA
#define TAM_SENHA 256
#endif

#ifndef TAM_SALT
#define TAM_SALT 16
#endif

#ifndef TAM_HASH
#define TAM_HASH SHA256_DIGEST_LENGTH
#endif

#define ARQUIVO_USUARIOS "userpass.txt"

extern char usuario_logado[TAM_USUARIO];

// Converte um caractere hexadecimal em seu valor numerico.
static int login_valorHex(char c) {
    if (c >= '0' && c <= '9')
        return c - '0';

    if (c >= 'A' && c <= 'F')
        return c - 'A' + 10;

    if (c >= 'a' && c <= 'f')
        return c - 'a' + 10;

    return -1;
}

// Converte hexadecimal para bytes e valida os caracteres.
static int login_hexParaBytes(const char hex[],
                              unsigned char bytes[],
                              int tamanho) {

    if (strlen(hex) != (size_t)(tamanho * 2))
        return 0;

    for (int i = 0; i < tamanho; i++) {

        int alto = login_valorHex(hex[i * 2]);
        int baixo = login_valorHex(hex[i * 2 + 1]);

        if (alto < 0 || baixo < 0)
            return 0;

        bytes[i] = (alto << 4) | baixo;
    }

    return 1;
}

// Le uma entrada e verifica se ultrapassou o limite.
static int login_lerEntrada(char destino[], size_t tamanho) {

    if (fgets(destino, tamanho, stdin) == NULL)
        return 0;

    if (strchr(destino, '\n') == NULL && !feof(stdin)) {

        int c;

        while ((c = getchar()) != '\n' && c != EOF);

        return -1;
    }

    destino[strcspn(destino, "\r\n")] = '\0';

    return 1;
}

void login(void) {

    // Verifica se ja existe alguem logado.
    if (usuario_logado[0] != '\0') {
        printf("Ja existe um usuario logado: %s\n", usuario_logado);
        return;
    }

    char nome_digitado[TAM_USUARIO];
    char senha_digitada[TAM_SENHA];
    char linha[512];

    unsigned char salt[TAM_SALT];
    unsigned char hashArmazenado[TAM_HASH];
    unsigned char hashCalculado[TAM_HASH];

    printf("Nome de usuario: ");

    if (login_lerEntrada(nome_digitado, sizeof(nome_digitado)) != 1) {
        printf("Nome de usuario invalido ou muito grande.\n");
        return;
    }

    if (nome_digitado[0] == '\0' || strchr(nome_digitado, ';') != NULL) {
        printf("Nome de usuario invalido.\n");
        return;
    }

    // Abre o arquivo de usuarios.
    FILE *arquivo = fopen(ARQUIVO_USUARIOS, "r");

    if (arquivo == NULL) {
        printf("Erro ao abrir arquivo de usuarios.\n");
        return;
    }

    int encontrado = 0;
    int registroValido = 0;

    // Procura o usuario no arquivo.
    while (fgets(linha, sizeof(linha), arquivo) != NULL) {

        // Ignora linhas maiores que o buffer.
        if (strchr(linha, '\n') == NULL && !feof(arquivo)) {

            int c;

            while ((c = fgetc(arquivo)) != '\n' && c != EOF);

            continue;
        }

        linha[strcspn(linha, "\r\n")] = '\0';

        char *primeiro = strchr(linha, ';');

        if (primeiro == NULL)
            continue;

        *primeiro = '\0';

        // Verifica se o nome corresponde ao usuario digitado.
        if (strcmp(nome_digitado, linha) != 0)
            continue;

        encontrado = 1;

        char *segundo = strchr(primeiro + 1, ';');

        // Verifica se existem exatamente tres campos.
        if (segundo == NULL || strchr(segundo + 1, ';') != NULL)
            break;

        *segundo = '\0';

        // Recupera e valida o salt e o hash.
        if (!login_hexParaBytes(primeiro + 1, salt, TAM_SALT))
            break;

        if (!login_hexParaBytes(segundo + 1,
                                hashArmazenado, TAM_HASH))
            break;

        registroValido = 1;
        break;
    }

    // Verifica possivel erro durante a leitura.
    int erroLeitura = ferror(arquivo);

    fclose(arquivo);

    if (erroLeitura) {
        printf("Erro ao ler arquivo de usuarios.\n");
        return;
    }

    if (!encontrado) {
        printf("Usuario nao registrado.\n");
        return;
    }

    if (!registroValido) {
        printf("Registro do usuario invalido ou corrompido.\n");
        return;
    }

    // Solicita e valida a senha.
    for (int tentativa = 1; tentativa <= 4; tentativa++) {

        printf("Senha: ");

        if (login_lerEntrada(senha_digitada,
                             sizeof(senha_digitada)) != 1) {

            printf("Senha invalida ou muito grande.\n");
            memset(senha_digitada, 0, sizeof(senha_digitada));
            return;
        }

        // Concatena senha + salt.
        unsigned char dados[TAM_SENHA + TAM_SALT];

        int tamanhoSenha = strlen(senha_digitada);

        memcpy(dados, senha_digitada, tamanhoSenha);
        memcpy(dados + tamanhoSenha, salt, TAM_SALT);

        // Calcula SHA-256.
        SHA256(dados, tamanhoSenha + TAM_SALT, hashCalculado);

        // Limpa os dados temporarios.
        memset(senha_digitada, 0, sizeof(senha_digitada));
        memset(dados, 0, sizeof(dados));

        // Compara os hashes em tempo constante.
        if (CRYPTO_memcmp(hashCalculado,
                          hashArmazenado,
                          TAM_HASH) == 0) {

            strcpy(usuario_logado, nome_digitado);

            printf("Login realizado com sucesso! Bem-vindo, %s.\n",
                   usuario_logado);

            memset(salt, 0, sizeof(salt));
            memset(hashArmazenado, 0, sizeof(hashArmazenado));
            memset(hashCalculado, 0, sizeof(hashCalculado));

            return;
        }

        printf("Senha incorreta. ");

        if (tentativa < 4) {
            printf("Voce ainda tem %d tentativa(s).\n",
                   4 - tentativa);
        }
    }

    memset(salt, 0, sizeof(salt));
    memset(hashArmazenado, 0, sizeof(hashArmazenado));
    memset(hashCalculado, 0, sizeof(hashCalculado));

    printf("Numero maximo de tentativas excedido. Login nao realizado.\n");
}
