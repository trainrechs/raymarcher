/* render.c — Camera ray generation. */

#include "render.h"

#include "ray.h"
#include "vec.h"

ray camera_ray(const camera *c, int px, int py, int width, int height) {
    float x_n = ((1.0f * (px + .5) / width) * 2) - 1;
    float y_n = -(((1.0f * (py + .5) / height) * 2) - 1);

    float asp_ratio = 1.0f * width / height;
    x_n *= asp_ratio;

    ray res = {.origin = c->position, .dir = vec3_normalize(vec3_new(x_n, y_n, 1))};
    return res;
}
