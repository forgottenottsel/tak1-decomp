#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad0[8]; f32 rest; f32 min; f32 max; f32 rate; f32 damping; f32 mass; f32 range; } Spring;
typedef struct { u8 pad0[0xc]; f32 reach; } Limits;
typedef struct {
    u8 pad0[8]; s32 spring; s32 limits; u8 pad10[0x48]; f32 inv_mass; u8 pad5c[0x14]; u8 head[0x190]; u8 body[0x1a0]; u8 tail[0x1f4];
    f32 rate_sq; f32 pull; f32 drag; f32 reach_sq; f32 range_sq;
} Rig;
typedef union { f32 f; u32 u; } FloatBits;

extern "C" {
extern void av1_fn_001d7848(void *a0);
extern void av1_fn_001dbc58(void *a0);
extern void av1_fn_001ff1d8(void *a0);
extern f32 av1_g_00427108[];
void func_00200278(Rig *self);
}

static __inline__ u32 exponent(f32 x) {
    FloatBits b;
    b.f = x;
    return (b.u >> 23) & 0xff;
}
/* True when n / d could overflow, or d is zero or denormal. */
static __inline__ bool bad_div(f32 n, f32 d) {
    u32 e = exponent(d);
    if (e != 0) return !(exponent(n) < e + 0x7f);
    return true;
}
static __inline__ f32 square(f32 x) { return x * x; }

/* Works out the rig's spring constants from its settings and resets its three parts. */
void func_00200278(Rig *self) {
    const Spring *spring = (const Spring *)PS2_PTR(self->spring);
    f32 reach_sq;

    self->rate_sq = spring->rate * spring->rate;
    self->pull = self->rate_sq * (spring->min - spring->rest) / (spring->max - spring->min);
    self->drag = (spring->damping + spring->damping) * spring->rate;
    f32 mass = spring->mass;
    self->inv_mass = 1.0f / mass;
    if (!bad_div(self->drag, spring->range)) {
        f32 range = ((const Spring *)PS2_PTR(self->spring))->range;
        self->range_sq = square(self->drag / range);
    } else {
        self->range_sq = av1_g_00427108[0];
    }
    reach_sq = square(((const Limits *)PS2_PTR(self->limits))->reach);
    if (self->range_sq < reach_sq) {
        self->reach_sq = reach_sq;
    } else {
        self->reach_sq = self->range_sq;
    }
    av1_fn_001ff1d8(self->head);
    av1_fn_001dbc58(self->body);
    av1_fn_001d7848(self->tail);
}
