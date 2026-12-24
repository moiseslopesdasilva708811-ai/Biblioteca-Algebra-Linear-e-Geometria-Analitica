# Álgebra Vetorial e Geometria Analítica em C

Programa de terminal para calcular operações com vetores e visualizar vetores, cônicas e quádricas com o gnuplot.

## Funcionalidades

- Operações em 2D: distância, ortogonalidade, soma e multiplicação por escalar
- Operações em 6D: produto interno, versor e ângulo entre vetores
- Cadastro de um vetor de 12 posições, com ordem direta, inversa e módulo
- Produto vetorial e produto misto no R³
- Cônicas: elipse, hipérbole e parábola
- Quádricas: elipsoide, paraboloides, hiperboloide de uma folha e cone elíptico

## Estrutura

| Arquivo | Conteúdo |
|---|---|
| `main.c` | Menu e leitura das opções |
| `geometria.h` | Declarações das funções |
| `geometria.c` | Cálculos e gráficos |

## Requisitos

- Compilador C com suporte a C11 (por exemplo, GCC)
- [gnuplot](http://www.gnuplot.info/) no PATH, para os gráficos

## Como compilar e executar

```bash
gcc -std=c11 -Wall -Wextra main.c geometria.c -lm -o geometria
./geometria
```

No Windows, execute `geometria.exe`.

## Observações

- Use ponto como separador decimal (`2.5`).
- Sem o gnuplot, os cálculos funcionam, mas os gráficos não abrem.
- Os gráficos 2D, 6D e 3D geram arquivos `.dat` na pasta atual.
- Parâmetros iguais a zero nas cônicas e quádricas ainda não são validados.
