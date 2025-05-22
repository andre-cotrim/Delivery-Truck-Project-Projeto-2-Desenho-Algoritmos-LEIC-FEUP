#include <iostream>
#include "parse.h"
#include "../data_structures/truck.h"
#include "bruteForceBacktracking.cpp"
#include "dynamicProg.cpp"
#include "greedy.cpp"
#include "bruteForce.cpp"
#include <chrono>
#include <fstream>

void erromensage() {
    std::cerr << "Uso incorreto. O formato correto é:\n";
    std::cerr << "./main batch <numero do tipo> <arquivo_vertices> <arquivo_arestas> <input-file> \n";
    std::cerr << "Os ficheiros tem de esta na pasta data\nTipos:\n 1-independent\n 2-restricted\n 3-environment-friendly\n";
    std::cerr << "Ou\n./main input para input mode\n";
}//ver melhor isto depois




//modo input
int main(int argc, char* argv[]) {

    std::string palletsFile,truckFile;
    palletsFile = "../data/Pallets_05.csv";
    truckFile = "../data/TruckAndPallets_05.csv";

    Truck truck = Truck();
    std::list<pallet> pallets;

    if(!parse(palletsFile,truckFile, &truck, pallets)){

        std::cerr << "incapaz de ler os ficheiros de input" << std::endl;
        return 1;
    }

    int algorithmAproach;
    std::cout << "Choose Algorithm Aproach:"<< std::endl;
    std::cout << "1.Exhaustive (Brute-Force)"<< std::endl;
    std::cout << "2.Exhaustive (Brute-Force) Approach with Backtracking"<< std::endl;
    std::cout << "3.Dynamic Programming Approach"<< std::endl;
    std::cout << "4.Approximation Algorithms (Greedy Approach)"<< std::endl;
    std::cout << "5.Integer Linear Programming Algorithm (ILP)"<< std::endl;
    std::cout << "6.All"<< std::endl;
    std::cin >> algorithmAproach;

    std::ofstream outputFile("../output/output.csv");
    if (!outputFile.is_open()) {
        std::cerr << "Failed to open output file." << std::endl;
    }

    std::ofstream solutionOutput("../output/output.csv");
    if (!solutionOutput.is_open()) {
        std::cerr << "Failed to open output file." << std::endl;
    }

    if (algorithmAproach==1) {

        auto start = std::chrono::high_resolution_clock::now();

        unsigned max = knapsackBF(truck,pallets);

        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> duration = end - start;
        std::cout << "Max profit: " << max << std::endl <<  "Time execution: " << std::chrono::duration_cast<std::chrono::microseconds>(duration).count()  << " µs" << std::endl;
        outputFile << "Brute Force"<< std::endl << "MaxValue, Time Execution(µs)" << std::endl << max << ", " << std::chrono::duration_cast<std::chrono::microseconds>(duration).count() << std::endl;

    }else if (algorithmAproach==2) {

        auto start = std::chrono::high_resolution_clock::now();

        unsigned max = knapsackBT(truck,pallets);

        auto end = std::chrono::high_resolution_clock::now();
        std::chrono::duration<double> duration = end - start;
        std::cout << "Max profit: " << max << std::endl <<  "Time execution: " << std::chrono::duration_cast<std::chrono::microseconds>(duration).count()  << " µs" << std::endl;
        outputFile << "Brute Force"<< std::endl << "MaxValue, Time Execution(µs)" << std::endl << max << ", " << std::chrono::duration_cast<std::chrono::microseconds>(duration).count() << std::endl;

    }
    else if (algorithmAproach==3) {
         std::vector<pallet> palletsVector(pallets.begin(), pallets.end());
         auto start = std::chrono::high_resolution_clock::now();
         unsigned max = knapsackDP(truck,palletsVector);
         auto end = std::chrono::high_resolution_clock::now();
         std::chrono::duration<double> duration = end - start;
         std::cout << "Max profit: " << max << std::endl <<  "Time execution: " << std::chrono::duration_cast<std::chrono::microseconds>(duration).count()  << " µs" << std::endl;
         outputFile << "Dynamic Programming"<< std::endl <<"MaxValue, Time Execution(µs)" << std::endl << max << ", " << std::chrono::duration_cast<std::chrono::microseconds>(duration).count() << std::endl;

     }else if (algorithmAproach==4) {
         auto start = std::chrono::high_resolution_clock::now();
         unsigned max = GreedyKnapsack(truck,pallets);
         auto end = std::chrono::high_resolution_clock::now();
         std::chrono::duration<double> duration = end - start;
         std::cout << "Max profit: " << max << std::endl <<  "Time execution: " << std::chrono::duration_cast<std::chrono::microseconds>(duration).count()  << " µs" << std::endl;
         outputFile << "Greedy"<< std::endl <<"MaxValue, Time Execution(µs)" << std::endl << max << ", " << std::chrono::duration_cast<std::chrono::microseconds>(duration).count() << std::endl;

     }/*else if (algorithmAproach==5) {

     }
     else if (algorithmAproach==6){

     }*/

    outputFile.close();
    return 0;
}

