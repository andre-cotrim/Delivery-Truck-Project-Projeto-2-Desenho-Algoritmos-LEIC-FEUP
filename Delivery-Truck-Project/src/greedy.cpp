#include "greedy.h"

bool biggerUnit(pallet a, pallet b) {
    double unit_a = a.profit / a.weight;
    double unit_b = b.profit / b.weight;
    return unit_a > unit_b;
}

bool biggerProfit(pallet a, pallet b) {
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

double KnapsackGD(Truck& t, std::list<pallet>& pallets, bool (*compare)(pallet, pallet)){
    
    pallets.sort(compare);

    for(pallet p : pallets) {
        if(!t.add(p)) {
            break;
        }
    }

    return t.getCurrProfit();
}

double KnapsackGDAll(Truck& t, std::list<pallet>& pallets) {

    Truck t1{t.getMaxWeight()}, t2{t.getMaxWeight()}, t3{t.getMaxWeight()};
    KnapsackGDWeight(t1, pallets);
    KnapsackGDProfit(t2, pallets);
    KnapsackGDUnit(t3, pallets);

    t = getSmallest(t1, t2, t3);

    return t.getCurrProfit();
}

double KnapsackGDWeight(Truck& t, std::list<pallet>& pallets) {

    return KnapsackGD(t, pallets, smallerWeight);
}

double KnapsackGDProfit(Truck& t, std::list<pallet>& pallets) {

    return KnapsackGD(t, pallets, biggerProfit);
}

double KnapsackGDUnit(Truck& t, std::list<pallet>& pallets) {

    return KnapsackGD(t, pallets, biggerUnit);
}
