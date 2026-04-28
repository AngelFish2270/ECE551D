#ifndef SHIPS_HPP
#define SHIPS_HPP

#include <cstdint>
#include <map>
#include <set>
#include <string>
#include <utility>
#include <vector>

#include "Cargos.hpp"
#include "avlmultimap11.hpp"

class Ship {
 protected:
  const std::string name;
  const std::string type;
  const std::pair<std::string, std::string> route;
  const uint64_t capacity;
  uint64_t used_capacity;
  std::vector<Cargo*> cargos;

 public:
  Ship(const std::string& n, const std::string& t,
       const std::pair<std::string, std::string> r, uint64_t c);
  virtual ~Ship();

  const std::string& getName() const;
  const std::string& getType() const;
  const std::pair<std::string, std::string>& getRoute() const;
  uint64_t getCapacity() const;
  uint64_t getRemain() const;

  virtual bool isCapable(const Cargo* cargo) const;
  virtual void loadCargo(Cargo* cargo);
  // is carrying:
  //   cargoname(weight)
  // (remain_slots) slots remain
  virtual void printCargos() const;
};

class ContainerShip : public Ship {
 private:
  const unsigned slots;
  unsigned used_slots;
  std::set<std::string> hazardous;

 public:
  ContainerShip(const std::string& n,
                const std::pair<std::string, std::string> r, uint64_t c,
                unsigned s, std::set<std::string> h);
  virtual bool isCapable(const Cargo* cargo) const override;
  virtual void loadCargo(Cargo* cargo) override;
  virtual void printCargos() const override;
};

class TankerShip : public Ship {
 private:
  class Tank {
   public:
    const uint64_t capacity;
    uint64_t used_capacity;
    std::string content;
    Tank(uint64_t c) : capacity(c), used_capacity(0), content("") {}
    uint64_t getRemain() const { return capacity - used_capacity; }
    bool isCapable(const Cargo* cargo) const {
      if (content != "" && content != cargo->getName()) {
        return false;
      }
      return true;
    }
    uint64_t addContent(const std::string& name, uint64_t weight) {
      if (content == "") {
        content = name;
      }
      uint64_t remain = getRemain();
      if (remain >= weight) {
        used_capacity += weight;
        return weight;
      } else {
        used_capacity = capacity;
        return remain;
      }
    }
  };
  const unsigned tanks;
  std::vector<Tank> v;
  const int min_temp;
  const int max_temp;
  const std::set<std::string> hazardous;

 public:
  TankerShip(const std::string& n, const std::pair<std::string, std::string> r,
             uint64_t c, unsigned t, int t1, int t2,
             const std::set<std::string>& h);
  virtual bool isCapable(const Cargo* cargo) const override;
  virtual void loadCargo(Cargo* cargo) override;
  virtual void printCargos() const override;
};

class AnimalsShip : public Ship {
 private:
  const unsigned max_size;
  bool has_roamer;

 public:
  AnimalsShip(const std::string& n, const std::pair<std::string, std::string> r,
              uint64_t c, unsigned s);
  virtual bool isCapable(const Cargo* cargo) const override;
  virtual void loadCargo(Cargo* cargo) override;
  virtual void printCargos() const override;
};

class ShipList {
 private:
  static bool comp(Ship* a, Ship* b) { return a->getName() < b->getName(); }
  std::set<Ship*, decltype(&comp)> v{&comp};
  std::vector<Ship*> v_original;
  AVLMultiMap<uint64_t, Ship*> ship_tree;

 public:
  ShipList() = default;
  ~ShipList();
  ShipList(const ShipList&) = delete;
  ShipList& operator=(const ShipList&) = delete;
  ShipList(ShipList&& rhs) noexcept;
  ShipList& operator=(ShipList&& rhs) noexcept;

  void addShip(Ship* ship);
  void printByRoute();
  void printCapableShips(Cargo* cargo) const;
  void printBestShip(Cargo* cargo);
  void printCargos() const;
};

#endif
