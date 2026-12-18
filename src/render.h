/* render.h — Camera and pixel-to-ray generation. */

#ifndef RENDER_H
#define RENDER_H

#include "ray.h"
#include "vec.h"

typedef struct {
    vec3 position;
} camera;

ray camera_ray(const camera *c, int px, int py, int width, int height);

#endif
