#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad000[0x40];
    ps2_u128 position; /* 0x40 */
    f32 matrix[9]; /* 0x50 */
    u8 pad074[0x0c];
    ps2_u128 velocity; /* 0x80 */
    u8 pad090[0x384];
    s32 control_channel; /* 0x414 */
} Actor;

typedef struct {
    s32 actor;
    u8 pad004[0x98];
    s32 mover; /* 0x9c */
    u8 pad0a0[0x70];
    s32 lean; /* 0x110 */
    u8 pad114[0x10];
    u8 finished; /* 0x124 */
} Rider;

extern u8 av1_g_004442a8[];
extern s32 av1_fn_001c19a0(void *actor, u16 id, s32 a2, s32 a3, s32 t0, s32 filter);
extern void av1_fn_002c3920(void *dispatcher, u32 event, s32 a2, s32 sender, s32 target);
extern void av1_fn_001d9ce8(void *self);

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}
/* Third row of a 3x3 matrix. */
static __inline__ ps2_u128 forward(const f32 *m) { return vec_make(m[6], m[7], m[8]); }

/* Length of a vector, as the bits of a float. */
static __inline__ s32 vec_length(ps2_u128 v) {
    ps2_u128 sum;
    ps2_u128 squares;
    f32 length;
    s32 bits;
    PS2_VU0J_ONE(sum);
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_ADDAY_MADDZK(sum, squares);
    PS2_VU0J_QMFC2(length, sum);
    PS2_FPU_SQRT_S(length, length);
    PS2_FPU_MFC1(bits, length);
    return bits;
}
static __inline__ f32 as_float(s32 bits) { f32 f; PS2_BITS_F32(f, bits); return f; }
static __inline__ u32 exponent(f32 x) { union { f32 f; u32 u; } b; b.f = x; return (b.u >> 23) & 0xff; }
/* True when num / den could overflow, or den is zero or denormal. */
static __inline__ u8 division_overflows(f32 num, f32 den) {
    u32 e = exponent(den);
    if (e != 0) return !(exponent(num) < e + 0x7f);
    return 1;
}
static __inline__ void vec_scale(ps2_u128 *v, f32 factor) {
    ps2_u128 k;
    PS2_VU0J_QMTC2(k, factor);
    PS2_VU0J_VBC(mul, x, xyzw, *v, *v, k);
}
/* Gives v length 1, unless it is too short for that. */
static __inline__ void vec_normalize(ps2_u128 *v) {
    s32 length = vec_length(*v);
    if (!division_overflows(1.0f, as_float(length))) vec_scale(v, 1.0f / as_float(length));
}
static __inline__ void set_y(ps2_u128 *v, f32 y) { ps2_u128 q = *v; PS2_VU0J_SETI_K(y, q, y); *v = q; }
/* Raises a vector's y. */
static __inline__ void raise(ps2_u128 *v, f32 f) {
    ps2_u128 y;
    PS2_VU0J_QMTC2(y, f);
    PS2_VU0J_VBC(add, y, x, y, y, *v);
    PS2_VU0J_VBCK_VF0(add, x, y, *v, y);
}
/* Calls a virtual function of a script channel with a pointer to a value; each table entry holds a this-adjustment
 * and an address. */
static __inline__ void call_channel(s32 channel, s32 slot, void *value) {
    s32 table = *(s32 *)PS2_PTR(channel + 4);
    PS2_CALLFN(void, (s32, void *), *(s32 *)PS2_PTR(table + slot + 4))(channel + *(s16 *)PS2_PTR(table + slot), value);
}
/* Event handler: 0x100af restarts the animation, 0x30022 is passed on to the mount, and 0x10094 and 0x1002d throw the
 * rider the way the mount faces, the first one harder. */
void func_001D98F8(Rider *self, u32 event) {
    if (event == 0x100af) {
        self->lean = 0;
        self->finished = 0;
        av1_fn_001c19a0(PS2_PTR(self->actor), 0x2b00, 1, 1, 0, 1);
    } else if (event == 0x30022) {
        s32 mount = *(s32 *)PS2_PTR(self->mover + 0x380);
        if (mount != 0) av1_fn_002c3920(av1_g_004442a8, 0x30022, 0, PS2_ADDR(self), mount + 0x200);
    } else if (event == 0x10094) {
        if (*(s32 *)PS2_PTR(self->mover + 0x380) != 0) {
            ps2_u128 push;
            u8 in_control;
            av1_fn_001c19a0(PS2_PTR(self->actor), 0x1c00, 1, 1, 0, 1);
            push = forward(((const Actor *)PS2_PTR(*(s32 *)PS2_PTR(self->mover + 0x380)))->matrix);
            vec_normalize(&push);
            vec_scale(&push, 30.0f);
            set_y(&push, 3.5f);
            ((Actor *)PS2_PTR(self->actor))->velocity = push;
            raise(&((Actor *)PS2_PTR(self->actor))->position, 1.0f);
            in_control = 0;
            call_channel(((Actor *)PS2_PTR(self->actor))->control_channel, 8, &in_control);
            av1_fn_001d9ce8(self);
        }
    } else if (event == 0x1002d) {
        if (*(s32 *)PS2_PTR(self->mover + 0x380) != 0) {
            ps2_u128 push;
            u8 in_control;
            av1_fn_001c19a0(PS2_PTR(self->actor), 0x1c00, 1, 1, 0, 1);
            push = forward(((const Actor *)PS2_PTR(*(s32 *)PS2_PTR(self->mover + 0x380)))->matrix);
            vec_normalize(&push);
            vec_scale(&push, 7.0f);
            set_y(&push, 2.0f);
            ((Actor *)PS2_PTR(self->actor))->velocity = push;
            raise(&((Actor *)PS2_PTR(self->actor))->position, 0.5f);
            in_control = 0;
            call_channel(((Actor *)PS2_PTR(self->actor))->control_channel, 8, &in_control);
            av1_fn_001d9ce8(self);
        }
    }
}
