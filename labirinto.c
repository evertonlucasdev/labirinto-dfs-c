#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>

/*
 * A empresa de tecnologia Poxim Tech está desenvolvendo
 * um robô humanoide que é capaz de se deslocar de forma
 * totalmente autônoma e sem precisar do conhecimento
 * prévio do ambiente físico no qual está localizado.
 * Durante o seu deslocamento, que é feito um passo por vez,
 * podemser realizadas as seguintes operações, listadas em
 * ordemde prioridade
 *     Direita (D)
 *     Frente (F)
 *     Esquerda (E)
 *     Trás (T)
 * A medida que vai explorando o ambiente, o robô cria uma
 * mapa interno para as rotas exploradas
 *     Caso uma rota não gere uma solução, outro caminho deve
 *     ser escolhido para ser explorado até que a solução seja
 *     obtida ou que não existammais opções, ou seja, a busca é
 *     finalizada no ponto de partida
 *     Para demonstrar suas habilidades exploratórias, são
 *     criados labirintos comexatamente 1 entrada e até 1 saída,
 *     comtamanhomáximo de 100 por 100 posições
 *     É possível que nenhuma rota seja possível para atravessar o
 *     labirinto criado,mas se existir uma saída, é sempre um
 *     espaço na borda do labirinto que não é o ponto de partida
 */

// Structs
typedef struct Arquivo
{
    uint16_t qtdLabirinto;
    uint16_t *largura;
    uint16_t *altura;
    char ***labirintos;
} Arquivo;

typedef struct Posicao
{
    uint16_t x;
    uint16_t y;
} Posicao;

// Leitura de dados
Arquivo lerArquivo(FILE *arquivo)
{
    Arquivo dados;

    // Lê quantidade de labirintos
    fscanf(arquivo, "%hu", &dados.qtdLabirinto);

    // Aloca vetores de dimensões
    dados.largura = malloc(dados.qtdLabirinto * sizeof(uint16_t));
    dados.altura  = malloc(dados.qtdLabirinto * sizeof(uint16_t));

    // Aloca vetor de labirintos
    dados.labirintos = malloc(dados.qtdLabirinto * sizeof(char **));

    for (uint16_t i = 0; i < dados.qtdLabirinto; i++)
    {
        // Lê largura e altura do labirinto i
        fscanf(arquivo, "%hu %hu", &dados.largura[i], &dados.altura[i]);

        // Aloca linhas
        dados.labirintos[i] = malloc(dados.altura[i] * sizeof(char *));

        for (uint16_t j = 0; j < dados.altura[i]; j++)
        {
            // Aloca colunas
            dados.labirintos[i][j] = malloc(dados.largura[i] * sizeof(char));

            for (uint16_t k = 0; k < dados.largura[i]; k++)
            {
                fscanf(arquivo, " %c", &dados.labirintos[i][j][k]);
            }
        }
    }

    return dados;
}

// Função para encontrar a posição inicial 'X' no labirinto
Posicao encontrarInicio(char **lab, uint16_t altura, uint16_t largura)
{
    // Percorre cada linha
    for (uint16_t i = 0; i < altura; i++)
    {
        // Percorre cada coluna
        for (uint16_t j = 0; j < largura; j++)
        {
            // Verifica se é a posição inicial
            if (lab[i][j] == 'X')
            {
                return (Posicao){i, j}; // Retorna a posição encontrada
            }
        }
    }

    // Nunca deveria acontecer se o input for válido
    return (Posicao){-1, -1};
}

// Função para verificar se a posição está dentro dos limites do labirinto
int dentro(int x, int y, uint16_t h, uint16_t w)
{
    return x >= 0 && x < h && y >= 0 && y < w; // Retorna 1 se dentro, 0 caso contrário
}

// Função para verificar se a posição é uma saída
int ehSaida(int x, int y, uint16_t h, uint16_t w, Posicao ini)
{
    // A posição inicial não é considerada saída
    if (x == ini.x && y == ini.y)
        return 0;

    // Retorna 1 se estiver na borda do labirinto
    return x == 0 || y == 0 || x == h - 1 || y == w - 1;
}

int dfs(char **lab, int **visitado, uint16_t h, uint16_t w, int x, int y, Posicao ini, FILE *out)
{
    // Direções: Direita, Frente, Esquerda, Trás
    int dx[4] = { 0, -1,  0,  1 };
    int dy[4] = { 1,  0, -1,  0 };
    char mov[4] = { 'D', 'F', 'E', 'T' };
    // Marca como visitado
    visitado[x][y] = 1;

    // Verifica se achou saída
    if (ehSaida(x, y, h, w, ini))
    {
        fprintf(out, "|FIM@%d,%d", x, y);
        return 1;
    }

    // Explora na ordem D, F, E, T
    for (int d = 0; d < 4; d++)
    {
        // Próxima posição
        int nx = x + dx[d];
        int ny = y + dy[d];

        // Verifica se pode visitar
        if (dentro(nx, ny, h, w) && !visitado[nx][ny] && lab[nx][ny] != '1')
        {
            // Move para a próxima posição
            fprintf(out, "|%c->%d,%d", mov[d], nx, ny);

            // Chamada recursiva para DFS
            if (dfs(lab, visitado, h, w, nx, ny, ini, out))
                return 1;

            // Backtracking explícito
            fprintf(out, "|BT@%d,%d->%d,%d", nx, ny, x, y);
        }
    }

    return 0;
}

// Procedimento para resolver o labirinto
void resolverLabirinto(char **lab, uint16_t h, uint16_t w, FILE *out)
{
    // Encontra posição inicial
    Posicao ini = encontrarInicio(lab, h, w);

    // Matriz de visitados
    int **visitado = malloc(h * sizeof(int *));

    // Inicializa matriz de visitados
    for (uint16_t i = 0; i < h; i++)
    {
        visitado[i] = calloc(w, sizeof(int));
    }

    // Inicia DFS a partir da posição inicial
    fprintf(out, "INI@%d,%d", ini.x, ini.y);

    // Realiza busca em profundidade
    if (!dfs(lab, visitado, h, w, ini.x, ini.y, ini, out))
    {
        fprintf(out, "|FIM@-,-");
    }

    // Libera memória
    for (uint16_t i = 0; i < h; i++)
        free(visitado[i]);
    free(visitado);
}

int main(int argc, char *argv[])
{
    if (argc != 3)
    {
        printf("Uso: %s <input> <output>\n", argv[0]);
        return 1;
    }

    FILE* input = fopen(argv[1], "r");
    FILE* output = fopen(argv[2], "w");
    if (!input || !output)
    {
        printf("Erro ao abrir arquivos.\n");
        fclose(input);
        fclose(output);
        return 1;
    }

    // Lê dados do arquivo de input
    Arquivo dadosArquivo = lerArquivo(input);

    // Processar cada labirinto
    for (uint16_t i = 0; i < dadosArquivo.qtdLabirinto; i++)
    {
        fprintf(output, "L%hu:", i);
        resolverLabirinto(dadosArquivo.labirintos[i], dadosArquivo.altura[i], dadosArquivo.largura[i], output);
        fprintf(output, "\n");
    }

    return 0;
}