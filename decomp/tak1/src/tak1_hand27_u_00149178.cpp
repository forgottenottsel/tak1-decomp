#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { f32 m[3][3]; } Matrix3;
struct Vector {
    ps2_u128 q;
    Vector() {}
    Vector(ps2_u128 from) { q = from; }
};
typedef struct {
    u8 pad000[0x4d0];
    ps2_u128 velocity;    /* 0x4d0 */
} Jar;
typedef struct { u8 pad00[0x2c]; s32 debris; } World;

extern "C" {
extern s32 av1_gp_00421f38;
extern const u8 av1_g_003e2180[312];  /* 26 Vec3: where each shard sits in the whole jar */
extern const char av1_g_00422d80[];   /* "napejar_break" */
extern u8 av1_g_0042cdf0[8];          /* random numbers */
extern f32 av1_fn_002c5f90(void *random, f32 low, f32 high);
extern s32 av1_fn_002a2f48(const char *name, const void *pos, const void *speed, s32 a3, s32 a4, f32 delay, f32 volume, s32 a7, f32 pitch, f32 range, s32 a10, s32 a11, s32 a12);
extern void av1_fn_00331c98(void *out, ps2_u128 direction, s32 a2, s32 a3, s32 a4); /* a matrix that looks along a direction */
extern s32 av1_fn_0014df00(s32 debris, s32 kind, ps2_u128 position, ps2_u128 velocity, ps2_u128 up, s32 a5, f32 scale);
}

#define WORLD ((World *)PS2_PTR(av1_gp_00421f38))
#define SHARDS ((const Vec3 *)(const void *)av1_g_003e2180)

static inline f32 lane_x(Vector v) { f32 f; PS2_MMI_W0_F(f, v.q); return f; }
static inline f32 lane_y(Vector v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v.q); return f; }
static inline f32 lane_z(Vector v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v.q); return f; }
static inline ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static inline ps2_u128 plus(Vector a, Vector b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a.q, b.q); return r; }
static inline ps2_u128 times(Vector v, f32 by) {
    ps2_u128 scaled;
    PS2_VU0J_QMTC2(scaled, by);
    PS2_VU0J_VBC(mul, x, xyzw, scaled, v.q, scaled);
    return scaled;
}
static inline ps2_u128 with_y(Vector v, f32 y) { ps2_u128 moved = v.q; PS2_VU0J_SETI_K(y, moved, y); return moved; }
static inline ps2_u128 load(const Vec3 *at) { ps2_u128 v; PS2_MMI_LOAD_UNALIGNED(v, at); return v; }

/* A vector turned by a matrix. */
static inline ps2_u128 turned(Vector v, const Matrix3 *by) {
    f32 x = lane_x(v);
    f32 y = lane_y(v);
    f32 z = lane_z(v);
    return vector(x * by->m[0][0] + y * by->m[1][0] + z * by->m[2][0], x * by->m[0][1] + y * by->m[1][1] + z * by->m[2][1],
                  x * by->m[0][2] + y * by->m[1][2] + z * by->m[2][2]);
}

/* Breaks the jar: plays its sound and sends its 26 shards flying away from the blow. */
extern "C" void func_00149178(Jar *self, Vector position, Vector direction) {
    if (WORLD->debris != 0) {
        Matrix3 turn;
        ps2_u128 centre;
        s32 i;
        av1_fn_002a2f48(av1_g_00422d80, &position.q, &direction.q, 0, 0, 0.0f, 2.0f, 0, 1.0f, 1.0f, 0, -1, 0);
        centre = plus(position, times(direction, 0.4f));
        av1_fn_00331c98(&turn, direction.q, 2, 1, 1);
        for (i = 0; i < 26; i++) {
            ps2_u128 offset = turned(load(&SHARDS[i]), &turn);
            ps2_u128 from = plus(centre, times(offset, 0.2f));
            ps2_u128 speed = times(offset, av1_fn_002c5f90(av1_g_0042cdf0, 2.0f, 4.0f));
            self->velocity = with_y(self->velocity, 0.0f);
            speed = plus(speed, self->velocity);
            f32 life = av1_fn_002c5f90(av1_g_0042cdf0, 0.8f, 1.2f);
            av1_fn_0014df00(WORLD->debris, 0, from, speed, direction.q, 0, life);
        }
    }
}
