#include <iostream>
#include "../data_structures/truck.h"
#include <vector>

#ifndef _DP_H_
#define _DP_H_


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
/**
* Time Complexity  --> Θ(n × W) (A full DP table of size (n+1) × (W+1) is always computed,making both the best-case and worst-case time complexity Θ(n × W))
 * Space Complexity --> Θ(n × W) (includes the DP matrix)
 */
unsigned int knapsackDP(Truck &truck, std::vector<pallet>& pallets);

#endif
