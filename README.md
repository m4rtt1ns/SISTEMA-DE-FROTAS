# Sistema de Controle de Frota — Rota Expressa

[![build](https://img.shields.io/badge/build-passing-brightgreen)](https://github.com/) <!-- substitua pelo badge real da Actions quando disponível -->
[![license](https://img.shields.io/badge/license-MIT-blue.svg)](LICENSE)

Descrição
---------

Programa em C para gerenciamento de uma frota pequena. É uma aplicação de console criada para fins educacionais e operacionais simples: cadastrar veículos, acompanhar saídas/retornos, controlar manutenção e gerar relatórios resumidos da frota.

Principais funcionalidades
-------------------------

- Cadastro de veículos (placa e modelo)
- Listagem e busca por placa
- Registro de saída e retorno de viagem (controle de estado)
- Controle de manutenção (enviar/retornar)
- Relatório com estatísticas: veículos por estado, maior número de viagens, maior quilometragem e média de km por viagem

Por que usar este projeto
-------------------------

- Código claro e compacto, ideal como base de aprendizado em C.
- Fácil de compilar e executar em ambientes Linux com GCC.
- Estrutura simples que facilita adição de persistência, testes e CI.

Requisitos
----------

- GCC (ou outro compilador C compatível)
- Sistema operacional: Linux (as instruções abaixo usam bash)

Compilação (local)
-------------------

No diretório do projeto, compile com:

```bash
gcc -o main main.c
```

Isso gera o executável `main`.

Execução
--------

Execute:

```bash
./main
```

O programa abre um menu interativo. Siga as instruções no terminal para cadastrar veículos, registrar saídas/retornos e gerar o relatório final (opção 8).

Exemplo de uso rápido
---------------------

1. Cadastrar veículo (opção 1) — placa: `ABC1234`, modelo: `Van Sprinter`.
2. Registrar saída (opção 4) — informe a placa.
3. Registrar retorno (opção 5) — informe a placa e a quilometragem da viagem.
4. Gerar relatório (opção 8).

Observações técnicas
--------------------

- Limite de veículos: `MAX_FROTA` (50).
- Placa armazenada em `placa[8]` (até 7 caracteres + terminador).
- O programa não persiste dados em disco — tudo é mantido em memória durante a execução.

Estrutura do repositório
------------------------

- `main.c` — código-fonte principal
- `README.md` — este documento
- `LICENSE` — licença do projeto (MIT)
- `.github/workflows/ci.yml` — workflow de CI para compilar o projeto (opcional)

Como contribuir
---------------

Contribuições são bem-vindas. Abra um Pull Request com alterações pequenas e focadas. Veja `CONTRIBUTING.md` para diretrizes de estilo e fluxo de trabalho.

Sugestões de melhorias (prioritárias)
------------------------------------

1. Persistência (salvar/ler a frota em CSV ou JSON)
2. Testes automatizados (separar lógica não-interativa para unit tests)
3. Integração contínua para compilação e checks (já incluí um workflow básico)

Licença
-------

Este projeto está licenciado sob a licença MIT — veja o arquivo `LICENSE`.

Contato
-------

Se quiser que eu ajuste o README (por exemplo, colocar seu nome no `LICENSE`, adicionar badges reais do GitHub Actions ou traduzir para inglês), diga como prefere.
# Sistema de Controle de Frota — Rota Expressa

Este repositório contém um programa em C para gerenciar uma pequena frota de veículos.
É uma aplicação de console simples que permite cadastrar veículos, registrar saídas e retornos,
controlar manutenção e gerar um relatório final com estatísticas da frota.

## Funcionalidades

- Cadastrar novo veículo (placa, modelo).
- Listar todos os veículos cadastrados.
- Buscar veículo por placa.
- Registrar saída para viagem (altera estado para "Em uso").
- Registrar retorno de viagem (atualiza km percorrido e contador de viagens).
- Enviar veículo para manutenção e retornar da manutenção.
- Gerar relatório final com: contagem por estado, veículo com mais viagens, veículo com maior km e média de km por viagem.

## Requisitos

- GCC (ou outro compilador C compatível)
- Sistema operacional: Linux (instruções abaixo assumem bash)
- Terminal com suporte a entrada padrão

## Como compilar

No diretório do projeto (onde está o arquivo `main.c`), execute:

```bash
gcc -o main main.c
```

Isso gera um executável chamado `main`.

## Como executar

Rode o executável:

```bash
./main
```

Ao executar, o programa apresenta um menu interativo com opções numeradas (1..8). Escolha a opção desejada digitando o número e pressionando Enter.

Exemplo de fluxo rápido (interação simulada):

1. Cadastrar veículo — digite `1`, informe a placa (ex: `ABC1234`) e o modelo (ex: `Van Sprinter`).
2. Registrar saída — digite `4` e informe a placa do veículo.
3. Registrar retorno — digite `5`, informe a placa e a quilometragem percorrida na viagem.
4. Enviar para manutenção — digite `6` e informe a placa.
5. Retornar da manutenção — digite `7` e informe a placa.
6. Encerrar e gerar relatório — digite `8`.

O programa usa leitura via `fgets` para strings e `scanf` para números; após leitura numérica ele limpa o buffer de entrada.

## Observações de implementação

- O arquivo principal é `main.c`.
- Constantes relevantes:
  - `MAX_FROTA` = 50 (capacidade máxima de veículos)
  - Estados: `ESTADO_DISPONIVEL` (1), `ESTADO_EM_USO` (2), `ESTADO_EM_MANUTENCAO` (3)
- A placa aceita até 7 caracteres (formato sugerido: `ABC1234`). O array `placa[8]` inclui espaço para o terminador nulo.
- O programa mantém em memória a frota durante a execução. Não há persistência em disco (ao encerrar, os dados são perdidos).

## Estrutura do projeto

- `main.c` — código-fonte do sistema de controle de frota.
- `README.md` — este documento.

## Possíveis melhorias

- Persistência: salvar/ler a frota de/para um arquivo (ex: CSV ou binário).
- Validação mais robusta de placas e entradas do usuário.
- Interface mais amigável ou versão com GUI/web.
- Suporte a remoção/edição de veículos.
- Internacionalização e tratamento de locales para formatação de números.

## Contribuição

1. Faça um fork do repositório.
2. Crie uma branch com sua feature: `git checkout -b feat/nova-feature`.
3. Faça commits pequenos e descritivos.
4. Abra um pull request descrevendo a mudança.

## Licença

Este projeto está, por padrão, sem uma licença especificada neste repositório. Se deseja usar ou distribuir, adicione um arquivo `LICENSE` com a licença apropriada (por exemplo, MIT).

---

Se quiser, eu posso:

- adicionar persistência simples (salvar/ler CSV),
- adicionar testes unitários mínimos (separar lógica em funções testáveis),
- ou criar um arquivo `LICENSE` (ex: MIT) e aplicar aqui no repositório.

Diga qual destas melhorias prefere que eu implemente a seguir.
