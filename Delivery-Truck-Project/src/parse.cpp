#include "parse.h"


/**
 * @brief Parses input files to initialize a Truck object and a list of pallets.
 *
 * This function reads truck capacity and number of pallets from the specified truck file,
 * and reads pallet information (ID, weight, and profit) from the specified pallets file.
 * It initializes the Truck object with the parsed capacity and fills the pallet list
 * with the parsed pallet data.
 *
 * @param palletsFile Path to the CSV file containing pallet data.
 * @param truckFile Path to the file containing truck capacity and number of pallets.
 * @param truck Pointer to a Truck object that will be initialized with the parsed capacity.
 * @param pallets Reference to a list that will be populated with pallet objects.
 *
 * @return true if both files are successfully read and parsed; false otherwise.
 *
 * @note Expects the truck file to contain a line with two comma-separated integers:
 *       capacity and number of pallets.
 * @note Expects the pallets file to contain a header followed by lines with three
 *       comma-separated values: pallet ID, weight, and profit.
 */
bool parse(std::string palletsFile, std::string truckFile, Truck *truck, std::list<pallet>& pallets){

    std::ifstream input(truckFile);

    if (!input.is_open()) {
        std::cerr << "Error when reading the file: " << truckFile << std::endl;
        return false;
    }
    std::string line;
    getline(input, line);

    std::string capacityStr, numPalletsStr;
    int capacity, numPallets;

    if (getline(input, line)) {
        std::stringstream ss(line);

        getline(ss, capacityStr, ',');
        getline(ss, numPalletsStr, ',');

        capacity = stoi(capacityStr);
        numPallets = stoi(numPalletsStr);
    }else {
        std::cerr << "Error when reading the file." << std::endl;
        return false;
    }

    input.close();

    input.open(palletsFile);

    if (!input.is_open()) {
        std::cerr << "Error when reading the file." << std::endl;
        return false;
    }

    getline(input,line);

    std::string idStr, weightStr, profitStr;
    pallet _pallet;
    while(getline(input,line)){
        std::stringstream ss(line);

        getline(ss, idStr, ',');
        getline(ss, weightStr, ',');
        getline(ss, profitStr, ',');

        _pallet.id = stoi(idStr);
        _pallet.weight = stod(weightStr);
        _pallet.profit = stod(profitStr);
        pallets.push_back(_pallet);
    }
    input.close();
    *truck = Truck(capacity);

    return true;
}