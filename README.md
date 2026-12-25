# Álgebra Vetorial e Geometria Analítica em C

Programa de terminal que calcula operações com vetores e usa o gnuplot para desenhar vetores, cônicas e quádricas.

## Como compilar e executar

É preciso ter um compilador C e o [gnuplot](http://www.gnuplot.info/) no PATH.

```bash
gcc -std=c11 -Wall -Wextra main.c geometria.c -lm -o geometria
./geometria
```

## Como o processo funciona

1. O usuário escolhe uma opção no menu (`main.c`).
2. Informa os parâmetros, quando a opção pede.
3. As funções de `geometria.c` fazem os cálculos ou montam o comando do gráfico.
4. O programa chama o gnuplot com `system()`, que abre a janela do gráfico.

## Vetores

## 🎬 Visualização: produto vetorial e produto misto

<p align="center">
  <img src="vetores3d.gif" width="720"
       alt="Animação 3D dos vetores u e v, do produto vetorial e do paralelepípedo">
</p>

<p align="center">
  <em>u = (1, 2, 3), v = (5, 4, 7), w = (10, −5, 2)<br>
  Área = √104 ≈ 10,198 · [u, v, w] = −32 · Volume = 32</em>
</p>
### Soma de Vetores 2D (Va, Vb e Va+Vb)

Opção **1**. Com Va = (1.2, 1.4) e Vb = (2.0, 2.5), o programa calcula a distância (1.360147), testa a ortogonalidade, soma os vetores, resultando em (3.2, 3.9), e multiplica cada um por 5. O gráfico mostra Va, Vb e a soma partindo da origem. Como as direções são próximas, as setas ficam quase sobrepostas.

![Soma de vetores em 2D](soma-vetores-2d.png)

### Espaço R3: Vetores u, v e Produto Vetorial (u x v)

Opção **5**, com u = (1, 2, 3), v = (5, 4, 7) e w = (10, −5, 2).

| Cálculo | Resultado |
|---|---|
| u × v | (2, 8, −6) |
| Área do paralelogramo | 10.198 |
| Produto misto [u, v, w] | −32 |
| Volume do paralelepípedo | 32 |

Como o produto misto é diferente de zero, os três vetores não são coplanares. No gráfico, u é azul, v é vermelho e u × v é verde. Os eixos têm escalas diferentes, por isso o ângulo reto entre u × v e os outros vetores não é visível como tal.

![Vetores no R3 e produto vetorial](espaco-r3.png)

## Cônicas (opção 6)

### Elipse (a=5.0, b=2.0)

A distância focal é c = √(a² − b²) = 4.583 e a excentricidade é e = c/a = 0.917. Como e está próxima de 1, a elipse é bem achatada.

![Elipse](elipse.png)

### Hipérbole (a=3.0, b=2.0)

Aqui c = √(a² + b²) = 3.606 e e = c/a = 1.202. Os dois ramos têm vértices em x = −3 e x = 3 e são desenhados com cosh e sinh.

![Hipérbole](hiperbole.png)

### Parábola (y² = 4·4.0·x)

Com p = 4, o foco fica em (4, 0), a diretriz é x = −4 e a excentricidade é 1. A curva é desenhada pelos pontos (t²/4p, t), com t de −10 a 10.

![Parábola](parabola.png)

## Quádricas (opção 7)

O programa sempre pede a, b e c, mas os paraboloides e o cone usam apenas a e b.

### Elipsoide

Equação (x/a)² + (y/b)² + (z/c)² = 1, com a = 2, b = 2 e c = 5. A figura parece achatada, mas o eixo z é o mais longo (−5 a 5, contra −2 a 2 em x e y). Isso acontece porque o gnuplot usa escalas diferentes em cada eixo.

![Elipsoide](elipsoide.png)

### Paraboloide Elíptico

Equação z = (x/a)² + (y/b)², com a = b = 2. Tem formato de taça, com o ponto mais baixo na origem.

![Paraboloide elíptico](paraboloide-eliptico.png)

### Paraboloide Hiperbólico (Sela)

Equação z = (x/a)² − (y/b)², com a = b = 2. A superfície sobe na direção de x e desce na direção de y. A origem é um ponto de sela.

![Paraboloide hiperbólico](paraboloide-hiperbolico.png)

### Cone Elíptico

Equação z² = (x/a)² + (y/b)², com a = b = 2. É desenhado em duas partes, z positivo (superior) e z negativo (inferior).

![Cone elíptico](cone-eliptico.png)

## Estrutura do código

| Arquivo | Conteúdo |
|---|---|
| `main.c` | Menu e leitura das opções |
| `geometria.h` | Declarações das funções |
| `geometria.c` | Cálculos e gráficos |
