#include <ctype.h>
#include <errno.h>
#include <limits.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

/* Limites generosos para acomodar caminhos longos e leitura em blocos */
#define CESAR_CAMINHO 4096
#define CESAR_BUFFER  4096

/* Códigos de retorno usados pela camada de arquivo para comunicar falhas
 * sem depender de impressão direta no terminal. */
typedef enum {
    CESAR_OK = 0,
    CESAR_ERR_ENTRADA = -1,
    CESAR_ERR_SAIDA = -2,
    CESAR_ERR_IO = -3
} CesarStatus;

/* ============================================================================
 * 1. NÚCLEO PURO
 * Transformações matemáticas e de bytes sem I/O ou efeitos colaterais.
 * ========================================================================== */

/* Converte qualquer chave inteira (positiva, negativa ou maior que 26)
 * para um deslocamento válido no intervalo 0..25, já ajustado para decifrar. */
static int cesar_normalizar_chave(int chave, int decifrar) {
    int deslocamento = ((chave % 26) + 26) % 26;
    if (decifrar) {
        deslocamento = (26 - deslocamento) % 26;
    }
    return deslocamento;
}

/* Desloca apenas letras ASCII (A-Z e a-z) preservando caixa;
 * pontuação, espaços e demais bytes seguem intactos. */
static unsigned char cesar_deslocar_byte(unsigned char byte, int deslocamento) {
    if (isupper(byte)) {
        return (unsigned char)('A' + (byte - 'A' + deslocamento) % 26);
    }
    if (islower(byte)) {
        return (unsigned char)('a' + (byte - 'a' + deslocamento) % 26);
    }
    return byte;
}

/* Aplica a cifra sobre um bloco de bytes já carregado em memória. */
static void cesar_transformar_buffer(unsigned char *buffer, size_t tamanho, int deslocamento) {
    if (buffer == NULL) {
        return;
    }
    for (size_t i = 0; i < tamanho; i++) {
        buffer[i] = cesar_deslocar_byte(buffer[i], deslocamento);
    }
}

/* ============================================================================
 * 2. MANIPULAÇÃO DE ARQUIVOS
 * Lê o arquivo de origem em partes, transforma e grava em um novo arquivo.
 * ========================================================================== */

/* Processa o arquivo em modo binário para não alterar quebras de linha ou bytes
 * crus. Usa "wbx" (C11) para evitar sobrescrever um arquivo existente por acidente
 * e remove o arquivo de saída caso ocorra falha no meio do processo. */
static CesarStatus cesar_processar_arquivo(const char *entrada,
                                           const char *saida,
                                           int chave,
                                           int decifrar) {
    if (entrada == NULL || saida == NULL || entrada[0] == '\0' || saida[0] == '\0') {
        return CESAR_ERR_ENTRADA;
    }

    FILE *in = fopen(entrada, "rb");
    if (in == NULL) {
        return CESAR_ERR_ENTRADA;
    }

    FILE *out = fopen(saida, "wbx");
    if (out == NULL) {
        fclose(in);
        return CESAR_ERR_SAIDA;
    }

    const int deslocamento = cesar_normalizar_chave(chave, decifrar);
    unsigned char buffer[CESAR_BUFFER];
    size_t lidos;
    CesarStatus status = CESAR_OK;

    /* Lê e escreve em chunks para manter uso de memória constante em arquivos grandes */
    while ((lidos = fread(buffer, 1, sizeof(buffer), in)) > 0) {
        cesar_transformar_buffer(buffer, lidos, deslocamento);
        if (fwrite(buffer, 1, lidos, out) != lidos) {
            status = CESAR_ERR_IO;
            break;
        }
    }

    if (status == CESAR_OK && ferror(in)) {
        status = CESAR_ERR_IO;
    }

    fclose(in);
    if (fclose(out) == EOF && status == CESAR_OK) {
        status = CESAR_ERR_IO;
    }

    /* Evita deixar arquivos incompletos ou corrompidos após erro de leitura/escrita */
    if (status != CESAR_OK) {
        remove(saida);
    }

    return status;
}

/* ============================================================================
 * 3. LEITURA DE ENTRADA E INTERFACE VIA CLI
 * Coleta dados do usuário com segurança contra sobras no buffer e entradas inválidas.
 * ========================================================================== */

/* Consome caracteres restantes até o fim da linha quando a entrada excede o buffer */
static void cesar_descartar_resto_linha(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

/* Remove aspas que envolvem todo o texto (comum ao arrastar/colar caminhos) */
static void cesar_remover_aspas_externas(char *texto) {
    size_t len = strlen(texto);
    if (len >= 2 && texto[0] == '"' && texto[len - 1] == '"') {
        texto[len - 1] = '\0';
        memmove(texto, texto + 1, len - 1);
    }
}

/* Lê uma linha não vazia do terminal, limpa quebras de linha e normaliza aspas */
static int cesar_ler_linha(const char *mensagem, char *destino, size_t tamanho) {
    if (destino == NULL || tamanho == 0) {
        return 0;
    }

    printf("%s", mensagem);
    if (fgets(destino, (int)tamanho, stdin) == NULL) {
        destino[0] = '\0';
        return 0;
    }

    if (strchr(destino, '\n') == NULL) {
        cesar_descartar_resto_linha();
    }

    destino[strcspn(destino, "\r\n")] = '\0';
    cesar_remover_aspas_externas(destino);

    return destino[0] != '\0';
}

/* Lê e valida a chave inteira usando strtol para rejeitar lixo ou overflow */
static int cesar_ler_chave(int *chave) {
    char linha[64];

    printf("Qual chave gostaria de usar? ");
    if (fgets(linha, sizeof(linha), stdin) == NULL) {
        return 0;
    }

    if (strchr(linha, '\n') == NULL) {
        cesar_descartar_resto_linha();
    }

    errno = 0;
    char *fim = NULL;
    long valor = strtol(linha, &fim, 10);

    if (errno == ERANGE || fim == linha || valor < INT_MIN || valor > INT_MAX) {
        return 0;
    }

    /* Permite apenas espaços/quebras após o número; qualquer outro caractere invalida */
    while (*fim != '\0') {
        if (!isspace((unsigned char)*fim)) {
            return 0;
        }
        fim++;
    }

    *chave = (int)valor;
    return 1;
}

/* Traduz o status técnico do processamento de arquivo em mensagem amigável */
static void cesar_exibir_resultado(CesarStatus status, int decifrar) {
    switch (status) {
        case CESAR_OK:
            printf(decifrar ? "Arquivo decifrado com sucesso!\n"
                          : "Arquivo cifrado com sucesso!\n");
            break;
        case CESAR_ERR_ENTRADA:
            printf("Arquivo nao encontrado ou sem permissao de leitura.\n");
            break;
        case CESAR_ERR_SAIDA:
            printf("Nao foi possivel criar o arquivo de saida.\n");
            printf("Ja pode existir um arquivo com esse nome ou falta permissao.\n");
            break;
        case CESAR_ERR_IO:
        default:
            printf("Erro durante o processamento do arquivo.\n");
            break;
    }
}

/* Orquestra o fluxo completo de cifra (decifrar = 0) ou decifra (decifrar = 1) */
static void cesar_executar_cli(int decifrar) {
    char entrada[CESAR_CAMINHO];
    char saida[CESAR_CAMINHO];
    int chave;

    if (!cesar_ler_linha("Arquivo de entrada: ", entrada, sizeof(entrada))) {
        printf("Nenhum arquivo informado.\n");
        return;
    }
    if (!cesar_ler_linha("Arquivo de saida: ", saida, sizeof(saida))) {
        printf("Nenhum arquivo de saida informado.\n");
        return;
    }
    if (!cesar_ler_chave(&chave)) {
        printf("Chave invalida.\n");
        return;
    }

    CesarStatus status = cesar_processar_arquivo(entrada, saida, chave, decifrar);
    cesar_exibir_resultado(status, decifrar);
}

/* Ponto de entrada público para cifrar um arquivo via CLI */
void CaesarEncryptFile(void) {
    cesar_executar_cli(0);
}

/* Ponto de entrada público para decifrar um arquivo via CLI */
void CaesarDecryptFile(void) {
    cesar_executar_cli(1);
}