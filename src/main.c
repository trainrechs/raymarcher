/* main.c — Builds a test scene, ray-marches every pixel, and writes out/render.ppm. */

#include <stdio.h>

#include "color.h"
#include "object.h"
#include "ray.h"
#include "render.h"
#include "scene.h"
#include "vec.h"

// Float channel (0..1) -> byte (0..255), clamped
static unsigned char to_byte(float v) {
    if (v < 0.0f) v = 0.0f;
    if (v > 1.0f) v = 1.0f;
    return (unsigned char)(v * 255.0f + 0.5f);
}

int main(void) {
    const int width  = 800;
    const int height = 600;

    sdf_object objects[] = {
        {
            .eval     = sd_box_frame,
            .params   = { .box_frame = { .center = {0.0f, 0.0f, 4.0f}, .half_extents = {1.0f, 1.0f, 1.0f}, .thickness = 0.1f}},
            .material = { .base_color = COLOR_BLUE },
        },
    };

    scene s = {
        .max_steps    = 128,
        .min_dist     = 0.0001f,
        .max_dist     = 100.0f,
        .objects      = objects,
        .object_count = sizeof(objects) / sizeof(objects[0]),
    };

    camera cam = { .position = vec3_new(0.0f, 0.0f, 0.0f) };

    FILE *f = fopen("out/render.ppm", "wb");
    if (!f) {
        perror("fopen");
        return 1;
    }

    // PPM header: binary RGB, dimensions, max channel value
    fprintf(f, "P6\n%d %d\n255\n", width, height);

    for (int py = 0; py < height; py++) {
        for (int px = 0; px < width; px++) {
            ray r = camera_ray(&cam, px, py, width, height);
            ray_result res = shoot_ray(&s, r);

            color col = COLOR_BLACK;
            if (res.collision) {
                col = get_object(&s, res.object_index)->material.base_color;
            }

            unsigned char rgb[3] = { to_byte(col.x), to_byte(col.y), to_byte(col.z) };
            fwrite(rgb, 1, 3, f);
        }
    }

    fclose(f);
    return 0;
}
