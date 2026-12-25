#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[0x40]; ps2_u128 position; u8 pad50[0x334]; f32 heading; } Actor;
typedef struct { u8 pad00[0x50]; u8 snapped; } Follow;
typedef struct {
    s32 actor;           /* 0x0000 */
    u8 pad0004[0x33c];
    u8 path[0xc05];      /* 0x0340 */
    u8 airborne;         /* 0x0f45 */
    u8 pad0f46[0xa];
    u8 on_ground;         /* 0x0f50 */
    u8 pad0f51[7];
    u8 leaning_left;     /* 0x0f58 */
    u8 leaning_right;    /* 0x0f59 */
    u8 pad0f5a[0x16];
    u8 swing[0x48];      /* 0x0f70 */
    f32 pitch;           /* 0x0fb8 */
    f32 bank;            /* 0x0fbc */
    u8 pad0fc0[0x2d];
    u8 splatted;         /* 0x0fed */
    u8 pad0fee[6];
    s32 wall;            /* 0x0ff4 */
    u8 pad0ff8[0x28];
    u8 frozen;           /* 0x1020 */
    u8 pad1021[7];
    u8 launched;         /* 0x1028 */
    u8 pad1029[0x27];
    Follow follow;       /* 0x1050 */
    u8 pad10a1[0x15f];
    ps2_u128 velocity;   /* 0x1200 */
} Board;
typedef struct { u8 pad000[0x1a0]; s32 vtable; } Trail;
typedef struct { s16 adjust; s16 index; s32 call; } Method;

extern f32 av1_g_0042b864;
extern s32 av1_g_004350c8[7];
extern s32 av1_gp_00426074;
extern u8 av1_gp_00426078;
extern void av1_fn_00100340(void *follow, s32 mode);
extern void av1_fn_00100750(void *follow, s32 axis, f32 value);
extern void av1_fn_0011e578(void);
extern void av1_fn_001ccb70(void *board, const void *tilt);
extern void av1_fn_001cfd50(void *board, ps2_u128 forward, ps2_u128 up);
extern void av1_fn_0021fd58(u32 channels, s32 mask);
extern void av1_fn_00288480(void *swing);
extern void av1_fn_002b2da0(s32 image);
extern void av1_fn_002d24e0(const void *from, void *to, f32 degrees, f32 distance);
extern void av1_fn_0033fcd8(void *path);
extern void av1_fn_00340f18(void *path);

static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ ps2_u128 no_vector(void) { ps2_u128 v; PS2_MMI_ZERO_NV(v); return v; }
typedef struct { ps2_u128 q; } Number;
static __inline__ Number number(f32 value) { Number n; PS2_FPU_MFC1_Q(n.q, value); return n; }
static __inline__ f32 value_of(Number n) { f32 r; PS2_MMI_W0_F(r, n.q); return r; }
static __inline__ Number vec_length(ps2_u128 v) {
    ps2_u128 squares, sum;
    f32 r;
    PS2_VU0J_ONE(sum);
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_ADDAY_MADDZK(sum, squares);
    PS2_VU0J_QMFC2(r, sum);
    PS2_FPU_SQRT_S(r, r);
    return number(r);
}
static __inline__ void vec_scale(ps2_u128 *v, f32 by) {
    ps2_u128 k;
    PS2_VU0J_QMTC2(k, by);
    PS2_VU0J_VBC(mul, x, xyzw, *v, *v, k);
}
static __inline__ void vec_normalize(ps2_u128 *v) { vec_scale(v, 1.0f / value_of(vec_length(*v))); }

static __inline__ void trail_delete(Trail *trail) {
    if (trail) {
        const Method *m = (const Method *)PS2_PTR(trail->vtable + 8);
        PS2_CALLFN(void, (s32, s32), m->call)(PS2_ADDR(trail) + m->adjust, 3);
    }
}

/* Puts the board and its rider at a place, standing still and upright and looking along `heading`. */
void func_001C9D38(Board *self, ps2_u128 position, f32 heading) {
    ps2_u128 up, level, origin, forward;
    Follow *follow = &self->follow;
    s32 i;

    up = vector(0.0f, 1.0f, 0.0f);
    ((Actor *)PS2_PTR(self->actor))->position = position;
    ((Actor *)PS2_PTR(self->actor))->heading = heading;
    self->on_ground = 0;
    self->leaning_left = 0;
    self->leaning_right = 0;
    av1_fn_00100340(follow, 0);
    av1_fn_00100750(follow, 0, 0.0f);
    av1_fn_00100750(follow, 1, 0.0f);
    av1_fn_00100750(follow, 2, 0.0f);
    level = vector(0.0f, 0.0f, 0.0f);
    av1_fn_001ccb70(self, &level);
    follow->snapped = 1;
    self->airborne = 0;
    self->velocity = no_vector();
    origin = no_vector();
    av1_fn_002d24e0(&origin, &forward, heading * av1_g_0042b864 + 90.0f, 1.0f);
    PS2_VU0J_SETI_K(y, forward, 0.0f);
    vec_normalize(&forward);
    av1_fn_001cfd50(self, forward, up);
    self->bank = 0.0f;
    self->pitch = 0.0f;
    self->splatted = 0;
    av1_gp_00426078 = 0;
    self->frozen = 0;
    for (i = 0; i < 7; i++) {
        trail_delete((Trail *)PS2_PTR(av1_g_004350c8[i]));
        av1_g_004350c8[i] = 0;
    }
    if (av1_gp_00426074) av1_fn_002b2da0(av1_gp_00426074);
    av1_gp_00426074 = 0;
    av1_fn_0021fd58(0x1b000080, -1);
    av1_fn_00340f18(self->path);
    av1_fn_0033fcd8(self->path);
    self->wall = 0;
    av1_fn_00288480(self->swing);
    if (self->launched) av1_fn_0011e578();
}
