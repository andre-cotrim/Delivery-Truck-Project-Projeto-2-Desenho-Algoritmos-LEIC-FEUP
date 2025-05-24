#include "../data_structures/truck.h"
#include <iostream>
#include <limits.h>
#include <vector>
#include <algorithm>

#ifndef _BF_H_
#define _BF_H_

/**
 * @brief Solves the 0/1 knapsack problem using brute force by evaluating all possible combinations of pallets.
 * @brief Time Complexity : O(n * 2^n)
 * @brief Space Complexity: O(n)
 *
 * @param pallets A vector containing all available pallets, each with a weight and profit.
 * @param truck Reference to the Truck object.
 * @param n Total number of pallets.
 * @param usedItems Output array (of size n) indicating which items are included in the best combination.
 * @param maxValue Reference to a variable where the maximum profit found.
 * @return The maximum total profit achievable without exceeding the truck's weight capacity.
 */
unsigned int knapsackBruteForce(const std::vector<pallet>& pallets, Truck &truck, unsigned int n, std::vector<bool>& usedItems, unsigned int &maxValue);

/**
 * @brief Wrapper function for the brute-force knapsack solver.
 *
 * @param truck Reference to the Truck object where selected pallets will be added.
 * @param palletsList A list of available pallets to consider for loading.
 * @return The maximum total profit achieved by loading the best combination of pallets.
 */
unsigned int knapsackBF(Truck &truck, std::list<pallet>& palletsList);

/**
 * @brief Solves the 0/1 knapsack problem using brute force by evaluating all possible combinations of pallets using backtracking
 * @brief Time Complexity : O(n * 2^n)
 * @brief Space Complexity: O(n)
 *
 * @param pallets A vector containing all available pallets with their weight and profit.
 * @param truck Reference to the Truck object
 * @param n Total number of pallets.
 * @param currentIndex Index of the pallet currently being considered.
 * @param currentItems Boolean array indicating which items are currently selected in the recursive path.
 * @param maxValue Reference to a variable where the maximum profit found.
 * @param usedItems Output array to store the selection of items that gives the best result.
 * @param usedPallets Reference to the minimum number of pallets used in the best solution (used for tie-breaking).
 *
 */
void knapsackRec(const std::vector<pallet>& pallets, Truck &truck,int n, int currentIndex, std::vector<bool>& currentItems, int& maxValue, std::vector<bool>& usedItems, int &usedPallets);

/**
 * @brief Wrapper function for the backtracking knapsack solver.
 *
 * @param truck Reference to the Truck.
 * @param palletsList List of available pallets.
 * @return The maximum profit achieved by choosing the best combination of pallets without exceeding the weight limit.
 */
unsigned int knapsackBT(Truck &truck, std::list<pallet>& palletsList);

#endif