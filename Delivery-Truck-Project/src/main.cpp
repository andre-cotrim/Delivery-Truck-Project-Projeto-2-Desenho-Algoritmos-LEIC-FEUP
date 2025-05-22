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

void erromensage() {
    std::cerr << "Uso incorreto. O formato correto é:\n";
    std::cerr << "./main batch <numero do tipo> <arquivo_vertices> <arquivo_arestas> <input-file> \n";
    std::cerr << "Os ficheiros tem de esta na pasta data\nTipos:\n 1-independent\n 2-restricted\n 3-environment-friendly\n";
    std::cerr << "Ou\n./main input para input mode\n";
}//ver melhor isto depois


/* modo batch, acho que não e preciso
int main(int argc, char* argv[]) {

  if (argc != 3) {
        erromensage();
        return  1;
  }

  string palletsFile,truckFile;
  palletsFile = "../data/" + string(argv[1]);
  truckFile = "../data/" + string(argv[2]);

  Truck truck;
  //trocar ordem dps maybe
  if(!parse(palletsFile,truckFile,&truck)){
    cerr << "incapaz de ler os ficheiros de input" << endl;
    return 1;
  }
  //chamar restantes funçoes
  return 0;
}*/

//modo input
int main(int argc, char* argv[]) {

    std::string palletsFile,truckFile;
    //ALTERAR PARA VOCES
    palletsFile = "../data/Pallets_05.csv";
    truckFile = "../data/TruckAndPallets_05.csv";
    /*std::cout << "Pallet File:";
    std::cin >> palletsFile;
    std::cout << "Truck File:";
    std::cin >> truckFile;
    palletsFile = "../data/a.csv" + palletsFile;
    truckFile = "../data/b.csv" + truckFile;*/

    Truck truck = Truck();
    std::list<pallet> pallets;
    //trocar ordem dps maybe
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

      }else if (algorithmAproach==5) {
        int error = ilp(truckFile, palletsFile, outputFile);
        std::cout << error << std::endl;
      }
      else if (algorithmAproach==6){

      }

    outputFile.close();
    return 0;
}

