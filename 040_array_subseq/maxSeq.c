#include <stdio.h>
#include <stdlib.h>

size_t maxSeq(int * array, size_t n) {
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
