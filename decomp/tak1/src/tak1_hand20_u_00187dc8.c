#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad00[0x40];
    ps2_u128 position;       /* 0x40 */
    u8 pad50[0x30];
    ps2_u128 velocity;       /* 0x80 */
} Object;

enum { STATE_KNOCKED = 3, EVENT_KNOCKED = 0xe00 };

extern void av1_fn_001847e8(void *self, s32 state);
extern s32 av1_fn_002dccf0(void *self, s32 event, s32 a2, s32 a3, s32 a4);

static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }

/* Length of a vector, as the bits of a float. */
static __inline__ s32 vec_length(ps2_u128 v) {
    ps2_u128 sum, squares;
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

static __inline__ f32 as_float(s32 bits) {
    f32 f;
    PS2_BITS_F32(f, bits);
    return f;
}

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

static __inline__ void vec_scale(ps2_u128 *v, f32 factor) {
    ps2_u128 k;
    PS2_VU0J_QMTC2(k, factor);
    PS2_VU0J_VBC(mul, x, xyzw, *v, *v, k);
}

/* Gives v length 1, unless it is too short for that. */
static __inline__ void vec_normalize(ps2_u128 *v) {
    s32 length = vec_length(*v);
    if (!division_overflows(1.0f, as_float(length))) {
        vec_scale(v, 1.0f / as_float(length));
    }
}

static __inline__ void set_y(ps2_u128 *v, f32 y) { ps2_u128 r = *v; PS2_VU0J_SETI_K(y, r, y); *v = r; }

/* Knocks the object away from a point: 1.5 units/s outwards and 7 upwards. */
void func_00187DC8(Object *self, const ps2_u128 *from) {
    ps2_u128 away = vec_sub(self->position, *from);

    vec_normalize(&away);
    vec_scale(&away, 1.5f);
    set_y(&away, 7.0f);
    self->velocity = away;
    av1_fn_001847e8(self, STATE_KNOCKED);
    av1_fn_002dccf0(self, EVENT_KNOCKED, 0, 0, 0);
}
