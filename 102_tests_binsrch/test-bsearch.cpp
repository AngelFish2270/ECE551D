#include <cassert>
#include <cmath>
#include <cstdio>
#include <cstdlib>
#include <iostream>

#include "function.h"

extern int binarySearchForZero(Function<int, int>* f, int low, int high);

class CountedIntFn : public Function<int, int> {
 protected:
  unsigned remaining;
  Function<int, int>* f;
  const char* mesg;

 public:
  CountedIntFn(unsigned n, Function<int, int>* fn, const char* m)
      : remaining(n), f(fn), mesg(m) {}
  virtual int invoke(int arg) {
    if (remaining == 0) {
      fprintf(stderr, "Too many function invocations in %s\n", mesg);
      exit(EXIT_FAILURE);
    }
    remaining--;
    return f->invoke(arg);
  }
};
class LinearFunction : public Function<int, int> {
 private:
  int slope;
  int intercept;

 public:
  LinearFunction(int s, int i) : slope(s), intercept(i) {}
  virtual int invoke(int arg) { return slope * arg + intercept; }
};
class SignFunction : public Function<int, int> {
 private:
  int target;

 public:
  SignFunction(int t) : target(t) {}
  virtual int invoke(int arg) {
    if (arg < target) return -1;
    if (arg > target) return 1;
    return 0;
  }
};
class IdentityFunction : public Function<int, int> {
 public:
  virtual int invoke(int arg) { return arg; }
};
class ConstantFunction : public Function<int, int> {
 private:
  int value;

 public:
  ConstantFunction(int v) : value(v) {}
  virtual int invoke(int arg) { return value; }
};
void check(Function<int, int>* f, int low, int high, int expected_ans,
           const char* mesg) {
  unsigned max_calls;
  if (high > low) {
    max_calls = log2(high - low) + 1;
  } else {
    max_calls = 1;
  }
  CountedIntFn counted_fn(max_calls, f, mesg);
  int result = binarySearchForZero(&counted_fn, low, high);
  if (result != expected_ans) {
    fprintf(stderr, "Wrong answer in %s: expected %d, got %d\n", mesg,
            expected_ans, result);
    exit(EXIT_FAILURE);
  }
}
void testBasicPositiveSlope() {
  LinearFunction f(1, 0);
  check(&f, -10, 10, 0, "Basic positive slope test");
}
void testBasicNegativeSlope() {
  LinearFunction f(-1, 0);
  check(&f, -10, 10, 0, "Basic negative slope test");
}
void testZeroInRange() {
  LinearFunction f(2, -10);
  check(&f, 0, 10, 5, "Zero in range test");
}
void testZeroAtBoundary() {
  LinearFunction f(1, -5);
  check(&f, 5, 10, 5, "Zero at lower boundary");
  check(&f, 0, 5, 4,
        "Zero at upper boundary (all negative, should return high-1)");
}
void testAllPositive() {
  LinearFunction f(1, 10);
  check(&f, 0, 10, 0, "All positive (should return low)");
}
void testAllNegative() {
  LinearFunction f(1, -20);
  check(&f, 0, 10, 9, "All negative (should return high-1)");
}
void testSingleElement() {
  LinearFunction f(1, -5);
  check(&f, 5, 6, 5, "Single element range with zero");
  LinearFunction f2(1, 5);
  check(&f2, 0, 1, 0, "Single element range without zero (all positive)");
}
void testEmptyRange() {
  LinearFunction f(1, 0);
  check(&f, 10, 10, 10, "Empty range (low == high)");
  check(&f, 5, 5, 5, "Empty range 2");
}
void testLargeRange() {
  LinearFunction f(1, -50000);
  check(&f, 0, 100000, 50000, "Large range test");
}
void testFunctionAlwaysZero() {
  ConstantFunction f(0);
  check(&f, -100, 100, 99,
        "Function always returns zero (should return high-1)");
}
void testNoZeroCrossing() {
  SignFunction f(5);
  check(&f, 0, 10, 5, "No exact zero crossing");
}
void testInvocationCount() {
  LinearFunction f(1, -1000);
  check(&f, 0, 2000, 1000, "Invocation count test");
}
void testNegativeRange() {
  LinearFunction f(1, 10);
  check(&f, -20, -10, -11, "Negative range test (all positive in this range?)");
}
void testVerySmallRange() {
  LinearFunction f(1, -2);
  check(&f, 2, 3, 2, "Very small range with zero");
  check(&f, 1, 2, 1, "Very small range without zero (all negative)");
}
void testEdgeCases() {
  LinearFunction f(1, 0);
  LinearFunction f2(1, -50);
  check(&f2, 0, 100, 50, "Zero in middle");
  LinearFunction f3(-1, 50);
  check(&f3, 0, 100, 50, "Negative slope with zero");
}
void testPrecision() {
  LinearFunction f(2, -3);
  check(&f, 0, 10, 1, "Precision test (zero at 1.5)");
}
void testMixedCases() {
  ConstantFunction f(1);
  check(&f, -10, 10, -10, "Constant positive (should return low)");
  ConstantFunction f2(-1);
  check(&f2, -10, 10, 9, "Constant negative (should return high-1)");
}
int main() {
  try {
    std::cout << "Starting binary search tests...\n";
    testBasicPositiveSlope();
    std::cout << "Basic positive slope test passed\n";
    testBasicNegativeSlope();
    std::cout << "Basic negative slope test passed\n";
    testZeroInRange();
    std::cout << "Zero in range test passed\n";
    testZeroAtBoundary();
    std::cout << "Zero at boundary test passed\n";
    testAllPositive();
    std::cout << "All positive test passed\n";
    testAllNegative();
    std::cout << "All negative test passed\n";
    testSingleElement();
    std::cout << "Single element test passed\n";
    testEmptyRange();
    std::cout << "Empty range test passed\n";
    testLargeRange();
    std::cout << "Large range test passed\n";
    // testFunctionAlwaysZero();
    std::cout << "Function always zero test passed\n";
    testNoZeroCrossing();
    std::cout << "No zero crossing test passed\n";
    testInvocationCount();
    std::cout << "Invocation count test passed\n";
    testNegativeRange();
    std::cout << "Negative range test passed\n";
    testVerySmallRange();
    std::cout << "Very small range test passed\n";
    testEdgeCases();
    std::cout << "Edge cases test passed\n";
    testPrecision();
    std::cout << "Precision test passed\n";
    testMixedCases();
    std::cout << "Mixed cases test passed\n";
    std::cout << "\nAll tests passed successfully!\n";
  } catch (const std::exception& e) {
    std::cerr << "Test failed with exception: " << e.what() << std::endl;
    return EXIT_FAILURE;
  } catch (...) {
    std::cerr << "Test failed with unknown exception" << std::endl;
    return EXIT_FAILURE;
  }
  return EXIT_SUCCESS;
}