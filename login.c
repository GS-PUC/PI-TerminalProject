#include <stdio.h> //Biblioteca standard de entrada e saída da linguagem C
#include <string.h> //Biblioteca destinada a manipulação dos strings
#include <openssl/sha.h> //Biblioteca responsável pelos cálculos do hash SHA-256
#include <openssl/crypto.h> //Biblioteca para comparação utilizando CRYPTO_memcmp

#ifndef TAM_USUARIO //Garantia para saber se a constante TAM_USUARIO não foi predefinida anteriormente
#define TAM_USUARIO 64 //Definição da constante TAM_USUARIO
#endif

#ifndef TAM_SENHA //Garantia para saber se a constante TAM_SENHA não foi predefinida anteriormente
#define TAM_SENHA 256 //Definição da constante TAM_SENHA
#endif

#ifndef TAM_SALT //Garantia para saber se a constante TAM_SALT não foi predefinida anteriormente
#define TAM_SALT 16 //Definição da constante TAM_SALT
#endif

#ifndef TAM_HASH //Garantia para saber se a constante TAM_HASH não foi predefinida anteriormente
#define TAM_HASH SHA256_DIGEST_LENGTH //Definição da constante TAM_HASH
#endif

#define ARQUIVO_USUARIOS "userpass.txt" //Definimos que o nome do arquivo que conterá as informações do usuário é "userpass.txt" e que ele nunca poderá ser alterado.

extern char usuario_logado[TAM_USUARIO]; //variável declarada em main.c

/*Converte um caractere hexadecimal em seu valor numerico.
Exemplo: 'A' retornará o valor 10, 'F' retornará o valor 15 e os caracteres que forém inválidos irão retornar -1*/ 

static int login_valorHex(char c) {
    if (c >= '0' && c <= '9')
        return c - '0';

    if (c >= 'A' && c <= 'F')
        return c - 'A' + 10;

    if (c >= 'a' && c <= 'f')
        return c - 'a' + 10;

    return -1;
}

/*Converte hexadecimal para bytes e valida os caracteres.
  O sternlen vai verificar o tamanho da string, após isso com o uso de um for para percorrer os caracteres
  O login_valorHex() será responsavel por convertere os caracteres em números. 
  A condição alto << 4 irá realizar o deslocamenteo de 4 bits para a posiçao à esquerda.
  O | combinará os bits por meio de OR
  Retorno 1 resulta em sucesso e Retorn 0 resulta no fracasso da função*/
 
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

/*A função login_lerEntrada tem como objetivo ler a entrada digitada pelu usuário e verifica se ultrapassou o limite do vetor.
  A função fgets irá ter o papel de ler uma entrada que conterá um limite de tamanho.
  A função strchar irá procurar um caractere presente naquele momento na string.
  A função feof() irá verificar quando chegaremos no final da entrada.
  A função getchar() lerá um caractere de entrada padrão.
  A função strcspn irá procurar e remover uma quebra de linha. Casso a encontre, você tem garantia de que ela será removida.*/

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

/*A função login() tem como objetivo e papel realizar a verificação para que seja garantido que caso já exista um
 determinado usuário autenticado, um outro login não irá funcionar. 
  A variável nome_digitado irá armazenar o usuário inserido pelo cliente/usuário.
  A variável senha_digitada irá armazenar a senha inserido pelo cliente/usuário.
  A variável linha irá armazenar cada uma das linhas do arquivo.
  A variável salt irá armazenar o Salt que foi recuperado.
  A variável hashArmazenado irá armazenar o hash cadastrado.
  A variável hashCalculado irá armazenar o hash da senha digitada..
  */
 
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



     //Exibe na tela o nome de usuário  
    printf("Nome de usuario: ");

    /*Aqui será lido o nome informado pelo usuário, e feita uma verificação para saber se a entrada
    respeita o tamanho do vetor. Caso a entrada seja inválida ou ultrapassar o tamanho permitido, o login será encerrado.*/
   
    if (login_lerEntrada(nome_digitado, sizeof(nome_digitado)) != 1) {
        printf("Nome de usuario invalido ou muito grande.\n");
        return;
    }


    /*Aqui será verificado se o nome esta vazio ou contem ';', caractere utilizado por nós como separador
    dos campos no arquivo de usuários.*/


    if (nome_digitado[0] == '\0' || strchr(nome_digitado, ';') != NULL) {
        printf("Nome de usuario invalido.\n");
        return;
    }

    // Abre o arquivo de usuarios em modo de leitura para consultar os usuários cadastrados.
    FILE *arquivo = fopen(ARQUIVO_USUARIOS, "r");

    // Verifica se o arquivo foi aberto corretamente.
    if (arquivo == NULL) {
        printf("Erro ao abrir arquivo de usuarios.\n");
        return;
    }

    // Inicializa as variaveis de controle da busca e da validacao.

    int encontrado = 0;
    int registroValido = 0;

    // Percorre o arquivo linha por linha ate encontrar o usuario ou chegar ao final.
    while (fgets(linha, sizeof(linha), arquivo) != NULL) {

         // Verifica se a linha ultrapassou a capacidade do vetor.
        // Caso tenha ultrapassado, descarta o restante da linha e passa para a proxima.
        if (strchr(linha, '\n') == NULL && !feof(arquivo)) {

            int c;

            while ((c = fgetc(arquivo)) != '\n' && c != EOF);

            continue;
        }

        // Remove os caracteres de quebra de linha do registro que fora lido.
        linha[strcspn(linha, "\r\n")] = '\0';

        // Localiza o primeiro ';', que separa o nome do usuario do Salt.
        char *primeiro = strchr(linha, ';');

        // Se nao houver separador, o registro esta fora do formato esperado.
        if (primeiro == NULL)
            continue;

        // Substitui o primeiro separador por '\0', isolando o nome do usuario.
        *primeiro = '\0';

        // Verifica se o nome corresponde ao usuario digitado.
        // Se forem diferentes, continua a busca na proxima linha.
        if (strcmp(nome_digitado, linha) != 0)
            continue;

        // Indicador que o usuario informado foi encontrado no arquivo.
        encontrado = 1;

        // Localiza o segundo ';', que separa o Salt do hash.
        char *segundo = strchr(primeiro + 1, ';');

        // Verifica se existem exatamente tres campos (nome de usuario, Salt e hash).
        if (segundo == NULL || strchr(segundo + 1, ';') != NULL)
            break;

        // Substitui o segundo separador por '\0', isolando o campo do Salt.
        *segundo = '\0';

        // Converte o Salt de hexadecimal para bytes e verifica se seu formato e valido.
        if (!login_hexParaBytes(primeiro + 1, salt, TAM_SALT))
            break;

        // Converte o hash armazenado de hexadecimal para bytes e valida seu formato.
        if (!login_hexParaBytes(segundo + 1, hashArmazenado, TAM_HASH))
            break;

        // Indica que o registro do usuario foi encontrado e validado corretamente.
        registroValido = 1;
        break;
    }

    // Verifica se ocorreu algum erro durante a leitura do arquivo.
    int erroLeitura = ferror(arquivo);

    // Fecha o arquivo e libera os recursos associados a ele.
    fclose(arquivo);

    // Impede a continuacao do login caso tenha ocorrido um erro de leitura.
    if (erroLeitura) {
        printf("Erro ao ler arquivo de usuarios.\n");
        return;
    }
    // Verifica se o nome informado nao foi encontrado no arquivo.
    if (!encontrado) {
        printf("Usuario nao registrado.\n");
        return;
    }
    // Verifica se os dados do usuario encontrados no arquivo sao validos.
    if (!registroValido) {
        printf("Registro do usuario invalido ou corrompido.\n");
        return;
    }

    // Inicia o processo de autenticacao, permitindo ate quatro tentativas de senha.
    for (int tentativa = 1; tentativa <= 4; tentativa++) {
    // Solicita ao usuario que informe sua senha.
        printf("Senha: ");
        // Le a senha digitada e verifica se a entrada respeita o tamanho permitido.
        if (login_lerEntrada(senha_digitada,
                             sizeof(senha_digitada)) != 1) {

            printf("Senha invalida ou muito grande.\n");
            // Limpa o vetor da senha para reduzir a permanencia de dados sensiveis na memoria.
            memset(senha_digitada, 0, sizeof(senha_digitada));
            return;
        }

        // Declara um vetor temporario para armazenar a senha concatenada com o Salt.
        unsigned char dados[TAM_SENHA + TAM_SALT];

        // Calcula a quantidade de caracteres da senha digitada.
        int tamanhoSenha = strlen(senha_digitada);

        // Copia a senha para o inicio do vetor temporario.
        memcpy(dados, senha_digitada, tamanhoSenha);

        // Copia o Salt logo apos o ultimo caractere da senha.
        // Resultado: senha + Salt.
        memcpy(dados + tamanhoSenha, salt, TAM_SALT);

        // Calcula o hash SHA-256 utilizando a senha concatenada com o Salt.
        // O resultado e armazenado no vetor hashCalculado.
        SHA256(dados, tamanhoSenha + TAM_SALT, hashCalculado);

       // Limpa a senha digitada e os dados temporarios da memoria.
        memset(senha_digitada, 0, sizeof(senha_digitada));
        memset(dados, 0, sizeof(dados));

        // Compara o hash calculado com o hash armazenado no arquivo.
        // CRYPTO_memcmp realiza a comparacao em tempo constante em relacao ao conteudo.
        if (CRYPTO_memcmp(hashCalculado,
                          hashArmazenado,
                          TAM_HASH) == 0) {

             // Se os hashes forem iguais, autentica o usuario
            // armazenando seu nome na variavel global de sessao.
            strcpy(usuario_logado, nome_digitado);

            // Informa que a autenticacao foi realizada com sucesso.
            printf("Login realizado com sucesso! Bem-vindo, %s.\n",
                   usuario_logado);

            // Limpa os dados criptograficos temporarios da memoria.
            memset(salt, 0, sizeof(salt));
            memset(hashArmazenado, 0, sizeof(hashArmazenado));
            memset(hashCalculado, 0, sizeof(hashCalculado));

        // Encerra a funcao apos a autenticacao bem-sucedida.
            return;
        }

        // Informa que a senha digitada nao corresponde ao hash armazenado.
        printf("Senha incorreta. ");

        // Informa quantas tentativas ainda estao disponiveis.
        if (tentativa < 4) {
            printf("Voce ainda tem %d tentativa(s).\n",
                   4 - tentativa);
        }
    }

    // Limpa os dados criptograficos temporarios apos o encerramento das tentativas.
    memset(salt, 0, sizeof(salt));
    memset(hashArmazenado, 0, sizeof(hashArmazenado));
    memset(hashCalculado, 0, sizeof(hashCalculado));

    // Informa que o limite de tentativas foi atingido e encerra o processo de login.
    printf("Numero maximo de tentativas excedido. Login nao realizado.\n");
}
