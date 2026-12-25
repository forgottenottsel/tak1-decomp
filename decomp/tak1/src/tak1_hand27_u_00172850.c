#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { ps2_u128 q; } Vector;
typedef union { Vector rows[4]; f32 f[4][4]; } Matrix; /* the last row is the position */
typedef struct { u8 pad00[0x10]; Matrix matrix; } Node;
typedef struct { u8 pad00[0xa4]; s32 node; } Actor;
typedef struct { u8 pad00[0xc8]; s32 actor; } Script;

extern s32 av1_fn_002be098(void *script, s32 argument); /* the address of a script argument */
extern void av1_fn_002a0020(void *from, void *to, void *middle, s32 kind, f32 a, f32 b, f32 c, f32 d);

static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
static __inline__ ps2_u128 zero(void) { ps2_u128 v; PS2_MMI_ZERO_NV(v); return v; }

/* One step along z. */
static __inline__ ps2_u128 unit_z(void) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, 1.0f, 0.0f);
    PS2_MMI_PEXTLW_NV(v, 0.0f, v);
    return v;
}

static __inline__ ps2_u128 times(ps2_u128 v, f32 k) {
    ps2_u128 q, r;
    PS2_VU0J_QMTC2(q, k);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, q);
    return r;
}

static __inline__ ps2_u128 to_world(const Matrix *m, ps2_u128 point) {
    ps2_u128 r;
    PS2_VU0J_MATMUL_POINT(r, point, m->rows[0].q, m->rows[1].q, m->rows[2].q, m->rows[3].q);
    return r;
}
static __inline__ void store(Vec3 *to, ps2_u128 v) {
    PS2_MMI_SW_W0(&to->x, v);
    to->y = lane_y(v);
    to->z = lane_z(v);
}

/* Moves a matrix, leaving its fourth lane alone. */
static __inline__ void move_to(Matrix *m, ps2_u128 v) {
    PS2_MMI_SW_W0(&m->f[3][0], v);
    m->f[3][1] = lane_y(v);
    m->f[3][2] = lane_z(v);
}

/* Script function: moves an actor's node to the origin, starts an effect along it and gives the point it ends at. */
void func_00172850(Script *script, s32 argument) {
    Vec3 *result = (Vec3 *)PS2_PTR(av1_fn_002be098(script, argument));
    Matrix *m = &((Node *)PS2_PTR(((Actor *)PS2_PTR(script->actor))->node))->matrix;
    Vector from, to, middle;
    ps2_u128 end, origin, ahead;

    origin = zero();
    from.q = to_world(m, origin);
    move_to(m, origin);
    ahead = unit_z();
    end = to_world(m, times(ahead, 2.0f));
    to.q = end;
    store(result, end);
    middle.q = to_world(m, times(ahead, 1.0f));
    av1_fn_002a0020(&from, &to, &middle, 8, 4.2f, 9.5f, 7.1f, 7.1f);
}
