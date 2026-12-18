/* scene.h — Scene description and ray marching against its SDF objects. */

#ifndef SCENE_H
#define SCENE_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#include "object.h"
#include "ray.h"

#define NO_OBJECT SIZE_MAX // object index meaning "no object"

typedef struct {
    int max_steps;
    double min_dist;
    double max_dist;

    sdf_object *objects;
    size_t object_count;
} scene;

typedef struct {
    bool collision;
    int steps;
    double distance;
    size_t object_index;
} ray_result;

const sdf_object *get_object(const scene *s, size_t i);
ray_result shoot_ray(const scene *s, ray r);

#endif
