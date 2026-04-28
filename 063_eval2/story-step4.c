#include <stdio.h>
#include <stdlib.h>

#include "rand_story.h"

int main(int argc, char ** argv) {
  if (argc == 3) {                                       // check the argument
    catarray_t cats = readCategory(argv[1]);             // read the catagory
    char * template = readTemplate(argv[2]);             // read the template
    char * story = substituteWords(template, &cats, 0);  // change it into story
    printf("%s", story);                                 // print the story
    free(story);                                         // free the memory
    freeCatarray(cats);
  }
  else if (argc == 4 && strcmp(argv[1], "-n") == 0) {
    catarray_t cats = readCategory(argv[2]);             // read the catagory
    char * template = readTemplate(argv[3]);             // read the template
    char * story = substituteWords(template, &cats, 1);  // change it into story
    printf("%s", story);                                 // print the story
    free(story);                                         // free the memory
    freeCatarray(cats);
  }
  else {
    fprintf(stderr, "error number of arguments");
    exit(EXIT_FAILURE);
  }
  return EXIT_SUCCESS;
}
