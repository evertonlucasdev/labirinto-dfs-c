# Resolução de Labirintos com DFS em C

Implementação de um resolvedor de labirintos utilizando busca em profundidade (DFS) com backtracking.

O programa simula um robô que explora o ambiente sem conhecimento prévio, construindo o caminho dinamicamente até encontrar uma saída (ou concluir que não existe).

## O que tem aqui

* Leitura de múltiplos labirintos a partir de arquivo
* Identificação automática do ponto inicial (`X`)
* Busca em profundidade (DFS)
* Backtracking explícito
* Registro detalhado dos movimentos realizados
* Verificação de saída na borda do labirinto

## Como funciona

O robô explora o labirinto seguindo uma ordem fixa de prioridade:

* Direita (D)
* Frente (F)
* Esquerda (E)
* Trás (T)

Durante a execução, o programa:

* marca posições visitadas
* evita paredes (`1`)
* tenta novos caminhos quando encontra bloqueios
* retorna (backtracking) quando necessário

A saída registra todo o percurso, incluindo:

* posição inicial (`INI`)
* movimentos realizados (`D`, `F`, `E`, `T`)
* backtracking (`BT`)
* fim da execução (`FIM`)

## Estrutura

```
labirinto/
├── labirinto.c
└── README.md
```

## Como rodar

Compile o programa:

```
gcc labirinto.c -o labirinto
```

Execute passando arquivo de entrada e saída:

```
./labirinto input.txt output.txt
```

## Formato de entrada

O arquivo deve conter:

1. Quantidade de labirintos
2. Para cada labirinto:
   * largura e altura
   * matriz com os caracteres:
     * `X` → posição inicial
     * `1` → parede
     * outros → caminho livre

## Exemplo de saída

```
L0:INI@x,y|D->...|BT@...|FIM@x,y
```

Ou, caso não exista solução:

```
L0:INI@x,y|...|FIM@-,-
```

## Observações

Esse projeto é focado na prática de:

* recursão
* busca em profundidade (DFS)
* backtracking
* manipulação de matrizes dinâmicas em C
* leitura de arquivos

## Próximos passos (talvez)

* implementar BFS para comparar com DFS
* visualizar o labirinto graficamente
* otimizar uso de memória

## Créditos

Feito por Everton Lucas  
Estudante de Ciência da Computação – Universidade Federal de Sergipe
