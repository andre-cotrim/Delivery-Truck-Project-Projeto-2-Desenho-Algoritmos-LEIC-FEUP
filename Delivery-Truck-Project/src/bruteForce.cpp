#include "../data_structures/truck.h"
#include <vector>
#include "gtest/gtest.h"

void knapsackRec(const std::vector<pallet>& pallets, Truck *truck,int n, int currentIndex, bool currentItems[], int& maxValue, bool usedItems[]) {

    if (currentIndex==n) {
        if (truck->getCurrProfit()>maxValue) {
            maxValue=truck->getCurrProfit();

            for (int i = 0; i < n; i++) {
                usedItems[i] = currentItems[i];
            }
        }
        return;
    }

    if (truck->add(pallets[currentIndex])) {
        currentItems[currentIndex] = true;
        knapsackRec(pallets,truck, n,currentIndex+1,currentItems,maxValue,usedItems);
        truck->remove(currentIndex);
    }

    currentItems[currentIndex]= false;
    knapsackRec(pallets, truck, n, currentIndex + 1, currentItems, maxValue, usedItems);

}

unsigned int knapsackBT(Truck *truck, std::list<pallet>& palletsList) {
    int maxValue = 0;
    int n = palletsList.size();
    std::vector<pallet> pallets(palletsList.begin(), palletsList.end());
    bool currentItems[n];
    bool usedItems[n];

    knapsackRec(pallets,truck, n,0,currentItems,maxValue,usedItems);

    for (int i = 0; i < n; i++) {
        if (usedItems[i]) {
            truck->add(pallets[i]);
        }
    }

    return maxValue;
}


// Teste 1: Nenhum pallet disponível
TEST(KnapsackBTTest, NoPallets) {
    Truck truck(100);
    std::list<pallet> pallets;
    EXPECT_EQ(knapsackBT(&truck, pallets), 0);
}

// Teste 2: Pallets que cabem no caminhão
TEST(KnapsackBTTest, PalletsFit) {
    Truck truck(100);
    std::list<pallet> pallets = {
        {1, 10, 60},
        {2, 20, 100},
        {3, 30, 120}
    };
    EXPECT_EQ(knapsackBT(&truck, pallets), 280);
}

// Teste 3: Pallets que excedem a capacidade do caminhão
TEST(KnapsackBTTest, PalletsExceedCapacity) {
    Truck truck(50);
    std::list<pallet> pallets = {
        {1, 10, 60},
        {2, 20, 100},
        {3, 30, 120}
    };
    EXPECT_EQ(knapsackBT(&truck, pallets), 220);
}

// Teste 4: Pallets com zero capacidade no caminhão
TEST(KnapsackBTTest, ZeroCapacityTruck) {
    Truck truck(0);
    std::list<pallet> pallets = {
        {1, 10, 60},
        {2, 20, 100}
    };
    EXPECT_EQ(knapsackBT(&truck, pallets), 0);
}