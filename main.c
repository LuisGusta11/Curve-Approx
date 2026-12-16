#include "curveapprox.h"

int main() {
    double resultado = calculate_expression("x^2 + 2*x - 4", 3);

    printf("Resultado: %.2lf\n", resultado);

    list_points("x^2 + 2*x - 4", -10, 10, 0.5);

    graphic("x^2 + 2*x - 4", 0.01);

    return 0;
}