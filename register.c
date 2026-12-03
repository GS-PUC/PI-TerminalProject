#include <stdio.h>
#include <string.h>
#include <openssl/sha.h>
#include <openssl/rand.h>
#include <errno.h>

#define ARQUIVO_USUARIOS "usuarios.txt"

#define TAM_USUARIO 64
#define TAM_SENHA 256

// O salt terá 16 bytes.
#define TAM_SALT 16

// SHA-256 gera um hash de 32 bytes.
#define TAM_HASH SHA256_DIGEST_LENGTH

// Converte os bytes em hexadecimal para facilitar o armazenamento.
void converterHex(unsigned char dados[], int tamanho, char resultado[]) {

    const char hexadecimal[] = "0123456789ABCDEF";

    for (int i = 0; i < tamanho; i++) {

        resultado[i * 2] = hexadecimal[dados[i] >> 4];
        resultado[i * 2 + 1] = hexadecimal[dados[i] & 15];
    }

    resultado[tamanho * 2] = '\0';
}

// Verifica se o nome de usuário já está cadastrado.
// Retorna 1 se existe, 0 se não existe e -1 se ocorrer erro.
int usuarioExiste(char usuario[]) {

    FILE *arquivo = fopen(ARQUIVO_USUARIOS, "r");

    if (arquivo == NULL) {
        if (errno == ENOENT) {
            return 0;
        }

        return -1;
    }

    char linha[512];

    while (fgets(linha, sizeof(linha), arquivo) != NULL) {

        // Localiza o primeiro ponto e vírgula.
        char *separador = strchr(linha, ';');

        if (separador == NULL) {
            continue;
        }

        // Separa o nome do usuário do restante da linha.
        *separador = '\0';

        if (strcmp(linha, usuario) == 0) {

            fclose(arquivo);
            return 1;
        }
    }

    fclose(arquivo);

    return 0;
}

// Função responsável pelo cadastro.
void registrar(void) {

    char usuario[TAM_USUARIO];
    char senha[TAM_SENHA];

    unsigned char salt[TAM_SALT];
    unsigned char hash[TAM_HASH];

    // Espaço para armazenar salt e hash em hexadecimal.
    char saltHex[TAM_SALT * 2 + 1];
    char hashHex[TAM_HASH * 2 + 1];

    // Solicita o nome de usuário.
    printf("Nome de usuario: ");

    if (fgets(usuario, sizeof(usuario), stdin) == NULL) {
        printf("Erro ao ler usuario.\n");
        return;
    }

    // Verifica se a entrada ultrapassou o limite.
    if (strchr(usuario, '\n') == NULL && !feof(stdin)) {

        int c;
        while ((c = getchar()) != '\n' && c != EOF);

        printf("Nome de usuario muito grande.\n");
        return;
    }

    // Remove a quebra de linha.
    usuario[strcspn(usuario, "\r\n")] = '\0';

    // Não permite usuário vazio ou com ponto e vírgula.
    if (usuario[0] == '\0' || strchr(usuario, ';') != NULL) {
        printf("Nome de usuario invalido.\n");
        return;
    }

    // Verifica se o usuário já existe.
    int existe = usuarioExiste(usuario);

    if (existe == 1) {
        printf("Esse usuario ja esta cadastrado.\n");
        return;
    }

    if (existe == -1) {
        printf("Erro ao consultar arquivo de usuarios.\n");
        return;
    }

    // Solicita a senha.
    printf("Senha: ");

    if (fgets(senha, sizeof(senha), stdin) == NULL) {
        printf("Erro ao ler senha.\n");
        return;
    }

    if (strchr(senha, '\n') == NULL && !feof(stdin)) {

        int c;
        while ((c = getchar()) != '\n' && c != EOF);

        printf("Senha muito grande.\n");
        memset(senha, 0, sizeof(senha));
        return;
    }

    // Remove a quebra de linha.
    senha[strcspn(senha, "\r\n")] = '\0';

    if (senha[0] == '\0') {
        printf("A senha nao pode estar vazia.\n");
        memset(senha, 0, sizeof(senha));
        return;
    }

    // Gera um salt aleatório para este usuário.
    if (RAND_bytes(salt, TAM_SALT) != 1) {
        printf("Erro ao gerar salt.\n");
        memset(senha, 0, sizeof(senha));
        return;
    }

    // Junta a senha e o salt em uma única sequência.
    unsigned char dados[TAM_SENHA + TAM_SALT];

    int tamanhoSenha = strlen(senha);

    memcpy(dados, senha, tamanhoSenha);
    memcpy(dados + tamanhoSenha, salt, TAM_SALT);

    // Calcula o SHA-256 da senha junto com o salt.
    SHA256(dados, tamanhoSenha + TAM_SALT, hash);

    // Converte salt e hash para hexadecimal.
    converterHex(salt, TAM_SALT, saltHex);
    converterHex(hash, TAM_HASH, hashHex);

    // Apaga a senha original da memória.
    memset(senha, 0, sizeof(senha));
    memset(dados, 0, sizeof(dados));

    // Abre o arquivo para adicionar o novo usuário.
    FILE *arquivo = fopen(ARQUIVO_USUARIOS, "a");

    if (arquivo == NULL) {
        printf("Erro ao abrir arquivo de usuarios.\n");
        return;
    }

    // Salva usuario, salt e hash.
    if (fprintf(arquivo, "%s;%s;%s\n",
                usuario, saltHex, hashHex) < 0) {

        printf("Erro ao salvar usuario.\n");

    } else {

        printf("Usuario cadastrado com sucesso!\n");
    }

    fclose(arquivo);
}
