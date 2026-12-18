/* sdf_ops.c — Boolean operations on (distance, material) samples. */

#include "sdf_ops.h"

#include "material.h"
#include "object.h"

static inline double clamp01(double x) {
    return x < 0.0 ? 0.0 : (x > 1.0 ? 1.0 : x);
}

/* t = 0 gives x, t = 1 gives y. */
static inline double lerp(double x, double y, double t) {
    return x + (y - x) * t;
}

sdf_sample op_union(sdf_sample a, sdf_sample b) {
    return a.dist <= b.dist ? a : b;
}

sdf_sample op_intersect(sdf_sample a, sdf_sample b) {
    return a.dist >= b.dist ? a : b;
}

sdf_sample op_subtract(sdf_sample base, sdf_sample cutter) {
    double inv = -cutter.dist;
    if (base.dist >= inv) return base;
    return (sdf_sample){ .dist = inv, .mat = cutter.mat };
}

sdf_sample op_smooth_union(sdf_sample a, sdf_sample b, double k) {
    if (k <= 0.0) return op_union(a, b);
    double h = clamp01(0.5 + 0.5 * (b.dist - a.dist) / k); // 1 = pure a, 0 = pure b
    return (sdf_sample){
        .dist = lerp(b.dist, a.dist, h) - k * h * (1.0 - h),
        .mat  = material_lerp(b.mat, a.mat, h),
    };
}

sdf_sample op_smooth_intersect(sdf_sample a, sdf_sample b, double k) {
    if (k <= 0.0) return op_intersect(a, b);
    double h = clamp01(0.5 - 0.5 * (b.dist - a.dist) / k); // 1 = pure a, 0 = pure b
    return (sdf_sample){
        .dist = lerp(b.dist, a.dist, h) + k * h * (1.0 - h),
        .mat  = material_lerp(b.mat, a.mat, h),
    };
}

sdf_sample op_smooth_subtract(sdf_sample base, sdf_sample cutter, double k) {
    if (k <= 0.0) return op_subtract(base, cutter);
    double h = clamp01(0.5 - 0.5 * (base.dist + cutter.dist) / k); // 0 = base, 1 = cut wall
    return (sdf_sample){
        .dist = lerp(base.dist, -cutter.dist, h) + k * h * (1.0 - h),
        .mat  = material_lerp(base.mat, cutter.mat, h),
    };
}
