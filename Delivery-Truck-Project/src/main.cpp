#include <iostream>
#include "parse.h"
#include "../data_structures/truck.h"
#include "bruteForceBacktracking.cpp"
#include "dynamicProg.cpp"
#include "greedy.cpp"
#include "bruteForce.cpp"
#include <chrono>
#include <fstream>
#include "ilp.cpp"
#include <iomanip>


void erromensage() {
    std::cerr << "Uso incorreto. O formato correto é:\n";
    std::cerr << "./main batch <numero do tipo> <arquivo_vertices> <arquivo_arestas> <input-file> \n";
    std::cerr << "Os ficheiros tem de esta na pasta data\nTipos:\n 1-independent\n 2-restricted\n 3-environment-friendly\n";
    std::cerr << "Ou\n./main input para input mode\n";
}//ver melhor isto depois




//modo input
int main(int argc, char* argv[]) {

    std::string outputFilePath = "../output/output.csv";
    std::string truckInputPath;
    std::string palletInputPath;
    std::ofstream outputFile("../output/output.csv");
    if (!outputFile.is_open()) {
        std::cerr << "Failed to open output file." << std::endl;
    }
    std::string palletsFile,truckFile;
    Truck truck = Truck();
    std::list<pallet> pallets;

    bool toLoop = true;
    while (toLoop) {
        std::cout << "1. Import from data sets"<< std::endl;
        std::cout << "2. Import from path"<< std::endl;
        std::cout << "Q. Quit :(" << std::endl;
        std::string input; std::cin >> input;
        int inputNum;
        if (input == "Q" || input == "q") break;
        try{
            inputNum = stoi(input);
            //input choosing the datata From the already use dataBase
            if (inputNum == 1) {
                std::cout << "Choose the data set (1-10)"<< std::endl;
                while (true) {
                    std::string dataSet; std::cin >> dataSet;
                    int dataSetNum;
                    try{
                        dataSetNum = stoi(dataSet);
                        if (dataSetNum > 0 && dataSetNum <= 10) {
                            std::string suffix = (dataSetNum < 10 ? "0" : "") + std::to_string(dataSetNum);
                            palletsFile = "../data/Pallets_"+ suffix +".csv";
                            truckFile = "../data/TruckAndPallets_" + suffix +".csv";
                            truckInputPath = truckFile;
                            palletInputPath = palletsFile;
                            if(!parse(palletsFile,truckFile, &truck, pallets)){
                                std::cerr << "incapaz de ler os ficheiros de input" << std::endl;
                            }
                            else {
                               break;
                            }
                        }
                        std::cout << "You need to choose a Number from 1-10" << std::endl;
                    }
                    catch (...){
                        std::cout << "You need to choose a Number from 1-10" << std::endl;
                    }
                }
            }
            else if(inputNum == 2) {
                std::string truckPath; std::string palletPath;
                std::cout << "Write the path(relative or absolute) to the file with the truck file:";
                std::cin >> truckPath; std::cout << std::endl;
                std::cout << "Write the path(relative or absolute) to the file with the pallets file:";
                std::cin >> palletPath;
                truckInputPath = truckFile;
                palletInputPath = palletPath;
                if(!parse(palletPath,truckPath, &truck, pallets)){
                    std::cerr << "incapaz de ler os ficheiros de input" << std::endl;
                }
            }
            else {
                std::cout << "Invalid input";
                continue;
            }
            while (true) {
                std::string algorithmAproachString;
                std::cout << "Choose Algorithm Aproach:"<< std::endl;
                std::cout << "1.Exhaustive (Brute-Force)"<< std::endl;
                std::cout << "2.Exhaustive (Brute-Force) Approach with Backtracking"<< std::endl;
                std::cout << "3.Dynamic Programming Approach"<< std::endl;
                std::cout << "4.Approximation Algorithms (Greedy Approach)"<< std::endl;
                std::cout << "5.Integer Linear Programming Algorithm (ILP)"<< std::endl;
                std::cin >> algorithmAproachString;
                try {
                    int algorithmAproach = std::stoi(algorithmAproachString);

                    if (algorithmAproach > 0 && algorithmAproach < 6) {
                        if (algorithmAproach==1) {
                            auto start = std::chrono::high_resolution_clock::now();
                            unsigned max = knapsackBF(truck,pallets);

                            auto end = std::chrono::high_resolution_clock::now();
                            std::chrono::duration<double> duration = end - start;
                            std::cout << "Max profit: " << max << std::endl <<  "Time execution: " << std::chrono::duration_cast<std::chrono::microseconds>(duration).count()  << " µs" << std::endl;
                            outputFile << "Nº pallets, Time Execution(µs)" << std::endl << pallets.size() << ", " << std::chrono::duration_cast<std::chrono::microseconds>(duration).count() << std::endl;

                        }else if (algorithmAproach==2) {

                            auto start = std::chrono::high_resolution_clock::now();

                            unsigned max = knapsackBT(truck,pallets);

                            auto end = std::chrono::high_resolution_clock::now();
                            std::chrono::duration<double> duration = end - start;
                            std::cout << "Max profit: " << max << std::endl <<  "Time execution: " << std::chrono::duration_cast<std::chrono::microseconds>(duration).count()  << " µs" << std::endl;
                            outputFile << "Nº palletes, Time Execution(µs)" << std::endl << pallets.size() << ", " << std::chrono::duration_cast<std::chrono::microseconds>(duration).count() << std::endl;

                        }
                        else if (algorithmAproach==3) {
                             std::vector<pallet> palletsVector(pallets.begin(), pallets.end());
                             auto start = std::chrono::high_resolution_clock::now();
                             unsigned max = knapsackDP(truck,palletsVector);
                             auto end = std::chrono::high_resolution_clock::now();
                             std::chrono::duration<double> duration = end - start;
                             std::cout << "Max profit: " << max << std::endl <<  "Time execution: " << std::chrono::duration_cast<std::chrono::microseconds>(duration).count()  << " µs" << std::endl;
                            outputFile << "Nº palletes, Time Execution(µs)" << std::endl << pallets.size() << ", " << std::chrono::duration_cast<std::chrono::microseconds>(duration).count() << std::endl;

                         }else if (algorithmAproach==4) {
                             auto start = std::chrono::high_resolution_clock::now();
                             unsigned max = GreedyKnapsack(truck,pallets);
                             auto end = std::chrono::high_resolution_clock::now();
                             std::chrono::duration<double> duration = end - start;
                             std::cout << "Max profit: " << max << std::endl <<  "Time execution: " << std::chrono::duration_cast<std::chrono::microseconds>(duration).count()  << " µs" << std::endl;
                             outputFile << "Nº palletes, Time Execution(µs)" << std::endl << pallets.size() << ", " << std::chrono::duration_cast<std::chrono::microseconds>(duration).count() << std::endl;

                         }else if (algorithmAproach==5) {
                            int error = ilp(truckInputPath, palletInputPath, outputFilePath);
                            if(error){
                                std::cout << "There was an error during the algorithm" << std::endl;
                            }
                         }
                        std::cout << std::left << std::setw(10) << "ID" << std::setw(15) << "Profit" << std::setw(15) << "Weight" << "\n";
                        std::cout << std::string(40, '-') << "\n";  // Divider
                        for (const auto& p : truck.getPallets()) {
                            std::cout << std::left
                                      << std::setw(10) << p.id
                                      << std::setw(15) << p.profit
                                      << std::setw(15) << p.weight << "\n";
                        }
                        std::cout << std::endl << std::endl;
                        truck.reset();
                        pallets.clear();
                    }
                    break;
                }
                catch (...) {
                    std::cout << "Invalid input" << std::endl;
                }
            }
        }
        catch (...) {
            std::cout << "Invalid input" << std::endl;
        }
    }

    outputFile.close();
    return 0;
}

