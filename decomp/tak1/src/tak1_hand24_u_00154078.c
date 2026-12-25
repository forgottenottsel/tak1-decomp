#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef union { ps2_u128 row[4]; f32 cell[4][4]; } Matrix;
typedef struct { u8 pad0[0x10]; Matrix world; } Node;

extern s32 av1_fn_0030bb68(void *args);
extern f32 av1_fn_0030ba78(void *args, void *key, void *fallback);
extern void *av1_fn_002c4db0(void *scene, s32 name, s32 flags);
extern void av1_fn_0029e048(void *pos, s32 a1, s32 a2, s32 a3, f32 strength, f32 start, f32 step, f32 least, f32 most,
                            f32 damping, f32 life);
extern u8 av1_g_0042cf10[];
extern u8 av1_g_00444350[];
extern u8 av1_g_00423130[];
extern u8 av1_g_00422228[];
extern u8 av1_g_00422278[];
extern u8 av1_g_00422280[];
extern u8 av1_g_00423170[];
extern u8 av1_g_00423180[];
extern u8 av1_g_00423190[];
extern u8 av1_g_004231a0[];

static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ ps2_u128 vec_zero(void) { ps2_u128 v; PS2_MMI_ZERO_NV(v); return v; }
static __inline__ ps2_u128 vec_scaled(ps2_u128 v, f32 s) {
    ps2_u128 k;
    PS2_VU0J_QMTC2(k, s);
    PS2_VU0J_VBC(mul, x, xyzw, k, v, k);
    return k;
}
static __inline__ ps2_u128 transform_point(const Matrix *m, ps2_u128 p) {
    ps2_u128 r;
    PS2_VU0J_MATMUL_POINT_H(r, p, m->row[0], m->row[1], m->row[2], m->row[3]);
    return r;
}
static __inline__ void matrix_set_position(Matrix *m, ps2_u128 pos) {
    PS2_MMI_SW_W0(&m->cell[3][0], pos);
    m->cell[3][1] = lane_y(pos);
    m->cell[3][2] = lane_z(pos);
}

/* Script op: starts a directed shock at a named node, with its shape read from the arguments. */
void func_00154078(void) {
    s32 name = av1_fn_0030bb68(av1_g_0042cf10);
    Node *node;
    ps2_u128 way;
    f32 strength, reach, damping, life, start, step, least, most;

    if (name == 0) return;
    node = av1_fn_002c4db0(av1_g_00444350, name, 0);
    if (node == 0) return;
    strength = av1_fn_0030ba78(av1_g_0042cf10, av1_g_00422228, av1_g_00423130);
    reach = av1_fn_0030ba78(av1_g_0042cf10, av1_g_00422228, av1_g_00423130);
    damping = av1_fn_0030ba78(av1_g_0042cf10, av1_g_00422278, av1_g_00423130);
    life = av1_fn_0030ba78(av1_g_0042cf10, av1_g_00422280, av1_g_00423130);
    start = av1_fn_0030ba78(av1_g_0042cf10, av1_g_00423170, av1_g_00423130);
    step = av1_fn_0030ba78(av1_g_0042cf10, av1_g_00423180, av1_g_00423130);
    least = av1_fn_0030ba78(av1_g_0042cf10, av1_g_00423190, av1_g_00423130);
    most = av1_fn_0030ba78(av1_g_0042cf10, av1_g_004231a0, av1_g_00423130);
    matrix_set_position(&node->world, vec_zero());
    way = transform_point(&node->world, vec_scaled(vec_make(0.0f, 0.0f, 1.0f), reach));
    av1_fn_0029e048(&way, 0, 0, 0, strength, start, step, least, most, damping, life);
}
