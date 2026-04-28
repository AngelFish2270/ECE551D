#include "Ships.hpp"

#include <algorithm>
#include <climits>
#include <cstdint>
#include <exception>
#include <fstream>
#include <iostream>
#include <map>
#include <set>
#include <stdexcept>
#include <string>
#include <utility>
#include <vector>

#include "Cargos.hpp"
#include "avlmultimap11.hpp"
using namespace std;

Ship::Ship(const string& n, const string& t, const pair<string, string> r,
           uint64_t c)
    : name(n), type(t), route(r), capacity(c), used_capacity(0) {}
Ship::~Ship() = default;

const string& Ship::getName() const { return name; }
const string& Ship::getType() const { return type; }
const pair<string, string>& Ship::getRoute() const { return route; }
uint64_t Ship::getCapacity() const { return capacity; }
uint64_t Ship::getRemain() const { return capacity - used_capacity; }

bool Ship::isCapable(const Cargo* cargo) const {
  if (route != cargo->getRoute()) {
    return false;
  }
  if (capacity - used_capacity < cargo->getWeight()) {
    return false;
  }
  return true;
}

void Ship::loadCargo(Cargo* cargo) {
  cargos.push_back(cargo);
  used_capacity += cargo->getWeight();
}

// The [ship type] Ship [ship name] ([used capacity]/[total capacity])
// is carrying:
//   cargoname(weight)
// (remain_slots) slots remain
void Ship::printCargos() const {
  cout << "The " << type << " Ship " << name << "(" << used_capacity << "/"
       << capacity << ") is carrying :" << endl;
  for (const auto& cargo : cargos) {
    cout << "  " << cargo->getName() << "(" << cargo->getWeight() << ")"
         << endl;
  }
}

ContainerShip::ContainerShip(const string& n, const pair<string, string> r,
                             uint64_t c, unsigned s, set<string> h)
    : Ship(n, "Container", r, c), slots(s), used_slots(0), hazardous(h) {}

bool ContainerShip::isCapable(const Cargo* cargo) const {
  if (!Ship::isCapable(cargo)) {
    return false;
  }
  if (!cargo->getType().count("container")) {
    return false;
  }
  if (!includes(hazardous.begin(), hazardous.end(),
                cargo->getHazardous().begin(), cargo->getHazardous().end())) {
    return false;
  }
  if (slots - used_slots < 1) {
    return false;
  }
  return true;
}

void ContainerShip::loadCargo(Cargo* cargo) {
  Ship::loadCargo(cargo);
  used_slots++;
}

void ContainerShip::printCargos() const {
  Ship::printCargos();
  cout << "  (" << slots - used_slots << ") slots remain" << endl;
}

TankerShip::TankerShip(const string& n, const pair<string, string> r,
                       uint64_t c, unsigned t, int t1, int t2,
                       const set<string>& h)
    : Ship(n, "Tanker", r, c),
      tanks(t),
      v(t, Tank(c / t)),
      min_temp(t1),
      max_temp(t2),
      hazardous(h) {}

bool TankerShip::isCapable(const Cargo* cargo) const {
  if (!Ship::isCapable(cargo)) {
    return false;
  }
  if (!cargo->getType().count("liquid") && !cargo->getType().count("gas")) {
    return false;
  }
  if (!includes(hazardous.begin(), hazardous.end(),
                cargo->getHazardous().begin(), cargo->getHazardous().end())) {
    return false;
  }
  if (min_temp > max_temp || cargo->getMinTemp() > cargo->getMaxTemp()) {
    return false;
  }
  if (min_temp > cargo->getMaxTemp() || max_temp < cargo->getMinTemp()) {
    return false;
  }
  uint64_t usable = 0;
  for (const auto& tank : v) {
    if (tank.isCapable(cargo)) {
      usable += tank.getRemain();
    }
  }
  if (usable < cargo->getWeight()) {
    return false;
  }
  return true;
}

void TankerShip::loadCargo(Cargo* cargo) {
  Ship::loadCargo(cargo);
  uint64_t weight = cargo->getWeight();
  for (auto& tank : v) {
    if (tank.isCapable(cargo)) {
      weight -= tank.addContent(cargo->getName(), weight);
      if (weight == 0) {
        return;
      }
    }
  }
}

void TankerShip::printCargos() const {
  Ship::printCargos();
  unsigned used_tanks = 0;
  for (const auto& tank : v) {
    if (tank.content != "") {
      used_tanks++;
    }
  }
  cout << "  " << used_tanks << " / " << tanks << " tanks used" << endl;
}

AnimalsShip::AnimalsShip(const string& n, const pair<string, string> r,
                         uint64_t c, unsigned s)
    : Ship(n, "Animals", r, c), max_size(s), has_roamer(0) {}

bool AnimalsShip::isCapable(const Cargo* cargo) const {
  if (!Ship::isCapable(cargo)) {
    return false;
  }
  if (cargo->getType().count("liquid") || cargo->getType().count("gas")) {
    return false;
  }
  if (cargo->getType().count("animal")) {
    if (cargo->isRoamer()) {
      if (has_roamer) {
        return false;
      }
    }
  } else {
    if (max_size < cargo->getWeight()) {
      return false;
    }
    if (!cargo->getHazardous().empty()) {
      return false;
    }
  }
  return true;
}

void AnimalsShip::loadCargo(Cargo* cargo) {
  Ship::loadCargo(cargo);
  if (cargo->isRoamer()) {
    has_roamer = true;
  }
}

void AnimalsShip::printCargos() const {
  Ship::printCargos();
  if (has_roamer) {
    cout << "  has a roamer" << endl;
  } else {
    cout << "  does not have a roamer" << endl;
  }
}

ShipList::~ShipList() {
  for (auto& ship : v) {
    delete ship;
  }
}

ShipList::ShipList(ShipList&& rhs) noexcept
    : v(move(rhs.v)),
      v_original(move(rhs.v_original)),
      ship_tree(move(rhs.ship_tree)) {}

ShipList& ShipList::operator=(ShipList&& rhs) noexcept {
  if (this != &rhs) {
    for (auto ship : v_original) {
      delete ship;
    }
    v = move(rhs.v);
    v_original = move(rhs.v_original);
    ship_tree = move(rhs.ship_tree);
  }
  return *this;
}

void ShipList::addShip(Ship* ship) {
  auto ret = v.insert(ship);
  if (!ret.second) {
    cerr << "Ship already exist" << endl;
    exit(EXIT_FAILURE);
  }
  v_original.push_back(ship);
  ship_tree.add(ship->getRemain(), ship);
}

// ([source] -> [destination]) has total capacity [capacity]
void ShipList::printByRoute() {
  // read data by route into a map (auto sorted)
  map<pair<string, string>, uint64_t> route_list;
  for (const auto& ship : v) {
    route_list[ship->getRoute()] += ship->getCapacity();
  }
  // print route and capacity
  for (const auto& r_c : route_list) {
    cout << "(" << r_c.first.first << " -> " << r_c.first.second
         << ") has total capacity " << r_c.second << endl;
  }
}

// print and load cargo
// (number) ships can carry the (cargo name) from (source) to (destination)
//   (shipname)
//   **Loading the cargo onto The Majestic Dreadnought**
// No ships can carry the (cargo name) from (source) to (destination)
void ShipList::printCapableShips(Cargo* cargo) const {
  vector<Ship*> ans;
  for (const auto& ship : v) {
    if (ship->isCapable(cargo)) {
      ans.push_back(ship);
    }
  }
  if (ans.size() == 0) {
    cout << "No ships can carry the " << cargo->getName() << " from "
         << cargo->getRoute().first << " to " << cargo->getRoute().second
         << endl;
    return;
  }
  cout << ans.size() << " ships can carry the " << cargo->getName() << " from "
       << cargo->getRoute().first << " to " << cargo->getRoute().second << endl;
  for (const auto& ship : ans) {
    cout << "  " << ship->getName() << endl;
  }
  cout << "  **Loading the cargo onto " << ans[0]->getName() << "**" << endl;
  ans[0]->loadCargo(cargo);
}

// Loading [cargo name] onto [ship name] from [source] to [destination]
// [remain capacity] capacity remains
void ShipList::printBestShip(Cargo* cargo) {
  auto canLoadCargo = [cargo](Ship* ship) -> bool {
    return ship->isCapable(cargo);
  };
  auto ans = ship_tree.findSmallestMatch(cargo->getWeight(), canLoadCargo);
  if (ans == nullptr) {
    cout << "No ships can carry the " << cargo->getName() << " from "
         << cargo->getRoute().first << " to " << cargo->getRoute().second
         << endl;
    return;
  }
  ship_tree.remove(ans->getRemain(), ans);
  ans->loadCargo(cargo);
  ship_tree.add(ans->getRemain(), ans);
  cout << "Loading " << cargo->getName() << " onto " << ans->getName()
       << " from " << cargo->getRoute().first << " to "
       << cargo->getRoute().second << " " << ans->getRemain()
       << " capacity remains" << endl;
}

// ---Done Loading---Here are the ships---
void ShipList::printCargos() const {
  cout << "---Done Loading---Here are the ships---" << endl;
  for (const auto& ship : v_original) {
    ship->printCargos();
  }
}
