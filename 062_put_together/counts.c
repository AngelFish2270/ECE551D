#include "counts.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

counts_t * createCounts(void) {
  //WRITE ME
  counts_t * counts = malloc(sizeof(*counts));
  counts->count_list = NULL;
  counts->n = 0;
  counts->unknown = 0;
  return counts;
}

void newCount(counts_t * c, const char * name) {
  one_count_t c1;
  c1.value = malloc((strlen(name) + 1) * sizeof(*c1.value));
  strcpy(c1.value, name);
  c1.appearance = 1;
  c->count_list = realloc(c->count_list, (c->n + 1) * sizeof(*c->count_list));
  c->count_list[c->n] = c1;
  c->n++;
  return;
}

void addCount(counts_t * c, const char * name) {
  //WRITE ME
  if (name == NULL) {
    c->unknown++;
    return;
  }
  for (size_t i = 0; i < c->n; i++) {
    if (strcmp(name, c->count_list[i].value) == 0) {
      c->count_list[i].appearance++;
      return;
    }
  }
  newCount(c, name);
  return;
}

void printCounts(counts_t * c, FILE * outFile) {
  //WRITE ME
  for (size_t i = 0; i < c->n; i++) {
    char * key = c->count_list[i].value;
    int appearance = c->count_list[i].appearance;
    fprintf(outFile, "%s: %d\n", key, appearance);
  }
  if (c->unknown != 0) {
    fprintf(outFile, "<unknown> : %d\n", c->unknown);
  }
  return;
}

void freeCounts(counts_t * c) {
  //WRITE ME
  for (size_t i = 0; i < c->n; i++) {
    free(c->count_list[i].value);
  }
  free(c->count_list);
  free(c);
  return;
}
