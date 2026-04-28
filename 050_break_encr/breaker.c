#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

int break_key(FILE * f) {
  int frequency[26] = {0};
  int c;
  while ((c = fgetc(f)) != EOF) {
    if (isalpha(c)) {
      frequency[c - 'a']++;
    }
  }
  int * most = frequency;
  for (int * p = frequency; p < frequency + 26; p++) {
    if (*p > *most) {
      most = p;
    }
  }
  int ans = most - (frequency + 4);
  if (ans < 0) {
    ans += 26;
  }
  return ans;
}

int main(int argc, char ** argv) {
  if (argc != 2) {
    fprintf(stderr, "Need 1 argument.");
    return EXIT_FAILURE;
  }
  FILE * f = fopen(argv[1], "r");

  if (f == NULL) {
    perror("Could not open file.");
    return EXIT_FAILURE;
  }
  int ans = break_key(f);
  printf("%d", ans);
  if (fclose(f) != 0) {
    perror("Failed to close the input file.");
  }
  return EXIT_SUCCESS;
}
