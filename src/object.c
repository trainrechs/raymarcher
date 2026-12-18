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

sdf_object object_sphere(vec3 center, double radius, material mat) {
    return (sdf_object){
        .eval = sd_sphere,
        .params = { .sphere = { .center = center, .radius = radius } },
        .material = mat,
    };
}

sdf_object object_plane(vec3 point, vec3 normal, material mat) {
    return (sdf_object){
        .eval = sd_plane,
        .params = { .plane = { .normal = vec3_normalize(normal), .point = point } },
        .material = mat,
    };
}

sdf_object object_box(vec3 center, vec3 half_extents, material mat) {
    return (sdf_object){
        .eval = sd_box,
        .params = { .box = { .center = center, .half_extents = half_extents } },
        .material = mat,
    };
}

sdf_object object_box_frame(vec3 center, vec3 half_extents, double thickness, material mat) {
    return (sdf_object){
        .eval = sd_box_frame,
        .params = { .box_frame = { .center = center, .half_extents = half_extents, .thickness = thickness } },
        .material = mat,
    };
}

sdf_sample object_sample(const sdf_object *obj, vec3 p) {
    return (sdf_sample){ .dist = obj->eval(p, &obj->params), .mat = obj->material };
}
