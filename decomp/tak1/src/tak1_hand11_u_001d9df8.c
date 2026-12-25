#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad000[0xa4];
    s32 animator; /* 0xa4 */
    u8 pad0a8[0x1c0];
    s32 kind; /* 0x268 */
    u8 pad26c[0x54];
    ps2_u128 rotation; /* 0x2c0 */
    u8 pad2d0[0x3b6c];
    s32 camera; /* 0x3e3c */
} Actor;

typedef struct {
    s32 actor;
    u8 pad004[0x37c];
    s32 mount; /* 0x380 */
} Mover;

typedef struct {
    s32 actor;
    u8 pad004[0x98];
    s32 mover; /* 0x9c */
    u8 pad0a0[0x70];
    f32 pace; /* 0x110 */
    f32 turn; /* 0x114 */
    u8 pad118[8];
    f32 blend; /* 0x120 */
    u8 finished; /* 0x124 */
} Rider;

extern f32 av1_g_0042b840; /* pi */
extern f32 av1_g_0042b844; /* 2 pi */
extern s32 av1_fn_002be8c8(s32 animator, s32 layer);
extern s32 av1_fn_001c2ac8(f32 x, f32 y);
extern f32 av1_fn_001c2b28(f32 x, f32 y);
extern f32 av1_fn_001c2b08(f32 x, f32 y);
extern f32 av1_fn_001ac988(void *view);
extern void av1_fn_001da188(void *self);
extern void av1_fn_00329d08(s32 actor, f32 yaw, f32 speed, f32 delay);
extern void av1_fn_00311710(s32 self, f32 speed);
extern void av1_fn_002c1858(u8 *track, f32 value);

/* Angle wrapped to [-pi, pi]; anything absurdly large counts as 0. */
static __inline__ f32 wrap_angle(f32 a) {
    if (a > 1000.0f || a < -1000.0f) a = 0.0f;
    while (a < -av1_g_0042b840) a += av1_g_0042b844;
    while (av1_g_0042b840 < a) a -= av1_g_0042b844;
    return a;
}
static __inline__ f32 minus_y(f32 a, const ps2_u128 *v) {
    ps2_u128 q;
    f32 r;
    PS2_VU0J_QMTC2(q, a);
    PS2_VU0J_VBC(sub, y, x, q, q, *v);
    PS2_VU0J_QMFC2(r, q);
    return r;
}
/* Wraps an angle that is at most one turn off. */
static __inline__ f32 wrap_once(f32 a) {
    if (a < -av1_g_0042b840) a += av1_g_0042b844;
    else if (a > av1_g_0042b840) a -= av1_g_0042b844;
    return a;
}

/* Kind of the camera's view; 0 when it has none. Each table entry holds a this-adjustment and an address. */
static __inline__ s32 view_kind(s32 camera) {
    s32 view = *(s32 *)PS2_PTR(camera + 0x84);
    s32 table, kind;
    if (view == 0) {
        kind = 0;
    } else {
        table = *(s32 *)PS2_PTR(view + 0xc);
        kind = PS2_CALLFN(s32, (s32), *(s32 *)PS2_PTR(table + 0x2c))(view + *(s16 *)PS2_PTR(table + 0x28));
    }
    return kind;
}

/* Steers the mount with the stick (x, y), relative to the camera. */
void func_001D9DF8(Rider *self, f32 x, f32 y) {
    s32 mount = ((const Mover *)PS2_PTR(self->mover))->mount;
    if ((av1_fn_002be8c8(((const Actor *)PS2_PTR(self->actor))->animator, 0) & 0xff00) == 0x2c00) {
        self->blend = x * 0.5f + 0.5f;
        if (self->blend == 0.5f) self->blend = 0.3f;
    }
    if (mount != 0 && ((const Actor *)PS2_PTR(mount))->kind == 12 && !self->finished) {
        s32 kind = 0;
        s32 camera = ((const Actor *)PS2_PTR(((const Mover *)PS2_PTR(self->mover))->actor))->camera;
        f32 push;
        f32 dead;
        if (av1_fn_001c2ac8(x, y) == 0 && camera != 0) kind = view_kind(camera);
        push = av1_fn_001c2b28(x, y);
        dead = 0.3f;
        if (kind == 10 && (av1_fn_002be8c8(((const Actor *)PS2_PTR(self->actor))->animator, 0) & 0xff00) == 0x2b00) {
            f32 angle = av1_fn_001ac988(PS2_PTR(*(s32 *)PS2_PTR(camera + 0x84)));
            angle += av1_fn_001c2b08(x, y);
            self->turn = wrap_once(minus_y(wrap_angle(angle), &((const Actor *)PS2_PTR(mount))->rotation));
            self->pace = (push - dead) * 2.0f / (1.0f - dead);
            av1_fn_001da188(self);
            av1_fn_00329d08(((const Mover *)PS2_PTR(self->mover))->mount, self->turn, 1.0f, 0.0f);
            if (self->pace >= 0.0f) av1_fn_00311710(mount, self->pace);
            else self->pace = 0.0f;
        }
        if (self->pace > 0.01f) av1_fn_002c1858((u8 *)PS2_PTR(((const Actor *)PS2_PTR(((const Mover *)PS2_PTR(self->mover))->actor))->animator + 0x108), self->pace * 0.6f);
    }
}
