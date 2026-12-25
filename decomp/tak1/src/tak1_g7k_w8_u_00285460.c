#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0028edb0(u8 *a0);
extern void av1_fn_00380e38(void *dst, s32 val, u32 len);

typedef struct {
    s32 f0;
    s32 b[2];
} S285460;

static inline void id_mtx(u8 *m) {
    ps2_u128 v2;
    ps2_u128 v1;
    PS2_VU0J_V2_VF0(mr32, xyzw, v2);
    PS2_VU0J_V2(mr32, xyzw, v1, v2);
    PS2_SQ(m + 0x20, v2);
    PS2_SQ(m + 0x10, v1);
    PS2_VU0J_SQC2_VF0(0x30, m);
    PS2_VU0J_V2(mr32, xyzw, v1, v1);
    PS2_SQ(m, v1);
}

s32 func_00285460(u8 *a0, u8 *a1, u8 *a2, s32 a3) {
    s32 i;

    if (a3 != 0) {
        av1_fn_00380e38(a1, 0, 0xb0);
        av1_fn_00380e38(a2, 0, 0x40);
    }

    *(s16 *)(a1 + 2) = 0;
    *(u8 **)(a1 + 0x94) = a2;
    *(u8 *)(a1 + 1) |= 0x20;
    *(u8 **)(a1 + 0x78) = a0;
    *(s32 *)a2 = 0;
    *(f32 *)(a1 + 0x8c) = 1.0f;
    *(u16 *)(a1 + 2) |= 8;

    {
        s32 *vt = *(s32 **)a0;
        PS2_CALLFN(void, (u8 *, u8 *), vt[7])(a0 + ((s16 *)vt)[12], a1);
    }
    av1_fn_0028edb0(a1);

    *(s32 *)(*(u8 **)(a1 + 0x94) + 0x14) = 0;
    *(s32 *)(*(u8 **)(a1 + 0x94) + 0x18) = 0;
    for (i = 0; i < 2; i++) {
        (*(S285460 **)(a1 + 0x94))->b[i] = 0;
    }

    id_mtx(a1 + 0x10);

    {
        u8 *vt = *(u8 **)a0;
        PS2_CALLFN(void, (u8 *, u8 *), *(s32 *)(vt + 0x34))(a0 + *(s16 *)(vt + 0x30), a1);
    }
    return 1;
}
