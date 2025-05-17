#ifndef TRUCK_H
#define TRUCK_H
#include <list>

struct pallet {
    int id;
    double profit;
    double weight;
};

class Truck {

    private:
        double maxWeight;
        double currWeight;
        double currProfit;
        std::list<pallet> pallets;

    public:
        explicit Truck();
        explicit Truck(double maxWeight);
        double getCurrWeight() const;
        double getCurrProfit() const;
        double getMaxWeight() const;
        std::list<pallet> getPallets() const;
        bool add(pallet p);
        bool addReverse(pallet p);
        bool remove(int id);
        void reset();
        pallet pop_back();
        bool operator==(const Truck& t) const;
        bool operator<(const Truck& t) const;
        bool operator>(const Truck& t) const;
        bool operator<=(const Truck& t) const;
        bool operator>=(const Truck& t) const;
        //fazer funçoes para currentweight
};


/************************* Truck  **************************/
#include "truck.h"
#include <list>

/************************* Truck  **************************/

Truck::Truck() : maxWeight(0), currWeight(0), currProfit(0), pallets({}){}

Truck::Truck(const double maxWeight)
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

bool Truck::addReverse(pallet p) {

    if(this->currWeight + p.weight > this->maxWeight) {
        return false;
    }
    else {
        this->pallets.push_front(p);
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

bool Truck::operator==(const Truck& t) const {
    return this->currProfit == t.currProfit && this->pallets.size() == t.pallets.size() && this->currWeight == t.currWeight;
}

bool Truck::operator<(const Truck& t) const {
    if(this->currProfit != t.currProfit) {
        return this->currProfit < t.currProfit;
    }
    else if(this->pallets.size() != t.pallets.size()) {
        return this->pallets.size() > t.pallets.size();
    }
    else if(this->currWeight != t.currWeight) {
        return this->currWeight > t.currWeight;
    }

    return false;
}

bool Truck::operator>(const Truck& t) const {
    return t < *this;
}

bool Truck::operator<=(const Truck& t) const {
    return *this < t || *this == t;
}

bool Truck::operator>=(const Truck& t) const {
    return *this > t || *this == t;
}

#endif //TRUCK_H
