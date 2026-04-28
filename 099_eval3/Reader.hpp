#ifndef READER_HPP
#define READER_HPP

#include <string>
#include <vector>

#include "Cargos.hpp"
#include "Ships.hpp"

class Reader {
 public:
  ShipList* readShips(const char* filename) const;
  CargoList* readCargos(const char* filename) const;

 private:
  Ship* readShip(const std::string& str) const;
  ContainerShip* makeContainerShip(const std::vector<std::string>& f,
                                   const std::vector<std::string>& t) const;
  TankerShip* makeTankerShip(const std::vector<std::string>& f,
                             const std::vector<std::string>& t) const;
  AnimalsShip* makeAnimalsShip(const std::vector<std::string>& f,
                               const std::vector<std::string>& t) const;
  Cargo* readCargo(const std::string& str) const;

  std::vector<std::string> split(const std::string& str, char c) const;
  uint64_t stoull_check(const std::string& str) const;
  int stoi_check(const std::string& str) const;
};

#endif
