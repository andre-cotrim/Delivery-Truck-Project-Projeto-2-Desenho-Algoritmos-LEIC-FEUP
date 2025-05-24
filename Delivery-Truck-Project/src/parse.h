#ifndef PARSE_H
#define PARSE_H

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include "../data_structures/truck.h"


bool parse(std::string palletsFile, std::string truckFile, Truck *truck, std::list<pallet>& pallets){

    std::ifstream input(truckFile);

    if (!input.is_open()) {
        std::cerr << "Error when reading the file: " << truckFile << std::endl;
        return false;
    }
    std::string line;
    getline(input, line);

    std::string capacityStr, numPalletsStr;
    int capacity,numPallets;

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
#endif // PARSE_H