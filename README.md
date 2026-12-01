# PI - Terminal Project

Projeto desenvolvido em linguagem C como parte da disciplina de Projeto Integrador (PI) da PUC.

O objetivo é desenvolver uma aplicação de terminal capaz de executar diferentes operações por meio de comandos digitados pelo usuário, incluindo manipulação de arquivos, leitura de textos e criptografia.

## Funcionalidades

O projeto reúne diferentes funcionalidades acessíveis por meio de uma interface de linha de comando (CLI).

### Comandos disponíveis

| Comando | Descrição |
|---|---|
| `help` | Exibe a lista de comandos disponíveis. |
| `exit` | Encerra a execução do programa. |
| `ec` | Lê e imprime um texto no terminal. |
| `create` | Cria um arquivo e permite inserir seu conteúdo. |
| `cat` | Exibe no terminal o conteúdo de um arquivo. |
| `clear` / `cls` | Limpa a tela do terminal. |
| `caesar-encrypt` | Criptografa um texto utilizando a Cifra de César. |
| `caesar-decrypt` | Descriptografa um texto utilizando a Cifra de César. |
| `caesar-encrypt-file` | Criptografa um arquivo com base na Cifra de César. |
| `caesar-decrypt-file` | Descriptografa um arquivo criptografado através da Cifra de César. |
| `encrypt` | Criptografa um arquivo com senha utilizando a cifra XTEA. |
| `decrypt` | Descriptografa um arquivo criptografado pelo `encrypt`. |

### Funcionalidades planejadas

As seguintes funcionalidades também estão previstas no projeto, mas ainda não possuem implementação completa:

- `register`: cadastro de usuários.
- `login`: autenticação de usuários.
- `logout`: encerramento da sessão.
- `whoami`: identificação do usuário autenticado.

## Tecnologias utilizadas

- **Linguagem C:** desenvolvimento da aplicação.
- **stdio.h:** entrada e saída de dados.
- **stdlib.h:** funções auxiliares e gerenciamento do programa.
- **string.h:** manipulação de strings.
- **ctype.h:** classificação e manipulação de caracteres.
- **stdint.h:** tipos inteiros de tamanho fixo (usados na XTEA).
- **time.h:** geração do nonce aleatório.
- **errno.h:** tratamento e inspeção de códigos de erro do sistema.
- **limits.h:** definição de limites de tipos numéricos e buffers.

## Estrutura do projeto

```text
PI-TerminalProject/
│
├── main.c           # Arquivo principal e gerenciamento dos comandos
├── ajuda.c          # Exibição das instruções de uso
├── catFunction.c    # Leitura e exibição de arquivos
├── cesarcifrar.c    # Criptografia e descriptografia de César
├── cesararquivo.c   # Criptografia de arquivos com base na Cifra de César
├── criar.c          # Criação e escrita de arquivos
├── limpar.c         # Limpeza da tela do terminal (clear / cls)
├── ec.c             # Leitura e impressão de textos
├── xtea.c           # Criptografia simétrica XTEA (modo CTR) para arquivos
│
└── README.md        # Documentação do projeto
```

## Criptografia: Cifra de César

Uma das funcionalidades implementadas é a Cifra de César, um método clássico de criptografia por substituição.

O algoritmo desloca cada letra do texto ou conteúdo de arquivo de acordo com uma chave numérica informada pelo usuário.

O projeto permite:

- Criptografar mensagens no terminal utilizando uma chave (`cesarcifrar.c`).
- Descriptografar mensagens no terminal utilizando a chave correspondente (`cesarcifrar.c`).
- Criptografar arquivos utilizando a Cifra de César (`cesararquivo.c`).
- Trabalhar com letras maiúsculas e minúsculas.
- Aceitar chaves negativas.

## Criptografia simétrica: XTEA

Os comandos `encrypt` e `decrypt` cifram e decifram arquivos com uma senha, usando a **XTEA**, uma cifra de bloco simétrica (blocos de 64 bits, chave de 128 bits, 32 rodadas) em **modo CTR**.

- Simétrica: a mesma senha cifra e decifra.
- No modo CTR a XTEA gera uma sequência de bytes que sofre XOR com os dados, então a mesma operação cifra e decifra e não é necessário padding.
- Um *nonce* aleatório de 8 bytes é gravado no início do arquivo, então o mesmo arquivo cifrado duas vezes com a mesma senha gera resultados diferentes.
- Um marcador de verificação permite detectar senha incorreta.
- Formato do arquivo: `"XTE1"` + nonce (8 bytes) + dados cifrados.
- Limitações (projeto acadêmico): a senha é transformada em chave com um hash simples (FNV-1a) e o nonce usa `rand()`, que não é criptograficamente seguro.

## Manipulação de arquivos

O projeto também disponibiliza operações básicas com arquivos:

- **Criação:** permite criar um arquivo de texto e inserir conteúdo.
- **Leitura:** permite informar o caminho de um arquivo e exibir seu conteúdo no terminal.

## Desenvolvimento

Este projeto está em desenvolvimento e corresponde a uma entrega acadêmica inicial.

Embora algumas funcionalidades já estejam implementadas, outras ainda precisam de ajustes, correções e desenvolvimento.

Os próximos passos incluem:

- Finalizar os comandos de autenticação.
- Corrigir inconsistências entre os comandos e suas respectivas funções.
- Melhorar o tratamento de erros e entradas do usuário.
- Aprimorar a organização e a documentação do código.

## Autores

Projeto desenvolvido em grupo como parte da disciplina de Projeto Integrador da PUC.

**Instituição:** Pontifícia Universidade Católica (PUC).

**Repositório:** [GS-PUC/PI-TerminalProject](https://github.com/GS-PUC/PI-TerminalProject)

---

*Projeto acadêmico desenvolvido para aplicar conceitos de programação em C, manipulação de arquivos, algoritmos e desenvolvimento de aplicações de terminal.*
