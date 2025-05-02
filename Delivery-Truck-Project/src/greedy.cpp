//
// Created by Miguel Souto on 02/05/2025.
//

#include "../data_structures/truck.h"
#include <gtest/gtest.h>
#include <algorithm>
#include <gmock/gmock.h>
#include <chrono>
#include <list>
#include <vector>
#include <map>
#include <vector>

// we will want to maximize the value
// and minimize the weight (hence using unitItems[])

bool biggerUnit(pallet a, pallet b) {
    double unit_a = a.profit / a.weight;
    double unit_b = b.profit / b.weight;
    return unit_a > unit_b;
}

double GreedyKnapsack(Truck& t, std::list<pallet>& pallets) {

    pallets.sort(biggerUnit);

    for(pallet p : pallets) {
        if(!t.add(p)) {
            break;
        }
    }

    return t.getCurrProfit();
}


TEST(GREEDY_SUIT, GREEDY1) {
    {
        std::vector<double> values = {60, 100, 120};
        std::vector<double> weights = {10, 20, 30};

        std::list<pallet> pallets;
        // std::vector<double>::size_type
        for(int i = 0; i < values.size(); i++) {
            pallets.push_back({i, values[i], weights[i]});
        }

        Truck t = Truck(50);

        EXPECT_NEAR(GreedyKnapsack(t, pallets), 160.0, 0.00001);
    }
}

TEST(GREEDY_SUIT, GREEDY2) {
    {
        std::vector<double> values = {10, 5, 15, 7, 6, 18, 3};
        std::vector<double> weights = {2, 3, 5, 7, 1, 4, 1};

        std::list<pallet> pallets;
        // std::vector<double>::size_type
        for(int i = 0; i < values.size(); i++) {
            pallets.push_back({i, values[i], weights[i]});
        }

        Truck t = Truck(15);

        EXPECT_NEAR(GreedyKnapsack(t, pallets), 52.0, 0.00001);
    }
}