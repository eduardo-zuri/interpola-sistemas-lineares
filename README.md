# 📐 Interpolação Polinomial via Sistemas Lineares

> Implementação do método de interpolação polinomial usando Matriz de Vandermonde e Eliminação de Gauss com Pivoteamento Parcial, desenvolvida para a disciplina de **Análise Numérica** — IFPR Campus Pinhais.

---

## 📋 Sumário

- [Sobre o Projeto](#-sobre-o-projeto)
- [Método Matemático](#-método-matemático)
- [Estrutura do Repositório](#-estrutura-do-repositório)
- [Compilação e Execução](#-compilação-e-execução)
- [Formato de Entrada e Saída](#-formato-de-entrada-e-saída)
- [Exemplos](#-exemplos)
- [Análise dos Resultados](#-análise-dos-resultados)
- [Tecnologias](#-tecnologias)
- [Autores](#-autores)

---

## 📌 Sobre o Projeto

Este projeto implementa um programa em **C++** capaz de encontrar o **polinômio interpolador** que passa exatamente por um conjunto de pontos conhecidos. O problema é modelado como um sistema de equações lineares — cuja matriz de coeficientes é a clássica **Matriz de Vandermonde** — e resolvido numericamente.

Um script Python complementar gera visualizações gráficas dos resultados, permitindo a comparação visual entre o polinômio interpolador e a função original (quando conhecida).

---

## 📐 Método Matemático

Dado um conjunto de `n+1` pontos `(xᵢ, yᵢ)`, o objetivo é encontrar os coeficientes `a₀, a₁, …, aₙ` do polinômio de grau `n`:

```
pₙ(x) = a₀ + a₁x + a₂x² + a₃x³ + ··· + aₙxⁿ
```

Isso equivale a resolver o sistema linear `V · a = y`, onde **V** é a Matriz de Vandermonde:

```
| 1   x₀   x₀²  ···  x₀ⁿ | | a₀ |   | y₀ |
| 1   x₁   x₁²  ···  x₁ⁿ | | a₁ | = | y₁ |
| ·    ·    ·         ·   | | ·  |   | ·  |
| 1   xₙ   xₙ²  ···  xₙⁿ | | aₙ |   | yₙ |
```

O sistema é resolvido em duas etapas:

1. **Eliminação de Gauss com Pivoteamento Parcial** — triangulariza a matriz aumentada, selecionando em cada coluna o elemento de maior módulo como pivô para garantir estabilidade numérica.
2. **Retrosubstituição** — resolve o sistema triangular superior para encontrar os coeficientes.

---

## 📁 Estrutura do Repositório

```
.
├── interpola.cpp        # Programa principal em C++ (interpolador)
├── graficos.py          # Script Python para visualização dos resultados
│
├── entrada1.txt         # Exemplo 1: 6 pontos de f(x) = x⁶ - 2x⁵ - 3x⁴ + 5x³ + 2x² - 3x + 1
├── entrada2.txt         # Exemplo 2: 4 pontos de f(x) = x⁵ + 3x⁴ + 1.5x³ - 2x² - 3x + 2
├── entrada3.txt         # Exemplo 3: 12 pontos de função desconhecida
│
├── saida1.txt           # Coeficientes do polinômio - Exemplo 1
├── saida2.txt           # Coeficientes do polinômio - Exemplo 2
└── saida3.txt           # Coeficientes do polinômio - Exemplo 3
```

---

## ⚙️ Compilação e Execução

### Pré-requisitos

- Compilador C++ com suporte a **C++11** ou superior (g++, clang++)
- Python 3 com `numpy` e `matplotlib` (para os gráficos)

### Compilar

```bash
g++ -O2 -o interpola interpola.cpp -lm
```

### Executar

O programa lê da **entrada padrão** e imprime na **saída padrão**.

```bash
# Execução direta com arquivo de entrada
./interpola < entrada1.txt

# Salvar saída em arquivo
./interpola < entrada1.txt > saida1.txt
```

### Gerar gráficos

```bash
# Instalar dependências Python (se necessário)
pip install numpy matplotlib

# Gerar todos os gráficos
python3 graficos.py
```

Os gráficos serão salvos como `grafico_exemplo1.png`, `grafico_exemplo2.png` e `grafico_exemplo3.png`.

---

## 📄 Formato de Entrada e Saída

### Entrada (`stdin`)

```
<p>              ← número inteiro de pontos conhecidos
<x₀> <y₀>       ← coordenadas do 1º ponto (separadas por espaço)
<x₁> <y₁>
...
<xₙ₋₁> <yₙ₋₁>
```

**Exemplo:**
```
6
-1 1
-0.8 1.808704
0.2 0.514624
0.5 0.390625
1.3 0.297649
2.5 15.765625
```

### Saída (`stdout`)

```
a₀      ← coeficiente do termo independente
a₁      ← coeficiente de x
a₂      ← coeficiente de x²
...
aₙ₋₁    ← coeficiente de xⁿ⁻¹
```

Os valores são impressos com **15 casas decimais** em notação de ponto fixo.

---

## 🔬 Exemplos

### Exemplo 1 — Polinômio de grau 5 vs. função de grau 6

| Parâmetro | Valor |
|---|---|
| Pontos de entrada | 6 |
| Grau do interpolador | 5 |
| Função original | `x⁶ - 2x⁵ - 3x⁴ + 5x³ + 2x² - 3x + 1` |

O polinômio interpolador se ajusta perfeitamente aos 6 pontos dados, com erro numérico na ordem de `10⁻¹⁶` (limite da precisão `double`). Porém, por ter grau inferior ao da função original, diverge visivelmente para valores de `x > 1.5`.

### Exemplo 2 — Aproximação com 4 pontos

| Parâmetro | Valor |
|---|---|
| Pontos de entrada | 4 |
| Grau do interpolador | 3 |
| Função original | `x⁵ + 3x⁴ + 1.5x³ - 2x² - 3x + 2` |

Com apenas 4 pontos para aproximar uma função de grau 5, o polinômio cúbico resultante permanece próximo da curva original no intervalo amostrado, com erro absoluto na ordem de `10⁻²` a `10⁻³`.

### Exemplo 3 — Fenômeno de Runge

| Parâmetro | Valor |
|---|---|
| Pontos de entrada | 12 |
| Grau do interpolador | 11 |
| Função original | Desconhecida |

Demonstração do **Fenômeno de Runge**: apesar de os dados de entrada terem valores de `y` abaixo de 10, o polinômio de grau 11 oscila violentamente entre os pontos, atingindo picos próximos a **700.000**. Isso ilustra como interpoladores de alto grau podem ser numericamente instáveis.

---

## 📊 Análise dos Resultados

| Exemplo | Pontos | Grau | Erro Máximo | Observação |
|---|---|---|---|---|
| 1 | 6 | 5 | ~`10⁻¹⁴` nos pontos | Diverge fora do intervalo amostrado |
| 2 | 4 | 3 | ~`6×10⁻²` | Boa aproximação no intervalo |
| 3 | 12 | 11 | N/A | Fenômeno de Runge evidente |

### Limitações do Método

- **Complexidade cúbica** — O(n³) para a Eliminação de Gauss, inviável para grandes conjuntos de pontos.
- **Mal-condicionamento** — Matrizes de Vandermonde são inerentemente mal-condicionadas para `n` grande, amplificando erros de ponto flutuante.
- **Fenômeno de Runge** — Polinômios de alto grau tendem a oscilar violentamente entre os pontos de interpolação.

### Alternativas Mais Robustas

- **Splines cúbicas** — interpolação por partes com polinômios de baixo grau; evita oscilações.
- **Forma de Newton** — permite adicionar novos pontos incrementalmente sem recalcular todo o sistema.
- **Forma de Lagrange** — formulação alternativa computacionalmente equivalente.

---

## 🛠️ Tecnologias

| Tecnologia | Uso |
|---|---|
| **C++11** | Implementação do interpolador e do solver linear |
| **Python 3** | Geração de gráficos e análise de erros |
| **NumPy** | Avaliação dos polinômios e cálculo de erros |
| **Matplotlib** | Visualização das curvas interpoladas |

### Decisões de Implementação

- **Sem `std::vector`** — toda a alocação de memória é feita manualmente com `new`/`delete`, seguindo a restrição da especificação.
- **Pivoteamento parcial** — seleciona o maior pivô em módulo a cada etapa, garantindo estabilidade numérica da Eliminação de Gauss.
- **Precisão `double`** — 64 bits de precisão para minimizar erros de arredondamento.

---

## 👨‍💻 Autor

| Nome | Instituição |
| **Eduardo Zuri de Sant'Ana** | IFPR Campus Pinhais — Ciência da Computação |

Trabalho desenvolvido sob orientação do **Professor Gabriel Vinicius Canzi Candido**, para a disciplina de **Análise Numérica** — 2025.

---

<p align="center">
  Instituto Federal do Paraná &nbsp;·&nbsp; Campus Pinhais &nbsp;·&nbsp; 2025
</p>
