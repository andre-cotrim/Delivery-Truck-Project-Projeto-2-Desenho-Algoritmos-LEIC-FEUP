#include <iostream>
#include "parse.cpp"
#include "../data_structures/Truck.h"
using namespace std;


void erromensage() {
    std::cerr << "Uso incorreto. O formato correto é:\n";
    std::cerr << "./main batch <numero do tipo> <arquivo_vertices> <arquivo_arestas> <input-file> \n";
    std::cerr << "Os ficheiros tem de esta na pasta data\nTipos:\n 1-independent\n 2-restricted\n 3-environment-friendly\n";
    std::cerr << "Ou\n./main input para input mode\n";
}//ver melhor isto depois


int main(int argc, char* argv[]) {

  if (argc != 3) {
        erromensage();
        return  1;
  }

  //meter no read.me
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
}

