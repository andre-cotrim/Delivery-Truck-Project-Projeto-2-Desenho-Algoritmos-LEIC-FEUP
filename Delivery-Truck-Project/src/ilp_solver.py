# knapsack_solver.py
from pulp import LpProblem, LpMaximize, LpVariable, lpSum
import sys
import csv
import time

"""
    @brief A simple class representing a pallet with profit and weight for the ILP.
    
    @param id Unique identifier for the pallet.
    @param profit Profit value associated with the pallet.
    @param weight Weight of the pallet.
    """
class Pallet:
    def __init__(self, id, profit, weight):
        self.id = id
        self.profit = profit
        self.weight = weight
       
"""
    Solves the knapsack problem using Integer Linear Programming (ILP) via PuLP.

    Reads input files (from command-line args) for capacity, pallet count, and pallet details,
    formulates and solves the ILP to maximize profit under capacity constraints.

    Results (selected pallets and timing) are appended to the output file and printed.

    Expects 3 command-line arguments:
    1) Capacity and number of pallets CSV
    2) Pallet details CSV (profit, weight)
    3) Output file path

    Uses binary variables for pallet selection.

    Measures execution time in microseconds.
    """
def ilp():
# Create a list to hold all pallets
    pallets = []

    with open(sys.argv[1], 'r') as f:
        reader = csv.DictReader(f)
        print(reader)
        row = next(reader)  # Get the first (and only) data row
        capacity = int(row['Capacity'])
        numPallets = int(row['Pallets'])

    with open(sys.argv[2], 'r') as f:
        reader = csv.DictReader(f)
        for i, row in enumerate(reader):
            id = i  # or read from CSV if you have an ID column
            profit = int(row['Profit'])
            weight = int(row['Weight'])
            pallets.append(Pallet(id, profit, weight))

    n = numPallets

    # Setup LP problem
    model = LpProblem("Knapsack", LpMaximize)
    x = [LpVariable(f"x{i}", cat="Binary") for i in range(n)]

    model += lpSum(x[i] * pallets[i].profit for i in range(n))
    model += lpSum(x[i] * pallets[i].weight for i in range(n)) <= capacity

    start_time_secs = time.perf_counter()

    model.solve()

    end_time_secs = time.perf_counter()

    elapsed_time_micro_secs = int((end_time_secs - start_time_secs) * 1_000_000)

    selected = [str(i) for i in range(n) if x[i].varValue > 0.5]
    total_profit = sum(pallets[int(i)].profit for i in selected)



    # Write result to output file -- with a system call ---- open(sys.argv[2], 'r') as f
    with open(sys.argv[3], 'a', newline='') as f:
        
        print("Integer Linear Programming Algorithm (ILP)")
        f.write("Integer Linear Programming Algorithm (ILP)")
        print(f"Max profit: {total_profit}")
        print(f"Time execution: {elapsed_time_micro_secs} µs")
        f.write("MaxValue, Time Execution(µs)\n")
        f.write(f"{total_profit}, {elapsed_time_micro_secs}\n")
        f.write("ID, Profit, Weight\n")
        print(f"{'ID':<10}{'Profit':<10}{'Weight'}")
        print("-" * 30)
        
        for select_str in selected:
            i = int(select_str)
            pallet = pallets[i]
            f.write(f"{pallet.id}, {pallet.profit}, {pallet.weight}\n")
            print(f"{pallet.id:<10}{pallet.profit:<10}{pallet.weight}")

        f.write('\n')
        
ilp()
