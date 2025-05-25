#ifndef _GD_H_
#define _GD_H_

#include "../data_structures/truck.h"
#include <list>
#include <vector>

bool biggerUnit(pallet a, pallet b);

bool biggerProfit(pallet a, pallet b);

bool smallerWeight(pallet a, pallet b);

const Truck& getSmallest(const Truck& t1, const Truck& t2, const Truck& t3);

double KnapsackGD(Truck& t, std::list<pallet>& pallets, bool (*compare)(pallet, pallet));

double KnapsackGDAll(Truck& t, std::list<pallet>& pallets);

double KnapsackGDWeight(Truck& t, std::list<pallet>& pallets);

double KnapsackGDProfit(Truck& t, std::list<pallet>& pallets);

double KnapsackGDUnit(Truck& t, std::list<pallet>& pallets);

#endif