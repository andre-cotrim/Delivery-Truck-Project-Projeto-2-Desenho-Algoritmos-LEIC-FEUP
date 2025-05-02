//
// Created by Miguel Souto on 02/05/2025.
//

#include "../data_structures/truck.h"
#include <map>

// we will want to maximize the value
// and minimize the weight (hence using unitItems[])

bool biggerUnit(pallet a, pallet b) {
    double unit_a = a.profit / a.weight;
    double unit_b = b.profit / b.weight;
    return unit_a > unit_b;
}

double GreedyKnapsack(Truck& t, std::list<pallet>& pallets) {

    std::sort(pallets.begin(), pallets.end(), biggerUnit);

    for(pallet p : pallets) {
        if(!t.add(p)) {
            break;
        }
    }

    return t.getCurrProfit();
}
