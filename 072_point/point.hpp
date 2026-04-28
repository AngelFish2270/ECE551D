#include <cmath>

class Point {
 private:
  double x;
  double y;

 public:
  Point() : x(0), y(0) {};
  void move(double dx, double dy) {
    x += dx;
    y += dy;
  }
  double distanceFrom(const Point& p) {
    return std::sqrt(std::pow(x - p.x, 2) + std::pow(y - p.y, 2));
  }
};