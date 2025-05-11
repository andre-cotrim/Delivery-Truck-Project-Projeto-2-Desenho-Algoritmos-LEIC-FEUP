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

double GreedyWeightKnapsack(Truck& t, std::list<pallet>& pallets);
double GreedyValueKnapsack(Truck& t, std::list<pallet>& pallets);
double GreedyUnitKnapsack(Truck& t, std::list<pallet>& pallets);

bool biggerUnit(pallet a, pallet b) {
    double unit_a = a.profit / a.weight;
    double unit_b = b.profit / b.weight;
    return unit_a > unit_b;
}

bool biggerValue(pallet a, pallet b) {
    return a.profit > b.profit;
}

bool smallerWeight(pallet a, pallet b) {
    return a.weight < b.weight;
}

const Truck& getSmallest(const Truck& t1, const Truck& t2, const Truck& t3) {
    if(t1 <= t2 && t1 <= t3) {
        return t1;
    }
    else if(t2 <= t1 && t2 <= t3) {
        return t2;
    }
    else {
        return t3;
    }
}

double GreedyKnapsack(Truck& t, std::list<pallet>& pallets) {

    Truck t1{t.getMaxWeight()}, t2{t.getMaxWeight()}, t3{t.getMaxWeight()};
    GreedyWeightKnapsack(t1, pallets);
    GreedyValueKnapsack(t2, pallets);
    GreedyUnitKnapsack(t3, pallets);

    t = getSmallest(t1, t2, t3);

    return t.getCurrProfit();
}

double GreedyWeightKnapsack(Truck& t, std::list<pallet>& pallets) {

    pallets.sort(smallerWeight);

    for(pallet p : pallets) {
        if(!t.add(p)) {
            break;
        }
    }

    return t.getCurrProfit();
}

double GreedyValueKnapsack(Truck& t, std::list<pallet>& pallets) {

    pallets.sort(biggerValue);

    for(pallet p : pallets) {
        if(!t.add(p)) {
            break;
        }
    }

    return t.getCurrProfit();
}

double GreedyUnitKnapsack(Truck& t, std::list<pallet>& pallets) {

    pallets.sort(biggerUnit);

    for(pallet p : pallets) {
        if(!t.add(p)) {
            break;
        }
    }

    return t.getCurrProfit();
}

TEST(GREEDY_a, GREEDY_SUIT) {

    std::vector<double> values = {60, 100, 120};
    std::vector<double> weights = {10, 20, 30};

    std::list<pallet> pallets;
    // std::vector<double>::size_type
    for(int i = 0; i < values.size(); i++) {
        pallets.push_back({i, values[i], weights[i]});
    }

    Truck t = Truck(50);

    EXPECT_NEAR(GreedyUnitKnapsack(t, pallets), 160.0, 0.00001);

}

TEST(GREEDY_b, GREEDY_SUIT) {

    std::vector<double> values = {10, 5, 15, 7, 6, 18, 3};
    std::vector<double> weights = {2, 3, 5, 7, 1, 4, 1};

    std::list<pallet> pallets;
    // std::vector<double>::size_type
    for(int i = 0; i < values.size(); i++) {
        pallets.push_back({i, values[i], weights[i]});
    }

    Truck t = Truck(15);

    EXPECT_NEAR(GreedyUnitKnapsack(t, pallets), 52.0, 0.00001);

}