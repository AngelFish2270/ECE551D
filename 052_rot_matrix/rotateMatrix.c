#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

char ** read_file(FILE * f) {
  char ** arr = malloc(10 * sizeof(*arr));
  int i = 0;

  char * line = NULL;
  size_t cap = 0;
  ssize_t len = 0;
  while ((len = getline(&line, &cap, f)) >= 0) {
    if (line[len - 1] == '\n') {
      line[len - 1] = '\0';
      len--;
    }
    if (len != 10) {
      fprintf(stderr, "Line too long or too short");
      exit(EXIT_FAILURE);
    }
    arr[i] = line;
    line = NULL;
    i++;
  }
  free(line);
  if (i != 10) {
    fprintf(stderr, "Too few or many lines.");
    exit(EXIT_FAILURE);
  }
  return arr;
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

  char ** arr = read_file(f);
  char arr1[10][10];
  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      arr1[j][9 - i] = arr[i][j];
    }
  }

  for (int i = 0; i < 10; i++) {
    for (int j = 0; j < 10; j++) {
      printf("%c", arr1[i][j]);
    }
    printf("\n");
  }

  for (int i = 0; i < 10; i++) {
    free(arr[i]);
  }
  free(arr);
  if (fclose(f) != 0) {
    perror("Failed to close the input file.");
  }
  return EXIT_SUCCESS;
}
