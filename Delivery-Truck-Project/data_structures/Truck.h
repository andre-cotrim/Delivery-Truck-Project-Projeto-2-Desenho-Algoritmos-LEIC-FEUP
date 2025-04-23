#ifndef TRUCK_H
#define TRUCK_H
#include <list>

struct pallet {
    int id;
    double weight;
    double profit;
};

class Truck {

    private:
        double maxWeight;
        double currWeight;
        int numPallets;
        std::list<pallet> pallets;

    public:
        Truck(): maxWeight(0), currWeight(0), numPallets(0), pallets({}) {};
        Truck(double maxWeight, int numPallets);
        double getCurrWeight() const;
        double getMaxWeight() const;
        std::list<pallet> getPallets() const;
        bool add(pallet p);
        bool remove(int id);
        void reset();
        pallet pop_back();
        //fazer funçoes para currentweight
};


/************************* Truck  **************************/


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

#endif //TRUCK_H
