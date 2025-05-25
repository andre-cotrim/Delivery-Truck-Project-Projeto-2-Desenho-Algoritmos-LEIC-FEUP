import csv
import matplotlib.pyplot as plt
import numpy as np

# Caminho do CSV
caminho_csv = '/home/andrecotrim/Desktop/programação/2a2s/da/Delivery-Truck-Project/Delivery-Truck-Project/output/dynamic.csv'

# Listas para armazenar os dados
n_pallets = []
tempos_execucao = []

# Ler o CSV
with open(caminho_csv, newline='', encoding='utf-8') as csvfile:
    leitor = csv.DictReader(csvfile)
    for linha in leitor:
        n_pallets.append(linha['Nº pallets'])
        tempos_execucao.append(float(linha['Time Execution']))

# Converter n_pallets para int se necessário
try:
    n_pallets_int = [int(x) for x in n_pallets]
except ValueError:
    n_pallets_int = list(range(1, len(n_pallets) + 1))

# Gráfico de pontos
plt.figure(figsize=(9, 5))
plt.scatter(n_pallets_int, tempos_execucao, color='teal', label='Execuções')

# Configurações do gráfico
plt.title('Comparação de Tempo por Nª de Paletes')
plt.xlabel('Nª de Paletes')
plt.ylabel('Tempo (µs)')
plt.grid(axis='y', linestyle='--', alpha=0.6)
plt.legend()
plt.tight_layout()
plt.show()