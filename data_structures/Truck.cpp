#include "Truck.h"
#include <list>

Truck::Truck(double maxWeight, int numPallets)
    : maxWeight(maxWeight), currWeight(0), numPallets(numPallets), pallets({}) {}

double Truck::getCurrWeight() const {
    return this->currWeight;
}

double Truck::getMaxWeight() const {
    return this->maxWeight;
}

std::list<pallet> Truck::getPallets() const {
    return this->pallets;
}

bool Truck::add(pallet p) {

    if(this->currWeight + p.weight > this->maxWeight) {
        return false;
    }
    else {
        this->pallets.push_back(p);
        this->currWeight += p.weight;
        return true;
    }
}

bool Truck::remove(int id) {

    auto it = this->pallets.begin();
    for(; it != this->pallets.end(); it++) {
        if(it->id == id) {
            break;
        }
    }

    if(it != this->pallets.end()) {
        this->currWeight -= it->weight;
        this->pallets.erase(it);
        return true;
    }
    else {
        return false;
    }
}

void Truck::reset() {
    while(!this->pallets.empty()) {
        this->pop_back();
    }
}

pallet Truck::pop_back() {
    pallet p = this->pallets.back();
    this->currWeight -= p.weight;
    this->pallets.pop_back();
    return p;
}
