/* object.h — SDF shape parameters, scene objects, and signed distance functions. */

#ifndef OBJECT_H
#define OBJECT_H

#include "material.h"
#include "vec.h"

typedef struct {
    vec3 center;
    double radius;
} sphere_data;

typedef struct {
    vec3 normal;
    vec3 point;
} plane_data;

typedef struct {
    vec3 center;
    vec3 half_extents;
} box_data;

typedef struct {
    vec3 center;
    vec3 half_extents;
    double thickness; // Thickness of the frame struts
} box_frame_data;

typedef union {
    sphere_data sphere;
    plane_data plane;
    box_data box;
    box_frame_data box_frame;
} shape_params;

typedef double (*sdf_function)(vec3 p, const shape_params *params);

typedef struct {
    sdf_function eval;
    shape_params params;
    material material;
} sdf_object;

/* A distance plus the material of the surface that distance belongs to. */
typedef struct {
    double dist;
    material mat;
} sdf_sample;

double sd_sphere(vec3 p, const shape_params *params);
double sd_plane(vec3 p, const shape_params *params);
double sd_box(vec3 p, const shape_params *params);
double sd_box_frame(vec3 p, const shape_params *params);

sdf_object object_sphere(vec3 center, double radius, material mat);
sdf_object object_plane(vec3 point, vec3 normal, material mat);
sdf_object object_box(vec3 center, vec3 half_extents, material mat);
sdf_object object_box_frame(vec3 center, vec3 half_extents, double thickness, material mat);

sdf_sample object_sample(const sdf_object *obj, vec3 p);

#endif
