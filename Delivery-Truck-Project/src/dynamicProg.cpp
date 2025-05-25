#include "dynamicProg.h"



/**
 * @brief Solves the 0/1 Knapsack problem for loading pallets into a truck to maximize profit.
 *
 * This function uses dynamic programming to determine the optimal selection of pallets
 * that can be loaded onto a truck without exceeding its weight capacity, in order to
 * maximize the total profit. It populates a DP matrix where each entry represents
 * the maximum profit obtainable with a given number of pallets and a specific weight limit.
 *
 * Selected pallets are then added to the truck in reverse order (due to the backtracking step).
 *
 * @param truck Reference to a Truck object where selected pallets will be loaded.
 * @param pallets Vector of pallet objects, each with an associated weight and profit.
 *
 * @return The total profit of the loaded pallets on the truck.
 *
 * @note If a pallet cannot be added to the truck (e.g., due to weight constraints during backtracking),
 * an error message will be printed to the console.
 */
unsigned int knapsackDP(Truck &truck, std::vector<pallet>& pallets) {
  std::vector<std::vector<double>> matrix(pallets.size()+1, std::vector<double>(truck.getMaxWeight()+1, 0));
  double maxWeight = truck.getMaxWeight();
  for (int i = 1; i <= pallets.size(); i++) {
    double weight = pallets[i-1].weight;
    double value = pallets[i-1].profit;
    for (int j = 1; j <= maxWeight; j++) {
      if (weight <= j) {
        if (matrix[i-1][j] < matrix[i-1][j-weight] + value) {
          matrix[i][j] = matrix[i-1][j-weight] + value;
        }
      }
      else {
        matrix[i][j] = matrix[i-1][j];
      }
    }
  }

  int i = pallets.size();
  int j = maxWeight;
  while (i > 0 && j > 0) {
    if (matrix[i][j] == matrix[i -1][j]) {
      i--;
    }
    else {
      if (!truck.addReverse(pallets[i-1])){
        std::cout << "Error trying to add to much weight!" << std::endl;
      }
      j -= pallets[i-1].weight;
      i--;
    }
  }
  return truck.getCurrProfit();
}