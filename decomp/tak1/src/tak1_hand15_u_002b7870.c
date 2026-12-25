#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_0037cdc8(f32 y, f32 x);
extern ps2_u128 *av1_fn_002d1b08(void *path, f32 time);
extern void av1_fn_002b73d0(void *self, f32 alpha, const ps2_u128 *edges);

typedef struct {
    u8 pad_00[0x20];
    ps2_u128 direction;  /* 0x20 */
} Path;

typedef struct {
    u8 pad_00[0x28];
    s32 path;            /* 0x28: Path */
    f32 half_width;      /* 0x2c */
    f32 time_step;       /* 0x30 */
    u8 pad_34[4];
    s32 capacity;        /* 0x38 */
    s32 count;           /* 0x3c */
} Ribbon;

static __inline__ f32 vec_x(ps2_u128 v) {
    f32 f;
    PS2_MMI_W0_F(f, v);
    return f;
}

static __inline__ f32 vec_z(ps2_u128 v) {
    f32 f;
    PS2_MMI_PEXTUW_Z_W2_NV(f, v);
    return f;
}

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(add, xyzw, r, a, b);
    return r;
}

static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(sub, xyzw, r, a, b);
    return r;
}

static __inline__ void vec_set(ps2_u128 *v, f32 x, f32 y, f32 z) {
    *v = vec_make(x, y, z);
}

typedef struct {
    f32 sine, cosine;
} SineCosine;

static __inline__ void sine_cosine(f32 angle, f32 *sine, f32 *cosine) {
    SineCosine r;
    PS2_VU0J_MICRO2(r.sine, r.cosine, 0xd0, angle);
    *sine = r.sine;
    *cosine = r.cosine;
}

/* Construction of an array of vectors: nothing to set up. */
static __inline__ void vectors_construct(s32 count) {
    s32 left;
    for (left = count - 1; left != -1; left--) {
    }
}

/* Fills a ribbon with the two edges of a path, one pair for each time step. */
void func_002B7870(Ribbon *self, f32 alpha) {
    f32 sine, cosine;
    f32 time;
    ps2_u128 direction;
    ps2_u128 side;
    self->count = 0;
    direction = ((const Path *)PS2_PTR(self->path))->direction;
    sine_cosine(av1_fn_0037cdc8(vec_x(direction), vec_z(direction)), &sine, &cosine);
    vec_set(&side, cosine * self->half_width, 0.0f, sine * -self->half_width);
    {
        ps2_u128 edges[2];
        vectors_construct(2);
        for (time = 0.0f; self->count < self->capacity - 1; time += self->time_step) {
            ps2_u128 position = *av1_fn_002d1b08(PS2_PTR(self->path), time);
            edges[0] = vec_sub(position, side);
            edges[1] = vec_add(position, side);
            av1_fn_002b73d0(self, alpha, edges);
        }
    }
}
