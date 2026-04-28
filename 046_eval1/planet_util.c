#include "planet_util.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

#include "provided.h"

point_t get_location_at(const planet_t * p, double time) {
  // Step 2: WRITE THIS
  if (p == NULL) {
    fprintf(stderr, "Null pointer.\n");
    exit(EXIT_FAILURE);
  }
  double angle = p->init_pos + 2 * M_PI * time / p->year_len;
  point_t point;
  point.x = p->orbital_radius * cos(angle);
  point.y = p->orbital_radius * sin(angle);
  return point;
}
planet_t * find_planet(const planet_list_t * lst, const char * name) {
  //Step 2: WRITE THIS
  if (lst == NULL || name == NULL) {
    fprintf(stderr, "Null pointer.\n");
    exit(EXIT_FAILURE);
  }
  for (size_t i = 0; i < lst->num_planets; i++) {
    if (strcmp(lst->planets[i]->name, name) == 0) {
      return lst->planets[i];
    };
  }
  fprintf(stderr, "Didn't find planet.\n");
  exit(EXIT_FAILURE);
}
