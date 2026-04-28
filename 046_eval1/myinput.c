#include "myinput.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "provided.h"

double degrees_to_radians(double degree) {
  return degree / 360 * 2 * M_PI;
}

void parse_planet_info(planet_t * planet, char * line) {
  //STEP 1: Write this
  if (planet == NULL || line == NULL) {
    fprintf(stderr, "Null pointer.\n");
    exit(EXIT_FAILURE);
  }
  int count = 0;
  for (char * p = line; *p != '\0'; p++) {
    if (*p == ':') {
      count++;
    }
  }
  if (count != 3) {
    fprintf(stderr, "There are wrong number of fields.\n");
    exit(EXIT_FAILURE);
  }

  char * name = strsep(&line, ":");
  char * radius = strsep(&line, ":");
  char * len = strsep(&line, ":");
  char * pos = strsep(&line, "\0");

  for (int i = 0; i < 32; i++) {
    planet->name[i] = '\0';
  }
  strncpy(planet->name, name, 32);
  if (planet->name[31] != '\0') {
    fprintf(stderr, "The name of the planet exceeds the space available.\n");
    exit(EXIT_FAILURE);
  }

  char * endptr;
  planet->orbital_radius = strtod(radius, &endptr);
  if (*endptr != '\0') {
    fprintf(stderr, "Any of the fields have the incorrect format.\n");
    exit(EXIT_FAILURE);
  }
  planet->year_len = strtod(len, &endptr);
  if (*endptr != '\0') {
    fprintf(stderr, "Any of the fields have the incorrect format.\n");
    exit(EXIT_FAILURE);
  }
  double degree = strtod(pos, &endptr);
  if (*endptr != '\n') {
    fprintf(stderr, "Any of the fields have the incorrect format.\n");
    exit(EXIT_FAILURE);
  }
  planet->init_pos = degrees_to_radians(degree);

  if (planet->orbital_radius <= 0) {
    fprintf(stderr, "Orbital radius must be positive.\n");
    exit(EXIT_FAILURE);
  }
  if (planet->year_len <= 0) {
    fprintf(stderr, "Year length must be positive.\n");
    exit(EXIT_FAILURE);
  }
  if (planet->init_pos < 0) {
    fprintf(stderr, "Initial angle must be non-negative.\n");
    exit(EXIT_FAILURE);
  }
  return;
}
