/* scene.h — Scene description and ray marching against its map() function. */

#ifndef SCENE_H
#define SCENE_H

#include <stdbool.h>

#include "material.h"
#include "object.h"
#include "ray.h"
#include "vec.h"

/* The whole scene as one function: distance + material at point p.
   ctx is passed through untouched, for whatever data map() needs. */
typedef sdf_sample (*scene_map_fn)(vec3 p, const void *ctx);

typedef struct {
    int max_steps;
    double min_dist;
    double max_dist;

    scene_map_fn map;
    const void *ctx;
} scene;

typedef struct {
    bool collision;
    int steps;
    double distance;
    material mat; // only meaningful when collision is true
} ray_result;

ray_result shoot_ray(const scene *s, ray r);

#endif
