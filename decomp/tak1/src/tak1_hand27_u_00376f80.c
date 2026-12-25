#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z, w; } __attribute__((aligned(16))) Vector;

extern f32 av1_fn_00377978(const void *v);                 /* length */
extern void av1_fn_003779a8(void *v);                      /* normalize */
extern f32 av1_fn_00377a18(const void *a, const void *b);  /* dot product */
extern void av1_fn_00377a48(void *out, const void *a, const void *b); /* cross product */

static __inline__ void subtract_scaled(Vector *v, const Vector *axis, f32 scale) {
    v->x -= axis->x * scale;
    v->y -= axis->y * scale;
    v->z -= axis->z * scale;
}

static __inline__ void negate(Vector *v) {
    v->x = -v->x;
    v->y = -v->y;
    v->z = -v->z;
}

static __inline__ void copy_row(f32 *to, const Vector *row) {
    s32 n = 3;
    const f32 *from = &row->x;

    do {
        *to++ = *from++;
        n--;
    } while (n != -1);
}

/* The rotation in a matrix: makes its three rows perpendicular and of length 1, dropping scale, shear, mirroring and position. */
void func_00376F80(f32 *out, const Vector *matrix) {
    Vector x, y, z, scale, normal;

    PS2_MMI_COPY_Q(&x, &matrix[0]);
    PS2_MMI_COPY_Q(&y, &matrix[1]);
    PS2_MMI_COPY_Q(&z, &matrix[2]);
    x.w = 0.0f;
    y.w = 0.0f;
    z.w = 0.0f;
    scale.x = av1_fn_00377978(&x);
    av1_fn_003779a8(&x);
    subtract_scaled(&y, &x, av1_fn_00377a18(&x, &y));
    scale.y = av1_fn_00377978(&y);
    av1_fn_003779a8(&y);
    subtract_scaled(&z, &x, av1_fn_00377a18(&x, &z));
    subtract_scaled(&z, &y, av1_fn_00377a18(&y, &z));
    scale.z = av1_fn_00377978(&z);
    av1_fn_003779a8(&z);
    av1_fn_00377a48(&normal, &y, &z);
    if (av1_fn_00377a18(&x, &normal) < 0.0f) {
        negate(&scale);
        negate(&x);
        negate(&y);
        negate(&z);
    }
    av1_fn_00377a48(&z, &x, &y);
    av1_fn_003779a8(&z);
    av1_fn_00377a48(&y, &z, &x);
    copy_row(out, &x);
    copy_row(out + 4, &y);
    copy_row(out + 8, &z);
    out[12] = 0.0f;
    out[13] = 0.0f;
    out[14] = 0.0f;
    out[15] = 1.0f;
}
