#include "../data_structures/truck.h"
#include <iostream>
#include <limits.h>
#include <vector>
#include <algorithm>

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
unsigned int knapsackBruteForce(const std::vector<pallet>& pallets, Truck &truck,unsigned int n, bool usedItems[], unsigned int &maxValue) {

    unsigned long totaln = (unsigned long)1 << n;
    unsigned int value_acc=0, weight_acc=0;
    unsigned int bestMask=0;
    unsigned int minPallets = UINT32_MAX;

    for (unsigned long i=0;i<totaln;i++){
        unsigned int palletCount = 0;
        value_acc=0, weight_acc=0;

        for (int j=0;j<n;j++){
            if (i & (1 << j)) {
                value_acc+= pallets[j].profit;
                weight_acc+= pallets[j].weight;
                palletCount++;
            }
        }

        if (weight_acc <= truck.getMaxWeight() && (value_acc > maxValue || (value_acc == maxValue && palletCount < minPallets))){
            maxValue=value_acc;
            bestMask = i;
            minPallets = palletCount;
        }
    }

    for (unsigned long i = 0; i < n; i++) {
        usedItems[i] = (bestMask & ((unsigned long)1 << i)) != 0;
    }

    return maxValue;
}

/**
 * @brief Wrapper function for the brute-force knapsack solver.
 *
 * @param truck Reference to the Truck object where selected pallets will be added.
 * @param palletsList A list of available pallets to consider for loading.
 * @return The maximum total profit achieved by loading the best combination of pallets.
 */
unsigned int knapsackBF(Truck &truck, std::list<pallet>& palletsList) {
    unsigned int maxValue = 0;
    int n = palletsList.size();
    std::vector<pallet> pallets(palletsList.begin(), palletsList.end());
    bool usedItems[n];

    knapsackBruteForce(pallets,truck,n,usedItems, maxValue);

    for (int i = 0; i < n; i++) {
        if (usedItems[i]) {
           truck.add(pallets[i]);
        }
    }

    return maxValue;
}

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