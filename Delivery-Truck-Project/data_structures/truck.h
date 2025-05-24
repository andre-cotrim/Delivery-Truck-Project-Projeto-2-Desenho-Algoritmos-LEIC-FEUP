#ifndef _TRUCK_H_
#define _TRUCK_H_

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
};

#endif 
