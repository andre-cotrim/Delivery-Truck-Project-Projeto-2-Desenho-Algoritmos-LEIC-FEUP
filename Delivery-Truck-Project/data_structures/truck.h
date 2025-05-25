#ifndef _TRUCK_H_
#define _TRUCK_H_

#include <list>

/**
 * @struct pallet
 * @brief Represents a pallet with an ID, profit, and weight.
 *
 * This struct is used to store information about a single pallet that can be loaded onto a truck.
 */
struct pallet {
    int id;
    double profit;
    double weight;
};

/**
 * @class Truck
 * @brief Represents a truck that can carry pallets up to a maximum weight.
 *
 * This class provides functionality to manage pallets within the truck, including
 * adding, removing, and comparing trucks based on total profit and weight.
 */
class Truck {

    private:
        double maxWeight;
        double currWeight;
        double currProfit;
        std::list<pallet> pallets;

    public:
        /**
        * @brief Default constructor initializing with zero max weight.
        */
        explicit Truck();
        /**
         * @brief Constructs a truck with a specified maximum weight.
         * @param maxWeight Maximum weight capacity for the truck.
         */
        explicit Truck(double maxWeight);
        /**
         * @brief Gets the current weight of the truck's load.
         * @return Current weight.
         */
        double getCurrWeight() const;
        /**
         * @brief Gets the current profit from the truck's load.
         * @return Current total profit.
         */
        double getCurrProfit() const;
        /**
         * @brief Gets the maximum weight capacity of the truck.
         * @return Maximum weight.
         */
        double getMaxWeight() const;
        /**
         * @brief Gets the list of pallets currently loaded on the truck.
         * @return A list of pallets.
         */
        std::list<pallet> getPallets() const;
        /**
        * @brief Attempts to add a pallet to the truck and updates the current profit and weight..
        *
        * Adds the pallet to the back of the truck's pallet list if the total weight does not exceed the maximum.
        *
        * @param p The pallet to be added.
        * @return True if the pallet was added successfully, false otherwise.
        * @see pallet
        */
        bool add(pallet p);
        /**
        * @brief Attempts to add a pallet to the front of the truck and updates the current profit and weight..
        *
        * Similar to add(), but places the pallet at the front of the pallet list.
        *
        * @param p The pallet to be added.
        * @return True if the pallet was added successfully, false otherwise.
        * @see pallet
        */
        bool addReverse(pallet p);
        /**
        * @brief Removes a pallet from the truck based on its ID and updates the current profit and weight..
        *
        * Searches for a pallet with the given ID and removes it if found.
        *
        * @param id The ID of the pallet to remove.
        * @return True if a pallet was removed, false if not found.
        */
        bool remove(int id);
        /**
        * @brief Clears all pallets from the truck and resets weight and profit to 0.
        */
        void reset();
        /**
        * @brief Removes and returns the last pallet in the truck and updates the current profit and weight.
        *
        * @return The last pallet from the truck.
        */
        pallet pop_back();
        /**
        * @brief Equality comparison operator.
        *
        * Trucks are considered equal if their profit, pallet count, and weight are equal.
        *
        * @param t The truck to compare against.
        * @return True if equal, false otherwise.
        */
        bool operator==(const Truck& t) const;
        /**
        * @brief Less-than comparison operator.
        *
        * Truck A is less than Truck B if:
        * 1. A has less profit, or
        * 2. Equal profit but more pallets, or
        * 3. Equal profit and pallets, but more weight.
        *
        * @param t The truck to compare against.
        * @return True if this truck is considered less, false otherwise.
        */
        bool operator<(const Truck& t) const;
        /**
        * @brief Greater-than comparison operator.
        *
        * Inverse of operator<.
        *
        * @param t The truck to compare against.
        * @return True if this truck is considered greater, false otherwise.
        */
        bool operator>(const Truck& t) const;
        /**
        * @brief Less-than or equal comparison operator.
        *
        * @param t The truck to compare against.
        * @return True if this truck is less than or equal, false otherwise.
        */
        bool operator<=(const Truck& t) const;
        /**
        * @brief Greater-than or equal comparison operator.
        *
        * @param t The truck to compare against.
        * @return True if this truck is greater than or equal, false otherwise.
        */
        bool operator>=(const Truck& t) const;
};

#endif 
