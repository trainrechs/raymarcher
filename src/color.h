/* color.h — RGB color type, named constants, and color helpers. */

#ifndef COLOR_H
#define COLOR_H

#include "vec.h"

typedef vec3 color;

#define COLOR_RED   ((color){1.0, 0.0, 0.0})
#define COLOR_GREEN ((color){0.0, 1.0, 0.0})
#define COLOR_BLUE  ((color){0.0, 0.0, 1.0})
#define COLOR_WHITE ((color){1.0, 1.0, 1.0})
#define COLOR_BLACK ((color){0.0, 0.0, 0.0})

static inline color color_lerp(color a, color b, double t) {
    return vec3_add(a, vec3_scale(vec3_sub(b, a), t));
}

#endif
