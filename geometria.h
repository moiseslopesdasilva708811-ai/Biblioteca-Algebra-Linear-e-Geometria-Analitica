#ifndef GEOMETRIA_H
#define GEOMETRIA_H

double distanciaPontos(double xa, double ya, double xb, double yb);
double ortogonalidadeVetores(double xa, double ya, double xb, double yb);
void cadastrandoVetor(float vetor[], int tamanho);
void somaVetores(float xa, float ya, float xb, float yb);
void multiplicacaoPorEscalar(float xa, float ya, float xb, float yb, float escalar);
double produtoInternoGeneralizado(const float vetor_x[], const float vetor_y[], int tamanho);
double calcularNorma(const float vetor[], int tamanho);
void versorCalculoNorma(const float vetor_x[], int tamanho);
double anguloEntreVetores(const float vetor_x[], const float vetor_y[], int tamanho);
double radianosParaGraus(double radianos);

void produtoVetorialR3(const double u[3], const double v[3], double resultado[3]);
double produtoMistoR3(const double u[3], const double v[3], const double w[3]);

void gerarGrafico2D(double xa, double ya, double xb, double yb);
void gerarGrafico6D(const float vetor_x[], const float vetor_y[], int tamanho);
void gerarGrafico3D(const double u[3], const double v[3], const double normal[3]);

void explorarConicas(void);
void explorarQuadricas(void);

#endif
