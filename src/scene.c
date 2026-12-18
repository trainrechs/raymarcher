/* scene.c — Scene SDF evaluation and sphere-tracing ray marcher. */

#include "scene.h"

#include <math.h>

#include "object.h"
#include "ray.h"
#include "vec.h"

typedef struct {
    double dist;
    size_t index; // NO_OBJECT if nothing was evaluated
} nearest_object;

static nearest_object scene_sdf(const scene *s, vec3 p) {
    nearest_object best = { .dist = INFINITY, .index = NO_OBJECT };

    for (size_t i = 0; i < s->object_count; i++) {
        const sdf_object *obj = &s->objects[i];
        if (!obj->eval) continue;

        double d = obj->eval(p, &obj->params);
        if (d < best.dist) {
            best.dist = d;
            best.index = i;
        }
    }
    return best;
}

const sdf_object *get_object(const scene *s, size_t i) {
    if (i >= s->object_count) { // Invalid index
        return NULL;
    }

    return &s->objects[i];
}

ray_result shoot_ray(const scene *s, ray r) {
    ray_result res = { .collision = false, .distance = 0.0, .steps = 0, .object_index = NO_OBJECT};

    vec3 curr_point = r.origin;

    int steps = 0;
    for (; steps < s->max_steps; steps++) {
        nearest_object obj = scene_sdf(s, curr_point);
        double d = obj.dist;
        res.distance += d;

        if (d < s->min_dist) { // Collision!
            res.collision = true;
            res.object_index = obj.index;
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
