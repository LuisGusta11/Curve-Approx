# CurveApprox

Biblioteca desenvolvida em C para a aproximação e visualização gráfica de funções matemáticas. Utilizando a biblioteca **Raylib**, permite transformar expressões matemáticas em curvas por meio do cálculo de pontos em intervalos definidos pelo usuário.

A biblioteca possui um interpretador de expressões matemáticas que reconhece números, a variável `x`, operadores aritméticos e parênteses. A partir disso, consegue avaliar funções, gerar conjuntos de pontos e representá-los graficamente.

## Objetivo do projeto

O CurveApprox tem como objetivo fornecer uma ferramenta simples para o processamento de expressões matemáticas, cálculo de funções e aproximação de curvas por meio de pontos discretos.

A separação entre interpretação de expressões, avaliação matemática, geração de pontos e representação gráfica permite que as funcionalidades sejam utilizadas independentemente, conforme a necessidade do programa.

## Compilação

Para compilar o projeto, utilize o seguinte comando no terminal:

```bash
gcc main.c curveapprox.o -o main -lraylib -lm -lGL -lpthread -ldl -lrt -lX11
```

**Entendendo os parâmetros:**

- `gcc`: compilador utilizado para compilar o código em C.
- `-Wall`: habilita os principais avisos do compilador, ajudando a identificar possíveis problemas no código.
- `main.c`: arquivo principal do programa.
- `curveapprox.o`: fornece a implementação das funções da biblioteca durante a compilação do programa principal.
- `-o main`: define o nome do executável gerado como `main`.
- `-lraylib`: vincula a biblioteca Raylib, utilizada para a renderização gráfica.
- `-lm`: vincula a biblioteca matemática padrão do C, necessária para operações como `pow()` e `fabs()`.
- `-lGL`: vincula a biblioteca OpenGL.
- `-lpthread`: disponibiliza suporte a threads POSIX.
- `-ldl`: vincula a biblioteca de carregamento dinâmico.
- `-lrt`: vincula a biblioteca de tempo de execução.
- `-lX11`: vincula a biblioteca X11, utilizada no ambiente gráfico Linux.

**Observação:** é necessário ter o GCC, a Raylib e suas dependências instaladas no sistema.

## Funções principais

### 1. `graphic(char func[], double passo)`

Responsável pela representação gráfica de uma função matemática.

Recebe uma expressão matemática em formato de string e o intervalo entre os pontos utilizados na aproximação da curva.

**Parâmetros:**

- `func`: expressão matemática que será representada graficamente.
- `passo`: distância entre os valores consecutivos de `x`.

**Funcionamento:**

1. Converte a expressão matemática em uma sequência de tokens.
2. Transforma a expressão da notação infixa para a notação pós-fixa.
3. Calcula os pontos da função no intervalo de `-10` até `10`.
4. Inicializa uma janela gráfica utilizando a Raylib.
5. Desenha os eixos cartesianos e conecta os pontos consecutivos para formar a curva.

A escala utilizada na representação gráfica é de 50 pixels por unidade, em uma janela de 1000 × 800 pixels.

**Exemplo de utilização:**

```c
graphic("x^2 + 2*x - 4", 0.01);
```

Nesse exemplo, a biblioteca aproxima a curva da função \(f(x) = x^2 + 2x - 4\), utilizando um passo de `0.01`.

### 2. `list_points(char func[], int min, int max, double passo)`

Responsável por gerar uma lista de pontos correspondentes a uma função matemática e armazená-los em um arquivo de texto chamado `Points.txt`.

**Parâmetros:**

- `func`: expressão matemática que será avaliada.
- `min`: valor mínimo de `x`.
- `max`: valor máximo de `x`.
- `passo`: incremento utilizado entre os valores de `x`.

**Funcionamento:**

1. Converte a expressão para tokens.
2. Transforma a expressão para notação pós-fixa.
3. Calcula a quantidade de pontos necessária.
4. Avalia a função para cada valor de `x` no intervalo especificado.
5. Armazena os pares ordenados no arquivo `Points.txt`.
6. Libera a memória alocada durante o processamento.

**Exemplo de utilização:**

```c
list_points("x^2 + 2*x - 4", -10, 10, 0.5);
```

O resultado será armazenado no arquivo `Points.txt`, seguindo o formato:

```text
(X = -10.000000, Y = 76.000000)
(X = -9.500000, Y = 67.250000)
(X = -9.000000, Y = 59.000000)
...
```

### 3. `calculate_expression(char func[], double x)`

Responsável por calcular o resultado de uma expressão matemática para um determinado valor de `x`.

**Parâmetros:**

- `func`: expressão matemática que será calculada.
- `x`: valor que será atribuído à variável da expressão.

**Retorno:** retorna um valor do tipo `double` correspondente ao resultado da expressão. Caso ocorra uma divisão por zero, retorna `NAN`.

**Funcionamento:**

1. Converte a expressão em tokens.
2. Transforma a expressão para notação pós-fixa.
3. Avalia a expressão utilizando uma pilha.
4. Retorna o resultado e libera a memória utilizada.

A função também imprime no terminal o valor de `x` e o resultado calculado.

**Exemplo de utilização:**

```c
double resultado = calculate_expression("x^2 + 2*x - 4", 3);

printf("Resultado: %.2lf\n", resultado);
```

Nesse caso, o resultado será `11`.

## Funções auxiliares

Além das funções principais, a biblioteca possui funções responsáveis pelo processamento das expressões matemáticas e pela geração dos pontos.

### Estruturas de dados

**`struct point`**

Armazena as coordenadas de um ponto no plano cartesiano:

- `x`: coordenada horizontal.
- `y`: coordenada vertical.

**`struct token`**

Representa os elementos de uma expressão matemática:

- `tipo`: identifica se o token é um número, uma variável ou um operador.
- `simbolo`: armazena o caractere correspondente à variável ou ao operador.
- `numero`: armazena o valor numérico do token.

Os tipos de tokens são definidos pelas constantes:

| Constante | Identificação |
|---|---|
| `NUMERO` | Número |
| `VARIAVEL` | Variável |
| `OPERADOR` | Operador |

### `prioridade(char operador)`

Determina a prioridade dos operadores matemáticos durante a conversão da expressão para notação pós-fixa.

| Operadores | Prioridade |
|---|---|
| `+` e `-` | 1 |
| `*` e `/` | 2 |
| `^` | 3 |

### `infixa(const char *func, int *quantidade)`

Realiza a leitura e a tokenização da expressão matemática.

Identifica números inteiros, a variável `x`, operadores e parênteses, armazenando cada elemento em uma estrutura `token`.

A função utiliza alocação dinâmica de memória para armazenar os tokens e retorna um ponteiro para essa sequência.

O parâmetro `quantidade` recebe o número de tokens identificados.

### `posfixa(struct token *expression, int quantidade, int *saida_quantidade)`

Converte a expressão da notação infixa para a notação pós-fixa, também conhecida como notação polonesa reversa.

Utiliza uma pilha para organizar os operadores conforme suas prioridades e o posicionamento dos parênteses.

Essa conversão permite avaliar expressões matemáticas sem precisar realizar diretamente o tratamento da precedência dos operadores durante o cálculo.

### `calcular(struct token *expression, int quantidade, double x)`

Executa o cálculo de uma expressão que já foi convertida para notação pós-fixa.

Utiliza uma pilha de valores numéricos para realizar as operações matemáticas:

- Adição (`+`)
- Subtração (`-`)
- Multiplicação (`*`)
- Divisão (`/`)
- Potenciação (`^`)

Quando encontra uma variável, substitui seu valor pelo argumento `x` recebido pela função.

### `lista_pontos(struct point *pontos, double passo, struct token *expression, int quantidade, int min, int max)`

Responsável por gerar os pontos que representam uma função matemática.

Percorre os valores de `x` dentro do intervalo especificado, utilizando o passo definido, e calcula o respectivo valor de `y` por meio da função `calcular()`.

Os resultados são armazenados em um vetor de estruturas `point`.

Essa função é utilizada internamente por `graphic()` e `list_points()`.

## Operadores e expressões suportadas

A implementação atual reconhece os seguintes elementos:

| Elemento | Descrição | Exemplo |
|---|---|---|
| `x` | Variável independente | `x + 2` |
| `+` | Adição | `x + 5` |
| `-` | Subtração | `x - 3` |
| `*` | Multiplicação | `2*x` |
| `/` | Divisão | `x/2` |
| `^` | Potenciação | `x^2` |
| `( )` | Parênteses | `(x + 2)*3` |

**Observação:** a implementação atual trabalha com números inteiros nas expressões e com uma única variável, `x`. Os resultados dos cálculos são armazenados como `double`.

## Exemplo de utilização

Um programa principal (`main.c`) pode utilizar as funções da biblioteca da seguinte maneira:

```c
#include "curveapprox.h"

int main() {
    double resultado = calculate_expression("x^2 + 2*x - 4", 3);

    printf("Resultado: %.2lf\n", resultado);

    list_points("x^2 + 2*x - 4", -10, 10, 0.5);

    graphic("x^2 + 2*x - 4", 0.01);

    return 0;
}
```

*Observação: `curveapprox.h` representa o cabeçalho da biblioteca, caso o código seja separado em arquivos `.c` e `.h`.*

## Tecnologias utilizadas

- **Linguagem C:** implementação da lógica e processamento das expressões matemáticas.
- **Raylib:** criação da janela e representação gráfica das funções.
- **OpenGL:** suporte à renderização gráfica.
- **Biblioteca Math (`math.h`):** operações matemáticas e potenciação.
- **GCC:** compilação do projeto.
