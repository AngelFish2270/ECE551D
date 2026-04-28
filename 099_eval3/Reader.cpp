#include "Reader.hpp"

#include <algorithm>
#include <climits>
#include <cstdint>
#include <fstream>
#include <iostream>
#include <sstream>
#include <string>
#include <vector>

#include "Cargos.hpp"
#include "Ships.hpp"
using namespace std;

// turn input into ships
ShipList* Reader::readShips(const char* filename) const {
  ifstream f(filename);
  if (!f.is_open()) {
    cerr << "File open failed." << endl;
    exit(EXIT_FAILURE);
  }
  string line;
  ShipList* ships = new ShipList();
  while (getline(f, line)) {
    if (!line.empty() && line.back() == '\r') {
      line.pop_back();
    }
    auto ship = readShip(line);
    ships->addShip(ship);
  }
  f.close();
  return ships;
}

// turn input into cargos
CargoList* Reader::readCargos(const char* filename) const {
  ifstream f(filename);
  if (!f.is_open()) {
    cerr << "File open failed." << endl;
    exit(EXIT_FAILURE);
  }
  string line;
  CargoList* cargos = new CargoList();
  while (getline(f, line)) {
    if (!line.empty() && line.back() == '\r') {
      line.pop_back();
    }
    auto cargo = readCargo(line);
    cargos->addCargo(cargo);
  }
  f.close();
  return cargos;
}

// turn input into a ship
// name:type:source:destination:capacity
Ship* Reader::readShip(const string& str) const {
  auto f = split(str, ':');
  if (f.size() != 5) {
    cerr << "Invalid input - too few or much ship fields." << endl;
    exit(EXIT_FAILURE);
  }
  auto t = split(f[1], ',');
  if (t.size() < 2) {
    cerr << "Invalid input - too few ship type info." << endl;
    exit(EXIT_FAILURE);
  }
  const string& type = t[0];
  if (type == "Container") {
    return makeContainerShip(f, t);
  } else if (type == "Tanker") {
    return makeTankerShip(f, t);
  } else if (type == "Animals") {
    return makeAnimalsShip(f, t);
  } else {
    cerr << "Invalid input - ship type." << endl;
    exit(EXIT_FAILURE);
  }
}

// Container,slots,[harzadous]
ContainerShip* Reader::makeContainerShip(const vector<string>& f,
                                         const vector<string>& t) const {
  set<string> h;
  for (size_t i = 2; i < t.size(); i++) {
    h.insert(t[i]);
  }
  return new ContainerShip(f[0], make_pair(f[2], f[3]), stoull_check(f[4]),
                           stoull_check(t[1]), h);
}

// Tanker,min_temp,max_temp,tanks,[harzadous]
TankerShip* Reader::makeTankerShip(const vector<string>& f,
                                   const vector<string>& t) const {
  uint64_t capacity = stoull_check(f[4]);
  unsigned tanks = stoull_check(t[3]);
  if (tanks == 0) {
    cerr << "Invalid input - tanks = 0." << endl;
    exit(EXIT_FAILURE);
  }
  if (capacity % tanks != 0) {
    cerr << "Invalid input - cannot divide tank capacity." << endl;
    exit(EXIT_FAILURE);
  }
  set<string> h;
  for (size_t i = 4; i < t.size(); i++) {
    h.insert(t[i]);
  }
  return new TankerShip(f[0], make_pair(f[2], f[3]), capacity, tanks,
                        stoi_check(t[1]), stoi_check(t[2]), h);
}

// Animals,max_size
AnimalsShip* Reader::makeAnimalsShip(const vector<string>& f,
                                     const vector<string>& t) const {
  return new AnimalsShip(f[0], make_pair(f[2], f[3]), stoull_check(f[4]),
                         stoull_check(t[1]));
}

// turn input into a cargo
// name,source,destination,weight,[properties]
Cargo* Reader::readCargo(const string& str) const {
  auto f = split(str, ',');
  if (f.size() < 5) {
    cerr << "Invalid input - too few cargo fields." << endl;
    exit(EXIT_FAILURE);
  }
  set<string> type;
  int min_temp = INT_MIN;
  bool min_temp_set = false;
  int max_temp = INT_MAX;
  bool max_temp_set = false;
  bool is_roamer = 0;
  set<string> h;
  for (size_t i = 4; i < f.size(); i++) {
    auto kv = split(f[i], '=');
    if (kv.size() > 2) {
      cerr << "Invalid input - too many = in cargo fields." << endl;
      exit(EXIT_FAILURE);
    }
    if (kv[0] == "mintemp") {
      if (min_temp_set) {
        cerr << "Invalid input - cargo min temp appears twice." << endl;
        exit(EXIT_FAILURE);
      }
      if (kv.size() == 2) {
        min_temp = stoi_check(kv[1]);
      }
      min_temp_set = true;
    } else if (kv[0] == "maxtemp") {
      if (max_temp_set) {
        cerr << "Invalid input - cargo max temp appears twice." << endl;
        exit(EXIT_FAILURE);
      }
      if (kv.size() == 2) {
        max_temp = stoi_check(kv[1]);
      }
      max_temp_set = true;
    } else if (kv[0].find("hazardous-") == 0) {
      h.insert(kv[0].substr(10));
    } else if (kv[0] == "roamer") {
      is_roamer = 1;
    } else {
      type.insert(kv[0]);
    }
  }
  return new Cargo(f[0], type, make_pair(f[1], f[2]), stoull_check(f[3]),
                   min_temp, max_temp, h, is_roamer);
}

// split input by specific char
vector<string> Reader::split(const string& str, char c) const {
  istringstream iss(str);
  vector<string> fields;
  string field;
  while (getline(iss, field, c)) {
    fields.push_back(field);
  }
  return fields;
}

// turn str into unsigned int, and check valid or not
uint64_t Reader::stoull_check(const string& str) const {
  size_t pos;
  uint64_t ans = stoull(str, &pos);
  if (pos != str.size()) {
    cerr << "Invalid input - characters in uint." << endl;
    exit(EXIT_FAILURE);
  }
  return ans;
}

// turn str into  int, and check valid or not
int Reader::stoi_check(const string& str) const {
  size_t pos;
  int ans = stoi(str, &pos);
  if (pos != str.size()) {
    cerr << "Invalid input - characters in int." << endl;
    exit(EXIT_FAILURE);
  }
  return ans;
}
