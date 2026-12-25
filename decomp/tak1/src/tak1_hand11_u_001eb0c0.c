#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad00[0x50];
    f32 matrix[9]; /* 0x50 */
    u8 pad74[0x0c];
    ps2_u128 velocity; /* 0x80 */
    ps2_u128 spin; /* 0x90 */
    u8 pada0[0x1b0];
    s32 flags; /* 0x250 */
    u8 pad254[0x17c];
    ps2_u128 position; /* 0x3d0 */
    u8 pad3e0[0x10];
    s32 ground_channel; /* 0x3f0 */
    s32 pad3f4;
    s32 height_channel; /* 0x3f8 */
    u8 pad3fc[0x18];
    s32 control_channel; /* 0x414 */
} Character;

typedef struct {
    s32 character;
    u8 pad0004[0xe4];
    s32 tuning; /* 0xe8 */
    u8 pad00ec[0x1dc];
    f32 frame_time; /* 0x2c8 */
    u8 pad02cc[0xd20];
    u8 on_ground; /* 0xfec */
    u8 pad0fed[3];
    s32 ground; /* 0xff0 */
    u8 pad0ff4[0x2c];
    ps2_u128 ground_point; /* 0x1020 */
    u8 pad1030;
    u8 was_on_ground; /* 0x1031 */
    u8 pad1032[0x7e];
    ps2_u128 direction; /* 0x10b0 */
    u8 pad10c0[0x14];
    f32 air_time; /* 0x10d4 */
    f32 mean_rise; /* 0x10d8 */
} Mover;

extern u8 av1_g_00426178[];
extern u8 av1_g_00426310[];
extern u8 av1_g_00426ad0[];
extern u8 av1_g_003fce08[];
extern u8 av1_g_00426ae0[];
extern u8 av1_g_00426b50[];
extern s32 av1_g_0042c8d0[2]; /* the trampoline type: kind, mask */
extern void av1_fn_001be1d8(s32 actor, void *name, s32 value, s32 a3);
extern void av1_fn_001be208(s32 actor, void *name, s32 a2, f32 value);
extern void av1_fn_001ed530(void *self);

static __inline__ f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 xz, q;
    PS2_MMI_PEXTLW_NV(xz, z, x);
    PS2_MMI_PEXTLW_NV(q, y, xz);
    return q;
}
/* Vector times the transpose of a 3x3 matrix. */
static __inline__ ps2_u128 rotate_back(const f32 *m, ps2_u128 v) {
    f32 x = vec_x(v);
    f32 y = vec_y(v);
    f32 z = vec_z(v);
    return vec_make(x * m[0] + y * m[1] + z * m[2], x * m[3] + y * m[4] + z * m[5], x * m[6] + y * m[7] + z * m[8]);
}
static __inline__ u32 exponent(f32 x) { union { f32 f; u32 u; } b; b.f = x; return (b.u >> 23) & 0xff; }
/* True when num / den could overflow, or den is zero or denormal. */
static __inline__ u8 division_overflows(f32 num, f32 den) {
    u32 e = exponent(den);
    if (e != 0) return !(exponent(num) < e + 0x7f);
    return 1;
}
static __inline__ ps2_u128 from_f32(f32 f) { ps2_u128 q; PS2_VU0J_QMTC2(q, f); return q; }
/* a * y(v) + b. */
static __inline__ f32 weighted_rise(ps2_u128 sum, const ps2_u128 *v, f32 b) {
    ps2_u128 rest;
    f32 r;
    PS2_VU0J_VBC(mul, y, x, sum, sum, *v);
    rest = from_f32(b);
    PS2_VU0J_VBC(add, x, x, sum, sum, rest);
    PS2_VU0J_QMFC2(r, sum);
    return r;
}
/* Calls a virtual function of a script channel with a pointer to a value; each table entry holds a this-adjustment
 * and an address. */
static __inline__ void call_channel(s32 channel, s32 slot, void *value) {
    s32 table = *(s32 *)PS2_PTR(channel + 4);
    PS2_CALLFN(void, (s32, void *), *(s32 *)PS2_PTR(table + slot + 4))(channel + *(s16 *)PS2_PTR(table + slot), value);
}
static __inline__ void send_number(s32 channel, s32 slot, f32 number) { call_channel(channel, slot, &number); }
/* Sets a script flag to 0 or 1. */
static __inline__ void set_flag(s32 actor, void *name, u8 value) {
    s32 number = 0;
    if (value) number = 1;
    av1_fn_001be1d8(actor, name, number, 0);
}
static __inline__ s32 is_trampoline(s32 body) { return (*(s32 *)PS2_PTR(body) & av1_g_0042c8d0[1]) == av1_g_0042c8d0[0]; }
static __inline__ s32 is_below(f32 a, f32 b) { return a < b; }

/* Tells the character's scripts how it moves this frame, marks trampolines, and keeps the mean vertical speed since
 * it left the ground. */
void func_001EB0C0(Mover *self) {
    u8 under_control;
    f32 speed = vec_z(rotate_back(((Character *)PS2_PTR(self->character))->matrix, self->direction));
    if (speed < 0.0f) speed = 0.0f;
    call_channel(((Character *)PS2_PTR(self->character))->ground_channel, 8, &self->on_ground);
    if (self->on_ground) {
        send_number(((Character *)PS2_PTR(self->character))->height_channel, 8, vec_y(self->ground_point));
    }
    call_channel(((Character *)PS2_PTR(self->character))->control_channel, 0x10, &under_control);
    set_flag(self->character, av1_g_00426178, self->on_ground);
    set_flag(self->character, av1_g_00426310, under_control);
    av1_fn_001be208(self->character, av1_g_00426ad0, 0, vec_y(((Character *)PS2_PTR(self->character))->spin));
    av1_fn_001be208(self->character, av1_g_003fce08, 0, speed);
    av1_fn_001be208(self->character, av1_g_00426ae0, 0, vec_y(((Character *)PS2_PTR(self->character))->velocity));
    if (self->on_ground && !self->was_on_ground) {
        if ((u8)is_below(vec_y(((Character *)PS2_PTR(self->character))->position), *(f32 *)PS2_PTR(self->tuning + 0x40))) {
            if (self->ground == 0 || !is_trampoline(self->ground)) {
                av1_fn_001be1d8(self->character, av1_g_00426b50, 0, 0);
            } else {
                av1_fn_001be1d8(self->character, av1_g_00426b50, 1, 0);
            }
        }
    }
    if (self->on_ground && !self->was_on_ground) {
        if (self->ground != 0 && is_trampoline(self->ground)) {
            ((Character *)PS2_PTR(self->character))->flags |= 2;
        } else {
            ((Character *)PS2_PTR(self->character))->flags &= 0xfffffffdU;
        }
    }
    av1_fn_001ed530(self);
    if (!self->was_on_ground || !self->on_ground) {
        self->mean_rise = vec_y(((Character *)PS2_PTR(self->character))->velocity);
    } else {
        f32 rise = weighted_rise(from_f32(self->air_time), &((Character *)PS2_PTR(self->character))->velocity, self->frame_time * self->mean_rise);
        f32 total = self->air_time + self->frame_time;
        if (!division_overflows(rise, total)) self->mean_rise = rise / total;
    }
}
