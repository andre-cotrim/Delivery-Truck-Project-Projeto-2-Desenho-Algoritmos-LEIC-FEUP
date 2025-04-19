#ifndef PARSE_H
#define PARSE_H

#include <string>
#include "../data_structures/Truck.h"

bool parse(std::string palletsFile, std::string truckFile, Truck *truck);
#endif // PARSE_H