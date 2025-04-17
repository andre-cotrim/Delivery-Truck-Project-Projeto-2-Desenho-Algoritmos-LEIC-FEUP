//
// Created by Miguel Souto on 17/04/2025.
//

#include "Truck.h"

Truck::Truck(double maxWeight, double currWeight) :
    maxWeight(maxWeight),
    currWeight(currWeight),
    pallets({}) {}

bool Truck::add(pallet p) {
    pallets.push_back(p);
    return true;
}

bool Truck::remove(int id) {

    auto it = pallets.begin();
    for(; it != pallets.end(); it++) {
        if(it->id == id) {
            break;
        }
    }

    if(it != pallets.end()) {
        pallets.erase(it);
        return true;
    }
    else {
        return false;
    }
}

void Truck::reset() {
    while(!pallets.empty()) {
        pop_back();
    }
}

pallet Truck::pop_back() {
    pallet p = pallets.back();
    pallets.pop_back();
    return p;
}
