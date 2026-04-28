#include "Reader.hpp"
#include "Ships.hpp"

int main(int argc, char** argv) {
  if (argc != 2) {
    std::cerr << "Wrong argument number" << std::endl;
    exit(EXIT_FAILURE);
  }
  Reader r;
  ShipList* ships = r.readShips(argv[1]);
  ships->printByRoute();
  delete ships;
  return EXIT_SUCCESS;
}