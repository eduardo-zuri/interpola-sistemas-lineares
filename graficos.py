import numpy as np
import matplotlib.pyplot as plt

def avaliar_polinomio(coeficientes, x):
    return np.polyval(coeficientes[::-1], x)

def f_exemplo1(x):
    return x**6 - 2*x**5 - 3*x**4 + 5*x**3 + 2*x**2 - 3*x + 1

def f_exemplo2(x):
    return x**5 + 3*x**4 + 1.5*x**3 - 2*x**2 - 3*x + 2

def analisar_exemplo(num_exemplo, f_original=None):
    print(f"ANÁLISE DO EXEMPLO {num_exemplo}")

    arquivo_entrada = f'entrada{num_exemplo}.txt'
    arquivo_saida = f'saida{num_exemplo}.txt'
    arquivo_grafico = f'grafico_exemplo{num_exemplo}.png'

    try:
        pontos_conhecidos = np.loadtxt(arquivo_entrada, skiprows=1)
        x_pontos = pontos_conhecidos[:, 0]
        y_pontos = pontos_conhecidos[:, 1]
        coeficientes = np.loadtxt(arquivo_saida)
    except FileNotFoundError as e:
        print(f"Erro: Arquivo não encontrado -> {e.filename}.")
        return

    x_min, x_max = np.min(x_pontos), np.max(x_pontos)
    x_curva = np.linspace(x_min, x_max, 400)
    y_polinomio = avaliar_polinomio(coeficientes, x_curva)

    plt.figure(figsize=(12, 7))

    if f_original:
        y_original = f_original(x_curva)
        plt.plot(x_curva, y_original, label='Função Original $f(x)$', color='green', linewidth=4)
        plt.plot(x_curva, y_polinomio, label='Polinômio Interpolador $p(x)$', color='blue', linestyle='--')
        plt.title(f'Exemplo {num_exemplo}')
    else:
        plt.plot(x_curva, y_polinomio, label='Polinômio Interpolador $p(x)$', color='blue')
        plt.title(f'Exemplo {num_exemplo}')
        
    plt.scatter(x_pontos, y_pontos, color='red', zorder=5, s=50, label='Pontos Conhecidos')
    plt.xlabel('x')
    plt.ylabel('y')
    plt.grid(True)
    plt.legend()
    plt.savefig(arquivo_grafico)
    
    print(f"Gráfico salvo como '{arquivo_grafico}'.\n")


if __name__ == "__main__":
    analisar_exemplo(1, f_original=f_exemplo1)
    analisar_exemplo(2, f_original=f_exemplo2)
    analisar_exemplo(3)