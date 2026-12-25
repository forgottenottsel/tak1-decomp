#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[0x40]; ps2_u128 position; } Actor;
typedef struct { ps2_u128 position; f32 range; s32 found; } Search;

extern s32 av1_fn_002be098(s32 thread, s32 stack);
extern void av1_fn_002bdf98(s32 thread, s32 stack, s32 value);
extern void av1_fn_002c3920(void *dispatcher, s32 message, void *search, s32 from, s32);
extern u8 av1_g_004442a8[];

static __inline__ f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }

static __inline__ f32 flat_distance_squared(ps2_u128 a, ps2_u128 b) {
    ps2_u128 d;
    f32 f;
    PS2_VU0J_V3(sub, xyzw, d, a, b);
    PS2_VU0J_V3(mul, xyzw, d, d, d);
    PS2_VU0J_VBC(add, z, x, d, d, d);
    PS2_VU0J_QMFC2(f, d);
    return f;
}

static __inline__ f32 height_between(ps2_u128 a, ps2_u128 b) {
    ps2_u128 d;
    f32 f;
    PS2_VU0J_VBC(sub, y, y, d, a, b);
    f = lane_y(d);
    PS2_FPU_ABS_S(f, f);
    return f;
}

static __inline__ s32 is_apart(const Actor *a, const Actor *b) {
    s32 apart = 1;
    if (flat_distance_squared(a->position, b->position) < 16.0f && height_between(a->position, b->position) < 0.5f) apart = 0;
    return apart;
}

/* Script call: answers for mode 3 and 1 at once, otherwise tells whether the nearest actor is out of reach. */
void func_00162438(s32 thread, s32 stack) {
    s32 mode = av1_fn_002be098(thread, stack);

    if (mode == 3) {
        av1_fn_002bdf98(thread, stack, 1);
    } else if (mode == 1) {
        av1_fn_002bdf98(thread, stack, 0);
    } else {
        s32 self = *(const s32 *)PS2_PTR(thread + 0xc8);
        Search search;
        search.range = 100000.0f;
        search.found = 0;
        search.position = ((const Actor *)PS2_PTR(self))->position;
        av1_fn_002c3920(av1_g_004442a8, 0x10000, &search, self, 0);
        av1_fn_002bdf98(thread, stack, is_apart((const Actor *)PS2_PTR(search.found), (const Actor *)PS2_PTR(self)));
    }
}
