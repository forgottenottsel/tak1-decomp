#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { ps2_u128 row[4]; } Matrix;
typedef struct { u8 pad0[0x10]; Matrix world; } Node;

extern s32 av1_fn_0030bb68(void *args);
extern f32 av1_fn_0030ba78(void *args, void *key, void *fallback);
extern void *av1_fn_002c4db0(void *scene, s32 name, s32 flags);
extern void av1_fn_0029e208(void *pos, s32 a1, s32 a2, s32 a3, f32 radius, f32 range, f32 speed, f32 accel, f32 amplitude,
                            f32 damping, f32 life);
extern u8 av1_g_0042cf10[];
extern u8 av1_g_00444350[];
extern u8 av1_g_00423130[];
extern u8 av1_g_004231b0[];
extern u8 av1_g_004222c0[];
extern u8 av1_g_004231c0[];
extern u8 av1_g_003f3a90[];
extern u8 av1_g_004222d8[];
extern u8 av1_g_00422278[];
extern u8 av1_g_00422280[];

static __inline__ ps2_u128 zero_vector(void) {
    ps2_u128 v;
    PS2_VU0J_VF0_VF0(sub, xyzw, v);
    return v;
}

static __inline__ ps2_u128 transform_point(const Matrix *m, ps2_u128 p) {
    ps2_u128 r;
    PS2_VU0J_MATMUL_POINT(r, p, m->row[0], m->row[1], m->row[2], m->row[3]);
    return r;
}

/* Script op: starts a shock wave at a named node, with its shape read from the arguments. */
void func_00154460(void) {
    s32 name = av1_fn_0030bb68(av1_g_0042cf10);
    Node *node;
    ps2_u128 pos;
    f32 radius, range, speed, accel, amplitude, damping, life;

    if (name == 0) return;
    node = av1_fn_002c4db0(av1_g_00444350, name, 0);
    if (node == 0) return;
    radius = av1_fn_0030ba78(av1_g_0042cf10, av1_g_004231b0, av1_g_00423130);
    range = av1_fn_0030ba78(av1_g_0042cf10, av1_g_004222c0, av1_g_00423130);
    speed = av1_fn_0030ba78(av1_g_0042cf10, av1_g_004231c0, av1_g_00423130);
    accel = av1_fn_0030ba78(av1_g_0042cf10, av1_g_003f3a90, av1_g_00423130);
    amplitude = av1_fn_0030ba78(av1_g_0042cf10, av1_g_004222d8, av1_g_00423130);
    damping = av1_fn_0030ba78(av1_g_0042cf10, av1_g_00422278, av1_g_00423130);
    life = av1_fn_0030ba78(av1_g_0042cf10, av1_g_00422280, av1_g_00423130);
    pos = transform_point(&node->world, zero_vector());
    av1_fn_0029e208(&pos, 0, 0, 0, radius, range, speed, accel, amplitude, damping, life);
}
