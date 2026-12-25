#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 m[9]; } Matrix3;
struct Uv {
    f32 u, v;
    Uv() {}
};
/* The constructors do nothing; the loops over arrays stay in the program. */
struct Vector {
    ps2_u128 v;
    Vector() {}
};

/* The timer shown on screen: a picture whose filled part grows, swinging about a pivot. */
typedef struct {
    f32 x, y, width, height;    /* 0x00, in 512x448 pixels */
    f32 swing_speed;            /* 0x10 */
    f32 swing_size;             /* 0x14 */
    f32 empty, full;            /* 0x18, parts of the picture */
    ps2_u128 pivot;             /* 0x20 */
    s32 texture;                /* 0x30 */
    s32 quad[2];                /* 0x34 */
} Timer;

extern "C" {
extern s32 av1_gp_00424098; /* the timer */
extern u8 av1_g_0043f9a0[];
extern f32 av1_fn_002be0f8(s32 mission, s32 kind);
extern s32 av1_fn_002b28c0(s32 id, s32 type, s32 group, s32 flags, void *corners, void *uv, s32);
}

typedef struct { u8 pad00[0x20]; f32 seconds; } Clock;
#define CLOCK ((const Clock *)(const void *)av1_g_0043f9a0)

static __inline__ f32 lane_x(ps2_u128 v) { f32 x; PS2_MMI_W0_F(x, v); return x; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ f32 sine(f32 angle) { f32 r; PS2_VU0J_MICRO1(r, 0x88, angle); return r; }
static __inline__ void sine_cosine(f32 angle, f32 *sine, f32 *cosine) { PS2_VU0J_MICRO2(*sine, *cosine, 0xd0, angle); }
static __inline__ void set_rotation_z(Matrix3 *r, f32 angle) {
    f32 s;
    f32 c;
    sine_cosine(angle, &s, &c);
    r->m[0] = c;    r->m[1] = s;    r->m[2] = 0.0f;
    r->m[3] = -s;   r->m[4] = c;    r->m[5] = 0.0f;
    r->m[6] = 0.0f; r->m[7] = 0.0f; r->m[8] = 1.0f;
}
static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 rotate_back(const Matrix3 *m, ps2_u128 v) {
    f32 x = lane_x(v);
    f32 y = lane_y(v);
    f32 z = lane_z(v);
    return vec_make(x * m->m[0] + y * m->m[3] + z * m->m[6], x * m->m[1] + y * m->m[4] + z * m->m[7],
                    x * m->m[2] + y * m->m[5] + z * m->m[8]);
}


static __inline__ void set_uv(Uv *at, f32 u, f32 v) {
    at->u = u;
    at->v = v;
}
static __inline__ void turn_corners(const Timer *timer, const Matrix3 *turn, Vector *corners) {
    s32 i;
    for (i = 0; i < 4; i++) corners[i].v = vec_add(rotate_back(turn, vec_sub(corners[i].v, timer->pivot)), timer->pivot);
}
/* The corners and texture coordinates of the whole picture, or of the part of it below `part`, in screen units. */
static __inline__ void place(const Timer *timer, Vector *corners, Uv *uv) {
    f32 left = timer->x * 0.001953125f;
    f32 right = (timer->x + timer->width) * 0.001953125f;
    f32 top = timer->y * 0.002232143f;
    f32 bottom = (timer->y + timer->height) * 0.002232143f;
    corners[0].v = vec_make(left, top, 0.0f);
    corners[1].v = vec_make(right, top, 0.0f);
    corners[2].v = vec_make(right, bottom, 0.0f);
    corners[3].v = vec_make(left, bottom, 0.0f);
    set_uv(&uv[0], 0.0f, 0.0f);
    set_uv(&uv[1], 0.0f, 1.0f);
    set_uv(&uv[2], 1.0f, 1.0f);
    set_uv(&uv[3], 1.0f, 0.0f);
}
static __inline__ void place_part(const Timer *timer, Vector *corners, Uv *uv, f32 part) {
    f32 left = timer->x * 0.001953125f;
    f32 right = (timer->x + timer->width) * 0.001953125f;
    f32 top = (timer->y + timer->height * part) * 0.002232143f;
    f32 bottom = (timer->y + timer->height) * 0.002232143f;
    corners[0].v = vec_make(left, top, 0.0f);
    corners[1].v = vec_make(right, top, 0.0f);
    corners[2].v = vec_make(right, bottom, 0.0f);
    corners[3].v = vec_make(left, bottom, 0.0f);
    set_uv(&uv[0], part, 0.0f);
    set_uv(&uv[1], part, 1.0f);
    set_uv(&uv[2], 1.0f, 1.0f);
    set_uv(&uv[3], 1.0f, 0.0f);
}
static __inline__ f32 clamp(f32 x, f32 low, f32 high) {
    PS2_FPU_MAX_S(x, x, low);
    PS2_FPU_MIN_S(x, x, high);
    return x;
}
static __inline__ void draw_quad(s32 quad, s32 group, void *corners, void *uv) {
    av1_fn_002b28c0(quad, 0x8000, group, 0x108, corners, uv, 0);
}
static __inline__ void draw(const Timer *timer, f32 progress) {
    Vector corners[4];
    Uv uv[4];
    Matrix3 turn;
    f32 filled;
    filled = clamp(timer->empty + progress * (timer->full - timer->empty), timer->empty, timer->full);
    set_rotation_z(&turn, sine(CLOCK->seconds * timer->swing_speed) * timer->swing_size);
    place(timer, corners, uv);
    turn_corners(timer, &turn, corners);
    draw_quad(timer->quad[0], 0x1ffe, corners, uv);
    place_part(timer, corners, uv, filled);
    turn_corners(timer, &turn, corners);
    draw_quad(timer->quad[1], 0x1fff, corners, uv);
}

/* Draws the timer: the whole picture, then the part of it that the mission's progress has filled. */
extern "C" void func_00179650(s32 mission, s32 kind) {
    f32 progress = clamp(av1_fn_002be0f8(mission, kind), 0.0f, 1.0f);
    if (av1_gp_00424098 != 0) draw((const Timer *)PS2_PTR(av1_gp_00424098), progress);
}
