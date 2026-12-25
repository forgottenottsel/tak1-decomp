#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

enum { SECTORS = 12 };                  /* of 30 degrees; bits 16 to 20 of a mask are sectors 11, 0, 1, 2 and 3 */
enum { AHEAD = 0xe0000 };               /* the middle three of the five */
enum { TYPE_SMALL = 2, TYPE_WIDE = 3 };

typedef struct { f32 m[9]; } Mat3;
typedef struct {
    u8 pad000[0x40];
    ps2_u128 position;     /* 0x040 */
    u8 pad050[0x225];
    u8 is_attacking;       /* 0x275 */
    u8 is_hurt;            /* 0x276 */
    u8 is_dying;           /* 0x277 */
    u8 pad278[0x48];
    ps2_u128 rotation;     /* 0x2c0 */
    u8 pad2d0[0x284];
    f32 walk_speed;        /* 0x554 */
    u8 pad558[0x264];
    f32 range;             /* 0x7bc */
    u8 pad7c0[8];
    s32 type;              /* 0x7c8 */
    u8 pad7cc[0x60];
    f32 turn_time;         /* 0x82c */
    u8 pad830[0x10];
    ps2_u128 home;         /* 0x840 */
    u8 pad850[0x30];
    f32 drift;             /* 0x880 */
    f32 drift_step;        /* 0x884 */
    s32 drift_timer;       /* 0x888 */
    f32 drift_limit;       /* 0x88c */
    u8 pad890[0x80];
    s32 turn;              /* 0x910: the frame of four in which it looks around */
    s32 walls;             /* 0x914 */
    s32 blocked;           /* 0x918 */
    u8 must_look;          /* 0x91c */
} Creature;
typedef struct { u8 pad000[0x27c]; s32 frame; } Game;

extern "C" {
extern s32 av1_gp_00421f38;            /* Game */
extern f32 av1_g_0042b840;             /* pi */
extern f32 av1_g_0042b844;             /* 2 pi */
extern f32 av1_g_0042b860;             /* degrees to radians */
extern u8 av1_g_0042c6a8[8];
extern u8 av1_g_0042cdf0[8];            /* random numbers */
extern f32 av1_fn_002c5f90(void *random, f32 low, f32 high);
extern s32 av1_fn_002c5ea0(void *random, s32 highest);
extern f32 av1_fn_0037cdc8(f32 y, f32 x);
extern void av1_fn_00311710(void *self, f32 speed);
extern s32 av1_fn_00313090(void *self, f32 a1, f32 a2, void *kinds);
extern s32 av1_fn_00317d80(void *self, f32 a1, f32 a2);
extern void av1_fn_003293c0(void *self, f32 heading, f32 time, f32 a3, f32 a4);
extern void *av1_fn_00380e38(void *dst, s32 val, u32 len);
void func_0018ACA8(Creature *self);
}

static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ ps2_u128 with_y(ps2_u128 v, f32 y) { PS2_VU0J_SETI_K(y, v, y); return v; }
static __inline__ ps2_u128 minus(const ps2_u128 *a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, *a, b); return r; }
static __inline__ f32 dot(ps2_u128 a, ps2_u128 b) {
    ps2_u128 one, products, sum;
    PS2_VU0J_ACC(acc);
    f32 r;
    PS2_VU0J_V3(mul, xyzw, products, a, b);
    PS2_VU0J_ONE(one);
    PS2_VU0J_ADDAY_H(acc, products);
    PS2_VU0J_MADDZ_H(sum, one, acc, products);
    PS2_MMI_W0_F(r, sum);
    return r;
}
static __inline__ f32 length_squared(ps2_u128 v) { return dot(v, v); }
static __inline__ bool is_outside(ps2_u128 offset, f32 range) { return length_squared(offset) > range * range; }
static __inline__ f32 plus_y(f32 a, ps2_u128 v) {
    ps2_u128 sum;
    f32 r;
    PS2_VU0J_QMTC2(sum, a);
    PS2_VU0J_VBC(add, y, x, sum, sum, v);
    PS2_VU0J_QMFC2(r, sum);
    return r;
}

/* The angle within -pi to pi; one far out of range becomes 0. */
static __inline__ f32 wrap_angle(f32 angle) {
    if (angle > 1000.0f || angle < -1000.0f) angle = 0.0f;
    while (angle < -av1_g_0042b840) angle += av1_g_0042b844;
    while (angle > av1_g_0042b840) angle -= av1_g_0042b844;
    return angle;
}
static __inline__ f32 radians(f32 degrees) { return av1_g_0042b860 * degrees; }
static __inline__ s32 is_attacking(const Creature *self) { return self->is_attacking; }
static __inline__ s32 is_hurt(const Creature *self) { return self->is_hurt; }
static __inline__ s32 is_dying(const Creature *self) { return self->is_dying; }
static __inline__ bool is_busy(const Creature *self) { return is_attacking(self) || is_hurt(self) || is_dying(self); }

/* Adds the sectors that lead away from home, which is at this angle. */
static __inline__ void add_sectors_away(s32 *sectors, f32 angle) {
    if (angle > radians(135.0f) || angle < radians(-135.0f)) return;
    if (angle > radians(105.0f)) *sectors = 0x100000;
    else if (angle > radians(75.0f)) *sectors = 0x180000;
    else if (angle > radians(45.0f)) *sectors = 0x1c0000;
    else if (angle > radians(15.0f)) *sectors = 0x1e0000;
    else if (angle > radians(-15.0f)) *sectors = 0x1f0000;
    else if (angle > radians(-45.0f)) *sectors = 0xf0000;
    else if (angle > radians(-75.0f)) *sectors = 0x70000;
    else if (angle > radians(-105.0f)) *sectors = 0x30000;
    else *sectors = 0x10000;
}

/* Steers a wandering creature: looks for walls and the edge of its range every fourth frame and turns to a free sector. */
void func_0018ACA8(Creature *self) {
    if (self->must_look || self->turn == ((const Game *)PS2_PTR(av1_gp_00421f38))->frame % 4) {
        s32 away = 0;
        ps2_u128 offset;
        f32 heading;
        self->must_look = 0;
        self->walls = 0;
        self->blocked = 0;
        if (self->type == TYPE_SMALL) self->walls = av1_fn_00317d80(self, 1.0f, 0.5f);
        else if (self->type == TYPE_WIDE) self->walls = av1_fn_00313090(self, 1.0f, 1.5f, av1_g_0042c6a8);
        else self->walls = av1_fn_00313090(self, 1.0f, 0.5f, av1_g_0042c6a8);
        offset = with_y(minus(&self->position, self->home), 0.0f);
        heading = av1_fn_0037cdc8(vec_x(offset), vec_z(offset));
        {
            f32 now = vec_y(self->rotation);
            f32 facing = now;
            if (is_outside(offset, self->range)) add_sectors_away(&away, wrap_angle(heading - now));
            if (self->walls & 0x10) self->walls |= 0x100000;
            if (self->walls & 8) self->walls |= 0x80000;
            if (self->walls & 4) self->walls |= 0x40000;
            if (self->walls & 2) self->walls |= 0x20000;
            if (self->walls & 1) self->walls |= 0x10000;
            self->blocked = self->walls | away;
            if ((self->blocked & AHEAD) && !is_busy(self)) {
                s32 unused[4];
                s32 taken[SECTORS];
                s32 left;
                s32 i;
                s32 sector;
                f32 jitter;
                av1_fn_00380e38(unused, 0, sizeof(unused));
                av1_fn_00380e38(taken, 0, sizeof(taken));
                left = SECTORS;
                if (self->blocked & 0x10000) taken[11] = taken[10] = taken[9] = 1;
                if (self->blocked & 0x20000) taken[0] = taken[11] = taken[10] = 1;
                if (self->blocked & 0x40000) taken[1] = taken[0] = taken[11] = 1;
                if (self->blocked & 0x80000) taken[2] = taken[1] = taken[0] = 1;
                if (self->blocked & 0x100000) taken[3] = taken[2] = taken[1] = 1;
                for (i = 0; i < SECTORS; i++)
                    if (taken[i]) left--;
                sector = av1_fn_002c5ea0(av1_g_0042cdf0, left - 1);
                for (i = 0; i < SECTORS; i++) {
                    if (taken[i]) continue;
                    if (sector == 0) {
                        sector = i;
                        break;
                    }
                    sector--;
                }
                jitter = av1_fn_002c5f90(av1_g_0042cdf0, -15.0f, 15.0f);
                facing += (jitter + (f32)sector * 30.0f) * av1_g_0042b860;
                av1_fn_003293c0(self, facing, 3.0f, 0.0f, 0.0f);
                self->drift = 0.0f;
            }
        }
    }
    if (!(self->blocked & AHEAD) && !is_busy(self)) {
        if (--self->drift_timer <= 0) {
            self->drift += av1_fn_002c5f90(av1_g_0042cdf0, -self->drift_step, self->drift_step);
            if (self->drift > self->drift_limit) self->drift = self->drift_limit;
            if (self->drift < -self->drift_limit) self->drift = -self->drift_limit;
            self->drift_timer = 10;
        }
        av1_fn_003293c0(self, plus_y(self->drift * av1_g_0042b860, self->rotation), self->turn_time, 0.0f, 0.0f);
    }
    if (!(self->walls & AHEAD)) av1_fn_00311710(self, self->walk_speed);
}
