#include <stdio.h>
#include <stdlib.h>

#include "rand_story.h"

int main(int argc, char ** argv) {
  if (argc != 2) {  // check the argument
    fprintf(stderr, "error number of arguments");
    exit(EXIT_FAILURE);
  }
  char * template = readTemplate(argv[1]);            // read the template
  char * story = substituteWords(template, NULL, 0);  // change it into story
  printf("%s", story);                                // print the story
  free(story);                                        // free the memory
  return EXIT_SUCCESS;
}
