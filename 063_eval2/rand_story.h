#ifndef __RAND_STORY_H__
#define __RAND_STORY_H__
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "provided.h"

// any functions you want your main to use
// common functions
FILE * openFile(char * filename);
void closeFile(FILE * f);
int countChar(char * str, char c);
void addWord(category_t * cat, const char * word);
void addLine(catarray_t * cats, char * name, char * word);

// functions for reading catagory
catarray_t readCategory(char * filename);
void freeCatagory(category_t cat);
void freeCatarray(catarray_t cats);

// functions for reading template
char * readTemplate(char * filename);

// functions for generating story
int isInteger(char * string);
const char * findWord(int num, category_t word_list);
// (chooseWord given)
const char * decideWord(char * name,
                        catarray_t * cats,
                        category_t word_list,
                        int to_delete);
char * substituteWord(char * str,
                      catarray_t * cats,
                      category_t * word_list,
                      int to_delete);
char * substituteWords(char * str, catarray_t * cats, int to_delete);

#endif
