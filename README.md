<div align="center">

# Biblioteca em Linguagem C para Inserção Gamificada de Pessoas com Transtorno do Espectro Autista em um Laboratório Digital Prático em Matemática Básica, Álgebra Vetorial e Geometria Analítica, Álgebra Linear e Cálculo Diferencial e Integral I
**Cálculos com vetores e gráficos de cônicas e quádricas, direto do terminal.**

![Linguagem C11](https://img.shields.io/badge/C-11-00599C?logo=c&logoColor=white)
![Gráficos com gnuplot](https://img.shields.io/badge/gr%C3%A1ficos-gnuplot-4E9A06)
![Animação com Manim](https://img.shields.io/badge/anima%C3%A7%C3%A3o-Manim-525893)

<img src="vetores3d.gif" width="720" alt="Animação 3D dos vetores u e v, do produto vetorial e do paralelepípedo">

<em>Produto vetorial e produto misto em 3D, animados com Manim.<br>
Na animação, <b>u</b> é vermelho, <b>v</b> é azul, <b>u × v</b> é amarelo e <b>w</b> é verde.</em>

</div>

---

## Sumário

- [Como compilar e executar](#como-compilar-e-executar)
- [Como o programa funciona](#como-o-programa-funciona)
- [Vetores](#vetores)
- [Cônicas](#cônicas-opção-6)
- [Quádricas](#quádricas-opção-7)
- [Estrutura do código](#estrutura-do-código)

## Como compilar e executar

É preciso ter um compilador C e o [gnuplot](http://www.gnuplot.info/) no `PATH`.

```bash
gcc -std=c11 -Wall -Wextra main.c geometria.c -lm -o geometria
./geometria
```

## Como o programa funciona

```mermaid
flowchart LR
    A[Escolha no menu<br><code>main.c</code>] --> B[Parâmetros,<br>quando a opção pede]
    B --> C[Cálculos e comandos do gráfico<br><code>geometria.c</code>]
    C --> D[gnuplot via <code>system</code>]
    D --> E[Janela do gráfico]
```

## Vetores

### Soma de vetores em 2D (opção 1)

Com $V_a = (1.2,\ 1.4)$ e $V_b = (2.0,\ 2.5)$:

| Cálculo | Resultado |
|---|---|
| Distância | 1.360147 |
| Ortogonalidade | não são ortogonais |
| $V_a + V_b$ | (3.2, 3.9) |
| $5V_a$ | (6.0, 7.0) |
| $5V_b$ | (10.0, 12.5) |

O gráfico mostra $V_a$, $V_b$ e a soma partindo da origem. Como as direções são próximas, as setas ficam quase sobrepostas.

<p align="center">
  <img src="soma-vetores-2d.png" width="640" alt="Soma de vetores em 2D">
</p>

### Vetores no R³ e produto vetorial (opção 5)

Com $u = (1, 2, 3)$, $v = (5, 4, 7)$ e $w = (10, -5, 2)$:

| Cálculo | Resultado |
|---|---|
| $u \times v$ | (2, 8, −6) |
| Área do paralelogramo | $\sqrt{104} \approx 10.198$ |
| Produto misto $[u, v, w]$ | −32 |
| Volume do paralelepípedo | 32 |

Como o produto misto é diferente de zero, os três vetores **não são coplanares**.

No gráfico do gnuplot, $u$ é azul, $v$ é vermelho e $u \times v$ é verde. Os eixos têm escalas diferentes, por isso o ângulo reto entre $u \times v$ e os outros vetores não aparece como tal.

<p align="center">
  <img src="espaco-r3.png" width="640" alt="Vetores no R³ e produto vetorial">
</p>

## Cônicas (opção 6)

### Elipse

$$\frac{x^2}{5^2} + \frac{y^2}{2^2} = 1$$

A distância focal é $c = \sqrt{a^2 - b^2} \approx 4.583$ e a excentricidade é $e = c/a \approx 0.917$. Como $e$ está próxima de 1, a elipse é bem achatada.

<p align="center">
  <img src="elipse.png" width="640" alt="Elipse com a = 5 e b = 2">
</p>

### Hipérbole

$$\frac{x^2}{3^2} - \frac{y^2}{2^2} = 1$$

Aqui $c = \sqrt{a^2 + b^2} \approx 3.606$ e $e = c/a \approx 1.202$. Os dois ramos têm vértices em $x = -3$ e $x = 3$ e são desenhados com `cosh` e `sinh`.

<p align="center">
  <img src="hiperbole.png" width="640" alt="Hipérbole com a = 3 e b = 2">
</p>

### Parábola

$$y^2 = 4px, \quad p = 4$$

O foco fica em $(4, 0)$, a diretriz é $x = -4$ e a excentricidade é 1. A curva é desenhada pelos pontos $(t^2/4p,\ t)$, com $t$ de −10 a 10.

<p align="center">
  <img src="parabola.png" width="640" alt="Parábola com p = 4">
</p>

## Quádricas (opção 7)

O programa sempre pede $a$, $b$ e $c$, mas os paraboloides e o cone usam apenas $a$ e $b$.

### Elipsoide

$$\left(\frac{x}{a}\right)^2 + \left(\frac{y}{b}\right)^2 + \left(\frac{z}{c}\right)^2 = 1$$

Com $a = 2$, $b = 2$ e $c = 5$. A figura parece achatada, mas o eixo $z$ é o mais longo (−5 a 5, contra −2 a 2 em $x$ e $y$). Isso acontece porque o gnuplot usa escalas diferentes em cada eixo.

<p align="center">
  <img src="elipsoide.png" width="640" alt="Elipsoide">
</p>

### Paraboloide elíptico

$$z = \left(\frac{x}{a}\right)^2 + \left(\frac{y}{b}\right)^2$$

Com $a = b = 2$. Tem formato de taça, com o ponto mais baixo na origem.

<p align="center">
  <img src="paraboloide-eliptico.png" width="640" alt="Paraboloide elíptico">
</p>

### Paraboloide hiperbólico (sela)

$$z = \left(\frac{x}{a}\right)^2 - \left(\frac{y}{b}\right)^2$$

Com $a = b = 2$. A superfície sobe na direção de $x$ e desce na direção de $y$. A origem é um **ponto de sela**.

<p align="center">
  <img src="paraboloide-hiperbolico.png" width="640" alt="Paraboloide hiperbólico">
</p>

### Cone elíptico

$$z^2 = \left(\frac{x}{a}\right)^2 + \left(\frac{y}{b}\right)^2$$

Com $a = b = 2$. É desenhado em duas partes: a superior ($z$ positivo) e a inferior ($z$ negativo).

<p align="center">
  <img src="cone-eliptico.png" width="640" alt="Cone elíptico">
</p>

## Estrutura do código

| Arquivo | Conteúdo |
|---|---|
| `main.c` | Menu e leitura das opções |
| `geometria.h` | Declarações das funções |
| `geometria.c` | Cálculos e gráficos |


# 📐 Laboratório de Matemática em C

> Da tabuada à sela de cavalo em 3D, tudo no terminal.

![C11](https://img.shields.io/badge/C-C11-blue) ![gnuplot](https://img.shields.io/badge/gr%C3%A1ficos-gnuplot-green) ![build](https://img.shields.io/badge/flags--Wall_--Wextra_--Werror-success)

Um programa modular em C11 que reúne **Matemática Básica** e **Álgebra Vetorial e Geometria Analítica**, com gráficos 2D e 3D via `gnuplot`.

## 🚀 Começando em 30 segundos

```bash
sudo apt install build-essential gnuplot   # Ubuntu/Debian
make run
```

Sem `make`:

```bash
gcc -std=c11 -Wall -Wextra -Werror main.c matematica.c geometria.c -lm -o programa
./programa
```

As janelas de gráfico precisam de um ambiente gráfico. Os cálculos funcionam sem o `gnuplot`.

## O que dá para fazer nessa biblioteca

### Módulo 1: Matemática Básica

| # | Opção | # | Opção |
|--:|---|--:|---|
| 1 | Metro para dm, cm e mm | 9 | Calculadora (`+ - * /`) |
| 2 | Tabuada de 1 a 9 | 10 | Médias da turma (nota 50 encerra) |
| 3 | Decimal para hexa e octal | 11 | Potência, recursiva e iterativa |
| 4 | Fahrenheit para Celsius | 12 | Fatorial recursivo (até 20) |
| 5 | Expressões com dois números | 13 | Formas de pagamento |
| 6 | Comparação e intervalo | 14 | Análise de texto |
| 7 | Tabela ASCII (0 a 127) | 15 | Produtos: ordenar e reajustar |
| 8 | Inflação de preço | 16 | Agenda eletrônica |

### Módulo 2: Vetores e Geometria Analítica

| # | Opção | Gráfico |
|--:|---|:-:|
| 1 | Distância, ortogonalidade, soma e escalar no plano | 2D |
| 2 | Produto interno, versor e ângulo em 6D | 2D |
| 3 | Vetor de 12 posições: ordem direta, inversa e módulo | não |
| 4 | Produto vetorial e misto com vetores padrão | 3D |
| 5 | O mesmo, com os seus vetores `u`, `v`, `w` | 3D |
| 6 | Elipse, hipérbole e parábola | 2D |
| 7 | Elipsoide, paraboloides, hiperboloide e cone | 3D |

As opções 1 e 2 usam vetores de exemplo definidos em `main.c`.

## Experimente

Do menu principal:

| Digite | Resultado |
|---|---|
| `2`, `7`, `3`, `2 2 3` | Uma sela de cavalo para girar com o mouse |
| `2`, `6`, `1`, `5 3` | Elipse com distância focal e excentricidade |
| `2`, `5`, `1 0 0`, `0 1 0`, `0 0 1` | A base canônica do R³ e um cubo de volume 1 |
| `1`, `9`, `8 / 2` | Resultado: 4 |

**Dica:** separe vários números com **espaços**. A vírgula é lida como separador decimal (`2,5` vale 2.5).

## 🏗️ Arquitetura

```mermaid
graph TD
    main[main.c: menus] --> mat[matematica.c]
    main --> geo[geometria.c]
    main --> ent[entrada.h]
    mat --> ent
    geo --> ent
    geo --> gp([gnuplot])
```

| Arquivo | Responsabilidade |
|---|---|
| `main.c` | Menu em dois níveis |
| `matematica.h` / `.c` | Módulo 1, com prefixo `mat_` |
| `geometria.h` / `.c` | Módulo 2 e gráficos |
| `entrada.h` | Leitura e validação de `stdin` |
| `Makefile` | `make`, `make run`, `make clean` |

## Arquivos gerados

Todos são criados na pasta de onde o programa é executado.

| Arquivo | Conteúdo | `make clean` |
|---|---|:-:|
| `agenda.tsv` | Contatos salvos | mantém |
| `impressao_agenda.txt` | A "impressora" da agenda | apaga |
| `*.dat` | Pontos usados pelo `gnuplot` | apaga |

## 🩺 Problemas comuns

- **`gnuplot: not found`:** instale com `sudo apt install gnuplot`.
- **Nenhuma janela abre:** confira se há ambiente gráfico (no WSL, é preciso o WSLg ou um servidor X).
- **`Makefile: missing separator`:** as linhas de comando do Makefile precisam começar com TAB.

## Limitações conhecidas

- O gráfico da opção 1 do Módulo 2 tem eixos fixos (x de 0 a 4, y de 0 a 5).
- Até 20 produtos (só em memória) e 100 contatos.
- Letras acentuadas não contam como minúsculas na análise de texto.

## Próximos passos: Cálculo I

Ainda **não implementado**:

- [ ] Interpretador de expressões, como `x^2*sin(x)`
- [ ] Gráfico de f(x)
- [ ] Derivada numérica e reta tangente
- [ ] Integral definida (Simpson) com área sombreada
- [ ] Estimativa de limites laterais
- [ ] Jogo para ensinar Matemática Básica, Álgebra Linear e Geometria Analítica e Cálculo I a pessoas com TEA - Transtorno do Espectro Autista
