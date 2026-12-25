#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { Vec3 v; f32 w; } Quaternion;

extern void av1_fn_00333DF0(void *from, void *to, void *out, f32 amount);

static __inline__ void set(Vec3 *r, f32 x, f32 y, f32 z) {
    r->x = x;
    r->y = y;
    r->z = z;
}
static __inline__ const Vec3 *add(Vec3 *r, const Vec3 *a, const Vec3 *b) {
    set(r, a->x + b->x, a->y + b->y, a->z + b->z);
    return r;
}
static __inline__ const Vec3 *subtract(Vec3 *r, const Vec3 *a, const Vec3 *b) {
    set(r, a->x - b->x, a->y - b->y, a->z - b->z);
    return r;
}
static __inline__ const Vec3 *squared(Vec3 *r, const Vec3 *v) {
    set(r, v->x * v->x, v->y * v->y, v->z * v->z);
    return r;
}
static __inline__ f32 sum(const Vec3 *v) { return v->x + v->y + v->z; }
static __inline__ f32 square(f32 f) { return f * f; }

/* As 0x333758, at an even turning speed: the short way round from one rotation to another, since q and -q are the same rotation. */
void func_00333CC0(Quaternion *from, Quaternion *to, Quaternion *out, f32 amount) {
    Quaternion opposite;
    Vec3 v, plus, minus;
    f32 with, against;

    add(&v, &from->v, &to->v);
    with = sum(squared(&plus, &v)) + square(from->w + to->w);
    subtract(&v, &from->v, &to->v);
    against = sum(squared(&minus, &v)) + square(from->w - to->w);
    if (against < with) {
        av1_fn_00333DF0(from, to, out, amount);
    } else {
        set(&v, -to->v.x, -to->v.y, -to->v.z);
        opposite.v = v;
        opposite.w = -to->w;
        av1_fn_00333DF0(from, &opposite, out, amount);
    }
}
