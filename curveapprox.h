#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <ctype.h>
#include "raylib.h"

struct point {
    double x;
    double y;
};

struct token {
    int tipo;
    char simbolo;
    double numero;
};

#define NUMERO 1
#define VARIAVEL 2
#define OPERADOR 3

int prioridade(char operador) {
    switch (operador) {
        case '+':
        case '-':
            return 1;

        case '*':
        case '/':
            return 2;

        case '^':
            return 3;

        default:
            return 0;
    }
}

struct token *infixa(const char *func, int *quantidade) {

    int n = 0;
    int capacidade = 10;

    struct token *expression = malloc(capacidade * sizeof(struct token));

    if (expression == NULL)
        return NULL;

    for (int i = 0; func[i] != '\0'; i++) {
        if (n >= capacidade) {
            capacidade *= 2;
            struct token *temp = realloc(expression, capacidade * sizeof(struct token));
            if (temp == NULL) {
                free(expression);
                return NULL;
            }
            expression = temp;
        }
        // Ignora espaços
        if (func[i] == ' ')
            continue;
        
        // Número
        if (isdigit(func[i])) {
            int numero = 0;
            while (isdigit(func[i])) {
                numero = numero * 10 + (func[i] - '0');
                i++;
            }
            expression[n].tipo = NUMERO;
            expression[n].numero = numero;
            n++;
            i--;
        }

        // Variável
        else if (func[i] == 'x') {
            expression[n].tipo = VARIAVEL;
            expression[n].simbolo = func[i];
            n++;
        }

        // Número negativo
        else if (func[i] == '-' && 
            (n == 0 || expression[n - 1].tipo != NUMERO) && isdigit(func[i + 1])) {

            int numero = 0;
            i++;

            while (isdigit(func[i])) {
                numero = numero * 10 + (func[i] - '0');
                i++;
            }

            expression[n].tipo = NUMERO;
            expression[n].numero = -numero;
            n++;
            i--;

        }

        // Operadores e parênteses
        else if (func[i] == '+' ||
                 func[i] == '-' ||
                 func[i] == '*' ||
                 func[i] == '/' ||
                 func[i] == '^' ||
                 func[i] == '(' ||
                 func[i] == ')') {
            expression[n].tipo = OPERADOR;
            expression[n].simbolo = func[i];
            n++;
        }

        else {
            printf("CARACTERE DESCONHECIDO: %c\n", func[i]);
        }
    }
    *quantidade = n;

    return expression;
}

struct token *posfixa(struct token *expression, int quantidade, int *saida_quantidade) {
    struct token *saida = malloc(quantidade * sizeof(struct token));
    struct token *pilha = malloc(quantidade * sizeof(struct token));

    if (saida == NULL || pilha == NULL) {
        free(saida);
        free(pilha);
        return NULL;
    }

    int n_saida = 0;
    int topo = 0;

    for (int i = 0; i < quantidade; i++) {
        // Número ou variável
        if (expression[i].tipo == NUMERO || expression[i].tipo == VARIAVEL) {
            saida[n_saida] = expression[i];
            n_saida++;
        }

        // Abre parênteses
        else if (expression[i].simbolo == '(') {
            pilha[topo] = expression[i];
            topo++;
        }

        // Fecha parênteses
        else if (expression[i].simbolo == ')') {
            while (topo > 0 && pilha[topo - 1].simbolo != '(') {
                saida[n_saida] = pilha[topo - 1];
                n_saida++;
                topo--;
            }

            // Remove o '(' da pilha
            if (topo > 0)
                topo--;
        }

        // Operador
        else if (expression[i].tipo == OPERADOR) {
            while (topo > 0 &&
                   pilha[topo - 1].tipo == OPERADOR &&
                   prioridade(pilha[topo - 1].simbolo) >=
                   prioridade(expression[i].simbolo)) {
                saida[n_saida] = pilha[topo - 1];
                n_saida++;
                topo--;
            }
            pilha[topo] = expression[i];
            topo++;
        }
    }

    // Coloca os operadores restantes na saída
    while (topo > 0) {
        saida[n_saida] = pilha[topo - 1];
        n_saida++;
        topo--;
    }
    free(pilha);
    *saida_quantidade = n_saida;

    return saida;
}

double calcular(struct token *expression, int quantidade, double x) {
    double *pilha = malloc(quantidade * sizeof(double));

    if (pilha == NULL)
        return 0;

    int topo = 0;

    for (int i = 0; i < quantidade; i++) {
        // Número
        if (expression[i].tipo == NUMERO) {
            pilha[topo] = expression[i].numero;
            topo++;
        }

        // Variável x
        else if (expression[i].tipo == VARIAVEL) {
            pilha[topo] = x;
            topo++;
        }

        // Operador
        else if (expression[i].tipo == OPERADOR) {
            double b = pilha[topo - 1];
            topo--;
            double a = pilha[topo - 1];
            topo--;
            double resultado;
            switch (expression[i].simbolo) {
                case '+':
                    resultado = a + b;
                    break;
                case '-':
                    resultado = a - b;
                    break;
                case '*':
                    resultado = a * b;
                    break;
                case '/':
                    if (fabs(b) < 1e-12) {
                        free(pilha);
                        return NAN;
                    }

                    resultado = a / b;
                    break;
                case '^':
                    resultado = pow(a, b);
                    break;
                default:
                    free(pilha);
                    return 0;
            }
            pilha[topo] = resultado;
            topo++;
        }
    }

    double resultado = pilha[0];

    free(pilha);

    return resultado;
}

struct point *lista_pontos(struct point *pontos, double passo, struct token *expression, int quantidade, int min, int max)
{
    int i = 0;

    for (double x = min; x <= max; x += passo) {
        pontos[i].x = x;
        pontos[i].y = calcular(expression, quantidade, x);
        i++;
    }

    return pontos;
}

void list_points(char func[], int min, int max, double passo) {

    int quantidade;
    int quantidade_posfixa;

    // Converte a expressão para tokens
    struct token *expression = infixa(func, &quantidade);

    if (expression == NULL) {
        printf("Erro ao criar a expressão.\n");
        return;
    }

    // Converte para pós-fixa
    struct token *pos = posfixa(
        expression,
        quantidade,
        &quantidade_posfixa
    );

    if (pos == NULL) {
        printf("Erro ao converter expressão.\n");
        free(expression);
        return;
    }

    // Calcula quantidade de pontos
    int quantidade_pontos = (int)((max - min) / passo) + 1;

    struct point *pontos = malloc(
        quantidade_pontos * sizeof(struct point)
    );

    if (pontos == NULL) {
        printf("Erro ao alocar pontos.\n");
        free(expression);
        free(pos);
        return;
    }

    // Gera os pontos
    lista_pontos(
        pontos,
        passo,
        pos,
        quantidade_posfixa,
        min,
        max
    );

    FILE *fd =  fopen("Points.txt", "w");

    if (fd == NULL) {
        printf("Erro ao abrir o arquivo.\n");
        free(pontos);
        free(expression);
        free(pos);
        return;
    }

    for(int i = 0; i < quantidade_pontos; i++) {
        fprintf(fd, "(X = %.6lf, Y = %.6lf)\n", pontos[i].x, pontos[i].y);
    }

    fclose(fd);

    free(pontos);
    free(expression);
    free(pos);
}

double calculate_expression(char func[], double x) {

    int quantidade;
    int quantidade_posfixa;

    // Converte a expressão para tokens
    struct token *expression = infixa(func, &quantidade);

    if (expression == NULL) {
        printf("Erro ao criar a expressão.\n");
        return NAN;
    }

    // Converte para pós-fixa
    struct token *pos = posfixa(
        expression,
        quantidade,
        &quantidade_posfixa
    );

    if (pos == NULL) {
        printf("Erro ao converter expressão.\n");
        free(expression);
        return NAN;
    }

    double result = calcular(pos, quantidade_posfixa, x);

    printf("=============================\n");
    printf("F(%.2lf) = %.3lf\n", x, result);
    printf("=============================\n");


    free(pos);
    free(expression);
    return result;
}

void graphic(char func[], double passo) {

    int quantidade;
    int quantidade_posfixa;

    // Converte a expressão para tokens
    struct token *expression = infixa(func, &quantidade);

    if (expression == NULL) {
        printf("Erro ao criar a expressão.\n");
        return;
    }

    // Converte para pós-fixa
    struct token *pos = posfixa(
        expression,
        quantidade,
        &quantidade_posfixa
    );

    if (pos == NULL) {
        printf("Erro ao converter expressão.\n");
        free(expression);
        return;
    }

    // Calcula quantidade de pontos
    int quantidade_pontos = (int)(20 / passo) + 1;

    struct point *pontos = malloc(
        quantidade_pontos * sizeof(struct point)
    );

    if (pontos == NULL) {
        printf("Erro ao alocar pontos.\n");
        free(expression);
        free(pos);
        return;
    }

    // Gera os pontos
    lista_pontos(
        pontos,
        passo,
        pos,
        quantidade_posfixa,
        -10,
        10
    );

    int largura = 1000;
    int altura = 800;

    InitWindow(largura, altura, "CurveApprox");

    int escala = 50;
    float espessura = 3.0f;

    while (!WindowShouldClose()) {

        BeginDrawing();

        ClearBackground(RAYWHITE);

        // Eixo x
        DrawLine(
            0,
            altura / 2,
            largura,
            altura / 2,
            BLACK
        );

        // Eixo y
        DrawLine(
            largura / 2,
            0,
            largura / 2,
            altura,
            BLACK
        );

        // Desenha a curva
        for (int i = 0; i < quantidade_pontos - 1; i++) {

            DrawLineEx(
                (Vector2) {
                    largura / 2 + pontos[i].x * escala,
                    altura / 2 - pontos[i].y * escala
                },

                (Vector2) {
                    largura / 2 + pontos[i + 1].x * escala,
                    altura / 2 - pontos[i + 1].y * escala
                },

                espessura,
                BLUE
            );
        }

        EndDrawing();
    }

    CloseWindow();

    free(expression);
    free(pos);
    free(pontos);
}
