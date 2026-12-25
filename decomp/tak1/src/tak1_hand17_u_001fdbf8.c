#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad000[0x60]; u32 count; u8 pad064[0x17c]; s32 is_armed; } Hands;
typedef struct {
    u8 pad0000[0x3e48];
    s32 hands;             /* 0x3e48 */
    u8 pad3e4c[4];
    u8 animation[0x40];    /* 0x3e50 */
    u8 skeleton[0x1fc];    /* 0x3e90 */
    s32 bone;              /* 0x408c */
    ps2_u128 aim;          /* 0x4090 */
    f32 aim_weight;        /* 0x40a0 */
    u8 pad40a4[2];
    u8 is_aiming;          /* 0x40a6 */
    u8 is_aim_done;        /* 0x40a7 */
    u8 pad40a8[8];
    ps2_u128 target;       /* 0x40b0 */
} Body;
typedef struct { s32 body; u8 pad04[0xf4]; f32 wait; } State;

#define BODY(self) ((Body *)PS2_PTR((self)->body))

extern void av1_fn_001c7378(void *animation, s32 id, s32 layer);
extern void av1_fn_001c70a0(void *animation, s32 layer);
extern s32 av1_fn_00151690(const void *skeleton, s32 kind);
extern ps2_u128 av1_fn_00151438(s32 pose, s32 body, s32 bone, s32 a3);
extern s32 av1_fn_001c19a0(s32 body, s32 animation, s32 is_looped, s32 is_blended, s32 start, s32 layer);

static __inline__ f32 as_float(s32 bits) { f32 f; PS2_FPU_MTC1(f, bits); return f; }
static __inline__ s32 vec_length(ps2_u128 v) {
    ps2_u128 one, squares, sum;
    f32 length;
    s32 bits;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_ADDAY_H(acc, squares);
    PS2_VU0J_MADDZ_H(sum, one, acc, squares);
    PS2_VU0J_QMFC2(length, sum);
    PS2_FPU_SQRT_S(length, length);
    PS2_FPU_MFC1(bits, length);
    return bits;
}
static __inline__ ps2_u128 vec_scaled(ps2_u128 v, f32 factor) { ps2_u128 k; PS2_VU0J_QMTC2(k, factor); PS2_VU0J_VBC(mul, x, xyzw, v, v, k); return v; }
static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 vec_normalized(ps2_u128 v) { return vec_scaled(v, 1.0f / as_float(vec_length(v))); }

/* Starts a shot once the wait is over: picks the hand animation and aims from the hand at the target. */
void func_001FDBF8(State *self) {
    if (self->wait <= 0.0f) {
        const Hands *hands = (const Hands *)PS2_PTR(BODY(self)->hands);
        ps2_u128 hand;
        if (hands->is_armed && hands->count >= 5) av1_fn_001c7378(BODY(self)->animation, 0x34, 14);
        else av1_fn_001c7378(BODY(self)->animation, 0, 14);
        av1_fn_001c70a0(BODY(self)->animation, 0);
        hand = av1_fn_00151438(av1_fn_00151690(BODY(self)->skeleton, 1), self->body, BODY(self)->bone, 0);
        BODY(self)->aim = vec_normalized(vec_sub(BODY(self)->target, hand));
        BODY(self)->aim_weight = 1.0f;
        BODY(self)->is_aim_done = 0;
        BODY(self)->is_aiming = 1;
        av1_fn_001c19a0(self->body, 0x802, 1, 1, 0, 1);
        self->wait = 1.0f;
    }
}
