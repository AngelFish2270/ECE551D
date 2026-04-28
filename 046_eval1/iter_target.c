#include "iter_target.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

launch_result_t solve_launch(const launch_input_t * this_launch,
                             const planet_list_t * planets) {
  //STEP 4: write this function
  /* if (this_launch->max_iterations == 0) {
    fprintf(stderr, "No iterations.");
    exit(EXIT_FAILURE);
    }*/

  planet_t * src = find_planet(planets, this_launch->src);
  planet_t * dest = find_planet(planets, this_launch->dest);

  point_t p_src = get_location_at(src, this_launch->time);
  point_t p_dest = get_location_at(dest, this_launch->time);

  double speed = this_launch->speed;

  launch_result_t best_result = {0, INFINITY};
  double best_time;

  for (uint64_t n = 0; n < this_launch->max_iterations; n++) {
    launch_result_t result = compute_launch_by_pos(p_src, p_dest, speed);
    double arrive_time = this_launch->time + result.duration;
    double time = when_does_planet_return_to(dest, p_dest, arrive_time);
    if (n == 0) {
      best_result = result;
      best_time = time;
    }
    if (time < best_time) {
      best_result = result;
      best_time = time;
    }
    point_t p_dest_moved = get_location_at(dest, arrive_time);
    if (calculate_distance(p_dest, p_dest_moved) <= this_launch->close_enough) {
      return result;
    }
    p_dest = p_dest_moved;
  }
  return best_result;
}
