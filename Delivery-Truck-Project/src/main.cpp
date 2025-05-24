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

//ver melhor isto depois

// Define a type for function pointers (no args, void return)

//modo input
int main(int argc, char* argv[]) {

    std::string palletsFilePath, truckFilePath, outputFilePath;
    outputFilePath = "../output/output.csv";
    std::ofstream outputFile("../output/output.csv");
    
    if (!outputFile.is_open()) {
        std::cerr << "Failed to open output file." << std::endl;
    }

    std::vector<std::string> algorithms = { "Exhaustive (Brute-Force)", 
        "Exhaustive (Brute-Force) Approach with Backtracking", 
        "Dynamic Programming Approach", 
        "Approximation Algorithms (Greedy Approach)", 
        "Integer Linear Programming Algorithm (ILP)"};

    
    Truck truck = Truck();
    std::list<pallet> pallets;

    bool reset;
    bool quit = false;

    while (!quit) {
        std::cout << "1. Import from data sets"<< std::endl;
        std::cout << "2. Import from path"<< std::endl;
        std::cout << "q. Quit" << std::endl;
        std::string input; 
        std::cin >> input;
        int inputNum;

        reset = false;

        if (input == "Q" || input == "q") {
            quit = true;
            continue;
        };

        try{
            inputNum = stoi(input);
            //input choosing the datata From the already use dataBase
            if (inputNum == 1) {
                std::cout << "Choose the data set (1-10)"<< std::endl;
                std::cout << "r. reset" << std::endl;

                while (!reset) {
                    std::string dataSet; 
                    std::cin >> dataSet;

                    if(dataSet == "r" || dataSet == "R"){
                        reset = true;
                        continue;
                    }

                    int dataSetNum;
                    try{

                        dataSetNum = stoi(dataSet);

                        if(dataSetNum < 0 || dataSetNum > 10){
                            throw std::runtime_error("input error");
                        }

                        std::string suffix = (dataSetNum < 10 ? "0" : "") + std::to_string(dataSetNum);
                        std::string palletsFile = "../data/Pallets_"+ suffix +".csv";
                        std::string truckFile = "../data/TruckAndPallets_" + suffix +".csv";
                        truckFilePath = truckFile;
                        palletsFilePath = palletsFile;
                        if(!parse(palletsFile,truckFile, &truck, pallets)){
                            std::cerr << "Incapable of reading the input files" << std::endl;
                        }
                        else {
                            break;
                        }
                        
                    }
                    catch (...){
                        std::cout << "You need to choose a Number from 1-10" << std::endl;
                    }
                }
            }
            else if(inputNum == 2) {

                std::cout << "Write the path(relative or absolute) to the file with the truck file:" << std::endl;
                std::cout << "r. reset" << std::endl;
                std::cin >> truckFilePath;
                if(truckFilePath == "r" || truckFilePath == "R"){
                    reset = true;
                    continue;
                }
                std::cout << "Write the path(relative or absolute) to the file with the pallets file:" << std::endl;
                std::cout << "r. reset" << std::endl;
                std::cin >> palletsFilePath;
                if(palletsFilePath == "r" || palletsFilePath == "R"){
                    reset = true;
                    continue;
                }

                if(!parse(palletsFilePath,truckFilePath, &truck, pallets)){
                    std::cerr << "Incapable of reading the input files" << std::endl;
                }
            }
            else {
                std::cout << "Invalid input" << std::endl;
                continue;
            }
            while (!reset) {

                std::string algorithmAproachString;
                std::cout << "Choose Algorithm Aproach:"<< std::endl;

                for(int i = 0; i < algorithms.size(); i++){
                    std::cout << i + 1 << '.' << algorithms[i] << std::endl;
                }

                std::cout << "r. reset" << std::endl;

                // std::cout << "1.Exhaustive (Brute-Force)"<< std::endl;
                // std::cout << "2.Exhaustive (Brute-Force) Approach with Backtracking"<< std::endl;
                // std::cout << "3.Dynamic Programming Approach"<< std::endl;
                // std::cout << "4.Approximation Algorithms (Greedy Approach)"<< std::endl;
                // std::cout << "5.Integer Linear Programming Algorithm (ILP)"<< std::endl;
                std::cin >> algorithmAproachString;

                try {

                    if(algorithmAproachString == "r" || algorithmAproachString == "R"){
                        reset = true;
                        continue;
                    }

                    int algorithmAproach = std::stoi(algorithmAproachString);

                    unsigned int maxProfit = 0;

                    std::chrono::duration<double> duration;

                    std::chrono::time_point<std::chrono::high_resolution_clock> start;

                    std::chrono::time_point<std::chrono::high_resolution_clock> end;

                    if (algorithmAproach <= 0 && algorithmAproach >= algorithms.size()) {
                        throw std::runtime_error("input error");
                    }

                    else if(algorithmAproach < algorithms.size()) {

                        std::cout << algorithms[algorithmAproach - 1] << std::endl;

                        if (algorithmAproach==1) {
                            start = std::chrono::high_resolution_clock::now();
                            maxProfit = knapsackBF(truck,pallets);
                            end = std::chrono::high_resolution_clock::now();

                        }else if (algorithmAproach==2) {
                            start = std::chrono::high_resolution_clock::now();
                            maxProfit = knapsackBT(truck,pallets);
                            end = std::chrono::high_resolution_clock::now();
                        }
                        else if (algorithmAproach==3) {
                            std::vector<pallet> palletsVector(pallets.begin(), pallets.end());
                            start = std::chrono::high_resolution_clock::now();
                            maxProfit = knapsackDP(truck, palletsVector);
                            end = std::chrono::high_resolution_clock::now();

                        }else if (algorithmAproach==4) {
                            start = std::chrono::high_resolution_clock::now();
                            maxProfit = GreedyKnapsack(truck,pallets);
                            end = std::chrono::high_resolution_clock::now();
                        }

                        duration = end - start;
                        std::cout << "Max profit: " << maxProfit << std::endl <<  "Time execution: " << std::chrono::duration_cast<std::chrono::microseconds>(duration).count()  << " µs" << std::endl;
                        outputFile << "Max profit, Time Execution(µs)" << std::endl << maxProfit << ", " << std::chrono::duration_cast<std::chrono::microseconds>(duration).count() << std::endl;
                        std::cout << std::left << std::setw(10) << "ID" << std::setw(15) << "Profit" << std::setw(15) << "Weight" << "\n";
                        outputFile << std::left << std::setw(10) << "ID" << std::setw(15) << "Profit" << std::setw(15) << "Weight" << "\n";
                        std::cout << std::string(40, '-') << "\n";  // Divider
                        outputFile << std::string(40, '-') << "\n";

                        for (const auto& p : truck.getPallets()) {
                            std::cout << std::left
                                        << std::setw(10) << p.id
                                        << std::setw(15) << p.profit
                                        << std::setw(15) << p.weight << "\n";
                            outputFile << std::left
                                        << std::setw(10) << p.id
                                        << std::setw(15) << p.profit
                                        << std::setw(15) << p.weight << "\n";
                        }

                        std::cout << std::endl << std::endl;
                        outputFile << std::endl << std::endl;
                        truck.reset();
                        pallets.clear();
                    }
                    else { // algorithmic approach == algorithms.size()
                        int error = ilp(truckFilePath, palletsFilePath, outputFilePath);
                        if(error){
                            std::cout << "Invalid input" << std::endl;
                        }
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

