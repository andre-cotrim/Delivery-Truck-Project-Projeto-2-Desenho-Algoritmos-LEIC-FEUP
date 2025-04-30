#include <iostream>
#include "parse.h"
#include "../data_structures/Truck.h"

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
    palletsFile = "../data/a.csv";
    truckFile = "../data/b.csv";

    std::cout << "Caminho do ficheiro de paletes: " << palletsFile << std::endl;
    std::cout << "Caminho do ficheiro de camiões: " << truckFile << std::endl;

    /*std::cout << "Pallet File:";
    std::cin >> palletsFile;
    std::cout << "Truck File:";
    std::cin >> truckFile;
    palletsFile = "../data/a.csv" + palletsFile;
    truckFile = "../data/b.csv" + truckFile;*/

    Truck truck;
    //trocar ordem dps maybe
    if(!parse(palletsFile,truckFile, &truck)){
        std::cerr << "incapaz de ler os ficheiros de input" << std::endl;
        return 1;
    }

    int algorithmAproach;
    std::cout << "Choose Algorithm Aproach:"<< std::endl;
    std::cout << "1.Exhaustive (Brute-Force) Approach"<< std::endl;
    std::cout << "2.Dynamic Programming Approach"<< std::endl;
    std::cout << "3.Approximation Algorithms (Greedy Approach)"<< std::endl;
    std::cout << "4.Integer Linear Programming Algorithm (ILP)"<< std::endl;
    std::cin >> algorithmAproach;

    //chamar restantes funçoes
    return 0;
}

