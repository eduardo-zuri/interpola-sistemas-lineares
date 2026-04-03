#include <iostream>
#include <cmath>
#include <iomanip>

// as funcoes auxiliares devem ser declaradas antes de serem usadas no main.

/**
 * @brief troca duas linhas de uma matriz.
 * @param matriz a matriz a ser modificada.
 * @param linha1 o indice da primeira linha.
 * @param linha2 o indice da segunda linha.
 * @param colunas o numero total de colunas na matriz.
 */
void trocarLinha(double **matriz, int linha1, int linha2, int colunas) {
    for (int j = 0; j < colunas; ++j) {
        double temp = matriz[linha1][j];
        matriz[linha1][j] = matriz[linha2][j];
        matriz[linha2][j] = temp;
    }
}

/**
 * @brief executa a eliminacao de gauss com pivoteamento parcial para triangularizar a matriz.
 * @param matriz a matriz aumentada do sistema (sera modificada).
 * @param n a ordem da matriz (numero de linhas/equacoes).
 */
void eliminacaoGaussPivoteamento(double **matriz, int n) {
    // itera sobre cada coluna
    for (int k = 0; k < n; ++k) {
        // pivoteamente parcial
        // encontra a linha com o maior pivo
        int pivo_linha = k;
        for (int i = k + 1; i < n; ++i) {
            if (std::abs(matriz[i][k]) > std::abs(matriz[pivo_linha][k])) {
                pivo_linha = i;
            }
        }

        // troca a linha atual com a linha do maior pivo se necessario
        if (pivo_linha != k) {
            trocarLinha(matriz, k, pivo_linha, n + 1);
        }
        
        // eliminacao
        // zera os elementos abaixo do pivo na coluna k
        for (int i = k + 1; i < n; ++i) {
            double fator = matriz[i][k] / matriz[k][k];
            for (int j = k; j < n + 1; ++j) {
                matriz[i][j] = matriz[i][j] - fator * matriz[k][j];
            }
        }
    }
}

/**
 * @brief resolve o sistema linear triangular superior usando retrosubstituicao.
 * @param matriz a matriz aumentada ja triangularizada.
 * @param solucao o array onde os resultados serao armazenados.
 * @param n a ordem da matriz.
 */
void retrosubstituicao(double **matriz, double *solucao, int n) {
    // calcula a solucao da ultima variavel para a primeira
    for (int i = n - 1; i >= 0; --i) {
        double soma = 0.0;
        for (int j = i + 1; j < n; ++j) {
            soma += matriz[i][j] * solucao[j];
        }
        solucao[i] = (matriz[i][n] - soma) / matriz[i][i];
    }
}


// a funcao principal onde o programa começa a execucao
int main() {
    // desativa a sincronizacao com stdio para I/O mais rapido
    std::ios_base::sync_with_stdio(false);
    std::cin.tie(NULL);

    int p; // numero de pontos conhecidos
    std::cin >> p;

    // alocacao dinamica para armazenar os pontos de entrada
    double *x = new double[p];
    double *y = new double[p];

    for (int i = 0; i < p; ++i) {
        std::cin >> x[i] >> y[i];
    }

    // alocacao dinamica para a matriz aumentada de dimensao p x (p+1)
    double **matrizAumentada = new double*[p];
    for (int i = 0; i < p; ++i) {
        matrizAumentada[i] = new double[p + 1];
    }

    // construcao da matriz de vandermonde
    for (int i = 0; i < p; ++i) {
        for (int j = 0; j < p; ++j) {
            matrizAumentada[i][j] = std::pow(x[i], j);
        }
        matrizAumentada[i][p] = y[i]; // a ultima coluna contem os valores de y
    }

    // resolucao do sistema linear 
    eliminacaoGaussPivoteamento(matrizAumentada, p);
    
    double *coeficientes = new double[p]; // array para guardar a solucao
    retrosubstituicao(matrizAumentada, coeficientes, p);

    // saida dos resultados 
    // configura a saida para notacao de ponto fixo com alta precisao
    std::cout << std::fixed << std::setprecision(15);
    for (int i = 0; i < p; ++i) {
        std::cout << coeficientes[i] << std::endl;
    }

    // liberacao da memoria alocada
    // e crucial liberar toda a memoria alocada dinamicamente para evitar vazamentos.
    delete[] x;
    delete[] y;
    delete[] coeficientes;
    for (int i = 0; i < p; ++i) {
        delete[] matrizAumentada[i];
    }
    delete[] matrizAumentada;

    return 0; // indica que o programa terminou com sucesso
}