#include "myinput.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "provided.h"

double degrees_to_radians(double degree) {
  return 360 * degree / 2 / M_PI;
}

void parse_planet_info(planet_t * planet, char * line) {
  //STEP 1: Write this
  int count = 0;
  for (char * p = line; *p != '\0'; p++) {
    if (*p == ':') {
      count++;
    }
  }
  if (count != 3) {
    fprintf(stderr, "There are wrong number of fields.");
    exit(EXIT_FAILURE);
  }

  char * name = line;
  char * radius = strsep(&name, ":");
  char * len = strsep(&radius, ":");
  char * post = strsep(&len, ":");

  for (int i = 0; i < 32; i++) {
    planet->name[i] = '\0';
  }
  strncpy(planet->name, line, 32);
  if (planet->name[31] != '\0') {
    fprintf(stderr, "The name of the planet exceeds the space available.");
    exit(EXIT_FAILURE);
  }
  int i = 0;
  char * p = radius;
  char;
  while (*p != '\0') {
  }
}
