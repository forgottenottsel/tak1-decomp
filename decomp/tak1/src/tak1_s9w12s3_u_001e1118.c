#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#ifdef __cplusplus
extern "C" {
#endif

extern u8 av1_s9w12s3_g_00401c30[];
extern u8 av1_s9w12s3_g_00401cb0[];
extern u8 av1_s9w12s3_g_00401cd0[];
extern u8 av1_s9w12s3_g_004030f0[];
extern void av1_s9w12s3_fn_001d8490(void *a0, s32 a1, void *a2);
extern void av1_s9w12s3_fn_001d5cb8(void *a0, s32 a1, void *a2);
extern void av1_s9w12s3_fn_001e0660(void *a0, s32 a1, void *a2);
extern void* av1_s9w12s3_fn_00380e38(void *dst, s32 val, s32 len);

struct Local8 {
    u8 b[8];
};

struct SubBase {
    u8 flag;
    u8 pad[3];
    s32 vt; /* u8 * */
    s32 f8;
    struct Local8 f12;
};

void* av1_s9w12s3_001e1118(void *arg0, s32 arg1) {
    struct Local8 tmp1;
    struct Local8 tmp2;
    struct SubBase *s2;
    struct SubBase *s3;

    *(s32 *)((u8 *)arg0 + 0) = arg1;
    *(u8 **)((u8 *)arg0 + 4) = av1_s9w12s3_g_00401c30;
    s2 = (struct SubBase *)((u8 *)arg0 + 0x350);
    av1_s9w12s3_fn_001d8490((u8 *)arg0 + 0x10, arg1, arg0);
    s3 = (struct SubBase *)((u8 *)arg0 + 0x368);
    av1_s9w12s3_fn_001d5cb8((u8 *)arg0 + 0x13c, arg1, arg0);
    av1_s9w12s3_fn_001e0660((u8 *)arg0 + 0x290, arg1, arg0);

    s2->vt = PS2_ADDR(av1_s9w12s3_g_004030f0);
    *(u8 *)((u8 *)arg0 + 0x350) = 0;
    s2->vt = PS2_ADDR(av1_s9w12s3_g_00401cd0);
    av1_s9w12s3_fn_00380e38(&tmp1, 0, 8);
    s2->f8 = 0;
    s2->f12 = tmp1;

    s3->vt = PS2_ADDR(av1_s9w12s3_g_004030f0);
    *(u8 *)((u8 *)arg0 + 0x368) = 0;
    s3->vt = PS2_ADDR(av1_s9w12s3_g_00401cb0);
    av1_s9w12s3_fn_00380e38(&tmp2, 0, 8);
    s3->f8 = 0;
    s3->f12 = tmp2;

    *(s32 *)((u8 *)arg0 + 0x380) = 0;
    return arg0;
}

#ifdef __cplusplus
}
#endif
