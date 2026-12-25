#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 m[9]; } Matrix3;
typedef struct { s32 value; s32 mask; } TypeTest;
typedef struct { u8 pad0[0x40]; ps2_u128 pos; } Node;
typedef struct { s32 type; u8 pad4[0x264]; s32 owner; u8 pad26c[0x37c]; s32 node; } Item;
typedef struct { s32 item; u8 pad4[0x10]; s32 next; } Link;
typedef struct { u8 pad0[0x20]; s32 first; } World;
typedef struct {
    u8 pad0[0x40]; ps2_u128 pos; Matrix3 local; u8 pad74[0xc]; ps2_u128 dir; u8 pad90[0x1d0]; Matrix3 world; u8 pad284[0x14c];
    ps2_u128 top; u8 pad3e0[0x50]; f32 speed; u8 pad434[0xbc]; ps2_u128 goal; u8 pad500[0x64]; u8 disabled;
} Actor;

extern s32 av1_g_0042ad84;
extern s32 av1_g_0042c820;
extern f32 av1_g_0043f9c4[];

#define WORLD ((World *)PS2_PTR(av1_g_0042ad84))
#define TEST ((const TypeTest *)PS2_PTR(PS2_ADDR(&av1_g_0042c820)))

static __inline__ f32 as_float(s32 bits) { f32 f; PS2_BITS_F32(f, bits); return f; }
static __inline__ u32 exponent(f32 x) {
    union { f32 f; u32 u; } b;
    b.f = x;
    return (b.u >> 23) & 0xff;
}
/* True when num / den could overflow, or den is zero or denormal. */
static __inline__ u8 division_overflows(f32 num, f32 den) {
    u32 e = exponent(den);
    if (e != 0) return !(exponent(num) < e + 0x7f);
    return 1;
}
static __inline__ s32 vec_length(ps2_u128 v) {
    ps2_u128 one;
    ps2_u128 squares;
    f32 length;
    s32 bits;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_ADDAY_MADDZK(one, squares);
    PS2_VU0J_QMFC2(length, one);
    PS2_FPU_SQRT_S(length, length);
    PS2_FPU_MFC1(bits, length);
    return bits;
}
static __inline__ void vec_scale(ps2_u128 *v, f32 s) {
    ps2_u128 k;
    PS2_VU0J_QMTC2(k, s);
    PS2_VU0J_VBC(mul, x, xyzw, *v, *v, k);
}
static __inline__ void vec_normalize(ps2_u128 *v) {
    s32 length = vec_length(*v);
    if (!division_overflows(1.0f, as_float(length))) {
        vec_scale(v, 1.0f / as_float(length));
    }
}
static __inline__ f32 lane_x(ps2_u128 v) { f32 x; PS2_MMI_W0_F(x, v); return x; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ ps2_u128 vec_scaled(ps2_u128 v, f32 s) {
    ps2_u128 k;
    ps2_u128 r;
    PS2_VU0J_QMTC2(k, s);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, k);
    return r;
}
static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 rotate(const Matrix3 *m, ps2_u128 v) {
    f32 x = lane_x(v);
    f32 y = lane_y(v);
    f32 z = lane_z(v);
    return vec_make(x * m->m[0] + y * m->m[1] + z * m->m[2], x * m->m[3] + y * m->m[4] + z * m->m[5],
                    x * m->m[6] + y * m->m[7] + z * m->m[8]);
}

static __inline__ s32 link_item(Link *const *it) { return (*it)->item; }

/* Steers a homing object towards the item that belongs to `owner`, or slows it down when there is none. */
void func_00149E88(void *unused, Actor *self, s32 owner) {
    Link *link;
    s32 found;
    World *list;

    (void)unused;
    if (self->disabled) return;
    link = PS2_PTR(WORLD->first);
    found = 0;
    list = WORLD;
    while (link != 0) {
        Item *item = PS2_PTR(link_item(&link));
        if (link != 0) link = PS2_PTR(link->next);
        else link = PS2_PTR(list->first);
        if ((item->type & TEST->mask) == av1_g_0042c820 && item->owner == owner && item->node != 0) {
            self->goal = ((Node *)PS2_PTR(item->node))->pos;
            found = 1;
            break;
        }
    }
    if (found) {
        ps2_u128 scaled;
        ps2_u128 turn;
        ps2_u128 from = self->pos;
        ps2_u128 dir = vec_sub(self->goal, from);
        vec_normalize(&dir);
        scaled = vec_scaled(dir, 3.0f);
        turn = rotate(&self->local, vec_scaled(vec_sub(scaled, self->dir), 2.0f));
        dir = scaled;
        self->top = vec_add(self->top, rotate(&self->world, turn));
    } else {
        self->speed = av1_g_0043f9c4[0];
    }
}
