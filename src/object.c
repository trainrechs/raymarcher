/* object.c — Signed distance functions for primitive shapes. */

#include "object.h"

#include <math.h>

#include "vec.h"

static inline double box_term(double x, double y, double z) {
    vec3 v = {x, y, z};
    return vec3_length(vec3_max(v, VEC3_ZERO)) + fmin(fmax(x, fmax(y, z)), 0.0);
}

double sd_sphere(vec3 p, const shape_params *params) {
    return vec3_length(vec3_sub(p, params->sphere.center)) - params->sphere.radius;
}

double sd_plane(vec3 p, const shape_params *params) {
    return vec3_dot(vec3_sub(p, params->plane.point), params->plane.normal);
}

double sd_box(vec3 p, const shape_params *params) {
    vec3 q = vec3_sub(vec3_abs(vec3_sub(p, params->box.center)), params->box.half_extents);
    return vec3_length(vec3_max(q, VEC3_ZERO)) + fmin(fmax(q.x, fmax(q.y, q.z)), 0.0);
}

double sd_box_frame(vec3 p, const shape_params *params) {
    vec3 b = params->box_frame.half_extents;
    double e = params->box_frame.thickness;
    vec3 offset = {e, e, e};

    p = vec3_sub(vec3_abs(vec3_sub(p, params->box_frame.center)), b);
    vec3 q = vec3_sub(vec3_abs(vec3_add(p, offset)), offset);

    double d1 = box_term(p.x, q.y, q.z);
    double d2 = box_term(q.x, p.y, q.z);
    double d3 = box_term(q.x, q.y, p.z);

    return fmin(fmin(d1, d2), d3);
}
