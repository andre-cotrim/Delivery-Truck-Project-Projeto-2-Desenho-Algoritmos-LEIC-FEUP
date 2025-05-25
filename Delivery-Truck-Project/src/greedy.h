#ifndef _GD_H_
#define _GD_H_

#include "../data_structures/truck.h"
#include <list>
#include <vector>

/**
 * @brief Compare two pallets based on their unit value (profit per weight).
 * This is used to sort the pallets for the @see KnapsackGDUnit()
 *
 * @param a The first pallet to compare.
 * @param b The second pallet to compare.
 * @return true if pallet a has a bigger unit value (profit/weight) than pallet b, false otherwise.
 */
bool biggerUnit(pallet a, pallet b);

/**
 * @brief Compare two pallets based on their profit.
 * This is used to sort the pallets for the @see KnapsackGDProfit()
 *
 * @param a The first pallet to compare.
 * @param b The second pallet to compare.
 * @return true if pallet a has a greater profit than pallet b, false otherwise.
 */
bool biggerProfit(pallet a, pallet b);

/**
 * @brief Compare two pallets by their weight.
 * This is used to sort the pallets for the @see KnapsackGDWeight()
 *
 * @param a The first pallet to compare.
 * @param b The second pallet to compare.
 * @return true if `a` is lighter than `b`, false otherwise.
 */
bool smallerWeight(pallet a, pallet b);

/**
 * @brief Returns the smallest truck among three based on multiple criteria.
 *
 * The comparison is done in the following priority:
 * 1. Maximum value (maxVal)
 * 2. Minimum number of pallets used
 * 3. Minimum total weight
 *
 * @see Truck::<operator() in ../data_structures/truck.h
 *
 * @param t1 The first truck to compare.
 * @param t2 The second truck to compare.
 * @param t3 The third truck to compare.
 * @return const Truck& Reference to the truck that is considered the smallest
 * according to the criteria.
 */
const Truck& getSmallest(const Truck& t1, const Truck& t2, const Truck& t3);

/**
 * @brief Greedy algorithm for the knapsack problem.
 *
 * Sorts the pallets using the provided comparison function and attempts to add
 * them to the truck until no more pallets fit. With the previous 3 functions
 * @see smallerWeight(), @see biggerProfit(), @see biggerUnit() as comparison functions for sorting.
 *
 * @param t Reference to the Truck object to fill.
 * @param pallets List of pallets to choose from.
 * @param compare Function pointer to a comparison function that takes two pallets
 *                and returns true if the first should come before the second.
 *
 * @return The total profit/value of the pallets added to the truck.
 *
 * Time Complexity --> O(n log n) (the Sorting is what takes the most Time)
 * Space Complexity --> O(n) (the pallet list or vector of size n)
 */
double KnapsackGD(Truck& t, std::list<pallet>& pallets, bool (*compare)(pallet, pallet));

/**
 * @brief Greedy knapsack approximation evaluating multiple strategies.
 *
 * Applies all three greedy heuristics—by profit, by unit value (profit per weight), and by weight—
 * and returns the best result according to the following priority:
 * 1. Highest total profit/value
 * 2. Lowest number of pallets used (in case of a tie)
 * 3. Lowest total weight (if still tied)
 *
 * @param t Reference to the Truck object to fill (result will be stored here).
 * @param pallets List of pallets to choose from.
 *
 * @return The total profit/value of the best greedy strategy applied.
 */
double KnapsackGDAll(Truck& t, std::list<pallet>& pallets);

/**
 * @brief Greedy knapsack solver prioritizing minimum weight.
 *
 * Attempts to fill the truck with pallets, selecting pallets based on their weight,
 * favoring lighter pallets first.
 * This method call for @see KnapsackGD() with @see smallerWeight() as comparison function
 *
 * @param t Reference to the Truck object to fill.
 * @param pallets List of pallets to choose from.
 *t
 * @return The total profit/value of the pallets added to the truck.
 */
double KnapsackGDWeight(Truck& t, std::list<pallet>& pallets);

/**
 * @brief Greedy knapsack solver prioritizing maximum profit/value.
 *
 * Attempts to fill the truck with pallets, selecting pallets based on their profit,
 * favoring pallets with higher profit first.
 * This method calls @see KnapsackGD() with @see biggerProfit() as comparison function.
 *
 * @param t Reference to the Truck object to fill.
 * @param pallets List of pallets to choose from.
 *
 * @return The total profit/value of the pallets added to the truck.
 */
double KnapsackGDProfit(Truck& t, std::list<pallet>& pallets);

/**
 * @brief Greedy knapsack solver prioritizing maximum profit per unit weight.
 *
 * Attempts to fill the truck with pallets, selecting pallets based on their unit profit
 * (profit divided by weight), favoring pallets with higher unit profit first.
 * This method calls @see KnapsackGD() with @see biggerUnit() as comparison function.
 *
 * @param t Reference to the Truck object to fill.
 * @param pallets List of pallets to choose from.
 *
 * @return The total profit/value of the pallets added to the truck.
 */
double KnapsackGDUnit(Truck& t, std::list<pallet>& pallets);

#endif