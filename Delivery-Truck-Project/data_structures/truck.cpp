#include "truck.h"
#include <list>

/************************* Truck  **************************/

Truck::Truck() : maxWeight(0), currWeight(0), currProfit(0), pallets({}) {};

Truck::Truck(double maxWeight)
    : maxWeight(maxWeight), currWeight(0), currProfit(0), pallets({}) {}

double Truck::getCurrWeight() const {
    return this->currWeight;
}

double Truck::getCurrProfit() const {
    return this->currProfit;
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
        this->currProfit += p.profit;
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
        this->currProfit -= it->profit;
        this->pallets.erase(it);
        return true;
    }
    else {
        return false;
    }
}

void Truck::reset() {
    // while(!this->pallets.empty()) {
    //     this->pop_back();
    // }
    pallets.clear();
    this->currProfit = 0;
    this->currWeight = 0;
}

pallet Truck::pop_back() {
    pallet p = this->pallets.back();
    this->currWeight -= p.weight;
    this->currProfit -= p.profit;
    this->pallets.pop_back();
    return p;
}
