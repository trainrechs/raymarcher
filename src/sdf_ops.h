/* sdf_ops.h — Boolean operations on (distance, material) samples. */

#ifndef SDF_OPS_H
#define SDF_OPS_H

#include "object.h"

/* Hard ops: the material comes from whichever input defines the surface. */
sdf_sample op_union(sdf_sample a, sdf_sample b);
sdf_sample op_intersect(sdf_sample a, sdf_sample b);
sdf_sample op_subtract(sdf_sample base, sdf_sample cutter); // cut walls take the cutter's material

/* Smooth ops: k is the blend width; materials blend with the same factor as the distances.
   k <= 0 falls back to the hard op. */
sdf_sample op_smooth_union(sdf_sample a, sdf_sample b, double k);
sdf_sample op_smooth_intersect(sdf_sample a, sdf_sample b, double k);
sdf_sample op_smooth_subtract(sdf_sample base, sdf_sample cutter, double k);

#endif
