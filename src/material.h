/* material.h — Surface properties attached to scene objects. */

#ifndef MATERIAL_H
#define MATERIAL_H

#include "color.h"

typedef struct {
    color base_color;
} material;

static inline material material_lerp(material a, material b, double t) {
    return (material){ .base_color = color_lerp(a.base_color, b.base_color, t)};
}

#endif
