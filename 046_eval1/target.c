#include "target.h"

#include <math.h>
#include <stdio.h>
#include <stdlib.h>

double calculate_atan(point_t p1, point_t p2) {
  double angle;
  if (p2.x - p1.x == 0) {
    if (p2.y - p1.y >= 0) {
      angle = M_PI / 2;
    }
    else {
      angle = -M_PI / 2;
    }
  }
  angle = atan((p2.y - p1.y) / (p2.x - p1.x));
  if (p2.x - p1.x < 0) {
    angle += M_PI;
  }
  if (angle < 0) {
    angle += 2 * M_PI;
  }
  return angle;
}

double calculate_distance(point_t p1, point_t p2) {
  return sqrt((p2.x - p1.x) * (p2.x - p1.x) + (p2.y - p1.y) * (p2.y - p1.y));
}

launch_result_t compute_launch_by_pos(point_t p1, point_t p2, double speed) {
  launch_result_t result;
  double distance = calculate_distance(p1, p2);
  result.duration = distance / speed;
  result.theta = calculate_atan(p1, p2);
  return result;
}

launch_result_t compute_launch_by_info(const launch_input_t * this_launch,
                                       const planet_list_t * planets) {
  //STEP 3: Write this
  if (this_launch == NULL || planets == NULL) {
    fprintf(stderr, "Null pointer.\n ");
    exit(EXIT_FAILURE);
  }
  launch_result_t result;
  planet_t * src = find_planet(planets, this_launch->src);
  planet_t * dest = find_planet(planets, this_launch->dest);
  point_t p1 = get_location_at(src, this_launch->time);
  point_t p2 = get_location_at(dest, this_launch->time);
  result = compute_launch_by_pos(p1, p2, this_launch->speed);
  return result;
}

double when_does_planet_return_to(const planet_t * planet,
                                  point_t pos,
                                  double start_time) {
  //STEP 3: Write this
  if (planet == NULL) {
    fprintf(stderr, "Null pointer.\n ");
    exit(EXIT_FAILURE);
  }

  double angle_s = planet->init_pos + 2 * M_PI * start_time / planet->year_len;
  point_t p0 = {0, 0};
  double angle_p = calculate_atan(p0, pos);
  while (angle_p < angle_s) {
    angle_p += 2 * M_PI;
  }
  double angle = angle_p - angle_s;
  double wait_time = planet->year_len / (2 * M_PI) * angle;
  return start_time + wait_time;
}
