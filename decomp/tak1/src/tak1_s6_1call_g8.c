#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 6 1-call functions (-O2 -G8 -fno-common, ee-gcc 2.95.3-136). */

extern u8 *av1_s6c1_gp_ptr_00421628;
extern u8 *av1_s6c1_gp_ptr_00421f38;
extern u32 av1_s6c1_gp_u32_004214cc;
extern u32 av1_s6c1_gp_u32_00421628;
extern u32 av1_s6c1_gp_u32_00421f38;
extern u32 av1_s6c1_gp_u32_00422798;
extern u32 av1_s6c1_gp_u32_00428b10;
extern u32 av1_s6c1_gp_u32_00428b14;
extern u32 av1_s6c1_gp_u32_00428b18;
extern u32 av1_s6c1_gp_u32_00428b1c;
extern u32 av1_s6c1_gp_u32_00429030;
extern u32 av1_s6c1_gp_u32_0042ad84;
extern u32 av1_s6c1_gp_u32_0042bafc;
extern const u8 av1_s6c1_ro_00394cc0[];
extern const u8 av1_s6c1_ro_003f1bc0[];
extern void av1_s6c1_c_0010d520_vpi(const void *p0, s32 p1);
extern void av1_s6c1_c_0010d9b8_vi(s32 p0);
extern void av1_s6c1_c_0010db10_vi(s32 p0);
extern void av1_s6c1_c_00123920_vipi(s32 p0, const void *p1, s32 p2);
extern void av1_s6c1_c_00136e80_vii(s32 p0, s32 p1);
extern void av1_s6c1_c_00136e80_vpi(const void *p0, s32 p1);
extern void av1_s6c1_c_00140070_vi(s32 p0);
extern void av1_s6c1_c_00140f78_vi(s32 p0);
extern void av1_s6c1_c_00143250_vii(s32 p0, s32 p1);
extern void av1_s6c1_c_0014e520_vi(s32 p0);
extern void av1_s6c1_c_00267d90_vii(s32 p0, s32 p1);
extern s32 av1_s6c1_c_0028c110_riii(s32 p0, s32 p1, s32 p2);
extern void av1_s6c1_c_002bdf98_viii(s32 p0, s32 p1, s32 p2);
extern void * av1_s6c1_c_002be098_p(void);
extern s32 av1_s6c1_c_002be098_r(void);
extern void av1_s6c1_c_002f2198_vip(s32 p0, const void *p1);
extern void av1_s6c1_c_002f2690_vip(s32 p0, const void *p1);
extern void av1_s6c1_c_0034e5c0_viiiiiii(s32 p0, s32 p1, s32 p2, s32 p3, s32 p4, s32 p5, s32 p6);
extern void av1_s6c1_c_003778b8_vp(const void *p0);

void av1_s6c1_fn_0011d5b8(s32 a0) {
    s32 res;
    res = av1_s6c1_c_0028c110_riii(a0, 0, 0);
    av1_s6c1_gp_u32_004214cc = res;
}

void av1_s6c1_fn_00137b48(u8 *a0) {
    av1_s6c1_c_00123920_vipi((av1_s6c1_gp_u32_00421628 + 260), av1_s6c1_ro_003f1bc0, 0);
    *(u8 *)((a0) + 40) = 1;
}

void av1_s6c1_fn_00143928(s32 a0, s32 a1) {
    av1_s6c1_c_00143250_vii(a0, *(u32 *)(((u8 *)&av1_s6c1_gp_u32_00422798 + ((a1) << 2))));
}

void av1_s6c1_fn_0016cf00(void) {
    s32 res;
    res = av1_s6c1_c_002be098_r();
    *(u32 *)((av1_s6c1_gp_ptr_00421f38) + 14328) = res;
}

void av1_s6c1_fn_0016d3c0(void) {
    av1_s6c1_c_00136e80_vii(av1_s6c1_gp_u32_00421f38, 1);
}

void av1_s6c1_fn_0016d438(void) {
    *(u8 *)((av1_s6c1_gp_ptr_00421f38) + 14609) = 0;
    av1_s6c1_c_00136e80_vpi(av1_s6c1_gp_ptr_00421f38, 1);
}

void av1_s6c1_fn_0016d900(s32 a0, s32 a1) {
    av1_s6c1_c_002bdf98_viii(a0, a1, ((((*(s32 *)((*(u8 **)((av1_s6c1_gp_ptr_00421628) + 20956)) + 44)) >> 11)) & (1)));
}

void av1_s6c1_fn_0016d930(void) {
    if (((((*(s32 *)((*(u8 **)((av1_s6c1_gp_ptr_00421628) + 20956)) + 44)) >> 11)) & (1)) != 0) {
        av1_s6c1_c_0010d520_vpi(*(u8 **)((av1_s6c1_gp_ptr_00421628) + 20956), 1);
    }
}

void av1_s6c1_fn_0016d968(void) {
    av1_s6c1_c_0010d9b8_vi(*(u32 *)((av1_s6c1_gp_ptr_00421628) + 20956));
}

void av1_s6c1_fn_0016d988(void) {
    av1_s6c1_c_0010db10_vi(*(u32 *)((av1_s6c1_gp_ptr_00421628) + 20956));
}

void av1_s6c1_fn_0016e320(s32 a0, s32 a1) {
    av1_s6c1_c_002bdf98_viii(a0, a1, ((*(u32 *)((av1_s6c1_gp_ptr_00421f38) + 596) == 0) ? (0) : ((s32)(*(u32 *)((av1_s6c1_gp_ptr_00421f38) + 588)))));
}

void av1_s6c1_fn_0017cf68(s32 a0, s32 a1) {
    av1_s6c1_c_002bdf98_viii(a0, a1, (((*(u32 *)((*(u8 **)((av1_s6c1_gp_ptr_00421f38) + 540)) + 4)) ^ (43)) == 0));
}

void av1_s6c1_fn_0017d0b0(s32 a0, s32 a1) {
    av1_s6c1_c_002bdf98_viii(a0, a1, (((*(u32 *)((*(u8 **)((av1_s6c1_gp_ptr_00421f38) + 540)) + 4)) ^ (1)) == 0));
}

void av1_s6c1_fn_0017d128(s32 a0, s32 a1) {
    av1_s6c1_c_002bdf98_viii(a0, a1, (((*(u32 *)((*(u8 **)((av1_s6c1_gp_ptr_00421f38) + 540)) + 4)) ^ (9)) == 0));
}

void av1_s6c1_fn_0017e060(void) {
    av1_s6c1_c_00140070_vi(av1_s6c1_gp_u32_00421f38);
}

void av1_s6c1_fn_0017e5b8(void) {
    av1_s6c1_c_00140f78_vi(*(u32 *)((av1_s6c1_gp_ptr_00421628) + 20960));
}

void av1_s6c1_fn_0017e5d8(void) {
    void * res;
    res = av1_s6c1_c_002be098_p();
    if (res != NULL) {
        *(u8 *)((*(u8 **)((av1_s6c1_gp_ptr_00421628) + 20960)) + 74) = 0;
    } else {
        *(u8 *)((*(u8 **)((av1_s6c1_gp_ptr_00421628) + 20960)) + 74) = 1;
    }
}

void av1_s6c1_fn_001ee0e0(void) {
    if (*(u32 *)((av1_s6c1_gp_ptr_00421f38) + 44) != 0) {
        av1_s6c1_c_0014e520_vi(*(u32 *)((av1_s6c1_gp_ptr_00421f38) + 44));
    }
}

void av1_s6c1_fn_0025a808(void) {
    av1_s6c1_gp_u32_00428b10 = 0;
    av1_s6c1_gp_u32_00428b14 = 0;
    av1_s6c1_gp_u32_00428b18 = 0;
    av1_s6c1_gp_u32_00428b1c = 0;
    av1_s6c1_c_003778b8_vp(av1_s6c1_ro_00394cc0);
}

void av1_s6c1_fn_002eff58(u8 *a0) {
    if (*(u32 *)((a0) + 484) != 0) {
        av1_s6c1_c_002f2198_vip(av1_s6c1_gp_u32_0042ad84, a0);
        *(u32 *)((a0) + 484) = 0;
    }
}

void av1_s6c1_fn_002eff90(u8 *a0) {
    if (*(u32 *)((a0) + 484) != 1) {
        av1_s6c1_c_002f2690_vip(av1_s6c1_gp_u32_0042ad84, a0);
        *(u32 *)((a0) + 484) = 1;
    }
}

void av1_s6c1_fn_0032f0a8(u8 *a0) {
    if (*(u32 *)((a0) + 1164) != 0) {
        av1_s6c1_c_00267d90_vii(av1_s6c1_gp_u32_00429030, *(u32 *)((a0) + 1164));
    }
}

void av1_s6c1_fn_0034ed48(s32 a0, s32 a1, s32 a2) {
    av1_s6c1_c_0034e5c0_viiiiiii(a0, a1, a2, 0, 0, 0, av1_s6c1_gp_u32_0042bafc);
}

void av1_s6c1_fn_0034ed70(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    av1_s6c1_c_0034e5c0_viiiiiii(a0, a1, a5, a2, a3, a4, av1_s6c1_gp_u32_0042bafc);
}
