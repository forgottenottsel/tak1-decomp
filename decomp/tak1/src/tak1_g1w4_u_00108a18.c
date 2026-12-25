#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern s32 av1_fn_0010b390(void *a0, s32 a1, s32 a2, s32 a3);
extern s32 av1_fn_0010b550(void *a0);
extern s32 av1_fn_002a8ba0(u32 id);
extern void av1_fn_002a4510(void *m);
extern u32 av1_fn_002a8610(void *a0, void *a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3, s32 s0);
struct Obj108A18 { u8 pad0[0x38]; u32 id; u8 pad3C[0x14]; u8 f50[0x50]; ps2_u128 fA0[4]; u8 padE0[4]; u32 fE4; u8 padE8[0x6C]; s32 f154; u8 pad158[4]; u8 f15C[4]; };
static inline void vu0_mat_identity(ps2_u128 *m, ps2_u128 *m0) {
    ps2_u128 r2, r1, r0;
    PS2_VU0J_V2_VF0(mr32, xyzw, r2);
    PS2_VU0J_V2(mr32, xyzw, r1, r2);
    m[2] = r2;
    m[1] = r1;
    PS2_VU0J_SQC2_VF0(0x30, m);
    PS2_VU0J_V2(mr32, xyzw, r0, r1);
    *(volatile ps2_u128 *)(void *)m0 = r0;
}
s32 func_00108A18(struct Obj108A18 *a0) {
    if (!av1_fn_0010b390(a0, 0xD, -1, -1)) return 0;
    vu0_mat_identity(a0->fA0, &a0->fA0[0]);
    av1_fn_002a4510(a0->fA0);
    a0->id = av1_fn_002a8610(a0->f15C, a0->f50, 0, 0, 0, 0, 0, 0, -1);
    if (!a0->id) return 0;
    av1_fn_002a8ba0(a0->id);
    if (!av1_fn_0010b390(a0, 0x21, -1, -1)) return 0;
    if (a0->f154 == 1) a0->fE4 |= 4;
    return av1_fn_0010b550(a0);
}
