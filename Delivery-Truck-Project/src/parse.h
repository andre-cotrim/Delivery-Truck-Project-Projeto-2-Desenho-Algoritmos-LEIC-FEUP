#ifndef _PARSE_H_
#define _PARSE_H_

#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include "../data_structures/truck.h"

bool parse(std::string palletsFile, std::string truckFile, Truck *truck, std::list<pallet>& pallets);

#endif