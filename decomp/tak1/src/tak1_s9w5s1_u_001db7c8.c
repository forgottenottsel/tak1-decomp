#include "ps2_types.h"

extern u8 *av1_s9w5s1_fn_00203560(u8 *a0, s32 a1, s32 a2);
extern u8 av1_s9w5s1_g_004022e8[];
extern u8 av1_s9w5s1_g_004023d0[];
extern u8 av1_s9w5s1_g_004023e8[];
extern u8 av1_s9w5s1_g_00402400[];
extern u8 av1_s9w5s1_g_00426480[];
extern u8 av1_s9w5s1_g_00426488[];
extern u8 av1_s9w5s1_g_00426490[];
extern u8 av1_s9w5s1_g_00426498[];
extern u8 av1_s9w5s1_g_004264a0[];
extern u8 av1_s9w5s1_g_004264a8[];
extern u8 av1_s9w5s1_g_004264b0[];
extern u8 av1_s9w5s1_g_004264b8[];
extern u8 av1_s9w5s1_g_004264c0[];
extern u8 av1_s9w5s1_g_004264c8[];
extern u8 av1_s9w5s1_g_004264d8[];
extern u8 av1_s9w5s1_g_004264e0[];
extern u8 av1_s9w5s1_g_004264e8[];
extern u8 av1_s9w5s1_g_004264f0[];
extern s32 av1_s9w5s1_fn_001be138(s32 a0, u8 *a1, u8 *a2, s32 a3);
extern void av1_s9w5s1_fn_00380e38(void *dst, s32 val, u32 len);

typedef struct {
    s16 delta;
    s16 idx;
    u32 fn;
} Ptmf;

u8 * av1_s9w5s1_001db7c8(u8 *arg0, s32 arg1, s32 arg2) {
    Ptmf p0, p1, p2, p3, p4, p5, p6, p7;
    Ptmf z0, z1, z2;
    u8 *temp_s4;
    u8 *temp_s2;
    u8 *temp_s3;

    temp_s4 = arg0 + 0x120;
    temp_s2 = arg0 + 0x130;
    temp_s3 = arg0 + 0x140;
    av1_s9w5s1_fn_00203560(arg0, arg1, arg2);

    p0 = *(Ptmf *)av1_s9w5s1_g_00426480;
    *(u8 **)(arg0 + 0x04) = av1_s9w5s1_g_004022e8;
    *(u8 **)(arg0 + 0xA0) = av1_s9w5s1_g_00402400;
    *(u8 **)(arg0 + 0xA4) = arg0;
    *(Ptmf *)(arg0 + 0xA8) = p0;

    p1 = *(Ptmf *)av1_s9w5s1_g_00426488;
    *(u8 **)(arg0 + 0xB0) = av1_s9w5s1_g_004023e8;
    *(u8 **)(arg0 + 0xB4) = arg0;
    *(Ptmf *)(arg0 + 0xB8) = p1;

    p2 = *(Ptmf *)av1_s9w5s1_g_00426490;
    *(u8 **)(arg0 + 0xC0) = av1_s9w5s1_g_004023e8;
    *(u8 **)(arg0 + 0xC4) = arg0;
    *(Ptmf *)(arg0 + 0xC8) = p2;

    p3 = *(Ptmf *)av1_s9w5s1_g_00426498;
    *(u8 **)(arg0 + 0xD0) = av1_s9w5s1_g_004023e8;
    *(u8 **)(arg0 + 0xD4) = arg0;
    *(Ptmf *)(arg0 + 0xD8) = p3;

    p4 = *(Ptmf *)av1_s9w5s1_g_004264a0;
    *(u8 **)(arg0 + 0xE0) = av1_s9w5s1_g_004023e8;
    *(u8 **)(arg0 + 0xE4) = arg0;
    *(Ptmf *)(arg0 + 0xE8) = p4;

    p5 = *(Ptmf *)av1_s9w5s1_g_004264a8;
    *(u8 **)(arg0 + 0xF0) = av1_s9w5s1_g_004023e8;
    *(u8 **)(arg0 + 0xF4) = arg0;
    *(Ptmf *)(arg0 + 0xF8) = p5;

    p6 = *(Ptmf *)av1_s9w5s1_g_004264b0;
    *(u8 **)(arg0 + 0x100) = av1_s9w5s1_g_004023e8;
    *(u8 **)(arg0 + 0x104) = arg0;
    *(Ptmf *)(arg0 + 0x108) = p6;

    p7 = *(Ptmf *)av1_s9w5s1_g_004264b8;
    *(u8 **)(arg0 + 0x110) = av1_s9w5s1_g_004023e8;
    *(u8 **)(arg0 + 0x114) = arg0;
    *(Ptmf *)(arg0 + 0x118) = p7;

    *(u8 **)(temp_s4) = av1_s9w5s1_g_004023d0;
    av1_s9w5s1_fn_00380e38(&z0, 0, 8U);
    *(u8 **)(temp_s4 + 4) = NULL;
    *(Ptmf *)(temp_s4 + 8) = z0;

    *(u8 **)(temp_s2) = av1_s9w5s1_g_004023d0;
    av1_s9w5s1_fn_00380e38(&z1, 0, 8U);
    *(u8 **)(temp_s2 + 4) = NULL;
    *(Ptmf *)(temp_s2 + 8) = z1;

    *(u8 **)(temp_s3) = av1_s9w5s1_g_004023d0;
    av1_s9w5s1_fn_00380e38(&z2, 0, 8U);
    *(u8 **)(temp_s3 + 4) = NULL;
    *(Ptmf *)(temp_s3 + 8) = z2;

    {
        Ptmf c0;
        c0 = *(Ptmf *)av1_s9w5s1_g_004264c0;
        *(u8 **)(temp_s4 + 4) = arg0;
        *(Ptmf *)(temp_s4 + 8) = c0;
        av1_s9w5s1_fn_001be138(*(s32 *)arg0, temp_s4, av1_s9w5s1_g_004264c8, 0);
    }
    {
        Ptmf c1;
        c1 = *(Ptmf *)av1_s9w5s1_g_004264d8;
        *(u8 **)(temp_s2 + 4) = arg0;
        *(Ptmf *)(temp_s2 + 8) = c1;
        av1_s9w5s1_fn_001be138(*(s32 *)arg0, temp_s2, av1_s9w5s1_g_004264e0, 0);
    }
    {
        Ptmf c2;
        c2 = *(Ptmf *)av1_s9w5s1_g_004264e8;
        *(u8 **)(temp_s3 + 4) = arg0;
        *(Ptmf *)(temp_s3 + 8) = c2;
        av1_s9w5s1_fn_001be138(*(s32 *)arg0, temp_s3, av1_s9w5s1_g_004264f0, 0);
    }

    return arg0;
}
