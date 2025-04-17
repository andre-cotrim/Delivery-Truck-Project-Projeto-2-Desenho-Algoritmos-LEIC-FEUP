#include <fstream>
#include <sstream>
#include <string>
#include <iostream>
#include "../data_structures/Truck.h"
using namespace std;

bool parse(string palletsFile, string truckFile, Truck *truck) {
    ifstream input(truckFile);

     if (!input.is_open()) {
        cerr << "Erro ao abrir o arquivo." <<endl;
        return false;
    }

    string line;
    getline(input, line);

   string capacityStr, numPalletsStr;
   int capacity,numPallets;

   if (getline(input, line)) {
        stringstream ss(line);

        getline(ss, capacityStr, ',');
        getline(ss, numPalletsStr, ',');

        capacity = stoi(capacityStr);
        numPallets = stoi(numPalletsStr);
	}else {
        cerr << "Erro ao ler os valores do arquivo." << endl;
        return false;
    }

	*truck = Truck(capacity,numPallets); // confirmar
    input.close();

    input.open(palletsFile);

     if (!input.is_open()) {
        cerr << "Erro ao abrir o arquivo." <<endl;
        return false;
    }

    getline(input,line);

    string idStr, weightStr, profitStr;
 	pallet _pallet;
    while(getline(input,line)){
      	stringstream ss(line);

        getline(ss, idStr, ',');
        getline(ss, weightStr, ',');
        getline(ss, profitStr, ',');

        _pallet.id = stoi(idStr);
        _pallet.weight = stod(weightStr);
        _pallet.profit = stod(profitStr);
        if (!truck->add(_pallet)) {
            cerr << "Erro ao adicionar o pallet ao caminhão." << endl;
           return false;
        }
    }
    input.close();
    return true;
}
