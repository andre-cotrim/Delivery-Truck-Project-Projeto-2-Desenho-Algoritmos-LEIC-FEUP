#include "../data_structures/truck.h"
#include <vector>
#include <algorithm>

void knapsackRec(const std::vector<pallet>& pallets, Truck &truck,int n, int currentIndex, bool currentItems[], int& maxValue, bool usedItems[], int &usedPallets) {
    if (currentIndex==n) {
        int tmpusedPallets = 0;

        for (int i = 0; i < n; i++) {
            if (currentItems[i]) tmpusedPallets++;
        }
            if (truck.getCurrProfit()>=maxValue && tmpusedPallets<usedPallets) {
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
            truck.remove(currentIndex+1); // falta confirmar nr de paltetes e bug
        }

        currentItems[currentIndex]= false;
        knapsackRec(pallets, truck, n, currentIndex + 1, currentItems, maxValue, usedItems,usedPallets);

    }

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
             std::cout << i+1 << ' ' << '-' << ' '; //pallets start at id=1
         }
    }

    return maxValue;
}
