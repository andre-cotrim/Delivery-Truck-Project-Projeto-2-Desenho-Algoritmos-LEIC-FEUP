//
// Created by Miguel Souto on 22/05/2025.
//
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include "../data_structures/truck.h"
#include <string>

int ilp(const std::string& truckInput, const std::string& palletsInput, const std::string& output) {

    std::string command = "python knapsack_solver.py " + truckInput + " " + palletsInput + " " + output;

    int ret = system("python3 knapsack_solver.py %s %s");

    if (ret != 0) {
        std::cerr << "Failed to run knapsack_solver.py" << std::endl;
    }

    return ret;

}