#ifndef CARGO_HPP
#define CARGO_HPP

#include <cstdint>
#include <set>
#include <string>
#include <vector>

class ShipList;

class Cargo {
 private:
  const std::string name;
  const std::set<std::string> type;
  const std::pair<std::string, std::string> route;
  const uint64_t weight;
  const int min_temp;
  const int max_temp;
  const std::set<std::string> hazardous;
  const bool is_roamer;

 public:
  Cargo(const std::string& n, const std::set<std::string>& t,
        const std::pair<std::string, std::string>& r, uint64_t w, int t1,
        int t2, const std::set<std::string>& h, bool rm)
      : name(n),
        type(t),
        route(r),
        weight(w),
        min_temp(t1),
        max_temp(t2),
        hazardous(h),
        is_roamer(rm) {}

  const std::string& getName() const { return name; }
  const std::set<std::string>& getType() const { return type; }
  const std::pair<std::string, std::string>& getRoute() const { return route; }
  uint64_t getWeight() const { return weight; }
  const int getMinTemp() const { return min_temp; }
  const int getMaxTemp() const { return max_temp; }
  const std::set<std::string>& getHazardous() const { return hazardous; }
  const bool isRoamer() const { return is_roamer; }
};

class CargoList {
 private:
  std::vector<Cargo*> v;

 public:
  CargoList() = default;
  ~CargoList();
  CargoList(const CargoList& rhs) = delete;
  CargoList& operator=(const CargoList& rhs) = delete;
  CargoList(CargoList&& rhs) noexcept;
  CargoList& operator=(CargoList&& rhs) noexcept;

  void addCargo(Cargo* Cargo) { v.push_back(Cargo); }
  void printCapableShips(const ShipList* ship_list) const;
  void printBestShip(ShipList* ship_list);
};
#endif
