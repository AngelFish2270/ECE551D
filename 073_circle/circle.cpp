#include "circle.hpp"

#include <algorithm>
#include <cmath>

double Circle::intersectionArea(const Circle& otherCircle) {
  double d = p.distanceFrom(otherCircle.p);

  if (d >= r + otherCircle.r) {
    return 0.0;
  }
  if (d <= fabs(r - otherCircle.r)) {
    return M_PI * pow(std::min(r, otherCircle.r), 2);
  }

  double a =
      2 * acos((r * r + d * d - otherCircle.r * otherCircle.r) / (2 * r * d));
  double b = 2 * acos((otherCircle.r * otherCircle.r + d * d - r * r) /
                      (2 * otherCircle.r * d));

  double ans =
      (r * r * (a - sin(a)) + otherCircle.r * otherCircle.r * (b - sin(b))) / 2;
  return ans;
}