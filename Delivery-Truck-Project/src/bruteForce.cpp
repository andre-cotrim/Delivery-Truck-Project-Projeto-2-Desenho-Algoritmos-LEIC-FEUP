#include "../data_structures/truck.h"
#include <iostream>
#include <limits.h>
#include <vector>

unsigned int knapsackBruteForce(const std::vector<pallet>& pallets, Truck &truck,unsigned int n, bool usedItems[], unsigned int &maxValue) {

    unsigned int totaln = 1 << n;
    unsigned int value_acc=0, weight_acc=0;
    unsigned int bestMask = 2049;
    unsigned int minPallets = UINT32_MAX;

    for (int i=0;i<totaln;i++){
        unsigned int palletCount = 0;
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
        }

        value_acc=0;
        weight_acc=0;
    }

    for (unsigned int i = 0; i < n; i++) {
        usedItems[i] = (bestMask & (1 << i)) != 0;
    }

    return maxValue;
}

unsigned int knapsackBF(Truck &truck, std::list<pallet>& palletsList) {
    unsigned int maxValue = 0;
    int n = palletsList.size();
    std::vector<pallet> pallets(palletsList.begin(), palletsList.end());
    bool usedItems[n];

    knapsackBruteForce(pallets,truck,n,usedItems, maxValue);

    for (int i = 0; i < n; i++) {
        if (usedItems[i]) {
            truck.add(pallets[i]);
            std::cout << i + 1 << ' ' << '-' << ' ';  //pallets start at id=1
        }
    }

    return maxValue;
}