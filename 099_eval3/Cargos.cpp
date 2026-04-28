#include "Cargos.hpp"

#include <cstdint>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "Ships.hpp"
using namespace std;

CargoList::~CargoList() {
  for (auto& c : v) {
    delete c;
  }
}

CargoList::CargoList(CargoList&& rhs) noexcept : v(move(rhs.v)) {}

CargoList& CargoList::operator=(CargoList&& rhs) noexcept {
  if (this != &rhs) {
    for (auto cargo : v) {
      delete cargo;
    }
    v = move(rhs.v);
  }
  return *this;
}

void CargoList::printCapableShips(const ShipList* ship_list) const {
  for (const auto& c : v) {
    ship_list->printCapableShips(c);
  }
}

void CargoList::printBestShip(ShipList* ship_list) {
  stable_sort(v.begin(), v.end(), [](Cargo* a, Cargo* b) {
    return a->getWeight() > b->getWeight();
  });
  for (const auto& c : v) {
    ship_list->printBestShip(c);
  }
}
