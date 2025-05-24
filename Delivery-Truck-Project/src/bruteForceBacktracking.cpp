#include "../data_structures/truck.h"
#include <vector>
#include <algorithm>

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
void knapsackRec(const std::vector<pallet>& pallets, Truck &truck,int n, int currentIndex, bool currentItems[], int& maxValue, bool usedItems[], int &usedPallets) {
    if (currentIndex==n) {
        int tmpusedPallets = 0;

        for (int i = 0; i < n; i++) {
            if (currentItems[i]) tmpusedPallets++;
        }
            if (truck.getCurrProfit()>maxValue ||  (truck.getCurrProfit()==maxValue && tmpusedPallets<usedPallets)) {
                maxValue=truck.getCurrProfit();

                for (int i = 0; i < n; i++) {
                    usedItems[i] = currentItems[i];
                }
                usedPallets=tmpusedPallets;
            }
            return;
        }

        if (truck.add(pallets[currentIndex])) {
            currentItems[currentIndex] = true;
            knapsackRec(pallets,truck, n,currentIndex+1,currentItems,maxValue,usedItems, usedPallets);
            truck.remove(currentIndex+1);
        }

        currentItems[currentIndex]= false;
        knapsackRec(pallets, truck, n, currentIndex + 1, currentItems, maxValue, usedItems,usedPallets);

    }

/**
 * @brief Wrapper function for the backtracking knapsack solver.
 *
 * @param truck Reference to the Truck.
 * @param palletsList List of available pallets.
 * @return The maximum profit achieved by choosing the best combination of pallets without exceeding the weight limit.
 */
unsigned int knapsackBT(Truck &truck, std::list<pallet>& palletsList) {
    int maxValue = 0;
    int n = palletsList.size();
    std::vector<pallet> pallets(palletsList.begin(), palletsList.end());
    bool currentItems[n];
    bool usedItems[n];
    int usedPallets=INT32_MAX;

    knapsackRec(pallets,truck, n,0,currentItems,maxValue,usedItems,usedPallets);


     for (int i = 0; i < n; i++) {
         if (usedItems[i]) {
             truck.add(pallets[i]);
         }
    }

    return maxValue;
}
