#include <stdio.h>
#include <stdlib.h>

unsigned power(unsigned x, unsigned y);

void run_check(unsigned x, unsigned y, unsigned expected_ans) {
  unsigned ans = power(x, y);
  if (ans == expected_ans) {
    return;
  }
  else {
    exit(EXIT_FAILURE);
  }
}

unsigned right_answer(unsigned x, unsigned y) {
  unsigned ans = 1;
  if (x == 0 && y == 0) {
    ans = 1;
  }
  else {
    for (int i = 0; i < y; i++) {
      ans *= x;
    }
  }
  return ans;
}

int main(void) {
  unsigned x = 0, y = 0;
  for (x = 0; x < 10; x++) {
    for (y = 0; y < 10; y++) {
      run_check(x, y, right_answer(x, y));
    }
  }
  return EXIT_SUCCESS;
}
