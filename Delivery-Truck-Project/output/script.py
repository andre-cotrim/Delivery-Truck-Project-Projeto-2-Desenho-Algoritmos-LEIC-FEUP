import csv
import matplotlib.pyplot as plt

# Caminho do CSV
caminho_csv = 'output.csv'

# Listas para armazenar os dados
tipos_execucao = []
tempos_execucao = []

# Ler o CSV
with open(caminho_csv, newline='', encoding='utf-8') as csvfile:
    leitor = csv.DictReader(csvfile)
    for linha in leitor:
        tipos_execucao.append(linha['Algorithm Aproach'])
        tempos_execucao.append(float(linha['Time Execution(µs)']))

# Criar gráfico de barras
plt.figure(figsize=(9, 5))
barras = plt.bar(tipos_execucao, tempos_execucao, color='teal')

# Adicionar rótulos de valores nas barras
for barra in barras:
    altura = barra.get_height()
    plt.text(barra.get_x() + barra.get_width()/2.0, altura + 0.2, f'{altura:.2f}s',
             ha='center', va='bottom')

# Configurações do gráfico
plt.title('Comparação de Tempo por Tipo de Execução')
plt.xlabel('Tipo de Execução')
plt.ylabel('Tempo (segundos)')
plt.grid(axis='y', linestyle='--', alpha=0.6)

# Exibir gráfico
plt.tight_layout()
plt.show()
