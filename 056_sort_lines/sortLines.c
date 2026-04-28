#include <stdio.h>
#include <stdlib.h>
#include <string.h>

//This function is used to figure out the ordering of the strings
//in qsort. You do not need to modify it.
int stringOrder(const void * vp1, const void * vp2) {
  const char * const * p1 = vp1;
  const char * const * p2 = vp2;
  return strcmp(*p1, *p2);
}
//This function will sort data (whose length is count).
void sortData(char ** data, size_t count) {
  qsort(data, count, sizeof(char *), stringOrder);
}

void sortFile(FILE * f) {
  char ** lines = NULL;
  size_t line_num = 0;
  char * line = NULL;
  size_t linecap = 0;
  ssize_t line_len = 0;
  while ((line_len = getline(&line, &linecap, f)) >= 0) {
    lines = realloc(lines, (line_num + 1) * sizeof(*lines));
    if (lines == NULL) {
      fprintf(stderr, "realloc failed");
      exit(EXIT_FAILURE);
    }
    lines[line_num] = line;
    line = NULL;
    line_num++;
  }
  free(line);

  sortData(lines, line_num);
  for (size_t i = 0; i < line_num; i++) {
    printf("%s", lines[i]);
    free(lines[i]);
  }
  free(lines);
}

int main(int argc, char ** argv) {
  //WRITE YOUR CODE HERE!
  if (argc == 1) {
    sortFile(stdin);
  }
  else {
    for (int i = 1; i < argc; i++) {
      FILE * f = fopen(argv[i], "r");
      if (f == NULL) {
        perror("file open failed");
        return EXIT_FAILURE;
      }
      sortFile(f);
      if (fclose(f) != 0) {
        perror("file close failed");
        return EXIT_FAILURE;
      }
    }
  }
  return EXIT_SUCCESS;
}
