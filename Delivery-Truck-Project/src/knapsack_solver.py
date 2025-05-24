# knapsack_solver.py

from pulp import LpProblem, LpMaximize, LpVariable, lpSum
import sys
import csv
import time

# import pandas as pd
#
# df = pd.read_csv(sys.argv[3], header=None)  # Load CSV without assuming headers
# weights = df.iloc[2].dropna().astype(int).tolist()
# profits = df.iloc[3].dropna().astype(int).tolist()

# Read input from file

with open(sys.argv[1], 'r') as f:
    reader = csv.DictReader(f)
    print(reader)
    row = next(reader)  # Get the first (and only) data row
    capacity = int(row['Capacity'])
    numPallets = int(row['Pallets'])

weights = []
profits = []

with open(sys.argv[2], 'r') as f:
    reader = csv.DictReader(f)
    for row in reader:
        weights.append(int(row['Weight']))
        profits.append(int(row['Profit']))

n = numPallets

# Setup LP problem
model = LpProblem("Knapsack", LpMaximize)
x = [LpVariable(f"x{i}", cat="Binary") for i in range(n)]

model += lpSum(x[i] * profits[i] for i in range(n))
model += lpSum(x[i] * weights[i] for i in range(n)) <= capacity

start_time_secs = time.perf_counter()
# Solve
model.solve()

end_time_secs = time.perf_counter()

elapsed_time_micro_secs = int((end_time_secs - start_time_secs) * 1_000_000)

selected = [str(i) for i in range(n) if x[i].varValue > 0.5]
total_profit = sum(profits[int(i)] for i in selected)

# Write result to output file -- with a system call ---- open(sys.argv[2], 'r') as f
with open(sys.argv[3], 'a') as f:
    writer = csv.writer(f)
    writer.writerow(["Brute Force"])
    writer.writerow(["MaxValue", "Time Execution(µs)"])
    writer.writerow([total_profit, elapsed_time_micro_secs])

print(f"{'ID':<9} {'Profit':<14} {'Weight':<0}")
print("-" * 40)

# para ja esta assim
# o melhor talvez seria ler de um ficheiro para escrever la (nesse ficheiro)