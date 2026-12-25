#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z, w; } Quaternion;

extern f32 av1_gp_0042b860; /* radians in a degree */

static __inline__ f32 sine(f32 angle) { f32 r; PS2_VU0J_MICRO1(r, 0x88, angle); return r; }
static __inline__ f32 cosine(f32 angle) { f32 r; PS2_VU0J_MICRO1(r, 0xb0, angle); return r; }

/* The rotation made by turning about x, y and z by these angles, in degrees. */
void func_00333668(Quaternion *q, f32 x, f32 y, f32 z) {
    f32 cos_x, cos_y, cos_z, sin_x, sin_y, sin_z;

    x = x * 0.5f * av1_gp_0042b860;
    y = y * 0.5f * av1_gp_0042b860;
    z = z * 0.5f * av1_gp_0042b860;
    cos_x = cosine(x);
    cos_y = cosine(y);
    cos_z = cosine(z);
    sin_x = sine(x);
    sin_y = sine(y);
    sin_z = sine(z);
    q->x = sin_x * (cos_y * cos_z) - cos_x * (sin_y * sin_z);
    q->y = cos_x * sin_y * cos_z + sin_x * cos_y * sin_z;
    q->z = cos_x * cos_y * sin_z - sin_x * sin_y * cos_z;
    q->w = cos_x * (cos_y * cos_z) + sin_x * (sin_y * sin_z);
}
