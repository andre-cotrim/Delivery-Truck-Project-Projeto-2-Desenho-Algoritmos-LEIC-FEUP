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
        double currWeight=0;
        int numPallets;
        std::list<pallet> pallets;

    public:
        Truck() : maxWeight(0), currWeight(0), numPallets(0), pallets({}) {} //meter no cpp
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

#endif //TRUCK_H
