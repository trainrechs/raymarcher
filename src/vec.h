/* vec.h — 2D and 3D double vector types and math. */

#ifndef VEC_H
#define VEC_H

#include <math.h>

typedef struct {
    double x;
    double y;
    double z;
} vec3;

typedef struct {
    double x;
    double y;
} vec2;

#define VEC3_ZERO ((vec3){0.0, 0.0, 0.0})
#define VEC2_ZERO ((vec2){0.0, 0.0})

/* --- vec3 --- */

static inline vec3 vec3_new(double x, double y, double z) {
    vec3 r;
    r.x = x;
    r.y = y;
    r.z = z;
    return r;
}

static inline vec3 vec3_add(vec3 a, vec3 b) {
    return vec3_new(a.x + b.x, a.y + b.y, a.z + b.z);
}

static inline vec3 vec3_sub(vec3 a, vec3 b) {
    return vec3_new(a.x - b.x, a.y - b.y, a.z - b.z);
}

static inline vec3 vec3_scale(vec3 a, double t) {
    return vec3_new(a.x * t, a.y * t, a.z * t);
}

static inline double vec3_dot(vec3 a, vec3 b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

static inline double vec3_length(vec3 v) {
    return sqrt(v.x*v.x + v.y*v.y + v.z*v.z);
}

static inline vec3 vec3_normalize(vec3 a) {
    double l = vec3_length(a);
    if (l == 0.0) return a; // zero vector has no direction; avoid divide-by-zero
    return vec3_new(a.x / l, a.y / l, a.z / l);
}

static inline vec3 vec3_abs(vec3 v) {
    return vec3_new(fabs(v.x), fabs(v.y), fabs(v.z));
}

static inline vec3 vec3_max(vec3 a, vec3 b) {
    return vec3_new(fmax(a.x, b.x), fmax(a.y, b.y), fmax(a.z, b.z));
}

/* --- vec2 --- */

static inline vec2 vec2_new(double x, double y) {
    vec2 r;
    r.x = x;
    r.y = y;
    return r;
}

static inline vec2 vec2_add(vec2 a, vec2 b) {
    return vec2_new(a.x + b.x, a.y + b.y);
}

static inline vec2 vec2_sub(vec2 a, vec2 b) {
    return vec2_new(a.x - b.x, a.y - b.y);
}

static inline double vec2_length(vec2 v) {
    return sqrt(fabs(v.x*v.x + v.y*v.y));
}

static inline vec2 vec2_abs(vec2 v) {
    return vec2_new(fabs(v.x), fabs(v.y));
}

static inline vec2 vec2_max(vec2 a, vec2 b) {
    return vec2_new(fmax(a.x, b.x), fmax(a.y, b.y));
}

#endif
