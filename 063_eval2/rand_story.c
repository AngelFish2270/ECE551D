#include "rand_story.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// open file and report error
FILE * openFile(char * filename) {
  FILE * f = fopen(filename, "r");
  if (f == NULL) {
    perror("file open failed");
    exit(EXIT_FAILURE);
  }
  return f;
}

// close file and report error
void closeFile(FILE * f) {
  if (fclose(f) != 0) {
    perror("file close failed");
    exit(EXIT_FAILURE);
  }
  return;
}

// count the occurence of the char
int countChar(char * str, char c) {
  char * p = str;
  int count = 0;
  while (*p != '\0') {
    if (*p == c) {
      count++;
    }
    p++;
  }
  return count;
}

// create a new category (also used for used words)
category_t createCatagory() {
  category_t cat;
  cat.name = NULL;
  cat.words = NULL;
  cat.n_words = 0;
  return cat;
}

// add a new word to a present category
void addWord(category_t * cat, const char * word) {
  // extend list of words
  cat->words = realloc(cat->words, (cat->n_words + 1) * sizeof(*cat->words));
  // malloc memory for new word and assign it
  cat->words[cat->n_words] =
      malloc((strlen(word) + 1) * sizeof(*cat->words[cat->n_words]));
  if (cat->words[cat->n_words] == NULL) {
    fprintf(stderr, "malloc failed");
    exit(EXIT_FAILURE);
  }
  strcpy(cat->words[cat->n_words], word);
  // size++
  cat->n_words++;
  return;
}

void addLine(catarray_t * cats, char * name, char * word) {
  // if category exists, add word
  int category_exist = 0;
  for (size_t i = 0; i < cats->n; i++) {
    if (strcmp(cats->arr[i].name, name) == 0) {
      addWord(&cats->arr[i], word);
      category_exist = 1;
    }
  }
  // if category doesn't exist, create a new cat, add word, and add cat to array
  if (category_exist == 0) {
    category_t cat = createCatagory();
    cat.name = malloc((strlen(name) + 1) * sizeof(*cat.name));
    if (cat.name == NULL) {
      fprintf(stderr, "malloc failed");
      exit(EXIT_FAILURE);
    }

    strcpy(cat.name, name);
    addWord(&cat, word);
    cats->arr = realloc(cats->arr, (cats->n + 1) * sizeof(*cats->arr));
    cats->arr[cats->n] = cat;
    cats->n++;
  }
  return;
}

// read the category file to a category array
catarray_t readCategory(char * filename) {
  // crate cats array
  catarray_t cats;
  cats.arr = NULL;
  cats.n = 0;
  // read lines
  FILE * f = openFile(filename);
  char * line = NULL;
  size_t linecap = 0;
  ssize_t line_len = 0;
  while ((line_len = getline(&line, &linecap, f)) >= 0) {
    if (line[line_len - 1] == '\n') {
      line[line_len - 1] = '\0';
      line_len--;
    }
    // check :
    int count = countChar(line, ':');
    if (count != 1) {
      fprintf(stderr, "error : number in catagory");
      exit(EXIT_FAILURE);
    }
    // seperate name and word, and add them
    char * p = line;
    char * name = strsep(&p, ":");
    char * word = strsep(&p, "\0");
    addLine(&cats, name, word);
    free(line);
    line = NULL;
  }
  free(line);
  closeFile(f);
  return cats;
}

// free a cat
void freeCatagory(category_t cat) {
  for (size_t j = 0; j < cat.n_words; j++) {
    free(cat.words[j]);
  }
  free(cat.name);
  free(cat.words);
  return;
}

// free cats
void freeCatarray(catarray_t cats) {
  for (size_t i = 0; i < cats.n; i++) {
    freeCatagory(cats.arr[i]);
  }
  free(cats.arr);
  return;
}

// read the template file to a string
char * readTemplate(char * filename) {
  FILE * f = openFile(filename);
  char * template = malloc(sizeof(*template));
  if (template == NULL) {
    fprintf(stderr, "malloc failed");
    exit(EXIT_FAILURE);
  }

  template[0] = '\0';
  size_t len = 1;
  int c = 0;
  while ((c = fgetc(f)) != EOF) {
    template = realloc(template, (len + 1) * sizeof(*template));
    if (template == NULL) {
      fprintf(stderr, "realloc failed");
      exit(EXIT_FAILURE);
    }
    template[len - 1] = c;
    template[len] = '\0';
    len++;
  }
  closeFile(f);
  return template;
}

// decide which way to choose the word
int isInteger(char * string) {
  char * endptr = NULL;
  int num = strtol(string, &endptr, 10);
  if (string == NULL || *string == '\0' || *endptr != '\0') {
    return 0;
  }
  else if (num <= 0) {
    return 0;
  }
  else {
    return num;
  }
}

// choose the word by finding previous word
const char * findWord(int num, category_t word_list) {
  if (word_list.n_words < (size_t)num) {
    // printf("%ld%ld", word_list.n_words, (size_t)num);
    fprintf(stderr, "no such previous word");
    exit(EXIT_FAILURE);
  }
  return word_list.words[word_list.n_words - num];
}

// delete the chosen word from category
void deleteWord(catarray_t * cats, char * name, const char * word) {
  for (size_t i = 0; i < cats->n; i++) {
    if (strcmp(cats->arr[i].name, name) == 0) {
      for (size_t j = 0; j < cats->arr[i].n_words; j++) {
        if (strcmp(cats->arr[i].words[j], word) == 0) {
          free(cats->arr[i].words[j]);
          cats->arr[i].words[j] = cats->arr[i].words[cats->arr[i].n_words - 1];
          cats->arr[i].words =
              realloc(cats->arr[i].words,
                      (cats->arr[i].n_words - 1) * sizeof(*cats->arr[i].words));
          cats->arr[i].n_words--;
          break;
        }
      }
    }
  }
}

// substitute first word between '_'
char * substituteWord(char * str,
                      catarray_t * cats,
                      category_t * word_list,
                      int to_delete) {
  // seperate the word to change
  size_t old_len = strlen(str) + 1;
  char * p = str;
  char * start = strsep(&p, "_");
  char * name = strsep(&p, "_");
  char * end = strsep(&p, "\0");
  // find out the word
  const char * word = NULL;
  int num = -1;
  if (cats == NULL) {
    word = chooseWord(name, NULL);
  }
  else {
    num = isInteger(name);
    if (num == 0) {
      word = chooseWord(name, cats);
    }
    if (num >= 1) {
      word = findWord(num, *word_list);
    }
  }
  // change the word
  size_t new_len = old_len - 2 - strlen(name) + strlen(word);
  char * newString = malloc(new_len * sizeof(*newString));
  if (newString == NULL) {
    fprintf(stderr, "malloc failed");
    exit(EXIT_FAILURE);
  }
  strcpy(newString, start);
  strcat(newString, word);
  strcat(newString, end);
  // add the word to list
  addWord(word_list, word);
  // delete the word from category if needed
  if (num == 0 && to_delete == 1) {
    deleteWord(cats, name, word);
  }
  // free the previous string
  free(str);
  return newString;
}

// check the '_' in the template and substitute words one by one
char * substituteWords(char * str, catarray_t * cats, int to_delete) {
  category_t word_list = createCatagory();
  while (1) {
    int count_ = countChar(str, '_');
    if (count_ == 0) {
      break;
    }
    if (count_ == 1) {
      fprintf(stderr, "can't pair _s");
      exit(EXIT_FAILURE);
    }
    if (count_ >= 2) {
      str = substituteWord(str, cats, &word_list, to_delete);
    }
  }
  freeCatagory(word_list);
  return str;
}
