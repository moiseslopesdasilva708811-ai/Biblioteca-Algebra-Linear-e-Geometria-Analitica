#include "geometria.h"

#include <stdio.h>

static void mostrarMenu(void) {
    printf("1. Operacoes no Plano 2D + Grafico (Va e Vb)\n");
    printf("2. Operacoes em 6D + Grafico (Vetor_X e Vetor_Y)\n");
    printf("3. Cadastrar e analisar Vetor de 12 posicoes\n");
    printf("4. Laboratorio R3 Padrao (Prod. Vetorial/Misto + Grafico 3D)\n");
    printf("5. Digitar meus vetores u, v, w no R3 e visualizar em 3D\n");
    printf("6. Explorar Conicas no R2 (Elipse, Hiperbole, Parabola)\n");
    printf("7. Explorar Superficies Quadricas no R3 (Sela, Elipsoide...)\n");
    printf("0. Sair\n");
    printf("Escolha uma opcao: ");
}

static int lerOpcao(void) {
    int opcao;
    int lidos = scanf("%d", &opcao);

    if (lidos == 1) return opcao;
    if (lidos == EOF) return 0;

    scanf("%*[^\n]");
    return -1;
}

static int lerVetorR3(const char *nome, double vetor[3]) {
    printf("Digite x, y, z para o vetor %s: ", nome);
    return scanf("%lf %lf %lf", &vetor[0], &vetor[1], &vetor[2]) == 3;
}

static void analisarR3(const double u[3], const double v[3], const double w[3]) {
    double normal[3];

    produtoVetorialR3(u, v, normal);
    produtoMistoR3(u, v, w);
    gerarGrafico3D(u, v, normal);
}

int main(void) {
    double xa = 1.2, ya = 1.4, xb = 2.0, yb = 2.5;
    float vetor_x[6] = {1.5f, 2.6f, 4.9f, 5.4f, 5.0f, 7.9f};
    float vetor_y[6] = {2.5f, 2.7f, 5.2f, 7.9f, 13.4f, 22.3f};
    float vetor[12] = {0};

    double u[3] = {2.0, 0.0, 0.0};
    double v[3] = {0.0, 2.0, 0.0};
    double w[3] = {0.0, 0.0, 2.0};

    int opcao;

    do {
        mostrarMenu();
        opcao = lerOpcao();
        printf("\n");

        switch (opcao) {
            case 1:
                distanciaPontos(xa, ya, xb, yb);
                ortogonalidadeVetores(xa, ya, xb, yb);
                somaVetores(xa, ya, xb, yb);
                multiplicacaoPorEscalar(xa, ya, xb, yb, 5.0f);
                gerarGrafico2D(xa, ya, xb, yb);
                break;

            case 2: {
                produtoInternoGeneralizado(vetor_x, vetor_y, 6);
                versorCalculoNorma(vetor_x, 6);
                double anguloRad = anguloEntreVetores(vetor_x, vetor_y, 6);
                if (anguloRad >= 0.0) {
                    printf("Angulo: %f radianos (%.2f graus)\n\n",
                           anguloRad, radianosParaGraus(anguloRad));
                }
                gerarGrafico6D(vetor_x, vetor_y, 6);
                break;
            }

            case 3:
                cadastrandoVetor(vetor, 12);
                break;

            case 4:
                printf("Usando u=(%.1f, %.1f, %.1f), v=(%.1f, %.1f, %.1f), w=(%.1f, %.1f, %.1f)\n\n",
                       u[0], u[1], u[2], v[0], v[1], v[2], w[0], w[1], w[2]);
                analisarR3(u, v, w);
                break;

            case 5:
                if (lerVetorR3("u", u) && lerVetorR3("v", v) && lerVetorR3("w (para volume)", w)) {
                    printf("\n");
                    analisarR3(u, v, w);
                } else {
                    printf("Entrada invalida!\n\n");
                }
                break;

            case 6:
                explorarConicas();
                break;

            case 7:
                explorarQuadricas();
                break;

            case 0:
                printf("Encerrando...\n");
                break;

            default:
                printf("Opcao invalida!\n\n");
                break;
        }
    } while (opcao != 0);

    return 0;
}
