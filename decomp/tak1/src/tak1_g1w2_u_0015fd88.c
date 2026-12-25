#include "ps2_types.h"

#include "ps2_vu0_mmi.h"

extern u8 av1_g_004442a8[];
extern void av1_fn_002c3920(void *a0, s32 a1, void *a2, s32 a3, s32 a4);
extern void av1_fn_002bdf98(void *a0, s32 a1, s32 a2);

struct Hit_15fd88 {
    ps2_u128 pos;
    f32 dist;
    s32 obj; /* u8 * */
};

struct Obj_15fd88 {
    u8 pad0[0x10];
    u8 sub10[0x30];
    f32 x, y, z;
    u8 pad4C[0x7c];
    s32 field_c8;
};

static inline ps2_u128 pack_15fd88(u8 *v1) {
    ps2_u128 q;
    f32 z = *(f32 *)(v1 + 0x38);
    f32 x = *(f32 *)(v1 + 0x30);
    f32 y = *(f32 *)(v1 + 0x34);
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}

static inline s32 get_hit_val(struct Hit_15fd88 *hit) {
    if (hit->obj != 0) {
        return *(s16 *)(*(u8 **)(*(u8 **)(((u8 *)PS2_PTR(hit->obj)) + 0xa4) + 0xf0) + 0xa);
    }
    return 0;
}

void func_0015FD88(struct Obj_15fd88 *a0, s32 a1) {
    struct Hit_15fd88 hit;
    hit.obj = 0;
    hit.dist = 100000.0f;
    hit.pos = pack_15fd88(a0->sub10);
    av1_fn_002c3920(av1_g_004442a8, 0x10000, &hit, a0->field_c8, 0);
    av1_fn_002bdf98(a0, a1, get_hit_val(&hit) & 0xff00);
}
