#include "function.h"

int binarySearchForZero(Function<int, int>* f, int low, int high) {
  if (low >= high || high - low == 1) {
    return low;
  }
  if (f->invoke(low) > 0) {
    return low;
  }
  if (f->invoke(high - 1) <= 0) {
    return high - 1;
  }
  int left = low;
  int right = high - 1;
  while (left <= right) {
    int mid = left + (right - left) / 2;
    if (f->invoke(mid) <= 0) {
      left = mid + 1;
    } else {
      right = mid - 1;
    }
  }
  return right;
}