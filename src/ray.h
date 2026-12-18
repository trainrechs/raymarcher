/* ray.h — Ray type and point-along-ray evaluation. */

#ifndef RAY_H
#define RAY_H

#include "vec.h"

typedef struct {
    vec3 origin;
    vec3 dir; // normalized
} ray;

static inline vec3 ray_at(ray r, double t) {
    return vec3_add(r.origin, vec3_scale(r.dir, t));
}

#endif
