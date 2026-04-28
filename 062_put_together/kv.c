#include "kv.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

kvarray_t * readKVs(const char * fname) {
  //WRITE ME
  FILE * f = fopen(fname, "r");
  if (f == NULL) {
    perror("file open failed");
    exit(EXIT_FAILURE);
  }

  kvarray_t * kvs = malloc(sizeof(*kvs));
  kvs->kv_list = NULL;
  kvs->n = 0;

  char * line = NULL;
  size_t linecap = 0;
  ssize_t len = 0;
  while ((len = getline(&line, &linecap, f)) >= 0) {
    //kvpair_t * kv = malloc(sizeof(*kv));
    if (line[len - 1] == '\n') {
      line[len - 1] = '\0';
    }
    kvpair_t kv;
    kv.k = strsep(&line, "=");
    kv.v = strsep(&line, "\0");
    kvs->kv_list = realloc(kvs->kv_list, (kvs->n + 1) * sizeof(*kvs->kv_list));
    kvs->kv_list[kvs->n] = kv;
    kvs->n++;
    line = NULL;
  }
  free(line);

  if (fclose(f) != 0) {
    perror("file close failed");
    exit(EXIT_FAILURE);
  }

  return kvs;
}

void freeKVs(kvarray_t * pairs) {
  //WRITE ME
  for (size_t i = 0; i < pairs->n; i++) {
    free(pairs->kv_list[i].k);
    //free(pairs->kv_list[i].v);
  }
  free(pairs->kv_list);
  free(pairs);
}

void printKVs(kvarray_t * pairs) {
  //WRITE ME
  for (size_t i = 0; i < pairs->n; i++) {
    char * k = pairs->kv_list[i].k;
    char * v = pairs->kv_list[i].v;
    printf("key = '%s' value = '%s'\n", k, v);
  }
  return;
}

char * lookupValue(kvarray_t * pairs, const char * key) {
  //WRITE ME
  for (size_t i = 0; i < pairs->n; i++) {
    char * k = pairs->kv_list[i].k;
    char * v = pairs->kv_list[i].v;
    if (strcmp(key, k) == 0) {
      return v;
    }
  }
  return NULL;
}
