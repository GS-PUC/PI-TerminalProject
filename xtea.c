#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdint.h>
#include <time.h>

// Cifra XTEA (modo CTR) para cifrar e decifrar arquivos
// formato do arquivo: "XTE1" + nonce (8 bytes) + dados cifrados

#define XTEA_RODADAS 32
#define XTEA_DELTA   0x9E3779B9u // para gerar entropia, sem um padrão aparente 
#define XTEA_MAGIC   "XTE1"   // marca dos arquivos cifrados
#define XTEA_CHECK   "OK!!"   // usado para ver se a senha esta certa
#define XTEA_CAMINHO 1024

// cifra um bloco de 8 bytes
static void xtea_bloco(uint32_t v[2], const uint32_t k[4]) {
    uint32_t v0 = v[0], v1 = v[1], soma = 0;

    for (int i = 0; i < XTEA_RODADAS; i++) {
        v0 += (((v1 << 4) ^ (v1 >> 5)) + v1) ^ (soma + k[soma & 3]);
        soma += XTEA_DELTA;
        v1 += (((v0 << 4) ^ (v0 >> 5)) + v0) ^ (soma + k[(soma >> 11) & 3]);
    }

    v[0] = v0;
    v[1] = v1;
}

// gera a chave a partir da senha
static void xtea_derivar_chave(const char *senha, uint32_t k[4]) {
    for (int i = 0; i < 4; i++) {
        uint32_t h = 2166136261u ^ ((uint32_t)(i + 1) * XTEA_DELTA);

        for (const char *p = senha; *p != '\0'; p++) {
            h ^= (unsigned char)*p;
            h *= 16777619u;
        }
        k[i] = h;
    }
}

// modo CTR (cifra e decifra)
static void xtea_ctr(uint8_t *dados, size_t tamanho,
                     uint64_t nonce, const uint32_t k[4]) {
    for (size_t i = 0; i < tamanho; i += 8) {
        uint64_t contador = nonce + (i / 8);
        uint32_t v[2] = { (uint32_t)(contador >> 32), (uint32_t)contador };

        xtea_bloco(v, k);   // gera 8 bytes para o xor

        for (size_t j = 0; j < 8 && i + j < tamanho; j++) {
            uint32_t palavra = v[j / 4];
            dados[i + j] ^= (uint8_t)(palavra >> (24 - 8 * (j % 4)));
        }
    }
}

// gera um numero aleatorio de 8 bytes
static uint64_t xtea_gerar_nonce(void) {
    static int iniciado = 0;
    uint64_t nonce = 0;

    if (!iniciado) {
        srand((unsigned)time(NULL) ^ (unsigned)clock());
        iniciado = 1;
    }
    for (int i = 0; i < 8; i++) {
        nonce = (nonce << 8) | (uint64_t)(rand() & 0xFF);
    }
    return nonce;
}

// le uma linha do teclado
static int xtea_ler_linha(const char *mensagem, char *destino, size_t tamanho) {
    printf("%s", mensagem);

    if (fgets(destino, (int)tamanho, stdin) == NULL) {
        return 0;
    }

    // limpa o resto da entrada se for muito grande
    if (strchr(destino, '\n') == NULL) {
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);
    }
    destino[strcspn(destino, "\r\n")] = '\0';

    size_t len = strlen(destino);
    if (len >= 2 && destino[0] == '"' && destino[len - 1] == '"') {
        destino[len - 1] = '\0';
        memmove(destino, destino + 1, len - 1);
    }

    return destino[0] != '\0';
}

// le o arquivo inteiro
static uint8_t *xtea_ler_arquivo(const char *caminho, size_t *tamanho) {
    FILE *f = fopen(caminho, "rb");   // rb = leitura binaria
    if (f == NULL) return NULL;

    fseek(f, 0, SEEK_END);
    long tam = ftell(f);
    fseek(f, 0, SEEK_SET);

    if (tam < 0) { fclose(f); return NULL; }

    uint8_t *buffer = (uint8_t *)malloc((size_t)tam + 16);
    if (buffer == NULL) { fclose(f); return NULL; }

    if (fread(buffer, 1, (size_t)tam, f) != (size_t)tam) {
        free(buffer);
        fclose(f);
        return NULL;
    }

    fclose(f);
    *tamanho = (size_t)tam;
    return buffer;
}

// grava o arquivo (nao sobrescreve)
static int xtea_gravar_arquivo(const char *caminho, const uint8_t *dados, size_t tamanho) {
    FILE *teste = fopen(caminho, "rb");
    if (teste != NULL) {
        fclose(teste);
        printf("Ja existe um arquivo com esse nome. Escolha outro nome de saida.\n");
        return 0;
    }

    FILE *f = fopen(caminho, "wb");   // wb = escrita binaria
    if (f == NULL) {
        printf("Nao foi possivel criar o arquivo de saida.\n");
        return 0;
    }

    int ok = (fwrite(dados, 1, tamanho, f) == tamanho);
    if (fclose(f) == EOF) ok = 0;

    if (!ok) printf("Erro ao escrever o arquivo de saida.\n");
    return ok;
}

// comando encrypt
void XteaEncrypt(void) {
    char entrada[XTEA_CAMINHO], saida[XTEA_CAMINHO], senha[128];
    uint32_t chave[4];
    size_t tamanho;

    if (!xtea_ler_linha("Arquivo a cifrar: ", entrada, sizeof(entrada))) {
        printf("Nenhum arquivo informado.\n");
        return;
    }
    if (!xtea_ler_linha("Arquivo de saida (ex: segredo.enc): ", saida, sizeof(saida))) {
        printf("Nenhum arquivo de saida informado.\n");
        return;
    }
    if (!xtea_ler_linha("Senha: ", senha, sizeof(senha))) {
        printf("A senha nao pode estar vazia.\n");
        return;
    }

    uint8_t *dados = xtea_ler_arquivo(entrada, &tamanho);
    if (dados == NULL) {
        printf("Arquivo nao encontrado ou sem permissao de leitura.\n");
        return;
    }

    // monta o arquivo de saida
    uint8_t *saida_buf = (uint8_t *)malloc(16 + tamanho);
    if (saida_buf == NULL) {
        printf("Memoria insuficiente.\n");
        free(dados);
        return;
    }

    uint64_t nonce = xtea_gerar_nonce();
    memcpy(saida_buf, XTEA_MAGIC, 4);
    for (int i = 0; i < 8; i++) {
        saida_buf[4 + i] = (uint8_t)(nonce >> (56 - 8 * i));
    }
    memcpy(saida_buf + 12, XTEA_CHECK, 4);
    memcpy(saida_buf + 16, dados, tamanho);

    xtea_derivar_chave(senha, chave);
    xtea_ctr(saida_buf + 12, tamanho + 4, nonce, chave);

    if (xtea_gravar_arquivo(saida, saida_buf, 16 + tamanho)) {
        printf("Arquivo cifrado com sucesso!\n");
    }

    free(dados);
    free(saida_buf);
}

// comando decrypt
void XteaDecrypt(void) {
    char entrada[XTEA_CAMINHO], saida[XTEA_CAMINHO], senha[128];
    uint32_t chave[4];
    size_t tamanho;

    if (!xtea_ler_linha("Arquivo a decifrar: ", entrada, sizeof(entrada))) {
        printf("Nenhum arquivo informado.\n");
        return;
    }
    if (!xtea_ler_linha("Arquivo de saida (ex: original.txt): ", saida, sizeof(saida))) {
        printf("Nenhum arquivo de saida informado.\n");
        return;
    }
    if (!xtea_ler_linha("Senha: ", senha, sizeof(senha))) {
        printf("A senha nao pode estar vazia.\n");
        return;
    }

    uint8_t *dados = xtea_ler_arquivo(entrada, &tamanho);
    if (dados == NULL) {
        printf("Arquivo nao encontrado ou sem permissao de leitura.\n");
        return;
    }

    if (tamanho < 16 || memcmp(dados, XTEA_MAGIC, 4) != 0) {
        printf("Este arquivo nao foi cifrado por este programa.\n");
        free(dados);
        return;
    }

    uint64_t nonce = 0;
    for (int i = 0; i < 8; i++) {
        nonce = (nonce << 8) | dados[4 + i];
    }

    xtea_derivar_chave(senha, chave);
    xtea_ctr(dados + 12, tamanho - 12, nonce, chave);

    // se nao deu OK!! a senha esta errada
    if (memcmp(dados + 12, XTEA_CHECK, 4) != 0) {
        printf("Senha incorreta ou arquivo corrompido.\n");
        free(dados);
        return;
    }

    if (xtea_gravar_arquivo(saida, dados + 16, tamanho - 16)) {
        printf("Arquivo decifrado com sucesso!\n");
    }

    free(dados);
}
