/* scene.c — Sphere-tracing ray marcher over a scene's map() function. */

#include "scene.h"

#include "object.h"
#include "ray.h"
#include "vec.h"

ray_result shoot_ray(const scene *s, ray r) {
    ray_result res = {0};

    vec3 curr_point = r.origin;

    int steps = 0;
    for (; steps < s->max_steps; steps++) {
        sdf_sample sample = s->map(curr_point, s->ctx);
        double d = sample.dist;
        res.distance += d;

        if (d < s->min_dist) { // Collision!
            res.collision = true;
            res.mat = sample.mat;
            break;
        }

        if (res.distance > s->max_dist) { // Out of bounds
            break;
        }

        // Step along ray
        curr_point = ray_at(r, res.distance);
    }

    res.steps = steps;
    return res;
}
