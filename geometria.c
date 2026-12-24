#include "geometria.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define EPSILON 1e-9
#define PI 3.14159265358979323846

static void imprimirVetor(const float vetor[], int tamanho, int inverso) {
    printf("[");
    for (int i = 0; i < tamanho; i++) {
        if (i > 0) printf(", ");
        printf("%f", vetor[inverso ? tamanho - 1 - i : i]);
    }
    printf("]");
}

static double somarProdutos(const float vetor_x[], const float vetor_y[], int tamanho) {
    double soma = 0.0;
    for (int i = 0; i < tamanho; i++) {
        soma += (double)vetor_x[i] * (double)vetor_y[i];
    }
    return soma;
}

static void calcularProdutoCruzado(const double u[3], const double v[3], double resultado[3]) {
    resultado[0] = (u[1] * v[2]) - (u[2] * v[1]);
    resultado[1] = (u[2] * v[0]) - (u[0] * v[2]);
    resultado[2] = (u[0] * v[1]) - (u[1] * v[0]);
}

double distanciaPontos(double xa, double ya, double xb, double yb) {
    double distancia = sqrt(pow(xb - xa, 2) + pow(yb - ya, 2));

    printf("Va: (%f, %f)\n", xa, ya);
    printf("Vb: (%f, %f)\n", xb, yb);
    printf("dist: %f\n\n", distancia);

    return distancia;
}

double ortogonalidadeVetores(double xa, double ya, double xb, double yb) {
    int ortogonais = fabs((xa * xb) + (ya * yb)) < EPSILON;

    printf("Ortogonais: %s\n\n", ortogonais ? "1 (Sim)" : "0 (Nao)");
    return ortogonais ? 1.0 : 0.0;
}

void cadastrandoVetor(float vetor[], int tamanho) {
    printf("Digite %d valores para o vetor:\n", tamanho);
    for (int i = 0; i < tamanho; i++) {
        if (scanf("%f", &vetor[i]) != 1) {
            printf("Entrada invalida!\n\n");
            return;
        }
    }

    printf("Ordem Direta do vetor: ");
    imprimirVetor(vetor, tamanho, 0);
    printf("\nOrdem Inversa do vetor: ");
    imprimirVetor(vetor, tamanho, 1);
    printf("\nModulo do Vetor: %f\n\n", calcularNorma(vetor, tamanho));
}

void somaVetores(float xa, float ya, float xb, float yb) {
    printf("A soma dos vetores: Va = (%f, %f) + Vb = (%f, %f) eh (%f, %f)\n\n",
           xa, ya, xb, yb, xa + xb, ya + yb);
}

void multiplicacaoPorEscalar(float xa, float ya, float xb, float yb, float escalar) {
    printf("%f * Va[%f, %f] = [%f, %f]\n",
           escalar, xa, ya, escalar * xa, escalar * ya);
    printf("%f * Vb[%f, %f] = [%f, %f]\n\n",
           escalar, xb, yb, escalar * xb, escalar * yb);
}

double produtoInternoGeneralizado(const float vetor_x[], const float vetor_y[], int tamanho) {
    double soma = somarProdutos(vetor_x, vetor_y, tamanho);

    printf("Produto Interno Generalizado: %f\n\n", soma);
    return soma;
}

double calcularNorma(const float vetor[], int tamanho) {
    return sqrt(somarProdutos(vetor, vetor, tamanho));
}

void versorCalculoNorma(const float vetor_x[], int tamanho) {
    double norma = calcularNorma(vetor_x, tamanho);

    if (norma < EPSILON) {
        printf("Vetor nulo nao possui um versor\n\n");
        return;
    }

    printf("O versor de VetX eh: [");
    for (int i = 0; i < tamanho; i++) {
        if (i > 0) printf(", ");
        printf("%f", (float)(vetor_x[i] / norma));
    }
    printf("]\n\n");
}

double anguloEntreVetores(const float vetor_x[], const float vetor_y[], int tamanho) {
    double norma_x = calcularNorma(vetor_x, tamanho);
    double norma_y = calcularNorma(vetor_y, tamanho);

    if (norma_x < EPSILON || norma_y < EPSILON) {
        return -1.0;
    }

    double cosseno = somarProdutos(vetor_x, vetor_y, tamanho) / (norma_x * norma_y);
    if (cosseno > 1.0) cosseno = 1.0;
    if (cosseno < -1.0) cosseno = -1.0;

    return acos(cosseno);
}

double radianosParaGraus(double radianos) {
    return radianos * (180.0 / PI);
}

void produtoVetorialR3(const double u[3], const double v[3], double resultado[3]) {
    calcularProdutoCruzado(u, v, resultado);

    double areaParalelogramo = sqrt(
        pow(resultado[0], 2) + pow(resultado[1], 2) + pow(resultado[2], 2)
    );

    printf("Produto Vetorial (u x v) = (%.3f, %.3f, %.3f)\n",
           resultado[0], resultado[1], resultado[2]);
    printf("Area do paralelogramo formado por u e v: %.3f\n\n", areaParalelogramo);
}

double produtoMistoR3(const double u[3], const double v[3], const double w[3]) {
    double vxw[3];
    calcularProdutoCruzado(v, w, vxw);

    double misto = (u[0] * vxw[0]) + (u[1] * vxw[1]) + (u[2] * vxw[2]);
    printf("Produto Misto [u, v, w]: %.3f\n", misto);
    printf("Volume do paralelepipedo: %.3f\n", fabs(misto));

    if (fabs(misto) < EPSILON) {
        printf("Status: Os 3 vetores sao COPLANARES (mesmo plano).\n\n");
    } else {
        printf("Status: Os 3 vetores formam uma base no R3 (nao coplanares).\n\n");
    }
    return misto;
}

void gerarGrafico2D(double xa, double ya, double xb, double yb) {
    FILE *fp = fopen("vetores2d.dat", "w");
    if (!fp) return;

    fprintf(fp, "0 0 %f %f\n", xa, ya);
    fprintf(fp, "0 0 %f %f\n", xb, yb);
    fprintf(fp, "0 0 %f %f\n", xa + xb, ya + yb);
    fclose(fp);

    system("gnuplot -p -e \""
           "set title 'Soma de Vetores 2D (Va, Vb e Va+Vb)'; "
           "set grid; set xlabel 'Eixo X'; set ylabel 'Eixo Y'; "
           "set xrange [0:4]; set yrange [0:5]; "
           "plot 'vetores2d.dat' using 1:2:3:4 with vectors head filled lw 2 title 'Vetores 2D'\"");
}

void gerarGrafico6D(const float vetor_x[], const float vetor_y[], int tamanho) {
    FILE *fp = fopen("vetores6d.dat", "w");
    if (!fp) return;

    for (int i = 0; i < tamanho; i++) {
        fprintf(fp, "%d %f %f\n", i + 1, vetor_x[i], vetor_y[i]);
    }
    fclose(fp);

    system("gnuplot -p -e \""
           "set title 'Perfil das Componentes (Vetor_X vs Vetor_Y)'; "
           "set grid; set xlabel 'Dimensao'; set ylabel 'Valor'; "
           "plot 'vetores6d.dat' using 1:2 with linespoints lw 2 pt 7 title 'Vetor_X', "
           "'vetores6d.dat' using 1:3 with linespoints lw 2 pt 5 title 'Vetor_Y'\"");
}

void gerarGrafico3D(const double u[3], const double v[3], const double normal[3]) {
    FILE *fpU = fopen("u3d.dat", "w");
    FILE *fpV = fopen("v3d.dat", "w");
    FILE *fpN = fopen("n3d.dat", "w");
    if (!fpU || !fpV || !fpN) {
        if (fpU) fclose(fpU);
        if (fpV) fclose(fpV);
        if (fpN) fclose(fpN);
        return;
    }

    fprintf(fpU, "0 0 0 %f %f %f\n", u[0], u[1], u[2]);
    fprintf(fpV, "0 0 0 %f %f %f\n", v[0], v[1], v[2]);
    fprintf(fpN, "0 0 0 %f %f %f\n", normal[0], normal[1], normal[2]);

    fclose(fpU);
    fclose(fpV);
    fclose(fpN);

    printf("Abrindo espaco 3D... (Arraste com o mouse para girar!)\n\n");
    system("gnuplot -p -e \""
           "set title 'Espaco R3: Vetores u, v e Produto Vetorial (u x v)'; "
           "set grid xtics ytics ztics; "
           "set xlabel 'Eixo X'; set ylabel 'Eixo Y'; set zlabel 'Eixo Z'; "
           "set ticslevel 0; "
           "splot 'u3d.dat' using 1:2:3:4:5:6 with vectors head filled lw 3 lc rgb 'blue' title 'Vetor u', "
           "'v3d.dat' using 1:2:3:4:5:6 with vectors head filled lw 3 lc rgb 'red' title 'Vetor v', "
           "'n3d.dat' using 1:2:3:4:5:6 with vectors head filled lw 3 lc rgb 'forest-green' title 'Normal (u x v)'\"");
}

void explorarConicas(void) {
    int tipo;
    double a, b, p, c, exc;
    char cmd[1024];

    printf("1. Elipse: (x^2 / a^2) + (y^2 / b^2) = 1\n");
    printf("2. Hiperbole: (x^2 / a^2) - (y^2 / b^2) = 1\n");
    printf("3. Parabola: y^2 = 4px\n");
    printf("Escolha a conica: ");
    if (scanf("%d", &tipo) != 1 || tipo < 1 || tipo > 3) {
        printf("Opcao invalida!\n\n");
        return;
    }

    if (tipo == 1) {
        printf("Digite os semieixos a e b (ex: 5 3): ");
        if (scanf("%lf %lf", &a, &b) != 2) {
            printf("Entrada invalida!\n\n");
            return;
        }
        c = sqrt(fabs(a * a - b * b));
        exc = c / (a > b ? a : b);
        printf("\nDistancia focal (c): %.3f | Excentricidade (e): %.3f\n\n", c, exc);

        snprintf(cmd, sizeof(cmd),
                 "gnuplot -p -e \"set title 'Elipse (a=%.1f, b=%.1f)'; set grid; set size ratio -1; "
                 "set parametric; set xrange [%.1f:%.1f]; set yrange [%.1f:%.1f]; "
                 "plot %.3f*cos(t), %.3f*sin(t) lw 2 lc rgb 'blue' title 'Elipse'\"",
                 a, b, -a - 1.0, a + 1.0, -b - 1.0, b + 1.0, a, b);
    } else if (tipo == 2) {
        printf("Digite os parametros a e b (ex: 3 2): ");
        if (scanf("%lf %lf", &a, &b) != 2) {
            printf("Entrada invalida!\n\n");
            return;
        }
        c = sqrt(a * a + b * b);
        exc = c / a;
        printf("\nDistancia focal (c): %.3f | Excentricidade (e): %.3f\n\n", c, exc);

        snprintf(cmd, sizeof(cmd),
                 "gnuplot -p -e \"set title 'Hiperbole (a=%.1f, b=%.1f)'; set grid; set size ratio -1; "
                 "set parametric; set trange [-2:2]; set xrange [%.1f:%.1f]; set yrange [%.1f:%.1f]; "
                 "plot %.3f*cosh(t), %.3f*sinh(t) lw 2 lc rgb 'red' title 'Ramo Direito', "
                 "-%.3f*cosh(t), %.3f*sinh(t) lw 2 lc rgb 'red' title 'Ramo Esquerdo'\"",
                 a, b, -a * 3.0, a * 3.0, -b * 3.0, b * 3.0, a, b, a, b);
    } else {
        printf("Digite o parametro focal p (ex: 2): ");
        if (scanf("%lf", &p) != 1) {
            printf("Entrada invalida!\n\n");
            return;
        }
        printf("\nFoco em (%.2f, 0) | Diretriz: x = %.2f | Excentricidade: 1.000\n\n", p, -p);

        snprintf(cmd, sizeof(cmd),
                 "gnuplot -p -e \"set title 'Parabola (y^2 = 4*%.1f*x)'; set grid; "
                 "set parametric; set trange [-10:10]; "
                 "plot t**2/(4*%.3f), t lw 2 lc rgb 'forest-green' title 'Parabola'\"",
                 p, p);
    }

    system(cmd);
}

void explorarQuadricas(void) {
    int tipo;
    double a, b, c;
    char cmd[1024];

    printf("1. Elipsoide / Esfera: (x/a)^2 + (y/b)^2 + (z/c)^2 = 1\n");
    printf("2. Paraboloide Eliptico (Taca): z = (x/a)^2 + (y/b)^2\n");
    printf("3. Paraboloide Hiperbolico (Sela de Cavalo): z = (x/a)^2 - (y/b)^2\n");
    printf("4. Hiperboloide de Uma Folha (Torre): (x/a)^2 + (y/b)^2 - (z/c)^2 = 1\n");
    printf("5. Cone Eliptico: z^2 = (x/a)^2 + (y/b)^2\n");
    printf("Escolha a quadrica: ");
    if (scanf("%d", &tipo) != 1 || tipo < 1 || tipo > 5) {
        printf("Opcao invalida!\n\n");
        return;
    }

    printf("Digite os parametros a, b, c (ex: 2 2 3): ");
    if (scanf("%lf %lf %lf", &a, &b, &c) != 3) {
        printf("Entrada invalida!\n\n");
        return;
    }
    printf("\nRenderizando superficie 3D... (Arraste com o mouse para girar!)\n\n");

    switch (tipo) {
        case 1:
            snprintf(cmd, sizeof(cmd),
                     "gnuplot -p -e \"set title 'Elipsoide'; set parametric; set pm3d depthorder; "
                     "set hidden3d; set isosamples 30,30; set urange [0:2*pi]; set vrange [-pi/2:pi/2]; "
                     "splot %.2f*cos(v)*cos(u), %.2f*cos(v)*sin(u), %.2f*sin(v) title 'Elipsoide'\"",
                     a, b, c);
            break;
        case 2:
            snprintf(cmd, sizeof(cmd),
                     "gnuplot -p -e \"set title 'Paraboloide Eliptico'; set pm3d; set hidden3d; "
                     "set isosamples 35,35; set xrange [-5:5]; set yrange [-5:5]; "
                     "splot (x/%.2f)**2 + (y/%.2f)**2 title 'z = (x/a)^2 + (y/b)^2'\"",
                     a, b);
            break;
        case 3:
            snprintf(cmd, sizeof(cmd),
                     "gnuplot -p -e \"set title 'Paraboloide Hiperbolico (Sela)'; set pm3d; set hidden3d; "
                     "set isosamples 35,35; set xrange [-5:5]; set yrange [-5:5]; "
                     "splot (x/%.2f)**2 - (y/%.2f)**2 title 'z = (x/a)^2 - (y/b)^2'\"",
                     a, b);
            break;
        case 4:
            snprintf(cmd, sizeof(cmd),
                     "gnuplot -p -e \"set title 'Hiperboloide de Uma Folha'; set parametric; set pm3d depthorder; "
                     "set hidden3d; set isosamples 30,30; set urange [0:2*pi]; set vrange [-1.5:1.5]; "
                     "splot %.2f*cosh(v)*cos(u), %.2f*cosh(v)*sin(u), %.2f*sinh(v) title 'Hiperboloide'\"",
                     a, b, c);
            break;
        default:
            snprintf(cmd, sizeof(cmd),
                     "gnuplot -p -e \"set title 'Cone Eliptico'; set hidden3d; set isosamples 35,35; "
                     "set xrange [-5:5]; set yrange [-5:5]; "
                     "splot sqrt((x/%.2f)**2 + (y/%.2f)**2) title 'Cone Superior', "
                     "-sqrt((x/%.2f)**2 + (y/%.2f)**2) title 'Cone Inferior'\"",
                     a, b, a, b);
            break;
    }

    system(cmd);
}
