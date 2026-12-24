# Álgebra Vetorial e Geometria Analítica em C

Programa de terminal que calcula operações com vetores e usa o gnuplot para desenhar vetores, cônicas e quádricas.

## Sumário

- [Como compilar e executar](#como-compilar-e-executar)
- [Menu](#menu)
- [Passo a passo do desenvolvimento](#passo-a-passo-do-desenvolvimento)
- [Exemplos de resultados](#exemplos-de-resultados)
- [Limitações e próximos passos](#limitações-e-próximos-passos)

## Como compilar e executar

Requisitos: compilador C com suporte a C11 e [gnuplot](http://www.gnuplot.info/) no PATH (necessário apenas para os gráficos).

```bash
gcc -std=c11 -Wall -Wextra main.c geometria.c -lm -o geometria
./geometria
```

No Windows, execute `geometria.exe`. Use ponto como separador decimal (`2.5`).

## Menu

| Opção | O que faz |
|---|---|
| 1 | Operações em 2D e gráfico de Va, Vb e Va+Vb |
| 2 | Produto interno, versor e ângulo em 6D, com gráfico |
| 3 | Cadastro e análise de um vetor de 12 posições |
| 4 | Produto vetorial e misto com vetores já definidos (os da opção 5 os substituem) |
| 5 | O mesmo, com vetores digitados |
| 6 | Cônicas |
| 7 | Quádricas |
| 0 | Sair |

## Passo a passo do desenvolvimento

As etapas abaixo seguem a ordem lógica de construção do projeto, do mais simples ao mais complexo.

### 1. Vetores no plano

O ponto de partida são vetores com duas componentes.

- `distanciaPontos`: d = √((xb − xa)² + (yb − ya)²)
- `ortogonalidadeVetores`: os vetores são ortogonais quando xa·xb + ya·yb = 0
- `somaVetores`: soma componente a componente
- `multiplicacaoPorEscalar`: multiplica cada componente por k

Como números de ponto flutuante têm erros de arredondamento, a comparação com zero usa uma tolerância:

```c
#define EPSILON 1e-9
fabs((xa * xb) + (ya * yb)) < EPSILON
```

### 2. Generalização para n dimensões

Com vetores armazenados em arrays, um laço substitui as contas feitas componente a componente.

- `cadastrandoVetor`: lê os valores e mostra a ordem direta, a inversa e o módulo
- `produtoInternoGeneralizado`: ⟨x, y⟩ = Σ xᵢyᵢ
- `calcularNorma`: ‖x‖ = √⟨x, x⟩
- `versorCalculoNorma`: x / ‖x‖, recusando o vetor nulo
- `anguloEntreVetores`: θ = arccos(⟨x, y⟩ / (‖x‖ ‖y‖))

O cosseno é limitado ao intervalo [−1, 1] antes do `acos`, pois um arredondamento pode gerar algo como 1.0000000002, fora do domínio da função.

### 3. Operações exclusivas do R³

- `produtoVetorialR3`: u × v é perpendicular a u e a v, e seu módulo é a área do paralelogramo
- `produtoMistoR3`: u · (v × w), cujo valor absoluto é o volume do paralelepípedo

Se o produto misto é zero, os três vetores são coplanares.

### 4. Visualização com gnuplot

O programa grava os dados em arquivos `.dat` e chama o gnuplot com `system()`.

1. `gerarGrafico2D` desenha as setas partindo da origem.
2. `gerarGrafico6D` não tenta desenhar 6 dimensões: mostra o valor de cada componente em um gráfico de linhas.
3. `gerarGrafico3D` usa `splot` para mostrar u, v e u × v.

### 5. Cônicas

`explorarConicas` desenha as curvas com equações paramétricas.

| Cônica | Parametrização | Valores calculados |
|---|---|---|
| Elipse | (a cos t, b sin t) | c = √\|a² − b²\|, e = c / max(a, b) |
| Hipérbole | (±a cosh t, b sinh t) | c = √(a² + b²), e = c / a |
| Parábola | (t² / 4p, t) | foco (p, 0), diretriz x = −p, e = 1 |

### 6. Quádricas

`explorarQuadricas` plota superfícies de duas formas: paramétrica (elipsoide e hiperboloide) e como função z = f(x, y) (paraboloides e cone). O cone é desenhado em duas partes, a superior e a inferior.

### 7. Refatoração

Depois que as funcionalidades estavam prontas, o código foi reorganizado:

- `geometria.h` declara a interface, `geometria.c` implementa os cálculos e gráficos, e `main.c` cuida do menu.
- Trechos repetidos viraram funções `static`, como `somarProdutos` e `calcularProdutoCruzado`.
- As leituras com `scanf` passaram a ser verificadas, evitando que uma letra no menu trave o programa em um loop.

## Exemplos de resultados

| Operação | Entrada | Resultado |
|---|---|---|
| Distância (opção 1) | (1.2, 1.4) e (2.0, 2.5) | 1.360147 |
| Ângulo em 6D (opção 2) | vetores definidos no código | 19.44° |
| Módulo (opção 3) | 1, 2, ..., 12 | 25.495098 |
| Produto misto (opção 4) | (2,0,0), (0,2,0), (0,0,2) | 8 |
| Elipse (opção 6) | a = 5, b = 3 | c = 4, e = 0.8 |

## Limitações e próximos passos

- [ ] Validar parâmetros iguais a zero nas cônicas e quádricas
- [ ] Ajustar automaticamente os limites do gráfico 2D
- [ ] Criar um `Makefile`
- [ ] Adicionar testes para as funções de cálculo
