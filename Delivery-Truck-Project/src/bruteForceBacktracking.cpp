#include "../data_structures/truck.h"
#include <vector>

void knapsackRec(const std::vector<pallet>& pallets, Truck &truck,int n, int currentIndex, bool currentItems[], int& maxValue, bool usedItems[]) {

    if (currentIndex==n) {
        if (truck.getCurrProfit()>maxValue) { // falta confirmar nr de paltetes e bug
            maxValue=truck.getCurrProfit();

            for (int i = 0; i < n; i++) {
                usedItems[i] = currentItems[i];
            }
        }
        return;
    }

    if (truck.add(pallets[currentIndex])) {
        currentItems[currentIndex] = true;
        knapsackRec(pallets,truck, n,currentIndex+1,currentItems,maxValue,usedItems);
        truck.remove(currentIndex);
    }

    currentItems[currentIndex]= false;
    knapsackRec(pallets, truck, n, currentIndex + 1, currentItems, maxValue, usedItems);

}

unsigned int knapsackBT(Truck &truck, std::list<pallet>& palletsList) {
    int maxValue = 0;
    int n = palletsList.size();
    std::vector<pallet> pallets(palletsList.begin(), palletsList.end());
    bool currentItems[n];
    bool usedItems[n];

    knapsackRec(pallets,truck, n,0,currentItems,maxValue,usedItems);

    for (int i = 0; i < n; i++) {
        if (usedItems[i]) {
            truck.add(pallets[i]);
            std::cout << i << ' ' << '-' << ' ';
        }
    }

    return maxValue;
}
