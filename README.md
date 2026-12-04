# PI - Terminal Project

Projeto desenvolvido em linguagem C como parte da disciplina de Projeto Integrador da Pontifícia Universidade Católica (PUC).

O PI - Terminal Project é uma aplicação de linha de comando (CLI) que reúne funcionalidades de manipulação de arquivos, criptografia e gerenciamento de usuários. O usuário interage com o programa por meio de comandos digitados diretamente no terminal.

## Funcionalidades

### 1. Autenticação e gerenciamento de sessão

O sistema possui cadastro de usuários, autenticação por senha e controle de sessão.

- **Cadastro (`register`):** permite criar uma conta informando nome de usuário e senha. O sistema verifica se o nome já está cadastrado e não aceita campos vazios.
- **Login (`login`):** verifica as credenciais cadastradas e inicia uma sessão para o usuário autenticado. Não permite iniciar outra sessão enquanto já houver um usuário conectado e limita a quatro tentativas de senha.
- **Logout (`logout`):** encerra a sessão atual, limpando o nome do usuário armazenado na variável de sessão.
- **Identificação (`whoami`):** informa qual usuário está conectado ou avisa quando não há sessão ativa.
- **Controle de acesso:** os comandos de operações do terminal exigem autenticação. Sem login, ficam disponíveis os comandos `register`, `login`, `help`, `clear`, `cls`, `whoami` e `exit`.

As informações dos usuários são armazenadas no arquivo `userpass.txt`, criado automaticamente na inicialização do programa caso ainda não exista. Para cada usuário, o arquivo armazena o nome, um salt e o hash da senha. O salt é gerado com a biblioteca OpenSSL, e o hash é calculado com SHA-256.

**Observação:** o projeto utiliza SHA-256 com salt para demonstrar o armazenamento de credenciais. Uma aplicação destinada a uso real deve adotar uma função específica para derivação de senhas, como Argon2id, scrypt, bcrypt ou PBKDF2, com parâmetros adequados.

### 2. Criptografia

#### Cifra de César

O projeto implementa a cifra de César para textos informados no terminal e para arquivos.

- Criptografa e descriptografa textos usando uma chave numérica.
- Aceita chaves positivas, negativas ou maiores que 26.
- Preserva letras maiúsculas e minúsculas.
- Na operação sobre arquivos, processa os dados em blocos e grava o resultado em um novo arquivo, sem sobrescrever um arquivo de saída existente.

#### XTEA

Os comandos `encrypt` e `decrypt` utilizam a cifra de bloco simétrica XTEA em modo CTR para criptografar e descriptografar arquivos com uma senha.

- A mesma senha é utilizada para criptografar e descriptografar.
- O modo CTR permite processar arquivos sem necessidade de preenchimento (*padding*).
- O arquivo criptografado contém a identificação `XTE1`, um nonce de 8 bytes e os dados cifrados.
- Um marcador de verificação é utilizado para detectar uma senha incorreta.

**Limitação:** esta implementação tem finalidade acadêmica. A derivação da chave utiliza uma função hash simples (FNV-1a), e o nonce é gerado com `rand()`. Esses mecanismos não são adequados para proteger informações sensíveis em aplicações reais.

### 3. Manipulação de arquivos e textos

- **Criação (`create`):** cria um arquivo `.txt` e permite inserir seu conteúdo até que o usuário digite `/fim`. Não sobrescreve um arquivo que já exista.
- **Leitura (`cat`):** solicita o caminho de um arquivo e exibe seu conteúdo no terminal.
- **Exibição de texto (`ec`):** lê uma linha digitada pelo usuário e a imprime no terminal.
- **Limpeza de tela (`clear` ou `cls`):** limpa a tela do terminal, utilizando o comando correspondente ao sistema operacional.

## Comandos disponíveis

| Comando | Descrição | Exige login |
|---|---|:---:|
| `help` | Exibe a lista de comandos disponíveis. | Não |
| `exit` | Encerra o programa. | Não |
| `register` | Cadastra um novo usuário. | Não |
| `login` | Autentica um usuário e inicia uma sessão. | Não |
| `whoami` | Exibe o usuário conectado ou informa que não há sessão ativa. | Não |
| `clear` / `cls` | Limpa a tela do terminal. | Não |
| `ec` | Lê um texto e imprime o conteúdo informado. | Sim |
| `create` | Cria um arquivo de texto e permite inserir conteúdo. | Sim |
| `cat` | Exibe o conteúdo de um arquivo. | Sim |
| `logout` | Encerra a sessão do usuário conectado. | Sim |
| `caesar-encrypt` | Criptografa um texto com a cifra de César. | Sim |
| `caesar-decrypt` | Descriptografa um texto com a cifra de César. | Sim |
| `caesar-encrypt-file` | Criptografa um arquivo com a cifra de César. | Sim |
| `caesar-decrypt-file` | Descriptografa um arquivo com a cifra de César. | Sim |
| `encrypt` | Criptografa um arquivo com senha utilizando XTEA. | Sim |
| `decrypt` | Descriptografa um arquivo criptografado pelo comando `encrypt`. | Sim |

Para consultar os comandos durante a execução, digite `help`.

## Tecnologias e bibliotecas

- **Linguagem C (C11):** desenvolvimento da aplicação.
- **stdio.h:** entrada e saída de dados.
- **stdlib.h:** funções auxiliares e gerenciamento de recursos.
- **string.h:** manipulação de strings e memória.
- **ctype.h:** classificação de caracteres na cifra de César.
- **stdint.h:** tipos inteiros de tamanho fixo utilizados na implementação XTEA.
- **time.h:** inicialização da geração do nonce da implementação XTEA.
- **errno.h / limits.h:** tratamento de erros e limites numéricos em operações com arquivos.
- **OpenSSL (libcrypto):** geração de salt aleatório, cálculo SHA-256 e comparação de hashes no sistema de autenticação.

## Requisitos

Para compilar e executar o projeto, são necessários:

- Um compilador C compatível com C11, como GCC.
- OpenSSL instalado, incluindo os arquivos de desenvolvimento e a biblioteca `libcrypto`.
- Um terminal compatível com o sistema operacional utilizado.

## Compilação e execução

Os arquivos de implementação são incluídos diretamente pela `main.c` por meio de `#include`. Portanto, a compilação deve ser feita a partir de `main.c`, sem passar os arquivos `.c` incluídos como unidades adicionais na mesma linha de compilação.

### Linux

Com GCC e OpenSSL instalados:

```bash
gcc -std=c11 -Wall -Wextra main.c -o terminal -lcrypto
./terminal
```

### Windows (MinGW / MSYS2)

Com GCC e OpenSSL disponíveis no ambiente:

```bash
gcc -std=c11 -Wall -Wextra main.c -o terminal.exe -lcrypto
.\terminal.exe
```

Se o compilador não localizar os arquivos do OpenSSL, informe os diretórios de inclusão e biblioteca com `-I` e `-L`. Exemplo para uma instalação MSYS2 UCRT64:

```powershell
gcc -std=c11 -Wall -Wextra main.c -o terminal.exe -IC:/msys64/ucrt64/include -LC:/msys64/ucrt64/lib -lcrypto
.\terminal.exe
```

Os caminhos devem ser ajustados conforme o local em que o OpenSSL está instalado.

## Arquivo de dados dos usuários

Na inicialização, a função de configuração verifica se o arquivo `userpass.txt` pode ser aberto e o cria caso ainda não exista.

Os registros são armazenados em linhas com três campos separados por ponto e vírgula:

```text
usuario;salt_em_hexadecimal;hash_em_hexadecimal
```

Esse arquivo é necessário para manter os cadastros entre execuções. Não o apague se quiser preservar os usuários cadastrados. Ele contém dados relacionados à autenticação e não deve ser compartilhado publicamente.

## Estrutura do projeto

```text
PI-TerminalProject/
│
├── main.c             # Inicialização, loop principal e roteamento dos comandos
├── config.c           # Verificação e criação do arquivo de dados dos usuários
├── register.c         # Cadastro de usuários e armazenamento de salt/hash
├── login.c            # Autenticação e início da sessão
├── logout.c           # Encerramento da sessão
├── whoami.c           # Identificação do usuário conectado
├── ajuda.c            # Exibição da ajuda e dos comandos disponíveis
├── criar.c            # Criação e escrita de arquivos de texto
├── catFunction.c      # Leitura e exibição do conteúdo de arquivos
├── ec.c               # Leitura e impressão de texto no terminal
├── limpar.c           # Limpeza da tela do terminal
├── cesarcifrar.c      # Cifra de César aplicada a textos
├── cesararquivo.c     # Cifra de César aplicada a arquivos
├── xtea.c             # Criptografia e descriptografia de arquivos com XTEA
└── README.md          # Documentação do projeto
```

## Colaboradores

Abaixo estão os integrantes do grupo e os arquivos/funções com os quais contribuíram:

| Colaborador | Arquivos / contribuições |
|---|---|
| **Gabriel Santise** | `main.c`, `ajuda.c`, `config.c`, `ec.c`, `register.c`, `logout.c` |
| **João Octavio** | `main.c`, `cat.c`, `login.c` |
| **Davi di Giacomo** | `main.c`, `criar.c`, `login.c` |
| **Felipe Checchia** | `main.c`, `ajuda.c`, `cesarcifrar.c`, `cesararquivo.c`, `whoami.c` |
| **Breno Cauã** | `main.c`, `xtea.c`, `limpar.c` |

## Instituição

**Pontifícia Universidade Católica (PUC)**  
Projeto desenvolvido como parte da disciplina de Projeto Integrador.

**Repositório:** [GS-PUC/PI-TerminalProject](https://github.com/GS-PUC/PI-TerminalProject)

---

Projeto acadêmico desenvolvido para aplicar conceitos de programação em C, estruturas de controle, manipulação de arquivos, criptografia, autenticação e desenvolvimento de aplicações de terminal.
