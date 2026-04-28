#include "Cargos.hpp"
#include "Reader.hpp"
#include "Ships.hpp"

int main(int argc, char** argv) {
  if (argc != 3) {
    std::cerr << "Wrong argument number" << std::endl;
    exit(EXIT_FAILURE);
  }
  Reader r;
  ShipList* ships = r.readShips(argv[1]);
  CargoList* cargos = r.readCargos(argv[2]);
  cargos->printCapableShips(ships);
  ships->printCargos();
  delete ships;
  delete cargos;
  return EXIT_SUCCESS;
}
