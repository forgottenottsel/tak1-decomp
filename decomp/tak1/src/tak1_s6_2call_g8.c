#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 6 2-Call Functions (-G8 -fno-common). */

#if defined(__mips__)
typedef u32 av1_s6c2_uptr;
typedef unsigned int av1_s6c2_u128 __attribute__((mode(TI)));
#else
#include <stdint.h>
typedef uintptr_t av1_s6c2_uptr;
typedef struct { u64 lo, hi; } av1_s6c2_u128;
#endif

extern void av1_s6c2_c_0010fd48_vp(void *);
extern void * av1_s6c2_c_001238f8_pip(s32, void *);
extern void av1_s6c2_c_00136c90_vii(s32, s32);
extern void av1_s6c2_c_00136e80_vii(s32, s32);
extern void * av1_s6c2_c_00136f00_pi(s32);
extern void av1_s6c2_c_00137c18_viif(s32, s32, f32);
extern void av1_s6c2_c_0013d530_vii(s32, s32);
extern void av1_s6c2_c_00140e18_vi(s32);
extern void av1_s6c2_c_00140e80_vi(s32);
extern void av1_s6c2_c_001b0fb8_vpp(void *, void *);
extern void av1_s6c2_c_001b0ff8_v0(void);
extern void av1_s6c2_c_001b1340_vp(void *);
extern void av1_s6c2_c_001be1d8_vipii(s32, void *, s32, s32);
extern void av1_s6c2_c_001c19a0_viiiiii(s32, s32, s32, s32, s32, s32);
extern void av1_s6c2_c_001c6060_vp(void *);
extern void av1_s6c2_c_001d8408_vppp(void *, void *, void *);
extern void av1_s6c2_c_001dbed8_vp(void *);
extern void * av1_s6c2_c_0021ca78_piii(s32, s32, s32);
extern void av1_s6c2_c_0021d098_vi(s32);
extern void av1_s6c2_c_0021d2b8_vp(void *);
extern void av1_s6c2_c_0021d348_vi(s32);
extern void av1_s6c2_c_0021f1c8_vpp(void *, void *);
extern void * av1_s6c2_c_0021f320_pp(void *);
extern void av1_s6c2_c_0021f390_vpp(void *, void *);
extern void * av1_s6c2_c_0021f688_ppiiiiii(void *, s32, s32, s32, s32, s32, s32);
extern void av1_s6c2_c_0024d540_v0(void);
extern void av1_s6c2_c_0024d818_v0(void);
extern void av1_s6c2_c_0024d890_v0(void);
extern void av1_s6c2_c_002531c8_v0(void);
extern void av1_s6c2_c_00253288_vi(s32);
extern void av1_s6c2_c_00257e08_v0(void);
extern void av1_s6c2_c_0025abc8_vii(s32, s32);
extern void av1_s6c2_c_0025be68_vp(void *);
extern void av1_s6c2_c_00267d38_vii(s32, s32);
extern void av1_s6c2_c_00267d58_vii(s32, s32);
extern void av1_s6c2_c_00287dd0_vi(s32);
extern void av1_s6c2_c_00288480_vp(void *);
extern void av1_s6c2_c_00288628_vp(void *);
extern void av1_s6c2_c_00288660_vpi(void *, s32);
extern void * av1_s6c2_c_0028c110_ppii(void *, s32, s32);
extern void av1_s6c2_c_00297d98_vp(void *);
extern void av1_s6c2_c_002acf70_vpi(void *, s32);
extern void av1_s6c2_c_002bdf98_vppp(void *, void *, void *);
extern void * av1_s6c2_c_002be098_pip(s32, void *);
extern void * av1_s6c2_c_002be098_ppp(void *, void *);
extern void av1_s6c2_c_002be098_vpp(void *, void *);
extern f32 av1_s6c2_c_002be0f8_fpp(void *, void *);
extern void av1_s6c2_c_002c3318_vp(void *);
extern void av1_s6c2_c_002c3688_vpp(void *, void *);
extern void av1_s6c2_c_002c3920_vppiii(void *, void *, s32, s32, s32);
extern void av1_s6c2_c_002c4db0_vppi(void *, void *, s32);
extern void av1_s6c2_c_002c60a0_vp(void *);
extern void av1_s6c2_c_002c65c0_vpp(void *, void *);
extern void av1_s6c2_c_002d7548_vp(void *);
extern void av1_s6c2_c_002d7600_vpi(void *, s32);
extern void av1_s6c2_c_002daf18_vp(void *);
extern void av1_s6c2_c_002dcd88_vppp(void *, void *, void *);
extern av1_s6c2_u128 av1_s6c2_c_002dd218_qpi(void *, s32);
extern void av1_s6c2_c_002df5c0_vp(void *);
extern void av1_s6c2_c_002df600_vpp(void *, void *);
extern void av1_s6c2_c_002ee030_vpp(void *, void *);
extern void av1_s6c2_c_002f44b0_vp(void *);
extern void av1_s6c2_c_002f46f0_vp(void *);
extern void av1_s6c2_c_002f4aa8_vp(void *);
extern void av1_s6c2_c_002fbaa8_vpi(void *, s32);
extern void * av1_s6c2_c_0030baa0_pppp(void *, void *, void *);
extern void * av1_s6c2_c_0030bb68_pp(void *);
extern void av1_s6c2_c_003342d0_vpi(void *, s32);
extern void av1_s6c2_c_00334390_vp(void *);
extern void av1_s6c2_c_003350b8_vp(void *);
extern void av1_s6c2_c_003350d0_vpi(void *, s32);
extern void av1_s6c2_c_00335588_vp(void *);
extern void av1_s6c2_c_00339840_vp(void *);
extern void av1_s6c2_c_0033f4a0_vpp(void *, void *);
extern void av1_s6c2_c_00343538_vp(void *);
extern void av1_s6c2_c_00345c70_vp(void *);
extern void av1_s6c2_c_0034cb28_vp(void *);
extern void av1_s6c2_c_003509e0_vp(void *);
extern void av1_s6c2_c_00350d68_vp(void *);
extern void av1_s6c2_c_003517c8_vi(s32);
extern void av1_s6c2_c_00351810_vi(s32);
extern void av1_s6c2_c_003536f0_vp(void *);
extern void av1_s6c2_c_00363058_vp(void *);
extern void av1_s6c2_c_00363060_vpi(void *, s32);
extern void av1_s6c2_c_00380c84_vpii(void *, s32, s32);
extern void * av1_s6c2_c_003811d0_ppp(void *, void *);

extern u32 av1_s6c2_gp_004214c4_u32;
extern u32 av1_s6c2_gp_004214c8_u32;
extern u32 av1_s6c2_gp_00421628_u32;
extern u32 av1_s6c2_gp_00421f38_u32;
extern u32 av1_s6c2_gp_0042429c_u32;
extern u32 av1_s6c2_gp_004289dc_u32;
extern u32 av1_s6c2_gp_004289f8_u32;
extern u32 av1_s6c2_gp_00428b10_u32;
extern u32 av1_s6c2_gp_00428b14_u32;
extern u32 av1_s6c2_gp_00428b18_u32;
extern u32 av1_s6c2_gp_00428b1c_u32;
extern u32 av1_s6c2_gp_00429030_u32;
extern u32 av1_s6c2_gp_00429820_u32;
extern u32 av1_s6c2_gp_00429824_u32;
extern u8 av1_s6c2_gp_00429828_u8;
extern u8 av1_s6c2_gp_0042ce50_u8;
extern u8 av1_s6c2_gp_0042ce70_u8;
extern u8 av1_s6c2_gp_0042cfc0_u8;
extern u8 av1_s6c2_lui_0018d778_arr[16];
extern u8 av1_s6c2_lui_003f0ed0_arr[16];
extern u8 av1_s6c2_lui_003f0ef0_arr[16];
extern u8 av1_s6c2_lui_003fccc8_arr[16];
extern u8 av1_s6c2_lui_00401340_arr[16];
extern u8 av1_s6c2_lui_00403348_arr[16];
extern u8 av1_s6c2_lui_00403690_arr[16];
extern u8 av1_s6c2_lui_00403d58_arr[16];
extern u8 av1_s6c2_lui_00403e70_arr[16];
extern u8 av1_s6c2_lui_004042f0_arr[16];
extern u8 av1_s6c2_lui_00408580_arr[16];
extern u8 av1_s6c2_lui_00408eb0_arr[16];
extern u8 av1_s6c2_lui_00410f30_arr[16];
extern u8 av1_s6c2_lui_00411010_arr[16];
extern u8 av1_s6c2_lui_004116f8_arr[16];
extern u8 av1_s6c2_lui_004117a0_arr[16];
extern u8 av1_s6c2_lui_004117c8_arr[16];
extern u8 av1_s6c2_lui_00413398_arr[16];
extern u8 av1_s6c2_lui_00413440_arr[16];
extern u8 av1_s6c2_lui_00413ed8_arr[16];
extern u8 av1_s6c2_lui_00413f28_arr[16];
extern u8 av1_s6c2_lui_00414290_arr[16];
extern u8 av1_s6c2_lui_00414798_arr[16];
extern u8 av1_s6c2_lui_00414858_arr[16];
extern u8 av1_s6c2_lui_00416020_arr[16];
extern u8 av1_s6c2_lui_004180b0_arr[16];
extern u8 av1_s6c2_lui_00419698_arr[16];
extern u8 av1_s6c2_lui_00419770_arr[16];
extern u8 av1_s6c2_lui_004198b0_arr[16];
extern u8 av1_s6c2_lui_004199d0_arr[16];
extern u8 av1_s6c2_lui_00419fa8_arr[16];
extern u8 av1_s6c2_lui_0041a178_arr[16];
extern u8 av1_s6c2_lui_0041a1e0_arr[16];
extern u8 av1_s6c2_lui_0041a3e0_arr[16];
extern u8 av1_s6c2_lui_0041ce20_arr[16];
extern u8 av1_s6c2_lui_00422018_arr[16];
extern u8 av1_s6c2_lui_00423c68_arr[16];
extern u8 av1_s6c2_lui_00423ea8_arr[16];
extern u8 av1_s6c2_lui_00426430_arr[16];
extern u8 av1_s6c2_lui_00426520_arr[16];
extern u8 av1_s6c2_lui_0042b178_arr[16];
extern u8 av1_s6c2_lui_0042b188_arr[16];
extern u8 av1_s6c2_lui_0042cf10_arr[16];
extern u8 av1_s6c2_lui_004374b0_arr[256];
extern u8 av1_s6c2_lui_0043f9f0_arr[16];
extern u8 av1_s6c2_lui_004412b4_arr[32];
extern u8 av1_s6c2_lui_00441374_arr[32];
extern u8 av1_s6c2_lui_00441388_arr[16];
extern u8 av1_s6c2_lui_00441394_arr[32];
extern u8 av1_s6c2_lui_004413b4_arr[32];
extern u8 av1_s6c2_lui_004442a8_arr[16];
extern u8 av1_s6c2_lui_00444350_arr[16];
extern u8 av1_s6c2_lui_00444520_arr[16];
extern u8 av1_s6c2_lui_00447210_arr[16];

void av1_s6c2_fn_0010fc18(u8 * a0, u8 * a1) {
    *(u32 *)(a0 + 416) = (u32)(av1_s6c2_uptr)av1_s6c2_lui_00408580_arr;
    av1_s6c2_c_0010fd48_vp(a0);
    av1_s6c2_c_0033f4a0_vpp(a0, a1);
}

void av1_s6c2_fn_0011d570(void) {
    u8 *r0;
    u8 *r1;
    r0 = av1_s6c2_c_0028c110_ppii(av1_s6c2_lui_003f0ed0_arr, 0, 0);
    av1_s6c2_gp_004214c4_u32 = (u32)(av1_s6c2_uptr)r0;
    r1 = av1_s6c2_c_0028c110_ppii(av1_s6c2_lui_003f0ef0_arr, 0, 0);
    av1_s6c2_gp_004214c8_u32 = (u32)(av1_s6c2_uptr)r1;
}

void av1_s6c2_fn_00153e68(void) {
    u8 *r0;
    r0 = av1_s6c2_c_0030bb68_pp(av1_s6c2_lui_0042cf10_arr);
    if (r0 != NULL) {
        av1_s6c2_c_002c4db0_vppi(av1_s6c2_lui_00444350_arr, r0, 0);
    }
}

void av1_s6c2_fn_00166150(u8 * a0) {
    av1_s6c2_u128 sp_buf[1];
    av1_s6c2_u128 r1;
    u8 * loc_0;
    loc_0 = (u8 *)(av1_s6c2_uptr)(*(s32 *)(a0 + 200));
    av1_s6c2_c_002dcd88_vppp(loc_0, av1_s6c2_lui_00423c68_arr, ((u8 *)sp_buf));
    r1 = av1_s6c2_c_002dd218_qpi(loc_0, (*(u8 *)((u8 *)sp_buf)));
    *(av1_s6c2_u128 *)(loc_0 + 672) = r1;
}

void av1_s6c2_fn_0016d370(void) {
    s32 phi_0016d398_r4;
    av1_s6c2_c_00136e80_vii(av1_s6c2_gp_00421f38_u32, 0);
    if ((*(s32 *)(((u8 *)(av1_s6c2_uptr)av1_s6c2_gp_00421f38_u32) + 596)) == 0) {
        phi_0016d398_r4 = 0;
        goto L_0016d398;
    }
    phi_0016d398_r4 = (*(s32 *)(((u8 *)(av1_s6c2_uptr)av1_s6c2_gp_00421f38_u32) + 588));
L_0016d398:;
    if (phi_0016d398_r4 != 0) {
        av1_s6c2_c_001be1d8_vipii(phi_0016d398_r4, av1_s6c2_lui_00423ea8_arr, 1, 0);
    }
}

void av1_s6c2_fn_0016d3e0(void) {
    s32 phi_0016d408_r4;
    av1_s6c2_c_00136e80_vii(av1_s6c2_gp_00421f38_u32, 0);
    if ((*(s32 *)(((u8 *)(av1_s6c2_uptr)av1_s6c2_gp_00421f38_u32) + 596)) == 0) {
        phi_0016d408_r4 = 0;
        goto L_0016d408;
    }
    phi_0016d408_r4 = (*(s32 *)(((u8 *)(av1_s6c2_uptr)av1_s6c2_gp_00421f38_u32) + 588));
L_0016d408:;
    if (phi_0016d408_r4 != 0) {
        av1_s6c2_c_001be1d8_vipii(phi_0016d408_r4, av1_s6c2_lui_00423ea8_arr, 1, 0);
    }
    *(u8 *)(((u8 *)(av1_s6c2_uptr)av1_s6c2_gp_00421f38_u32) + 14609) = (u8)1;
}

void av1_s6c2_fn_0016d460(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_00136f00_pi(av1_s6c2_gp_00421f38_u32);
    av1_s6c2_c_002bdf98_vppp(a0, a1, r0);
}

void av1_s6c2_fn_0016dde8(u8 * a0, u8 * a1) {
    av1_s6c2_c_002be098_vpp(a0, a1);
    av1_s6c2_c_0013d530_vii(av1_s6c2_gp_00421f38_u32, 0);
}

void av1_s6c2_fn_00176078(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    av1_s6c2_c_00136c90_vii(av1_s6c2_gp_00421f38_u32, (r0 != 0));
}

void av1_s6c2_fn_0017e280(void) {
    av1_s6c2_c_0013d530_vii(av1_s6c2_gp_00421f38_u32, 0);
    av1_s6c2_c_00140e18_vi((*(s32 *)(((u8 *)(av1_s6c2_uptr)av1_s6c2_gp_00421628_u32) + 20960)));
}

void av1_s6c2_fn_0017e2b0(void) {
    av1_s6c2_c_0013d530_vii(av1_s6c2_gp_00421f38_u32, 0);
    av1_s6c2_c_00140e80_vi((*(s32 *)(((u8 *)(av1_s6c2_uptr)av1_s6c2_gp_00421628_u32) + 20960)));
}

void av1_s6c2_fn_0017e388(void) {
    u8 *r0;
    r0 = av1_s6c2_c_001238f8_pip((av1_s6c2_gp_00421628_u32 + 260), av1_s6c2_lui_00422018_arr);
    av1_s6c2_c_002acf70_vpi(r0, 0);
}

void av1_s6c2_fn_0017e400(u8 * a0, u8 * a1) {
    f32 r0;
    r0 = av1_s6c2_c_002be0f8_fpp(a0, a1);
    av1_s6c2_c_00137c18_viif(av1_s6c2_gp_00421f38_u32, 1, r0);
}

void av1_s6c2_fn_0017e430(u8 * a0, u8 * a1) {
    f32 r0;
    r0 = av1_s6c2_c_002be0f8_fpp(a0, a1);
    av1_s6c2_c_00137c18_viif(av1_s6c2_gp_00421f38_u32, 0, r0);
}

void av1_s6c2_fn_00180448(u8 * a0, u8 * a1) {
    u8 *r0;
    u8 *r1;
    r0 = av1_s6c2_c_002be098_ppp(a0, a1);
    r1 = av1_s6c2_c_0021f688_ppiiiiii(av1_s6c2_lui_0018d778_arr, 0, 452985088, 1, 4096, 192, 0);
    *(u32 *)((u8 *)(av1_s6c2_uptr)(*(s32 *)r1)) = (u32)(av1_s6c2_uptr)r0;
}

void av1_s6c2_fn_00181f58(u8 * a0, u8 * a1) {
    f32 r1;
    av1_s6c2_c_002be098_vpp(a0, a1);
    r1 = av1_s6c2_c_002be0f8_fpp(a0, a1);
    if (av1_s6c2_gp_0042429c_u32 != 0) {
        *(f32 *)(((u8 *)(av1_s6c2_uptr)av1_s6c2_gp_0042429c_u32) + 36) = r1;
        goto L_00181f8c;
    }
L_00181f8c:;
}

void * av1_s6c2_fn_001b0f00(u8 * a0, u8 * a1) {
    *(u32 *)(a0 + 12) = (u32)(av1_s6c2_uptr)av1_s6c2_lui_004042f0_arr;
    *(u32 *)(a0 + 8) = 5;
    *(u32 *)a0 = 0;
    *(u32 *)(a0 + 4) = 0;
    if (a1 != NULL) {
        av1_s6c2_c_001b0fb8_vpp(a0, a1);
    } else {
        av1_s6c2_c_001b1340_vp(a0);
    }
    return a0;
}

void av1_s6c2_fn_001b0f60(u8 * a0, u8 * a1) {
    s32 loc_0;
    *(u32 *)(a0 + 12) = (u32)(av1_s6c2_uptr)av1_s6c2_lui_004042f0_arr;
    av1_s6c2_c_001b0ff8_v0();
    loc_0 = ((u32)(av1_s6c2_uptr)a1 & 1);
    *(u32 *)(a0 + 12) = (u32)(av1_s6c2_uptr)av1_s6c2_lui_00408eb0_arr;
    if (loc_0 != 0) {
        av1_s6c2_c_0021d2b8_vp(a0);
    }
}

void av1_s6c2_fn_001bea00(u8 * a0, u8 * a1) {
    u8 *r0;
    r0 = av1_s6c2_c_002be098_pip((*(s32 *)(a0 + 164)), a1);
    av1_s6c2_c_002c3920_vppiii(av1_s6c2_lui_004442a8_arr, r0, 0, 0, 0);
}

void av1_s6c2_fn_001c5fc0(u8 * a0, u8 * a1) {
    *(u32 *)(a0 + 16) = (u32)(av1_s6c2_uptr)av1_s6c2_lui_00401340_arr;
    av1_s6c2_c_001c6060_vp(a0);
    av1_s6c2_c_002c65c0_vpp(a0, a1);
}

void av1_s6c2_fn_001d7d58(u8 * a0) {
    *(u32 *)(a0 + 224) = 0;
    *(u32 *)(a0 + 228) = 0;
    av1_s6c2_c_001c19a0_viiiiii((*(s32 *)a0), 0, 0, 1, 0, 1);
    av1_s6c2_c_001d8408_vppp(a0, av1_s6c2_lui_003fccc8_arr, av1_s6c2_lui_00426430_arr);
}

void av1_s6c2_fn_001dbe80(u8 * a0) {
    *(u32 *)(a0 + 24) = (u32)(av1_s6c2_uptr)(a0 + (s32)224);
    *(u32 *)(a0 + 28) = (u32)(av1_s6c2_uptr)(a0 + (s32)192);
    av1_s6c2_c_001be1d8_vipii((*(s32 *)a0), av1_s6c2_lui_00426520_arr, 2, 0);
    *(u32 *)(a0 + 336) = 2;
    av1_s6c2_c_001dbed8_vp(a0);
}

void av1_s6c2_fn_001e1bd0(u8 * a0, u8 * a1) {
    *(u32 *)(a0 + 4) = (u32)(av1_s6c2_uptr)av1_s6c2_lui_00403690_arr;
    if ((*(s32 *)(a0 + 416)) != 0) {
        av1_s6c2_c_00288480_vp((a0 + (s32)416));
    }
    if (((u32)(av1_s6c2_uptr)a1 & 1) != 0) {
        av1_s6c2_c_0021d2b8_vp(a0);
    }
}

void av1_s6c2_fn_001f4530(u8 * a0, u8 * a1) {
    *(u32 *)(a0 + 4) = (u32)(av1_s6c2_uptr)av1_s6c2_lui_00403348_arr;
    if ((*(s32 *)(a0 + 228)) != 0) {
        av1_s6c2_c_00288480_vp((a0 + (s32)228));
    }
    if (((u32)(av1_s6c2_uptr)a1 & 1) != 0) {
        av1_s6c2_c_0021d2b8_vp(a0);
    }
}

void av1_s6c2_fn_001f8650(u8 * a0, u8 * a1) {
    *(u32 *)(a0 + 4) = (u32)(av1_s6c2_uptr)av1_s6c2_lui_00403d58_arr;
    if ((*(s32 *)(a0 + 268)) != 0) {
        av1_s6c2_c_00288480_vp((a0 + (s32)268));
    }
    if (((u32)(av1_s6c2_uptr)a1 & 1) != 0) {
        av1_s6c2_c_0021d2b8_vp(a0);
    }
}

void av1_s6c2_fn_00207af8(u8 * a0, u8 * a1) {
    *(u32 *)(a0 + 4) = (u32)(av1_s6c2_uptr)av1_s6c2_lui_00403e70_arr;
    if ((*(s32 *)(a0 + 112)) != 0) {
        av1_s6c2_c_00288480_vp((a0 + (s32)112));
    }
    if (((u32)(av1_s6c2_uptr)a1 & 1) != 0) {
        av1_s6c2_c_0021d2b8_vp(a0);
    }
}

void av1_s6c2_fn_0020e8b8(u8 * a0, u8 * a1) {
    *(u32 *)(a0 + 496) = (u32)(av1_s6c2_uptr)av1_s6c2_lui_00414798_arr;
    *(u32 *)(a0 + 48) = (u32)(av1_s6c2_uptr)av1_s6c2_lui_00414858_arr;
    av1_s6c2_c_002fbaa8_vpi((a0 + (s32)496), 0);
    av1_s6c2_c_002ee030_vpp(a0, a1);
}

void av1_s6c2_fn_0024ce38(void) {
    if (av1_s6c2_gp_004289dc_u32 != 0) {
        av1_s6c2_c_00257e08_v0();
        av1_s6c2_gp_004289dc_u32 = 0;
    }
    av1_s6c2_c_0024d540_v0();
}

void av1_s6c2_fn_0024d548(void) {
    av1_s6c2_gp_004289f8_u32 = 1;
    av1_s6c2_c_0024d818_v0();
    av1_s6c2_c_0024d890_v0();
}

void av1_s6c2_fn_00253310(void) {
    u8 * loc_0;
    loc_0 = av1_s6c2_lui_004374b0_arr;
    if ((*(s32 *)(loc_0 + 180)) != 0) {
        av1_s6c2_c_00253288_vi(1);
        av1_s6c2_c_0021d098_vi((*(s32 *)(loc_0 + 180)));
    }
}

void av1_s6c2_fn_00253b30(void) {
    u8 * loc_0;
    loc_0 = av1_s6c2_lui_004374b0_arr;
    av1_s6c2_c_0025be68_vp(loc_0);
    if ((*(u16 *)(loc_0 + 12)) != 0) {
        av1_s6c2_c_0025abc8_vii((*(u16 *)(loc_0 + 12)), 0);
        *(u16 *)(loc_0 + 12) = (u16)0;
    }
}

void av1_s6c2_fn_00254cf8(void) {
    u8 * loc_0;
    loc_0 = av1_s6c2_lui_004374b0_arr;
    if ((*(u8 *)(loc_0 + 176)) != 0) {
        av1_s6c2_c_00253288_vi(0);
        av1_s6c2_c_002531c8_v0();
        *(u8 *)(loc_0 + 176) = (u8)0;
    }
}

void av1_s6c2_fn_0025ab20(void) {
    u8 *r0;
    if (av1_s6c2_gp_00428b18_u32 != 0) {
        av1_s6c2_gp_00428b14_u32 = av1_s6c2_gp_00428b1c_u32;
        r0 = av1_s6c2_c_0021ca78_piii((av1_s6c2_gp_00428b1c_u32 << 7), 16, 0);
        av1_s6c2_gp_00428b10_u32 = (u32)(av1_s6c2_uptr)r0;
        av1_s6c2_c_00380c84_vpii(r0, av1_s6c2_gp_00428b18_u32, (av1_s6c2_gp_00428b14_u32 << 7));
    }
}

void av1_s6c2_fn_00287d70(u8 * a0) {
    av1_s6c2_gp_00429828_u8 = (u32)(av1_s6c2_uptr)a0;
    av1_s6c2_c_00287dd0_vi(av1_s6c2_gp_00429820_u32);
    av1_s6c2_c_00287dd0_vi(av1_s6c2_gp_00429824_u32);
}

s32 av1_s6c2_fn_00287f88(void) {
    if (av1_s6c2_gp_00429824_u32 != 0) {
        av1_s6c2_c_003517c8_vi(av1_s6c2_gp_00429824_u32);
        av1_s6c2_c_00351810_vi(av1_s6c2_gp_00429824_u32);
    }
    return 1;
}

void av1_s6c2_fn_002885a8(u8 * a0, u8 * a1) {
    if ((s32)(av1_s6c2_uptr)a1 != 65535) {
        goto L_002885dc;
    }
    if (a0 == NULL) {
        goto L_002885d0;
    }
    av1_s6c2_c_00288628_vp(av1_s6c2_lui_0043f9f0_arr);
    goto L_002885e0;
L_002885d0:;
    av1_s6c2_c_00288660_vpi(av1_s6c2_lui_0043f9f0_arr, 2);
L_002885dc:;
L_002885e0:;
}

void av1_s6c2_fn_00297ca0(u8 * a0, u8 * a1) {
    s32 loc_0;
    *(u32 *)a0 = (u32)(av1_s6c2_uptr)av1_s6c2_lui_00410f30_arr;
    av1_s6c2_c_00297d98_vp(a0);
    loc_0 = ((u32)(av1_s6c2_uptr)a1 & 1);
    if (loc_0 != 0) {
        av1_s6c2_c_0021d2b8_vp(a0);
    }
}

void av1_s6c2_fn_0029d218(u8 * a0) {
    u8 * loc_0;
#if defined(__mips__)
    loc_0 = av1_s6c2_lui_004412b4_arr;
#else
    loc_0 = av1_s6c2_lui_004412b4_arr + 16;
#endif
    av1_s6c2_c_0021f1c8_vpp(loc_0, a0);
    av1_s6c2_c_0021f390_vpp((loc_0 + (s32)-12), a0);
    *(u16 *)(a0 + 2) = (u16)0;
}

void av1_s6c2_fn_002a0f28(u8 * a0) {
    u8 * loc_0;
#if defined(__mips__)
    loc_0 = av1_s6c2_lui_00441374_arr;
#else
    loc_0 = av1_s6c2_lui_00441374_arr + 16;
#endif
    av1_s6c2_c_0021f1c8_vpp(loc_0, a0);
    av1_s6c2_c_0021f390_vpp((loc_0 + (s32)-12), a0);
}

void * av1_s6c2_fn_002a10b0(void) {
    u8 *r0;
    u8 * loc_0;
    u8 * phi_002a10f0_r2;
    loc_0 = av1_s6c2_lui_00441388_arr;
    r0 = av1_s6c2_c_0021f320_pp(loc_0);
    if (r0 != NULL) {
        av1_s6c2_c_0021f390_vpp((loc_0 + (s32)12), r0);
        phi_002a10f0_r2 = r0;
    } else {
        phi_002a10f0_r2 = (u8 *)(av1_s6c2_uptr)0;
    }
    return phi_002a10f0_r2;
}

void av1_s6c2_fn_002a1108(u8 * a0) {
    u8 * loc_0;
#if defined(__mips__)
    loc_0 = av1_s6c2_lui_00441394_arr;
#else
    loc_0 = av1_s6c2_lui_00441394_arr + 16;
#endif
    av1_s6c2_c_0021f1c8_vpp(loc_0, a0);
    av1_s6c2_c_0021f390_vpp((loc_0 + (s32)-12), a0);
}

void av1_s6c2_fn_002a1420(u8 * a0) {
    u8 * loc_0;
#if defined(__mips__)
    loc_0 = av1_s6c2_lui_004413b4_arr;
#else
    loc_0 = av1_s6c2_lui_004413b4_arr + 16;
#endif
    av1_s6c2_c_0021f1c8_vpp(loc_0, a0);
    av1_s6c2_c_0021f390_vpp((loc_0 + (s32)-12), a0);
}

void av1_s6c2_fn_002c2fd8(u8 * a0, u8 * a1) {
    s32 loc_0;
    *(u32 *)(a0 + 24) = (u32)(av1_s6c2_uptr)av1_s6c2_lui_00411010_arr;
    av1_s6c2_c_002c3318_vp(a0);
    loc_0 = ((u32)(av1_s6c2_uptr)a1 & 1);
    if (loc_0 != 0) {
        av1_s6c2_c_0021d2b8_vp(a0);
    }
}

void av1_s6c2_fn_002c5ad0(u8 * a0, u8 * a1) {
    *(u32 *)(a0 + 24) = (u32)(av1_s6c2_uptr)av1_s6c2_lui_004116f8_arr;
    if ((*(s32 *)(a0 + 28)) != 0) {
        av1_s6c2_c_0021d348_vi((*(s32 *)(a0 + 28)));
    }
    av1_s6c2_c_002c3688_vpp(a0, a1);
}

void av1_s6c2_fn_002c6048(u8 * a0, u8 * a1) {
    s32 loc_0;
    *(u32 *)(a0 + 4) = (u32)(av1_s6c2_uptr)av1_s6c2_lui_004117a0_arr;
    av1_s6c2_c_002c60a0_vp(a0);
    loc_0 = ((u32)(av1_s6c2_uptr)a1 & 1);
    *(u32 *)(a0 + 4) = (u32)(av1_s6c2_uptr)av1_s6c2_lui_004117c8_arr;
    if (loc_0 != 0) {
        av1_s6c2_c_0021d2b8_vp(a0);
    }
}

void av1_s6c2_fn_002dae58(u8 * a0, u8 * a1) {
    s32 loc_0;
    *(u32 *)a0 = (u32)(av1_s6c2_uptr)av1_s6c2_lui_00413398_arr;
    av1_s6c2_c_002daf18_vp(a0);
    loc_0 = ((u32)(av1_s6c2_uptr)a1 & 1);
    *(u32 *)a0 = (u32)(av1_s6c2_uptr)av1_s6c2_lui_00413440_arr;
    if (loc_0 != 0) {
        av1_s6c2_c_0021d2b8_vp(a0);
    }
}

void av1_s6c2_fn_002db040(u8 * a0, u8 * a1) {
    if ((s32)(av1_s6c2_uptr)a1 != 65535) {
        goto L_002db074;
    }
    if (a0 == NULL) {
        goto L_002db068;
    }
    av1_s6c2_c_002d7548_vp(av1_s6c2_lui_00444520_arr);
    goto L_002db078;
L_002db068:;
    av1_s6c2_c_002d7600_vpi(av1_s6c2_lui_00444520_arr, 2);
L_002db074:;
L_002db078:;
}

void av1_s6c2_fn_002e77c8(u8 * a0, u8 * a1) {
    *(u32 *)(a0 + 64) = (u32)(av1_s6c2_uptr)av1_s6c2_lui_00414290_arr;
    if ((*(s32 *)(a0 + 84)) != 0) {
        av1_s6c2_c_0021d348_vi((*(s32 *)(a0 + 84)));
    }
    av1_s6c2_c_002df600_vpp(a0, a1);
}

void av1_s6c2_fn_002f4510(u8 * a0, u8 * a1) {
    *(u32 *)(a0 + 16) = (u32)(av1_s6c2_uptr)av1_s6c2_lui_00413f28_arr;
    av1_s6c2_c_002f46f0_vp(a0);
    av1_s6c2_c_002c65c0_vpp(a0, a1);
}

void av1_s6c2_fn_002f4a50(u8 * a0, u8 * a1) {
    s32 loc_0;
    *(u32 *)(a0 + 4) = (u32)(av1_s6c2_uptr)av1_s6c2_lui_00413ed8_arr;
    av1_s6c2_c_002f4aa8_vp(a0);
    loc_0 = ((u32)(av1_s6c2_uptr)a1 & 1);
    *(u32 *)(a0 + 4) = (u32)(av1_s6c2_uptr)av1_s6c2_lui_004117c8_arr;
    if (loc_0 != 0) {
        av1_s6c2_c_0021d2b8_vp(a0);
    }
}

void av1_s6c2_fn_002f5560(u8 * a0, u8 * a1) {
    if ((s32)(av1_s6c2_uptr)a1 != 65535) {
        goto L_002f5590;
    }
    if (a0 == NULL) {
        goto L_002f5594;
    }
    av1_s6c2_c_002df5c0_vp((&av1_s6c2_gp_0042ce50_u8));
    av1_s6c2_c_002f44b0_vp((&av1_s6c2_gp_0042ce70_u8));
L_002f5590:;
L_002f5594:;
}

void av1_s6c2_fn_002fe9e8(u8 * a0, u8 * a1) {
    *(u32 *)(a0 + 496) = (u32)(av1_s6c2_uptr)av1_s6c2_lui_00414798_arr;
    *(u32 *)(a0 + 48) = (u32)(av1_s6c2_uptr)av1_s6c2_lui_00414858_arr;
    av1_s6c2_c_002fbaa8_vpi((a0 + (s32)496), 0);
    av1_s6c2_c_002ee030_vpp(a0, a1);
}

s32 av1_s6c2_fn_0030b9d0(u8 * a0) {
    u8 *r0;
    u8 *r1;
    s32 loc_0;
    s32 phi_0030ba18_r2;
    if ((*(s32 *)a0) == 0) {
        phi_0030ba18_r2 = 0;
    } else {
        r0 = av1_s6c2_c_0030baa0_pppp(a0, av1_s6c2_lui_0042b178_arr, av1_s6c2_lui_0042b178_arr);
        r1 = av1_s6c2_c_003811d0_ppp(r0, av1_s6c2_lui_0042b188_arr);
        loc_0 = (s32)(av1_s6c2_uptr)((r1 == NULL) ? (u8 *)(av1_s6c2_uptr)0 : r0);
        phi_0030ba18_r2 = loc_0;
    }
    return phi_0030ba18_r2;
}

void av1_s6c2_fn_0032f068(u8 * a0, u8 * a1) {
    if ((*(s32 *)(a0 + 1164)) != 0) {
        if (a1 != NULL) {
            av1_s6c2_c_00267d38_vii(av1_s6c2_gp_00429030_u32, (*(s32 *)(a0 + 1164)));
        } else {
            av1_s6c2_c_00267d58_vii(av1_s6c2_gp_00429030_u32, (*(s32 *)(a0 + 1164)));
        }
    }
}

void av1_s6c2_fn_003342d0(u8 * a0, u8 * a1) {
    s32 loc_0;
    *(u32 *)(a0 + 44) = (u32)(av1_s6c2_uptr)av1_s6c2_lui_004198b0_arr;
    av1_s6c2_c_00334390_vp(a0);
    loc_0 = ((u32)(av1_s6c2_uptr)a1 & 1);
    if (loc_0 != 0) {
        av1_s6c2_c_0021d2b8_vp(a0);
    }
}

void av1_s6c2_fn_003350d0(u8 * a0, u8 * a1) {
    s32 loc_0;
    *(u32 *)(a0 + 16440) = (u32)(av1_s6c2_uptr)av1_s6c2_lui_00419770_arr;
    av1_s6c2_c_00335588_vp(a0);
    loc_0 = ((u32)(av1_s6c2_uptr)a1 & 1);
    if (loc_0 != 0) {
        av1_s6c2_c_0021d2b8_vp(a0);
    }
}

void av1_s6c2_fn_003395c0(u8 * a0, u8 * a1) {
    s32 loc_0;
    *(u32 *)(a0 + 16) = (u32)(av1_s6c2_uptr)av1_s6c2_lui_004180b0_arr;
    av1_s6c2_c_00339840_vp(a0);
    loc_0 = ((u32)(av1_s6c2_uptr)a1 & 1);
    if (loc_0 != 0) {
        av1_s6c2_c_0021d2b8_vp(a0);
    }
}

void av1_s6c2_fn_003433b8(u8 * a0, u8 * a1) {
    s32 loc_0;
    *(u32 *)(a0 + 8) = (u32)(av1_s6c2_uptr)av1_s6c2_lui_00419698_arr;
    av1_s6c2_c_00343538_vp(a0);
    loc_0 = ((u32)(av1_s6c2_uptr)a1 & 1);
    if (loc_0 != 0) {
        av1_s6c2_c_0021d2b8_vp(a0);
    }
}

void av1_s6c2_fn_00345bc0(u8 * a0, u8 * a1) {
    s32 loc_0;
    *(u32 *)(a0 + 8) = (u32)(av1_s6c2_uptr)av1_s6c2_lui_00416020_arr;
    av1_s6c2_c_00345c70_vp(a0);
    loc_0 = ((u32)(av1_s6c2_uptr)a1 & 1);
    if (loc_0 != 0) {
        av1_s6c2_c_0021d2b8_vp(a0);
    }
}

void av1_s6c2_fn_00347fb8(u8 * a0, u8 * a1) {
    if ((s32)(av1_s6c2_uptr)a1 != 65535) {
        goto L_00347fec;
    }
    if (a0 == NULL) {
        goto L_00347fe0;
    }
    av1_s6c2_c_003350b8_vp(av1_s6c2_lui_00447210_arr);
    goto L_00347ff0;
L_00347fe0:;
    av1_s6c2_c_003350d0_vpi(av1_s6c2_lui_00447210_arr, 2);
L_00347fec:;
L_00347ff0:;
}

void av1_s6c2_fn_003480a0(u8 * a0, u8 * a1) {
    s32 loc_0;
    av1_s6c2_c_003342d0_vpi((a0 + (s32)4), 2);
    loc_0 = ((u32)(av1_s6c2_uptr)a1 & 1);
    *(u32 *)a0 = (u32)(av1_s6c2_uptr)av1_s6c2_lui_004199d0_arr;
    if (loc_0 != 0) {
        av1_s6c2_c_0021d2b8_vp(a0);
    }
}

void av1_s6c2_fn_0034c1b0(u8 * a0, u8 * a1) {
    s32 loc_0;
    *(u32 *)(a0 + 12) = (u32)(av1_s6c2_uptr)av1_s6c2_lui_0041a3e0_arr;
    av1_s6c2_c_0034cb28_vp(a0);
    loc_0 = ((u32)(av1_s6c2_uptr)a1 & 1);
    if (loc_0 != 0) {
        av1_s6c2_c_0021d2b8_vp(a0);
    }
}

void av1_s6c2_fn_003506f0(u8 * a0, u8 * a1) {
    s32 loc_0;
    *(u32 *)(a0 + 60) = (u32)(av1_s6c2_uptr)av1_s6c2_lui_0041a178_arr;
    av1_s6c2_c_003509e0_vp(a0);
    loc_0 = ((u32)(av1_s6c2_uptr)a1 & 1);
    if (loc_0 != 0) {
        av1_s6c2_c_0021d2b8_vp(a0);
    }
}

void av1_s6c2_fn_00350d18(u8 * a0, u8 * a1) {
    s32 loc_0;
    *(u32 *)(a0 + 40) = (u32)(av1_s6c2_uptr)av1_s6c2_lui_00419fa8_arr;
    av1_s6c2_c_00350d68_vp(a0);
    loc_0 = ((u32)(av1_s6c2_uptr)a1 & 1);
    if (loc_0 != 0) {
        av1_s6c2_c_0021d2b8_vp(a0);
    }
}

void av1_s6c2_fn_00353570(u8 * a0, u8 * a1) {
    s32 loc_0;
    *(u32 *)(a0 + 80) = (u32)(av1_s6c2_uptr)av1_s6c2_lui_0041a1e0_arr;
    av1_s6c2_c_003536f0_vp(a0);
    loc_0 = ((u32)(av1_s6c2_uptr)a1 & 1);
    if (loc_0 != 0) {
        av1_s6c2_c_0021d2b8_vp(a0);
    }
}

void av1_s6c2_fn_00364038(u8 * a0, u8 * a1) {
    if ((s32)(av1_s6c2_uptr)a1 != 65535) {
        goto L_00364070;
    }
    if (a0 == NULL) {
        goto L_00364064;
    }
    av1_s6c2_c_00363058_vp((&av1_s6c2_gp_0042cfc0_u8));
    goto L_00364074;
L_00364064:;
    av1_s6c2_c_00363060_vpi((&av1_s6c2_gp_0042cfc0_u8), 2);
L_00364070:;
L_00364074:;
}

void av1_s6c2_fn_003643c0(u8 * a0, u8 * a1) {
    *(u32 *)a0 = (u32)(av1_s6c2_uptr)av1_s6c2_lui_0041ce20_arr;
    if ((*(s32 *)(a0 + 8)) != 0) {
        av1_s6c2_c_0021d348_vi((*(s32 *)(a0 + 8)));
    }
    if (((u32)(av1_s6c2_uptr)a1 & 1) != 0) {
        av1_s6c2_c_0021d2b8_vp(a0);
    }
}
