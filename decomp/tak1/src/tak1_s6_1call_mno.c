#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 6 1-call functions (-O2 -G0 -mno-split-addresses -fno-common, ee-gcc 2.95.3-136). */

extern u8 *av1_s6c1_g_ptr_00421628;
extern u32 av1_s6c1_g_u32_00426fb8;
extern u32 av1_s6c1_g_u32_0042820c;
extern u32 av1_s6c1_g_u32_004283ac;
extern u32 av1_s6c1_g_u32_0042861c;
extern u32 av1_s6c1_g_u32_0042a900;
extern u32 av1_s6c1_g_u32_0042b988;
extern u32 av1_s6c1_g_u32_0042c6c8;
extern void av1_s6c1_c_00141878_vi(s32 p0);
extern void av1_s6c1_c_001fc550_vp(const void *p0);
extern void * av1_s6c1_c_001fe190_piii(s32 p0, s32 p1, s32 p2);
extern void av1_s6c1_c_00227490_vi(s32 p0);
extern void av1_s6c1_c_0022b270_viiipiiii(s32 p0, s32 p1, s32 p2, const void *p3, s32 p4, s32 p5, s32 p6, s32 p7);
extern void av1_s6c1_c_0022b4a0_viiipiiii(s32 p0, s32 p1, s32 p2, const void *p3, s32 p4, s32 p5, s32 p6, s32 p7);
extern void av1_s6c1_c_0022bcd8_viiipiiii(s32 p0, s32 p1, s32 p2, const void *p3, s32 p4, s32 p5, s32 p6, s32 p7);
extern void av1_s6c1_c_0022bf78_vpi(const void *p0, s32 p1);
extern void av1_s6c1_c_00233cd0_viii(s32 p0, s32 p1, s32 p2);
extern void av1_s6c1_c_0034e260_vif(s32 p0, f32 fp0);

void av1_s6c1_fn_00115420(void) {
    av1_s6c1_c_00141878_vi(*(u32 *)((av1_s6c1_g_ptr_00421628) + 20960));
}

void av1_s6c1_fn_0016c2b0(void) {
    av1_s6c1_c_00227490_vi(av1_s6c1_g_u32_0042820c);
}

void av1_s6c1_fn_0016f908(void) {
    av1_s6c1_c_00233cd0_viii(av1_s6c1_g_u32_0042861c, 1, 1);
}

void av1_s6c1_fn_0016f9c0(void) {
    av1_s6c1_c_00233cd0_viii(av1_s6c1_g_u32_0042861c, 1, 0);
}

void av1_s6c1_fn_001c5d20(u8 *a0, u8 *a1, s32 a2, s32 a3, f32 f0) {
    *(f32 *)(a1) = f0;
    if (*(u32 *)(a0) != 0) {
        av1_s6c1_c_0022b4a0_viiipiiii(av1_s6c1_g_u32_004283ac, *(u32 *)(a0), a2, a1, 0, 0, ((a3 == 0) ? (-1) : (0x10010)), 0);
    }
}

void av1_s6c1_fn_001c5d70(u8 *a0, u8 *a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6) {
    (void)a4;
    (void)a5;
    *(u32 *)(a1) = a3;
    if (*(u32 *)(a0) != 0) {
        av1_s6c1_c_0022b270_viiipiiii(av1_s6c1_g_u32_004283ac, *(u32 *)(a0), a2, a1, 0, 0, ((a6 == 0) ? (-1) : (0x10010)), 0);
    }
}

void av1_s6c1_fn_001c5e68(u8 *a0, u8 *a1, s32 a2, s32 a3, f32 f0, f32 f1, f32 f2) {
    *(f32 *)(a1) = f0;
    *(f32 *)((a1) + 4) = f1;
    *(f32 *)((a1) + 8) = f2;
    if (*(u32 *)(a0) != 0) {
        av1_s6c1_c_0022bcd8_viiipiiii(av1_s6c1_g_u32_004283ac, *(u32 *)(a0), a2, a1, 0, 0, ((a3 == 0) ? (-1) : (0x10010)), 0);
    }
}

u32 av1_s6c1_fn_001f4338(u8 *a0, s32 a1) {
    void * res;
    res = av1_s6c1_c_001fe190_piii(av1_s6c1_g_u32_00426fb8, *(u32 *)((*(u8 **)(a0)) + 20), a1);
    if (res != NULL) {
        return *(u32 *)(((u8 *)res) + 32);
    }
    return 0;
}

void av1_s6c1_fn_001f9f60(u8 *a0) {
    if (*(u32 *)((a0) + 260) == 18) {
        av1_s6c1_c_001fc550_vp(a0);
    }
    *(u32 *)((*(u8 **)(a0)) + 20) = av1_s6c1_g_u32_0042c6c8;
}

void av1_s6c1_fn_0022bfb0(u8 *a0, s32 a1, s32 a2) {
    if ((av1_s6c1_g_u32_0042a900 != 0) && ((*(s32 *)((a0) + 4) < a1) == 0)) {
        av1_s6c1_c_0022bf78_vpi(a0, a2);
    }
}

void av1_s6c1_fn_002c33f8(u8 *a0) {
    if (a0 != NULL) {
        *(u8 *)((a0) + 12) = 0;
        av1_s6c1_c_0034e260_vif((av1_s6c1_g_u32_0042b988 + 200), *(f32 *)((a0) + 20));
    }
}
