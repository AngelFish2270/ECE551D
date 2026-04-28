#include <stdio.h>
#include <stdlib.h>
#include <time.h>

size_t maxSeq(int * array, size_t n);

void run_check(int * array, size_t n, size_t expected_ans) {
  size_t ans = maxSeq(array, n);
  if (ans == expected_ans) {
    return;
  }
  else {
    exit(EXIT_FAILURE);
  }
}

size_t right_answer(int * array, size_t n) {
  size_t ans = 1;
  if (n <= 0) {
    //exit(EXIT_FAILURE);
    return 0;
  }

  if (n == 1) {
    ans = 1;
  }
  else {
    size_t l = 1;
    for (size_t i = 0; i < n - 1; i++) {
      if (array[i] < array[i + 1]) {
        l++;
        if (ans < l) {
          ans = l;
        }
      }
      else {
        l = 1;
      }
    }
  }
  return ans;
}

int main(void) {
  srand(time(NULL));
  //int a[] = {};
  //run_check(a, 0, right_answer(a, 0));
  int b[] = {0};
  run_check(b, 1, right_answer(b, 1));
  int c[] = {1, 1};
  run_check(c, 2, right_answer(c, 2));
  run_check(c, 1, right_answer(c, 1));
  run_check(c, 0, right_answer(c, 0));
  int d[100] = {0};
  run_check(d, 100, right_answer(d, 100));
  for (int x = 0; x < 100; x++) {
    for (int y = 0; y < 100; y++) {
      d[y] = rand() % 200 - 100;
    }
    run_check(d, 100, right_answer(d, 100));
  }
  int e[] = {1, 2, 3, 4, 5, 6, 7, 8, 9, 10};
  run_check(e, 10, right_answer(e, 10));
  int f[] = {1, 1, 2, 3, 4, 1, 1, 2, 3, 4};
  run_check(f, 10, right_answer(f, 10));
  return EXIT_SUCCESS;
}
