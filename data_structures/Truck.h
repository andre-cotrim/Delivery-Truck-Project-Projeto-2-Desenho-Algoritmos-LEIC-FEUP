//
// Created by Miguel Souto on 17/04/2025.
//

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
        std::list<pallet> pallets;

    public:
        Truck(double maxWeight);
        double getCurrWeight() const;
        double getMaxWeight() const;
        std::list<pallet> getPallets() const;
        bool add(pallet p);
        bool remove(int id);
        void reset();
        pallet pop_back();
};

#endif //TRUCK_H
