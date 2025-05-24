#include <iostream>
#include "parse.h"
#include "../data_structures/truck.h"
#include "dynamicProg.cpp"
#include "greedy.cpp"
#include "bruteForce.cpp"
#include <chrono>
#include <fstream>
#include "ilp.cpp"
#include <iomanip>

//ver melhor isto depois

// Define a type for function pointers (no args, void return)

int menuMode();
int inputMode();

//modo input
int main(int argc, char* argv[]) {

    if(argc == 1){
        return menuMode();
    }
    else if(argc == 4){ // ./main truckfile palletsfile outputfile
        return inputMode();
    }
    else{
        return 1;
    }
    
}

int inputMode(){
    return 0;
}

int menuMode() {

    std::string palletsFilePath, truckFilePath, outputFilePath;
    outputFilePath = "../output/output.csv";
    std::ofstream outputFile("../output/output.csv");
    
    if (!outputFile.is_open()) {
        std::cerr << "Failed to open output file." << std::endl;
    }

    std::vector<std::string> algorithms = { "Exhaustive (Brute-Force)", 
        "Exhaustive (Brute-Force) Approach with Backtracking", 
        "Dynamic Programming Approach", 
        "Approximation Algorithms (Greedy Unit Approach)",
        "Approximation Algorithms (Greedy Profit Approach)",
        "Approximation Algorithms (Greedy Weight Approach)",
        "Approximation Algorithms (Greedy All Approach)",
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
                        palletsFilePath = "../data/Pallets_"+ suffix +".csv";
                        truckFilePath = "../data/TruckAndPallets_" + suffix +".csv";

                        if(!parse(palletsFilePath,truckFilePath, &truck, pallets)){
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

                    int algorithmAproachInt = std::stoi(algorithmAproachString);

                    unsigned int maxProfit = 0;

                    std::chrono::duration<double> duration;

                    std::chrono::time_point<std::chrono::high_resolution_clock> start;

                    std::chrono::time_point<std::chrono::high_resolution_clock> end;

                    std::string algorithmAproach;

                    if (algorithmAproachInt <= 0 && algorithmAproachInt > algorithms.size()) {
                        throw std::runtime_error("input error");
                    }
                    else{
                        algorithmAproach = algorithms[algorithmAproachInt - 1];
                    }

                    if(algorithmAproachInt < algorithms.size()) {

                        std::cout << algorithmAproach << std::endl;
                        outputFile << algorithmAproach << std::endl;

                        if (algorithmAproach == "Exhaustive (Brute-Force)") {
                            start = std::chrono::high_resolution_clock::now();
                            maxProfit = knapsackBF(truck,pallets);
                            end = std::chrono::high_resolution_clock::now();

                        }else if (algorithmAproach == "Exhaustive (Brute-Force) Approach with Backtracking") {
                            start = std::chrono::high_resolution_clock::now();
                            maxProfit = knapsackBT(truck,pallets);
                            end = std::chrono::high_resolution_clock::now();
                        }
                        else if (algorithmAproach == "Dynamic Programming Approach") {
                            std::vector<pallet> palletsVector(pallets.begin(), pallets.end());
                            start = std::chrono::high_resolution_clock::now();
                            maxProfit = knapsackDP(truck, palletsVector);
                            end = std::chrono::high_resolution_clock::now();

                        }else if (algorithmAproach == "Approximation Algorithms (Greedy Unit Approach)") {
                            start = std::chrono::high_resolution_clock::now();
                            maxProfit = KnapsackGDUnit(truck,pallets);
                            end = std::chrono::high_resolution_clock::now();
                        }else if (algorithmAproach == "Approximation Algorithms (Greedy Profit Approach)") {
                            start = std::chrono::high_resolution_clock::now();
                            maxProfit = KnapsackGDProfit(truck,pallets);
                            end = std::chrono::high_resolution_clock::now();
                        }
                        else if (algorithmAproach == "Approximation Algorithms (Greedy Weight Approach)") {
                            start = std::chrono::high_resolution_clock::now();
                            maxProfit = KnapsackGDWeight(truck,pallets);
                            end = std::chrono::high_resolution_clock::now();
                        }else if (algorithmAproach == "Approximation Algorithms (Greedy All Approach)") {
                            start = std::chrono::high_resolution_clock::now();
                            maxProfit = KnapsackGDAll(truck,pallets);
                            end = std::chrono::high_resolution_clock::now();
                        }

                        duration = end - start;
                        std::cout << "Max profit: " << maxProfit << std::endl <<  "Time execution: " << std::chrono::duration_cast<std::chrono::microseconds>(duration).count()  << " µs" << std::endl;
                        outputFile << "Max profit, Time Execution(µs)" << std::endl << maxProfit << ", " << std::chrono::duration_cast<std::chrono::microseconds>(duration).count() << std::endl;
                        std::cout << std::left << std::setw(10) << "ID" << std::setw(10) << "Profit" << "Weight" << "\n";
                        outputFile << "ID, Profit, Weight" << "\n";
                        std::cout << std::string(30, '-') << "\n";  // Divider

                        for (const auto& p : truck.getPallets()) {
                            std::cout << std::left
                                        << std::setw(10) << p.id
                                        << std::setw(10) << p.profit
                                        << p.weight << "\n";
                            outputFile << p.id
                                        << ", " << p.profit
                                        << ", " << p.weight << "\n";
                        }

                        std::cout << std::endl;
                        outputFile << std::endl;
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
