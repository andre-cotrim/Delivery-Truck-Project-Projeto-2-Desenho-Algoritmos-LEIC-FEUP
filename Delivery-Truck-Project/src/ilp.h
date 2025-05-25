#ifndef _ILP_H_
#define _ILP_H_

#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include "../data_structures/truck.h"
#include <string>

/**
 * @brief Solves the Knapsack problem using a Python ILP solver.
 *
 * This function builds a shell command to call a Python script that solves the Knapsack problem
 * using Integer Linear Programming (ILP) via the PuLP library.
 *
 * @param truckInput Path to the CSV file with truck capacity and number of pallets.
 * @param palletsInput Path to the CSV file with pallet weights and profits.
 * @param output Path to the CSV file where the solution will be written.
 * @return int The return code from the system call. 0 if successful, non-zero otherwise.
 * 
 * Time Complexity --> O(n^2) in the worst case (it is just a way of optimizing the problem, not a way of solving it in a better time complexity all the time). The amortized complexity would depend on the underlying algorithm used
 * Space Complexity --> O(n * m) if a matrix is used, O(2^n) or O(2^n * n) in the worst case if the strategy is branch and bound (the pallet list or vector of size n)
 * 
 * Maximize: sum(profit[i]) (i in selected)​
 * Restriction sum(weight[i]) < maxWeight (i in selected)
 */
int ilp(const std::string& truckInput, const std::string& palletsInput, const std::string& output);

#endif