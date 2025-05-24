#include "ilp.h"

int ilp(const std::string& truckInput, const std::string& palletsInput, const std::string& output) {

    std::string command = "python3 ilp_solver.py " + truckInput + " " + palletsInput + " " + output;

    int ret = system(command.c_str());

    if (ret != 0) {
        std::cerr << "Failed to run the python script to solve the knapsack with ilp" << std::endl;
    }

    return ret;

}