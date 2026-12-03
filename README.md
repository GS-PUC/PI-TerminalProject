# PI - Terminal Project

Projeto desenvolvido em linguagem C como parte da disciplina de Projeto Integrador da Pontifícia Universidade Católica de Campinas (PUC-Campinas).

O objetivo é desenvolver uma aplicação de terminal (CLI) que reúne operações de manipulação de arquivos, leitura de textos e criptografia, acessíveis por meio de comandos digitados pelo usuário.

## Funcionalidades

### Comandos disponíveis

| Comando | Descrição |
|---|---|
| `help` | Exibe a lista de comandos disponíveis. |
| `exit` | Encerra a execução do programa. |
| `ec` | Lê um texto digitado e o imprime no terminal. |
| `create` | Cria um arquivo `.txt` e permite inserir seu conteúdo. |
| `cat` | Lê e exibe o conteúdo de um arquivo informado pelo usuário. |
| `clear` / `cls` | Limpa a tela do terminal. |
| `caesar-encrypt` | Criptografa um texto utilizando a Cifra de César. |
| `caesar-decrypt` | Descriptografa um texto utilizando a Cifra de César. |
| `caesar-encrypt-file` | Criptografa o conteúdo de um arquivo utilizando a Cifra de César. |
| `caesar-decrypt-file` | Descriptografa um arquivo cifrado pela Cifra de César. |
| `encrypt` | Criptografa um arquivo utilizando uma senha e a cifra XTEA. |
| `decrypt` | Descriptografa um arquivo utilizando a senha correspondente. |

### Comandos em desenvolvimento

Os comandos abaixo já estão reconhecidos pelo programa, mas ainda não possuem implementação funcional:

- `register`: cadastro de usuários.
- `login`: autenticação de usuários.
- `logout`: encerramento da sessão.
- `whoami`: identificação do usuário autenticado.

## Tecnologias utilizadas

- **C:** linguagem utilizada no desenvolvimento.
- **stdio.h:** entrada e saída de dados e manipulação de arquivos.
- **stdlib.h:** funções auxiliares, alocação de memória e encerramento do programa.
- **string.h:** manipulação de strings.
- **ctype.h:** classificação de caracteres.
- **stdint.h:** tipos inteiros de tamanho fixo, utilizados na implementação da XTEA.
- **time.h:** funções relacionadas ao tempo, utilizadas na geração do nonce da XTEA.
- **errno.h / limits.h:** tratamento de erros e limites numéricos, utilizados nas operações com arquivos.

## Estrutura do projeto

```text
PI-TerminalProject/
│
├── main.c           # Arquivo principal e gerenciamento dos comandos
├── ajuda.c          # Exibição da lista de comandos
├── catFunction.c    # Leitura e exibição de arquivos
├── cesarcifrar.c    # Cifra de César para textos
├── cesararquivo.c   # Cifra de César aplicada a arquivos
├── criar.c          # Criação e escrita de arquivos
├── limpar.c         # Limpeza da tela do terminal
├── ec.c             # Leitura e impressão de textos
├── xtea.c           # Implementação da cifra XTEA
│
└── README.md        # Documentação do projeto
```

## Criptografia

### Cifra de César

A Cifra de César é um método clássico de criptografia por substituição, no qual cada letra é deslocada no alfabeto de acordo com uma chave numérica.

A implementação permite:

- Criptografar e descriptografar textos digitados no terminal.
- Criptografar e descriptografar arquivos.
- Preservar letras maiúsculas e minúsculas.
- Aceitar chaves positivas, negativas e superiores a 26.
- Preservar espaços, pontuação e caracteres que não sejam letras do alfabeto inglês.

### XTEA

A XTEA (eXtended Tiny Encryption Algorithm) é uma cifra de bloco simétrica utilizada nos comandos `encrypt` e `decrypt`.

A implementação utiliza o modo CTR (Counter), com as seguintes características:

- Blocos de 64 bits.
- Chave de 128 bits.
- 32 rodadas de processamento.
- A mesma senha é utilizada para criptografar e descriptografar.
- Um nonce de 8 bytes é armazenado no início do arquivo criptografado.
- Um marcador interno é utilizado para verificar se a senha informada está correta.

**Formato do arquivo criptografado:**

```text
"XTE1" + nonce (8 bytes) + dados cifrados
```

**Limitações de segurança:** esta implementação possui finalidade acadêmica. A chave é derivada da senha utilizando FNV-1a, e o nonce é gerado com `rand()`. Esses mecanismos não oferecem as garantias criptográficas necessárias para proteger informações sensíveis em aplicações reais.

## Compilação e execução

### Requisitos

- Compilador GCC.
- Terminal compatível com a execução de programas de linha de comando.

### Windows

Com o GCC instalado e disponível no PATH, abra o terminal na pasta do projeto e execute:

```bash
gcc -std=c11 -Wall -Wextra main.c -o terminal.exe
```

Para executar:

```powershell
.\terminal.exe
```

### Linux

Na pasta do projeto, execute:

```bash
gcc -std=c11 -Wall -Wextra main.c -o terminal
```

Para executar:

```bash
./terminal
```

**Observação:** os módulos `.c` são incluídos diretamente pelo `main.c` utilizando `#include`. Por isso, a compilação deve ser feita a partir do `main.c`, sem listar novamente os demais arquivos no comando GCC.

Não é necessário adicionar `-lcrypto` para compilar a versão atualmente publicada, pois ela não utiliza a biblioteca OpenSSL.

## Desenvolvimento

O projeto reúne conceitos de programação em C, estruturas de controle, manipulação de strings, operações com arquivos e implementação de algoritmos criptográficos.

As funcionalidades de autenticação estão previstas para desenvolvimento, assim como possíveis melhorias no tratamento de erros e na segurança dos mecanismos de criptografia.

---

Projeto acadêmico desenvolvido para a disciplina de Projeto Integrador da PUC-Campinas.
