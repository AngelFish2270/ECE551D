#include "point.hpp"

class Circle {
 private:
  Point p;
  const double r;

 public:
  Circle() : p(), r(0) {};
  Circle(Point p, double r) : p(p), r(r) {};
  void move(double dx, double dy) { p.move(dx, dy); }
  double intersectionArea(const Circle& otherCircle);
};