/* main.c — Builds a test scene, ray-marches every pixel, and writes out/render.ppm. */

#include <stdio.h>

#include "color.h"
#include "object.h"
#include "ray.h"
#include "render.h"
#include "scene.h"
#include "sdf_ops.h"
#include "vec.h"

/* Everything the demo map() needs, passed in through scene.ctx. */
typedef struct {
    sdf_object frame;
    sdf_object block;
    sdf_object hole;
    sdf_object ball;
} demo_objects;

// Float channel (0..1) -> byte (0..255), clamped
static unsigned char to_byte(float v) {
    if (v < 0.0f) v = 0.0f;
    if (v > 1.0f) v = 1.0f;
    return (unsigned char)(v * 255.0f + 0.5f);
}

static sdf_sample demo_map(vec3 p, const void *ctx) {
    const demo_objects *o = ctx;

    sdf_sample frame = object_sample(&o->frame, p);
    sdf_sample block = object_sample(&o->block, p);
    sdf_sample hole  = object_sample(&o->hole, p);
    sdf_sample ball  = object_sample(&o->ball, p);

    sdf_sample carved = op_subtract(block, hole);          // red block, green hole walls
    sdf_sample blob   = op_smooth_union(carved, ball, 0.3); // white ball melts in, colors fade
    return op_union(frame, blob);
}

int main(void) {
    const int width  = 800;
    const int height = 600;

    material blue  = { .base_color = COLOR_BLUE };
    material red   = { .base_color = COLOR_RED };
    material green = { .base_color = COLOR_GREEN };
    material white = { .base_color = COLOR_WHITE };

    demo_objects objects = {
        .frame = object_box_frame(vec3_new(0.0, 0.0, 4.0), vec3_new(1.0, 1.0, 1.0), 0.1, blue),
        .block = object_box(vec3_new(0.0, 0.0, 4.0), vec3_new(0.5, 0.5, 0.5), red),
        .hole  = object_sphere(vec3_new(0.0, 0.0, 3.5), 0.45, green),
        .ball  = object_sphere(vec3_new(0.5, 0.5, 4.0), 0.3, white),
    };

    scene s = {
        .max_steps = 128,
        .min_dist  = 0.0001f,
        .max_dist  = 100.0f,
        .map       = demo_map,
        .ctx       = &objects,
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
                col = res.mat.base_color;
            }

            unsigned char rgb[3] = { to_byte(col.x), to_byte(col.y), to_byte(col.z) };
            fwrite(rgb, 1, 3, f);
        }
    }

    fclose(f);
    return 0;
}
