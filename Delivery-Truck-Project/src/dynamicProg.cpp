//
// Created by Manuel Pedro on 13/05/2025.
//
#include <iostream>

#include "../data_structures/truck.h"
#include <vector>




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