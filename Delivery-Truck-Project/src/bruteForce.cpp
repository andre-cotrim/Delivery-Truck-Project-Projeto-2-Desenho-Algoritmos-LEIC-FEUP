#include "bruteForce.h"

unsigned int knapsackBruteForce(const std::vector<pallet>& pallets, Truck &truck, unsigned int n, std::vector<bool>& usedItems, unsigned int &maxValue) {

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

unsigned int knapsackBF(Truck &truck, std::list<pallet>& palletsList) {
    unsigned int maxValue = 0;
    int n = palletsList.size();
    std::vector<pallet> pallets(palletsList.begin(), palletsList.end());
    std::vector<bool> usedItems(n);

    knapsackBruteForce(pallets,truck,n, usedItems, maxValue);

    for (int i = 0; i < n; i++) {
        if (usedItems[i]) {
           truck.add(pallets[i]);
        }
    }

    return maxValue;
}

void knapsackRec(const std::vector<pallet>& pallets, Truck &truck,int n, int currentIndex, std::vector<bool>& currentItems, int& maxValue, std::vector<bool>& usedItems, int &usedPallets) {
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
    knapsackRec(pallets, truck, n, currentIndex + 1, currentItems, maxValue, usedItems ,usedPallets);

}

unsigned int knapsackBT(Truck &truck, std::list<pallet>& palletsList) {
    int maxValue = 0;
    int n = palletsList.size();
    std::vector<pallet> pallets(palletsList.begin(), palletsList.end());
    std::vector<bool> currentItems(n);
    std::vector<bool> usedItems(n);
    int usedPallets=INT32_MAX;

    knapsackRec(pallets,truck, n,0,currentItems,maxValue,usedItems,usedPallets);


     for (int i = 0; i < n; i++) {
         if (usedItems[i]) {
             truck.add(pallets[i]);
         }
    }

    return maxValue;
}