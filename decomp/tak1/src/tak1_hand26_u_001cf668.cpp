#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define TO_RAIL 1

struct Matrix { f32 m[4][4]; };
struct Method { s16 delta; s16 pad; s32 fn; };

struct RailTable { u8 pad00[0x20]; Method nearest; };
struct Rail { u8 pad00[0x14]; s32 table; };

struct Player {
    u8 pad0000[0x40];
    ps2_u128 position;  /* 0x40 */
    u8 pad0050[0x30];
    ps2_u128 velocity;  /* 0x80 */
};

struct Board {
    s32 player;         /* 0x0000 */
    u8 pad0004[0xfd0];
    f32 rail_blend;     /* 0x0fd4, seconds until the board is on the rail */
    u8 pad0fd8[0x78];
    s32 mode;           /* 0x1050 */
    s32 rail;           /* 0x1054 */
};

extern "C" {
extern ps2_u128 av1_fn_001c8a38(s32 rail, f32 place);
extern ps2_u128 av1_fn_001c8ad0(s32 rail, f32 place);
extern ps2_bool8 av1_fn_001c8b88(s32 rail, ps2_u128 velocity, f32 place);
extern void av1_fn_001cd920(const void *self, void *matrix);
extern ps2_u128 av1_fn_001cdeb8(const void *self, s32 a1);
extern s32 av1_fn_002d2be0(void);
extern s32 av1_fn_002d2d98(s32 world, const void *name);
extern s32 av1_fn_002d30f0(s32 world, ps2_u128 position, s32 kind);
extern f32 av1_g_0042b860;    /* degrees to radians */
extern u8 av1_g_00422058[];   /* "rail" */
}

#define PLAYER(self) ((Player *)PS2_PTR((self)->player))

static inline f32 y_of(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static inline ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static inline ps2_u128 number(f32 f) { ps2_u128 v; PS2_VU0J_QMTC2(v, f); return v; }
static inline ps2_u128 add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static inline ps2_u128 subtract(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }
static inline ps2_u128 scaled(ps2_u128 v, f32 by) { ps2_u128 r; PS2_VU0J_VBC(mul, x, xyzw, r, v, number(by)); return r; }
static inline ps2_u128 cross(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_ACC(held);
    PS2_VU0J_OPMULA_H(held, a, b);
    PS2_VU0J_OPMSUB_H(r, b, a, held);
    return r;
}
/* The dot product, in lane x. */
static inline ps2_u128 dot_lane(ps2_u128 a, ps2_u128 b) {
    ps2_u128 sum, products, one;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, products, a, b);
    PS2_VU0J_ADDAY_H(acc, products);
    PS2_VU0J_MADDZ_H(sum, one, acc, products);
    return sum;
}
static inline f32 x_of(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static inline f32 dot(ps2_u128 a, ps2_u128 b) { return x_of(dot_lane(a, b)); }
static inline f32 cosine(f32 angle) { f32 r; PS2_VU0J_MICRO1(r, 0xb0, angle); return r; }
static inline f32 radians(f32 degrees) { return degrees * av1_g_0042b860; }
static inline ps2_u128 up_of(const Matrix *axes) { return vector(axes->m[1][0], axes->m[1][1], axes->m[1][2]); }
static inline ps2_u128 world_up() { return vector(0.0f, 1.0f, 0.0f); }
/* The upward direction at right angles to a rail. */
static inline ps2_u128 up_from(ps2_u128 along) { return cross(cross(along, world_up()), along); }
/* Whether a board with this velocity can go on from here. */
static inline bool is_free(s32 rail, ps2_u128 velocity, f32 place) { return !av1_fn_001c8b88(rail, velocity, place); }

/* Close enough to step on: less than half a unit above the board and less than two units away. */
static inline bool within_reach(ps2_u128 offset) { return y_of(offset) < 0.5f && dot(offset, offset) < 4.0f; }
/* Whether a board with this upward direction stands on top of the rail. */
static inline bool is_above(ps2_u128 up, ps2_u128 along) {
    return dot(up, up_from(along)) > cosine(radians(90.0f));
}
static inline f32 rail_nearest(s32 rail, ps2_u128 position) {
    const Method *nearest = &((RailTable *)PS2_PTR(((Rail *)PS2_PTR(rail))->table))->nearest;
    return PS2_CALLFN(f32, (s32, ps2_u128), nearest->fn)(rail + nearest->delta, position);
}


/* Moves the board by its velocity, after sending it to the nearest rail if it can step on one. */
extern "C" void func_001CF668(Board *self, f32 dt) {
    Matrix matrix;
    s32 world = av1_fn_002d2be0();
    s32 rail = av1_fn_002d30f0(world, PLAYER(self)->position, av1_fn_002d2d98(av1_fn_002d2be0(), av1_g_00422058));

    if (rail) {
        f32 place = rail_nearest(rail, PLAYER(self)->position);
        ps2_u128 offset = subtract(av1_fn_001c8a38(rail, place), PLAYER(self)->position);
        if (within_reach(offset) && is_free(rail, av1_fn_001cdeb8(self, 0), place)) {
            av1_fn_001cd920(self, &matrix);
            if (is_above(up_of(&matrix), av1_fn_001c8ad0(rail, place))) {
                self->rail_blend = 0.1f;
                self->mode = TO_RAIL;
                self->rail = rail;
            }
        }
    }
    PLAYER(self)->position = add(PLAYER(self)->position, scaled(PLAYER(self)->velocity, dt));
}
