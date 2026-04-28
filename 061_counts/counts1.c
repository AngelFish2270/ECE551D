#include "counts.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

counts_t * createCounts(void) {
  //WRITE ME
  counts_t * counts = malloc(sizeof(*counts));
  counts->count_list = NULL;
  counts->n = 0;
  return counts;
}
void newCount(counts_t * c, const char * name) {
  one_count_t c1;
  if (name == NULL) {
    c1.key = NULL;
  }
  else {
    c1.key = malloc((strlen(name) + 1) * sizeof(*c1.key));
    strcpy(c1.key, name);
  }
  c1.appearance = 1;
  c->count_list = realloc(c->count_list, (c->n + 1) * sizeof(*c->count_list));
  c->count_list[c->n] = c1;
}

void addCount(counts_t * c, const char * name) {
  //WRITE ME
  if (name == NULL) {
    for (size_t i = 0; i < c->n; i++) {
      if (c->count_list[i].key == NULL) {
        c->count_list[i].appearance++;
        return;
      }
    }
    newCount(c, name);
  }
  else {
    for (size_t i = 0; i < c->n; i++) {
      if (strcmp(name, c->count_list[i].key) == 0) {
        c->count_list[i].appearance++;
        return;
      }
    }
    newCount(c, name);
  }
}
void printCounts(counts_t * c, FILE * outFile) {
  //WRITE ME
}

void freeCounts(counts_t * c) {
  //WRITE ME
}
