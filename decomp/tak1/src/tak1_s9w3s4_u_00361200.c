#include "ps2_types.h"

extern s16 av1_s9w3s4_g_0042cfb0[8];
extern s32 av1_s9w3s4_g_0042cfb4[4];
extern s32 av1_s9w3s4_g_0042cfb8[4];
extern void *av1_s9w3s4_gp_0042beac;
extern u8 av1_s9w3s4_g_0041c2a0[];
extern u8 av1_s9w3s4_g_0041c2c0[];
extern u8 av1_s9w3s4_g_0041c308[];
extern u8 av1_s9w3s4_g_0041c328[];
extern void *av1_s9w3s4_fn_00362080(u32 a0, u32 a1);
extern void av1_s9w3s4_fn_00362138(void);
extern void av1_s9w3s4_fn_003621d8(void);
extern void av1_s9w3s4_fn_0038d258(const char *fmt, ...);

s32 av1_s9w3s4_00361200(s32 arg0, u32 arg1) {
    s32 i;
    s32 count;
    struct {
        u32 f0;
        s32 f4;
        s32 f8;
    } *ptr;

    count = arg0 + 2;
    av1_s9w3s4_fn_00362138();
    if (av1_s9w3s4_gp_0042beac != 0) {
        av1_s9w3s4_fn_0038d258((const char *)av1_s9w3s4_g_0041c2a0);
        av1_s9w3s4_fn_0038d258((const char *)av1_s9w3s4_g_0041c2c0);
        av1_s9w3s4_fn_003621d8();
        return -1;
    }
    if (arg1 > 0x200000U) {
        av1_s9w3s4_fn_0038d258((const char *)av1_s9w3s4_g_0041c2a0);
        av1_s9w3s4_fn_0038d258((const char *)av1_s9w3s4_g_0041c308, arg1);
        av1_s9w3s4_fn_0038d258((const char *)av1_s9w3s4_g_0041c328);
        av1_s9w3s4_fn_003621d8();
        return -1;
    }
    av1_s9w3s4_gp_0042beac = av1_s9w3s4_fn_00362080(0x40U, (u32)(count * 12 + 0x3f));
    ptr = av1_s9w3s4_gp_0042beac;
    for (i = 0; i < count; i++) {
        ptr->f0 = 0;
        ptr->f4 = 0;
        ptr->f8 = i + 1;
        ptr++;
    }
    ptr = av1_s9w3s4_gp_0042beac;
    ptr->f4 = 0x5010;
    ptr++;
    ptr->f0 = arg1;
    ptr->f8 = 1;
    av1_s9w3s4_g_0042cfb4[0] = 2;
    av1_s9w3s4_g_0042cfb0[0] = 0;
    av1_s9w3s4_g_0042cfb8[0] = arg0;
    av1_s9w3s4_fn_003621d8();
    return 0;
}
