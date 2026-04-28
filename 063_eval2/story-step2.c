#include <stdio.h>
#include <stdlib.h>

#include "rand_story.h"

int main(int argc, char ** argv) {
  if (argc != 2) {  // check the argument
    fprintf(stderr, "error number of arguments");
    exit(EXIT_FAILURE);
  }
  catarray_t cats = readCategory(argv[1]);  // read the category
  printWords(&cats);                        // print it
  freeCatarray(cats);                       // free the memory
  return EXIT_SUCCESS;
}
