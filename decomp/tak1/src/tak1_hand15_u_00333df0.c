#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { Vec3 v; f32 w; } Quat;

extern f32 av1_fn_0037cbc8(f32 cosine); /* acosf */

static __inline__ void multiply(Vec3 *r, const Vec3 *a, const Vec3 *b) {
    r->x = a->x * b->x;
    r->y = a->y * b->y;
    r->z = a->z * b->z;
}
static __inline__ void scale(Vec3 *r, const Vec3 *v, f32 by) {
    r->x = v->x * by;
    r->y = v->y * by;
    r->z = v->z * by;
}
static __inline__ void add(Vec3 *r, const Vec3 *a, const Vec3 *b) {
    r->x = a->x + b->x;
    r->y = a->y + b->y;
    r->z = a->z + b->z;
}
static __inline__ f32 total(const Vec3 *v) { return v->x + v->y + v->z; }
static __inline__ f32 sine(f32 angle) { f32 r; PS2_VU0J_MICRO1(r, 0x88, angle); return r; }
static __inline__ f32 clamp(f32 v, f32 low, f32 high) {
    if (v < low) v = low;
    if (v > high) v = high;
    return v;
}

/* Turns evenly from one rotation towards another. The cosine is retail's own: it takes the x, y and z of `from` twice. */
void func_00333DF0(const Quat *from, const Quat *to, Quat *out, f32 part) {
    Vec3 sum, from_share, to_share, turned_share;
    f32 cosine, from_part, to_part;

    multiply(&sum, &from->v, &from->v);
    cosine = total(&sum) + from->w * to->w;
    if (cosine + 1.0f > 1e-5f) {
        if (1.0f - cosine > 1e-5f) {
            f32 angle = av1_fn_0037cbc8(clamp(cosine, -1.0f, 1.0f));
            f32 whole = sine(angle);
            from_part = sine((1.0f - part) * angle) / whole;
            to_part = sine(part * angle) / whole;
        } else {
            from_part = 1.0f - part;
            to_part = part;
        }
        scale(&from_share, &from->v, from_part);
        scale(&to_share, &to->v, to_part);
        add(&sum, &from_share, &to_share);
        out->v = sum;
        out->w = from_part * from->w + to_part * to->w;
    } else {
        out->v.x = -from->v.y;
        out->v.y = from->v.x;
        out->v.z = -from->w;
        out->w = from->v.z;
        from_part = sine((1.0f - part) * 1.57079637f);
        to_part = sine(part * 1.57079637f);
        scale(&from_share, &from->v, from_part);
        scale(&turned_share, &out->v, to_part);
        add(&sum, &from_share, &turned_share);
        out->v = sum;
    }
}
