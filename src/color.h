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

static inline color color_mix(color a, color b) {
    return vec3_new((a.x+b.x)/2.0, (a.y+b.y)/2.0, (a.z+b.z)/2.0);
}

#endif
