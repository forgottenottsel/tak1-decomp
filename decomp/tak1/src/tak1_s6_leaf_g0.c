/* Sprint 6 leaf functions (main/tak1_s6_leaf_g0) */
#include "ps2_types.h"

#if defined(__mips__)
#define AV1_U8P(x) ((u8 *)(x))
#else
#define AV1_U8P(x) ((u8 *)(u64)(x))
#endif

#if defined(__mips__)
typedef unsigned int Av1U128 __attribute__((mode(TI)));
#else
__extension__ typedef unsigned __int128 Av1U128;
#endif

typedef struct { s32 f0; s32 f4; u8 pad[72]; } Av1S6GT_0018ed78;
typedef struct { s32 f[5]; } Av1S6_L_20;
typedef struct { s32 p0; s32 p1; s32 p2; s32 p3; s32 f; s32 p5; s32 p6; } Av1S6_B_28_16_s32;
typedef struct { u8 pad0[12]; s32 val; u8 pad1[16]; } Av1S6T_0019d7d0;
typedef struct { u8 pad0[20]; s32 val; u8 pad1[8]; } Av1S6T_0019d770;
typedef struct { u8 pad0[24]; s32 val; u8 pad1[4]; } Av1S6T_0019d7a0;
typedef struct { u8 pad0[28]; s32 val; } Av1S6T_0019d838;
typedef struct { u8 pad0[4]; s32 val; u8 pad1[24]; } Av1S6T_0019d738;
typedef struct { u8 pad_0[132]; s32 f_132; s32 f_136; } Av1S6G_0024e9c8;
typedef struct { u8 pad_0[140]; s32 f_140; s32 f_144; } Av1S6G_002501b8;
typedef struct { u8 pad_0[20]; s32 f_20; s32 f_24; s32 f_28; } Av1S6G_0028db08;
typedef struct { u8 pad_0[24]; s32 f_24; s32 f_28; } Av1S6G_0028de58;
typedef struct { u8 pad_0[46]; u16 f_46; u8 pad_48[4]; u16 f_52; } Av1S6G_00254878;
typedef struct { u8 pad_0[48]; s32 f_48; } Av1S6G_002aec80;
typedef struct { u8 pad_0[52]; s32 f_52; } Av1S6G_0028b9a8;
typedef struct { u8 pad_0[60]; s32 f_60; } Av1S6G_0028b9d0;
typedef struct { u8 pad_0[72]; s32 f_72; s32 f_76; } Av1S6G_002501d0;

extern u8 * av1_s6lf_g_002b2d18_00441420_g0;
extern u8 * av1_s6lf_g_002b2d60_00441420_g0;
extern Av1S6_B_28_16_s32 av1_s6lf_g_003ded38_s28_001213e0_g0[54];
extern u8 av1_s6lf_g_003ded38_u8_a16_g0[16];
extern s32 av1_s6lf_g_003e410c_s32_g0;
extern s32 av1_s6lf_g_003e4704_s32_g0;
extern s32 av1_s6lf_g_003e4a98_s32_g0;
extern s32 av1_s6lf_g_003e5738_s32_g0;
extern u8 av1_s6lf_g_003e72d8_u8_a16_g0[16];
extern u8 av1_s6lf_g_00401ab0_u8_a16_g0[16];
extern u8 av1_s6lf_g_00401b30_u8_a16_g0[16];
extern u8 av1_s6lf_g_00404008_u8_a16_g0[16];
extern u8 av1_s6lf_g_004041d8_u8_a16_g0[16];
extern u8 av1_s6lf_g_00404210_u8_a16_g0[16];
extern u8 av1_s6lf_g_00404248_u8_a16_g0[16];
extern u8 av1_s6lf_g_00408e68_u8_a16_g0[16];
extern Av1S6_L_20 av1_s6lf_g_004095a0_l20_00152540_g0[249];
extern u8 av1_s6lf_g_0040d250_u8_a16_g0[16];
extern u8 av1_s6lf_g_0040d268_u8_a16_g0[16];
extern u8 av1_s6lf_g_0040d3c0_u8_a16_g0[16];
extern u8 av1_s6lf_g_0040d3d8_u8_a16_g0[16];
extern u8 av1_s6lf_g_0040d3f0_u8_a16_g0[16];
extern u8 av1_s6lf_g_0040d408_u8_a16_g0[16];
extern u8 av1_s6lf_g_0040d420_u8_a16_g0[16];
extern u8 av1_s6lf_g_0040d438_u8_a16_g0[16];
extern u8 av1_s6lf_g_0040d558_u8_a16_g0[16];
extern u8 av1_s6lf_g_0040d568_u8_a16_g0[16];
extern u8 av1_s6lf_g_0040d578_u8_a16_g0[16];
extern u8 av1_s6lf_g_0040d588_u8_a16_g0[16];
extern u8 av1_s6lf_g_0040d5b8_u8_a16_g0[16];
extern u8 av1_s6lf_g_0040f988_u8_a16_g0[16];
extern u8 av1_s6lf_g_00410240_u8_a16_g0[16];
extern u8 av1_s6lf_g_00410f30_u8_a16_g0[16];
extern u8 av1_s6lf_g_004117a0_u8_a16_g0[16];
extern u8 av1_s6lf_g_00413280_u8_a16_g0[16];
extern u8 av1_s6lf_g_00413378_u8_a16_g0[16];
extern u8 av1_s6lf_g_00413478_u8_a16_g0[16];
extern u8 av1_s6lf_g_00413ed8_u8_a16_g0[16];
extern u8 av1_s6lf_g_004142d8_u8_a16_g0[16];
extern u8 av1_s6lf_g_00414320_u8_a16_g0[16];
extern u8 av1_s6lf_g_00414718_u8_a16_g0[16];
extern u8 av1_s6lf_g_004151a0_u8_a16_g0[16];
extern u8 av1_s6lf_g_00416020_u8_a16_g0[16];
extern u8 av1_s6lf_g_004180b0_u8_a16_g0[16];
extern u8 av1_s6lf_g_00419698_u8_a16_g0[16];
extern u8 av1_s6lf_g_00419770_u8_a16_g0[16];
extern u8 av1_s6lf_g_004198b0_u8_a16_g0[16];
extern u8 av1_s6lf_g_0041a3c0_u8_a16_g0[16];
extern u8 av1_s6lf_g_0041a3e0_u8_a16_g0[16];
extern u8 av1_s6lf_g_0041cf10_u8_a16_g0[16];
extern u8 av1_s6lf_g_00428320_u8_a16_g0[16];
extern u8 av1_s6lf_g_00428328_u8_a16_g0[16];
extern u8 av1_s6lf_g_00428330_u8_a16_g0[16];
extern u8 av1_s6lf_g_00428338_u8_a16_g0[16];
extern u8 av1_s6lf_g_00428340_u8_a16_g0[16];
extern u8 av1_s6lf_g_00428348_u8_a16_g0[16];
extern u8 av1_s6lf_g_00428350_u8_a16_g0[16];
extern u8 av1_s6lf_g_00428358_u8_a16_g0[16];
extern u8 av1_s6lf_g_00428378_u8_a16_g0[16];
extern u8 av1_s6lf_g_00428388_u8_a16_g0[16];
extern f32 av1_s6lf_g_0042b190_f32_g0;
extern u8 av1_s6lf_g_00433e20_u8_a16_g0[16];
extern u8 * av1_s6lf_g_00437580_u8_ptr_g0;
extern f32 av1_s6lf_g_0043f9c4_f32_g0;
extern u8 * av1_s6lf_g_00440ddc_u8_ptr_g0;
extern s32 av1_s6lf_g_00440f64_s32_g0;
extern u8 av1_s6lf_g_004410b0_u8_a16_g0[16];
extern f32 av1_s6lf_g_00441120_f32_g0;
extern u8 av1_s6lf_g_0044116c_u8_g0;
extern s32 av1_s6lf_g_00441200_s32_g0;
extern u8 av1_s6lf_g_00441200_u8_a16_g0[256];
extern u8 * av1_s6lf_g_004412dc_u8_ptr_g0;
extern s32 av1_s6lf_g_00441300_s32_g0;
extern Av1S6G_0024e9c8 av1_s6lf_gs_0024e9c8_003e5700_g0;
extern Av1S6G_002501b8 av1_s6lf_gs_002501b8_003e5700_g0;
extern Av1S6G_002501d0 av1_s6lf_gs_002501d0_003e5700_g0;
extern Av1S6G_00254878 av1_s6lf_gs_00254878_004374b0_g0;
extern Av1S6G_0028b9a8 av1_s6lf_gs_0028b9a8_00441178_g0;
extern Av1S6G_0028b9d0 av1_s6lf_gs_0028b9d0_00441178_g0;
extern Av1S6G_0028db08 av1_s6lf_gs_0028db08_00441200_g0;
extern Av1S6G_0028de58 av1_s6lf_gs_0028de58_00441200_g0;
extern Av1S6G_002aec80 av1_s6lf_gs_002aec80_00440f30_g0;
extern const Av1S6GT_0018ed78 av1_s6lf_gt_0018ed78_003f9db0_g0[42];
extern Av1S6T_0019d738 av1_s6lf_utbl_0019d738_003e2d58_g0[];
extern Av1S6T_0019d770 av1_s6lf_utbl_0019d770_003e2d58_g0[];
extern Av1S6T_0019d7a0 av1_s6lf_utbl_0019d7a0_003e2d58_g0[];
extern Av1S6T_0019d7d0 av1_s6lf_utbl_0019d7d0_003e2d58_g0[];
extern Av1S6T_0019d838 av1_s6lf_utbl_0019d838_003e2d58_g0[];

/* 0x00105e00 (24B) */
void av1_s6lf_00105e00_v_o2_uI(u8 *a0, s32 a1, s32 a2, Av1U128 a3, s32 a4, f32 f0) { *((s32 *)(AV1_U8P(a0) + (4))) = a1; *((s32 *)(AV1_U8P(a0) + (8))) = a2; *((Av1U128 *)(AV1_U8P(a0) + (16))) = a3; *((s32 *)(AV1_U8P(a0) + (32))) = a4; *((f32 *)(AV1_U8P(a0) + (36))) = f0; }

/* 0x00105f90 (12B) */
u32 av1_s6lf_00105f90_u32_o0_uI(void) { return 0xffffffffU; }

/* 0x0010e0f0 (24B) */
void av1_s6lf_0010e0f0_v_o0_uI(u8 *a0) { *((s32 *)(AV1_U8P(a0) + (44))) = (s32)(((u32)(*((s32 *)(AV1_U8P(a0) + (44)))) & (u32)(0xffff7fffU))); }

/* 0x0010e218 (12B) */
void av1_s6lf_0010e218_v_o1_uI(u8 *a0, f32 f0, f32 f1) { *((f32 *)(AV1_U8P(a0) + (8))) = f0; *((f32 *)(AV1_U8P(a0) + (12))) = f1; }

/* 0x0010ff98 (28B) */
s32 av1_s6lf_0010ff98_cfg_s32_NuLF(u8 *a0) { s32 l0; s32 l1; s32 p2; s32 l3; (void)p2; l0 = *((s32 *)(AV1_U8P(a0) + (436))); p2 = l0; if ((l0) == (0)) { l1 = *((s32 *)(AV1_U8P(a0) + (4))); *((s32 *)(AV1_U8P(a0) + (436))) = l1; p2 = l1; } l3 = *((s32 *)(AV1_U8P(a0) + (436))); return l3; }

/* 0x00114a18 (20B) */
void av1_s6lf_00114a18_v_o0_uI(s32 a0) { *((s32 *)(AV1_U8P(((a0) + (0x48000U))) + (7284))) = 0; }

/* 0x001213e0 (52B) */
s32 av1_s6lf_001213e0_bnd1_10_28(s32 a0, s32 a1) { (void)a0; if (a1 >= 54) return 0; return ((av1_s6lf_g_003ded38_s28_001213e0_g0[a1].f >> 1) & 0x1); }

/* 0x00123188 (44B) */
void av1_s6lf_00123188_revsb(u8 *p) { s32 i; p += (205); for (i = 18; i >= 0; i--) { *p-- = 0; } }

/* 0x001231b8 (80B) */
void av1_s6lf_001231b8_v_o0_uL(u8 *a0, f32 f0) { f32 l0; f32 l1; f32 l2; l0 = *((f32 *)AV1_U8P(a0)); l1 = *((f32 *)(AV1_U8P(a0) + (4))); l2 = *((f32 *)(AV1_U8P(a0) + (8))); *((f32 *)(AV1_U8P(a0) + (8))) = l1; *((f32 *)(AV1_U8P(a0) + (4))) = l0; *((f32 *)AV1_U8P(a0)) = ((((((((l0) * (1.5f))) - (((l1) * (0.75f))))) + (((l2) * (0.125f))))) + (((f0) * (0.125f)))); }

/* 0x00130cd8 (16B) */
void av1_s6lf_00130cd8_v_o0_uI(s32 a0) { *((s32 *)(AV1_U8P(((a0) + (0x8000U))) + (8672))) = 0; }

/* 0x00130e50 (24B) */
void av1_s6lf_00130e50_v_o0_uI(s32 a0) { *((s32 *)(AV1_U8P(((a0) + (0x8000U))) + (8208))) = ((*((s32 *)(AV1_U8P(((a0) + (0x8000U))) + (8208)))) + (-1)); }

/* 0x00130e68 (24B) */
void av1_s6lf_00130e68_v_o0_uI(s32 a0) { *((s32 *)(AV1_U8P(((a0) + (0x8000U))) + (8208))) = ((*((s32 *)(AV1_U8P(((a0) + (0x8000U))) + (8208)))) + (1)); }

/* 0x00130e80 (44B) */
void av1_s6lf_00130e80_cfg_void_NuLF(s32 a0) { s32 l0; s32 p1; (void)p1; l0 = *((s32 *)(AV1_U8P(((a0) + (0x8000U))) + (8216))); *((s32 *)(AV1_U8P(((a0) + (0x8000U))) + (8216))) = ((l0) + (-1)); p1 = 0x8000U; if ((((l0) + (-1))) == (-1)) { *((s32 *)(AV1_U8P(((a0) + (0x8000U))) + (8216))) = 53; p1 = 53; } }

/* 0x00139320 (36B) */
s32 av1_s6lf_00139320_s32_o0_uI(u8 *a0) { return *((s32 *)AV1_U8P((AV1_U8P(av1_s6lf_g_003ded38_u8_a16_g0) + (((*((s32 *)(AV1_U8P(*((s32 *)(AV1_U8P(a0) + (540)))) + (4)))) * (28)))))); }

/* 0x0013fff0 (28B) */
void av1_s6lf_0013fff0_v_o0_uI_p3_1(u8 *a0) { *((s32 *)(AV1_U8P(*((s32 *)(AV1_U8P(a0) + (540)))) + (32))) = 5; (AV1_U8P(a0))[14584] = 1; (AV1_U8P(a0))[40] = 1; }

/* 0x001406e8 (52B) */
void av1_s6lf_001406e8_revsw(u8 *a0, s32 val) { s32 i; u8 *q = *(u8 **)(a0 + (44)) + (4224); for (i = 24; i >= 0; i--) { *(s32 *)q = val; q += (-176); } *(s32 *)(a0 + (4)) = val; }

/* 0x00140720 (52B) */
void av1_s6lf_00140720_revf(u8 *a0, f32 val) { s32 i; u8 *q = *(u8 **)(a0 + (44)) + (4348); for (i = 24; i >= 0; i--) { *(f32 *)q = val; q += (-176); } }

/* 0x00140758 (52B) */
void av1_s6lf_00140758_revsw(u8 *a0, s32 val) { s32 i; u8 *q = *(u8 **)(a0 + (44)) + (4336); for (i = 24; i >= 0; i--) { *(s32 *)q = val; q += (-176); }  }

/* 0x00141ec8 (36B) */
s32 av1_s6lf_00141ec8_cfg_s32_NuIR(u8 *a0, u8 *a1) { if (((AV1_U8P(a0))[73]) != (0)) { return (s32)(((u32)(((s32)(*((s32 *)(AV1_U8P(a1) + (352)))) >> 28)) & 0x1U)); } return (s32)(((u32)(((s32)(*((s32 *)(AV1_U8P(a1) + (352)))) >> 29)) & 0x1U)); }

/* 0x0014f808 (36B) */
void * av1_s6lf_0014f808_p_o0_uI_u32m(u8 *a0) { *((u8 **)(AV1_U8P(a0) + (96))) = AV1_U8P(av1_s6lf_g_004041d8_u8_a16_g0); *((u32 *)AV1_U8P(a0)) = 0xffffffffU; *((u32 *)(AV1_U8P(a0) + (4))) = 0; return a0; }

/* 0x00152540 (52B) */
s32 av1_s6lf_00152540_gl4_20_249_4_0(s32 a0) { s32 i; for (i = 0; i < 249; i++) { if (av1_s6lf_g_004095a0_l20_00152540_g0[i].f[1] == a0) return av1_s6lf_g_004095a0_l20_00152540_g0[i].f[0]; } return 0; }

/* 0x00155a20 (68B) */
s32 av1_s6lf_00155a20_cfg_s32_NuLF(u8 *a0) { s32 l0; u8 l1; u8 l2; s32 l3; l0 = *((s32 *)(AV1_U8P(a0) + (612))); if ((l0) != (-1)) { return l0; } l1 = (AV1_U8P(a0))[646]; if ((l1) == (0)) { return 0; } l2 = (AV1_U8P(a0))[1552]; if ((l2) != (0)) { l3 = *((s32 *)(AV1_U8P(a0) + (1092))); return ((l3) != 0 ? (0) : (5)); } return 0; }

/* 0x00158538 (24B) */
void av1_s6lf_00158538_cfg_void_NuLF(u8 *a0, s32 a1) { if ((a1) != (0)) { *((s32 *)(AV1_U8P(a0) + (1876))) = 1; return; } *((s32 *)(AV1_U8P(a0) + (1876))) = 0; }

/* 0x00174840 (32B) */
void av1_s6lf_00174840_cfg_void_NuLF(u8 *a0) { s32 l0; s32 l1; s32 l2; l0 = *((s32 *)(AV1_U8P(a0) + (200))); l1 = *((s32 *)(AV1_U8P(l0) + (164))); l2 = *((s32 *)(AV1_U8P(l1) + (144))); if ((l2) != (0)) { *((s16 *)(AV1_U8P(l2) + (10))) = -1; } }

/* 0x00183e00 (48B) */
s32 av1_s6lf_00183e00_scan0_3_2300(u8 *a0) { s32 i; s32 *p = (s32 *)(a0 + (2300)); for (i = 0; i < 3; i++, p++) { if (*p == 0) return 1; } return 0; }

/* 0x0018ed78 (56B) */
s32 av1_s6lf_0018ed78_gt_i(s32 key) { s32 i; for (i = 0; i < 42; i++) { if (av1_s6lf_gt_0018ed78_003f9db0_g0[i].f4 == key) { return i; } } return -1; }

/* 0x0018f860 (36B) */
void av1_s6lf_0018f860_v_o0_uI(u8 *a0, u8 *a1, u8 *a2, u8 *a3, u8 *a4) { *((s32 *)AV1_U8P(a1)) = *((s32 *)AV1_U8P(a0)); *((Av1U128 *)AV1_U8P(a2)) = *((Av1U128 *)(AV1_U8P(a0) + (16))); *((Av1U128 *)AV1_U8P(a3)) = *((Av1U128 *)(AV1_U8P(a0) + (32))); *((u8 **)(a4)) = (u8 *)((AV1_U8P(a0) + (48))); }

/* 0x00191b38 (36B) */
s32 av1_s6lf_00191b38_cfg_s32_NuLR(u8 *a0) { s32 l0; u8 l1; l0 = *((s32 *)(AV1_U8P(a0) + (612))); if ((l0) != (-1)) { return l0; } l1 = (AV1_U8P(a0))[646]; return ((l1) != 0); }

/* 0x001947b0 (52B) */
s32 av1_s6lf_001947b0_ll1(const u8 *a0, s32 key) { const u8 *n = *(const u8 *const *)(a0 + (8)); while (n != NULL) { if (*(const s32 *)(n + (0)) == key) { return 1; } n = *(const u8 *const *)(n + (8)); } return 0; }

/* 0x0019ca90 (72B) */
s32 av1_s6lf_0019ca90_cfg_s32_NuLF(u8 *a0, u8 *a1, u8 *a2, u8 *a3, u8 *a4) { s32 l0; u8 l1; Av1U128 l2; s32 l3; f32 l4; s32 l5; f32 l6; s32 l7; f32 l8; s32 l9; s32 p10; s32 p11; u8 l12; (void)p10; l0 = *((s32 *)(AV1_U8P(a0) + (1188))); l1 = *(AV1_U8P(l0)); p10 = l1; p11 = l0; if ((l1) != (0)) { l2 = *((Av1U128 *)(AV1_U8P(l0) + (16))); *((Av1U128 *)AV1_U8P(a1)) = l2; l3 = *((s32 *)(AV1_U8P(a0) + (1188))); l4 = *((f32 *)(AV1_U8P(l3) + (32))); *((f32 *)AV1_U8P(a2)) = l4; l5 = *((s32 *)(AV1_U8P(a0) + (1188))); l6 = *((f32 *)(AV1_U8P(l5) + (36))); *((f32 *)AV1_U8P(a3)) = l6; l7 = *((s32 *)(AV1_U8P(a0) + (1188))); l8 = *((f32 *)(AV1_U8P(l7) + (40))); *((f32 *)AV1_U8P(a4)) = l8; l9 = *((s32 *)(AV1_U8P(a0) + (1188))); p10 = l7; p11 = l9; } l12 = *(AV1_U8P(p11)); return (s32)(l12); }

/* 0x0019d738 (44B) */
s32 av1_s6lf_0019d738_tblu(const u8 *a0) { s32 idx = *(const s32 *)(a0 + (1376)); if (idx == -1) { return 0; } return av1_s6lf_utbl_0019d738_003e2d58_g0[idx].val; }

/* 0x0019d770 (44B) */
s32 av1_s6lf_0019d770_tblu(const u8 *a0) { s32 idx = *(const s32 *)(a0 + (1376)); if (idx == -1) { return 0; } return av1_s6lf_utbl_0019d770_003e2d58_g0[idx].val; }

/* 0x0019d7a0 (44B) */
s32 av1_s6lf_0019d7a0_tblu(const u8 *a0) { s32 idx = *(const s32 *)(a0 + (1376)); if (idx == -1) { return 0; } return av1_s6lf_utbl_0019d7a0_003e2d58_g0[idx].val; }

/* 0x0019d7d0 (44B) */
s32 av1_s6lf_0019d7d0_tblu(const u8 *a0) { s32 idx = *(const s32 *)(a0 + (1376)); if (idx == -1) { return 0; } return av1_s6lf_utbl_0019d7d0_003e2d58_g0[idx].val; }

/* 0x0019d838 (44B) */
s32 av1_s6lf_0019d838_tblu(const u8 *a0) { s32 idx = *(const s32 *)(a0 + (1376)); if (idx == -1) { return 0; } return av1_s6lf_utbl_0019d838_003e2d58_g0[idx].val; }

/* 0x0019d868 (28B) */
s32 av1_s6lf_0019d868_cfg_s32_NuLF(u8 *a0) { s32 l0; l0 = *((s32 *)(AV1_U8P(a0) + (1452))); (AV1_U8P(a0))[1441] = 0; if ((((u32)(l0) & 0x40U)) != (0)) { (AV1_U8P(a0))[1443] = 0; } return (s32)(((u32)(l0) & 0x40U)); }

/* 0x0019edd8 (68B) */
s32 av1_s6lf_0019edd8_cfg_s32_NuLF(u8 *a0) { s32 l0; u8 l1; u8 l2; s32 l3; l0 = *((s32 *)(AV1_U8P(a0) + (612))); if ((l0) != (-1)) { return l0; } l1 = (AV1_U8P(a0))[646]; if ((l1) == (0)) { return 0; } l2 = (AV1_U8P(a0))[1440]; if ((l2) != (0)) { l3 = *((s32 *)(AV1_U8P(a0) + (1092))); return ((l3) != 0 ? (0) : (5)); } return 0; }

/* 0x001a4ca0 (76B) */
s32 av1_s6lf_001a4ca0_cfg_s32_NuLR(u8 *a0) { f32 l0; s32 l1; l0 = *((f32 *)(AV1_U8P(a0) + (116))); if ((l0) == (0.0f)) { return 1; } l1 = *((s32 *)(AV1_U8P(a0) + (8))); return (s32)(((u32)(((s32)(((s32)(((((f32)(l1))) * (l0))))) < (s32)(((l1) + (-1))))) ^ 0x1U)); }

/* 0x001aa0c0 (84B) */
void * av1_s6lf_001aa0c0_cfg_ptr_NuLR(u8 *a0, u8 *a1) { s32 l0; s32 p1; s32 l2; u8 l3; (void)p1; l0 = *((s32 *)(AV1_U8P(a0) + (448))); *((s32 *)AV1_U8P(a1)) = ((l0) + (-1)); p1 = ((l0) + (-1)); if ((((l0) + (-1))) < 0) { *((s32 *)AV1_U8P(a1)) = 39; p1 = 39; } l2 = *((s32 *)AV1_U8P(a1)); l3 = *(AV1_U8P((AV1_U8P(av1_s6lf_g_00433e20_u8_a16_g0) + (((l2) * (48)))))); if ((l3) == (0)) { *((s32 *)AV1_U8P(a1)) = -1; return (av1_s6lf_g_00433e20_u8_a16_g0 + (16)); } return (AV1_U8P((av1_s6lf_g_00433e20_u8_a16_g0 + (16))) + (((l2) * (48)))); }

/* 0x001ae258 (40B) */
void av1_s6lf_001ae258_cfg_void_NuLF(u8 *a0, s32 a1) { s32 l0; u32 p1; (void)p1; l0 = *((s32 *)(AV1_U8P(a0) + (20))); *((s32 *)(AV1_U8P(a0) + (20))) = (s32)(((u32)(l0) & (u32)((~(u32)(a1))))); p1 = ((u32)(l0) & (u32)((~(u32)(a1)))); if ((((u32)(a1) & 0x800U)) != (0)) { *((s32 *)(AV1_U8P(a0) + (20))) = (s32)(((u32)(((u32)(l0) & (u32)((~(u32)(a1))))) | 0x1000U)); p1 = ((u32)(((u32)(l0) & (u32)((~(u32)(a1))))) | 0x1000U); } }

/* 0x001b0088 (84B) */
void av1_s6lf_001b0088_cfg_void_NuLR(u8 *a0, s32 a1) { f32 l0; s32 l7; s32 p8; f32 pf9; s32 p10; s32 p11; f32 pf12; s32 l13; s32 p14; f32 pf15; (void)p10; (void)p11; (void)pf12; (void)p14; (void)pf15; l0 = *((f32 *)(AV1_U8P(a0) + (272))); if ((-3.75f) < (l0)) { l13 = *((s32 *)(AV1_U8P(a0) + (20))); p14 = -1066401792; pf15 = l0; if ((((u32)(l13) & (u32)(16777216))) == (0)) { *((f32 *)(AV1_U8P(a0) + (308))) = 1.5f; p14 = 1069547520; pf15 = 1.5f; } return; } p10 = -1066401792; p11 = 1; pf12 = l0; if ((a1) == (1)) { l7 = *((s32 *)(AV1_U8P(a0) + (20))); p8 = -1066401792; pf9 = l0; if ((((u32)(l7) & (u32)(16777216))) == (0)) { *((f32 *)(AV1_U8P(a0) + (308))) = 1.5f; p8 = 1069547520; pf9 = 1.5f; } p10 = p8; p11 = ((u32)(l7) & (u32)(16777216)); pf12 = pf9; } }

/* 0x001b0a90 (72B) */
void * av1_s6lf_001b0a90_p_o0_uI(u8 *a0) { *((u8 **)(AV1_U8P(a0) + (12))) = AV1_U8P(av1_s6lf_g_00404248_u8_a16_g0); *((f32 *)(AV1_U8P(a0) + (16))) = 2.0f; *((f32 *)(AV1_U8P(a0) + (20))) = 10.0f; *((s32 *)AV1_U8P(a0)) = 0; *((s32 *)(AV1_U8P(a0) + (4))) = 0; *((s32 *)(AV1_U8P(a0) + (8))) = 0; *((s32 *)(AV1_U8P(a0) + (68))) = 0; *((s32 *)(AV1_U8P(a0) + (24))) = 0; *((s32 *)(AV1_U8P(a0) + (28))) = 0; *((s32 *)(AV1_U8P(a0) + (32))) = 0; return a0; }

/* 0x001b28d0 (12B) */
void av1_s6lf_001b28d0_v_o0_uI(u8 *a0, u8 *a1) { *((Av1U128 *)(AV1_U8P(a0) + (16))) = *((Av1U128 *)AV1_U8P(a1)); }

/* 0x001b28f0 (84B) */
void * av1_s6lf_001b28f0_p_o0_uI_u32m(u8 *a0) { *((u8 **)(AV1_U8P(a0) + (12))) = AV1_U8P(av1_s6lf_g_00404210_u8_a16_g0); *((u32 *)(AV1_U8P(a0) + (24))) = 0xffffffffU; *((f32 *)(AV1_U8P(a0) + (116))) = 0.5f; *((f32 *)(AV1_U8P(a0) + (120))) = 3.0f; *((u32 *)AV1_U8P(a0)) = 0; *((u32 *)(AV1_U8P(a0) + (4))) = 0; *((u32 *)(AV1_U8P(a0) + (8))) = 0; *((u32 *)(AV1_U8P(a0) + (16))) = 0; *((u32 *)(AV1_U8P(a0) + (20))) = 0; *((u32 *)(AV1_U8P(a0) + (228))) = 0; *((u32 *)(AV1_U8P(a0) + (232))) = 0; return a0; }

/* 0x001b3d10 (32B) */
void av1_s6lf_001b3d10_v_o0_uI(u8 *a0, Av1U128 a1, f32 f0) { *((Av1U128 *)(AV1_U8P(a0) + (272))) = a1; *((Av1U128 *)(AV1_U8P(a0) + (256))) = *((Av1U128 *)(AV1_U8P(a0) + (48))); *((f32 *)(AV1_U8P(a0) + (288))) = f0; *((f32 *)(AV1_U8P(a0) + (292))) = av1_s6lf_g_0043f9c4_f32_g0; }

/* 0x001b3d30 (32B) */
void av1_s6lf_001b3d30_v_o0_uI(u8 *a0, Av1U128 a1, f32 f0) { *((Av1U128 *)(AV1_U8P(a0) + (320))) = a1; *((Av1U128 *)(AV1_U8P(a0) + (304))) = *((Av1U128 *)(AV1_U8P(a0) + (32))); *((f32 *)(AV1_U8P(a0) + (336))) = f0; *((f32 *)(AV1_U8P(a0) + (340))) = av1_s6lf_g_0043f9c4_f32_g0; }

/* 0x001b3d50 (8B) */
Av1U128 av1_s6lf_001b3d50_q_o0_uI(u8 *a0) { return *((Av1U128 *)(AV1_U8P(a0) + (48))); }

/* 0x001b3d58 (8B) */
Av1U128 av1_s6lf_001b3d58_q_o0_uI(u8 *a0) { return *((Av1U128 *)(AV1_U8P(a0) + (32))); }

/* 0x001b3d60 (52B) */
void av1_s6lf_001b3d60_v_o3_uI(u8 *a0) { *((Av1U128 *)(AV1_U8P(a0) + (256))) = *((Av1U128 *)(AV1_U8P(a0) + (48))); *((Av1U128 *)(AV1_U8P(a0) + (272))) = *((Av1U128 *)(AV1_U8P(a0) + (48))); *((f32 *)(AV1_U8P(a0) + (288))) = -1.0f; *((s32 *)(AV1_U8P(a0) + (292))) = 0; *((Av1U128 *)(AV1_U8P(a0) + (304))) = *((Av1U128 *)(AV1_U8P(a0) + (32))); *((Av1U128 *)(AV1_U8P(a0) + (320))) = *((Av1U128 *)(AV1_U8P(a0) + (32))); *((f32 *)(AV1_U8P(a0) + (336))) = -1.0f; *((s32 *)(AV1_U8P(a0) + (340))) = 0; }

/* 0x001bab58 (44B) */
void av1_s6lf_001bab58_revsb(u8 *p) { s32 i; p += (17073); for (i = 9; i >= 0; i--) { *p-- = 0; } }

/* 0x001bab88 (28B) */
void av1_s6lf_001bab88_v_o0_uI_p3_1(u8 *a0) { (AV1_U8P(a0))[17064] = 1; *((Av1U128 *)(AV1_U8P(a0) + (16864))) = *((Av1U128 *)(AV1_U8P(a0) + (64))); *((f32 *)(AV1_U8P(a0) + (17024))) = *((f32 *)(AV1_U8P(a0) + (900))); }

/* 0x001baba8 (20B) */
void av1_s6lf_001baba8_v_o2_uI(u8 *a0, Av1U128 a1, f32 f0) { (AV1_U8P(a0))[17064] = 1; *((Av1U128 *)(AV1_U8P(a0) + (16864))) = a1; *((f32 *)(AV1_U8P(a0) + (17024))) = f0; }

/* 0x001be9e8 (24B) */
void av1_s6lf_001be9e8_v_o0_uI(u8 *a0) { *((s32 *)(AV1_U8P(a0) + (592))) = (s32)(((u32)(*((s32 *)(AV1_U8P(a0) + (592)))) & (u32)(0xfffffffeU))); }

/* 0x001c1928 (12B) */
void av1_s6lf_001c1928_v_o1_uI(u8 *a0, Av1U128 a1, f32 f0) { *((Av1U128 *)(AV1_U8P(a0) + (17616))) = a1; *((f32 *)(AV1_U8P(a0) + (17632))) = f0; }

/* 0x001c1938 (20B) */
void av1_s6lf_001c1938_v_o0_uI(u8 *a0, u8 *a1, u8 *a2) { *((Av1U128 *)AV1_U8P(a1)) = *((Av1U128 *)(AV1_U8P(a0) + (17616))); *((f32 *)AV1_U8P(a2)) = *((f32 *)(AV1_U8P(a0) + (17632))); }

/* 0x001c2630 (20B) */
void av1_s6lf_001c2630_v_o2_uI(u8 *a0) { *((s32 *)(AV1_U8P(a0) + (18184))) = -1; (AV1_U8P(a0))[18188] = 0; *((s32 *)(AV1_U8P(a0) + (18176))) = 0; }

/* 0x001c2a50 (48B) */
void av1_s6lf_001c2a50_cfg_void_NuLF(u8 *a0, u8 *a1, u8 *a2) { u8 l0; s32 l1; f32 l2; s32 l3; f32 l4; l0 = (AV1_U8P(a0))[8]; if ((l0) != (0)) { l1 = *((s32 *)(AV1_U8P(a0) + (4))); l2 = *((f32 *)(AV1_U8P(l1) + (4))); *((f32 *)AV1_U8P(a1)) = l2; l3 = *((s32 *)(AV1_U8P(a0) + (4))); l4 = *((f32 *)(AV1_U8P(l3) + (8))); *((f32 *)AV1_U8P(a2)) = l4; return; } *((s32 *)AV1_U8P(a1)) = 0; *((s32 *)AV1_U8P(a2)) = 0; }

/* 0x001c2a80 (72B) */
void av1_s6lf_001c2a80_cfg_void_NuLF(u8 *a0, u8 *a1, u8 *a2) { u8 l0; s32 l1; s32 l2; u8 l3; f32 l4; f32 pf5; u8 l6; f32 l7; f32 pf8; l0 = (AV1_U8P(a0))[9]; if ((l0) != (0)) { l1 = *((s32 *)(AV1_U8P(a0) + (4))); l2 = *((s32 *)AV1_U8P(l1)); l3 = (AV1_U8P(l2))[108]; if ((l3) == (0)) { pf5 = 0.0f; } else { l4 = *((f32 *)(AV1_U8P(l2) + (52))); pf5 = l4; } *((f32 *)AV1_U8P(a1)) = pf5; l6 = (AV1_U8P(l2))[108]; if ((l6) == (0)) { pf8 = 0.0f; } else { l7 = *((f32 *)(AV1_U8P(l2) + (56))); pf8 = l7; } *((f32 *)AV1_U8P(a2)) = pf8; return; } *((s32 *)AV1_U8P(a1)) = 0; *((s32 *)AV1_U8P(a2)) = 0; }

/* 0x001ca138 (28B) */
Av1U128 av1_s6lf_001ca138_q_o0_uI(u8 *a0) { *((Av1U128 *)(AV1_U8P(*((s32 *)AV1_U8P(a0))) + (128))) = ((Av1U128)0); (AV1_U8P(a0))[3909] = 1; *((Av1U128 *)(AV1_U8P(a0) + (4608))) = ((Av1U128)0); return ((Av1U128)0); }

/* 0x001cee08 (40B) */
s32 av1_s6lf_001cee08_cfg_s32_NuLF(s32 a0, u8 *a1) { f32 l0; s32 p1; (void)a0; l0 = *((f32 *)AV1_U8P(a1)); p1 = 1; if ((l0) != (0.0f)) { p1 = 0; } return p1; }

/* 0x001cee70 (40B) */
s32 av1_s6lf_001cee70_cfg_s32_NuLF(s32 a0, u8 *a1) { f32 l0; s32 p1; (void)a0; l0 = *((f32 *)(AV1_U8P(a1) + (20))); p1 = 0; if ((l0) != (0.0f)) { p1 = 1; } return p1; }

/* 0x001d3e38 (16B) */
void av1_s6lf_001d3e38_v_o0_uI(u8 *a0) { *((f32 *)(AV1_U8P(a0) + (356))) = *((f32 *)(AV1_U8P(*((s32 *)(AV1_U8P(a0) + (156)))) + (776))); }

/* 0x001d5c58 (44B) */
void * av1_s6lf_001d5c58_p_o5_uI(u8 *a0, s32 a1) { *((s32 *)AV1_U8P(a0)) = a1; *((u8 **)(AV1_U8P(a0) + (4))) = AV1_U8P(av1_s6lf_g_00401b30_u8_a16_g0); *((u8 **)(AV1_U8P(a0) + (16))) = AV1_U8P(av1_s6lf_g_00404008_u8_a16_g0); *((s32 *)(AV1_U8P(a0) + (12))) = a1; (AV1_U8P(a0))[8] = 0; return a0; }

/* 0x001d7848 (36B) */
void av1_s6lf_001d7848_v_o2_uI(u8 *a0) { *((f32 *)(AV1_U8P(a0) + (232))) = *((f32 *)(AV1_U8P(a0) + (268))); *((s32 *)(AV1_U8P(a0) + (228))) = 0; *((s32 *)(AV1_U8P(a0) + (236))) = 0; *((s32 *)(AV1_U8P(a0) + (240))) = 0; *((s32 *)(AV1_U8P(a0) + (244))) = 0; *((s32 *)(AV1_U8P(a0) + (248))) = 0; *((s32 *)(AV1_U8P(a0) + (252))) = 0; }

/* 0x001dbf70 (28B) */
void av1_s6lf_001dbf70_v_o0_uI(u8 *a0) { *((f32 *)(AV1_U8P(a0) + (404))) = 1.0f; *((s32 *)(AV1_U8P(*((s32 *)(AV1_U8P(a0) + (156)))) + (1296))) = 1; }

/* 0x001e1060 (24B) */
Av1U128 av1_s6lf_001e1060_q_o0_uI(u8 *a0) { *((Av1U128 *)(AV1_U8P(*((s32 *)AV1_U8P(a0))) + (128))) = ((Av1U128)0); (AV1_U8P(a0))[248] = 1; return ((Av1U128)0); }

/* 0x001e7c80 (16B) */
Av1U128 av1_s6lf_001e7c80_q_o0_uI(u8 *a0) { *((Av1U128 *)(AV1_U8P(*((s32 *)AV1_U8P(a0))) + (144))) = ((Av1U128)0); return ((Av1U128)0); }

/* 0x001e8968 (24B) */
Av1U128 av1_s6lf_001e8968_q_o0_uI(u8 *a0, u8 *a1) { *((Av1U128 *)(AV1_U8P(*((s32 *)AV1_U8P(a0))) + (128))) = ((Av1U128)0); *((Av1U128 *)AV1_U8P(a1)) = ((Av1U128)0); *((Av1U128 *)(AV1_U8P(a0) + (4272))) = ((Av1U128)0); return ((Av1U128)0); }

/* 0x001f1d70 (28B) */
void * av1_s6lf_001f1d70_cfg_ptr_NuLR(u8 *a0) { u8 l0; l0 = (AV1_U8P(a0))[4]; if ((l0) != (0)) { (AV1_U8P(a0))[4] = 0; return (AV1_U8P(a0) + (8)); } return NULL; }

/* 0x001f2930 (20B) */
void av1_s6lf_001f2930_v_o1_uI(u8 *a0) { *((u8 **)(AV1_U8P(a0) + (24))) = (u8 *)((AV1_U8P(a0) + (200))); *((u8 **)(AV1_U8P(a0) + (152))) = (u8 *)((AV1_U8P(a0) + (184))); }

/* 0x001f62c0 (20B) */
void av1_s6lf_001f62c0_v_o0_uI(u8 *a0) { *((u16 *)(AV1_U8P(a0) + (200))) = *((u16 *)(AV1_U8P(a0) + (148))); *((f32 *)(AV1_U8P(a0) + (204))) = *((f32 *)(AV1_U8P(a0) + (160))); }

/* 0x001f86b0 (52B) */
void av1_s6lf_001f86b0_v_o2_uI(u8 *a0) { *((u8 **)(AV1_U8P(a0) + (32))) = (u8 *)((AV1_U8P(a0) + (164))); *((u8 **)(AV1_U8P(a0) + (16))) = (u8 *)((AV1_U8P(a0) + (180))); *((u8 **)(AV1_U8P(a0) + (20))) = (u8 *)((AV1_U8P(a0) + (196))); *((u8 **)(AV1_U8P(a0) + (160))) = (u8 *)((AV1_U8P(a0) + (212))); *((u8 **)(AV1_U8P(a0) + (48))) = (u8 *)((AV1_U8P(a0) + (228))); *((u8 **)(AV1_U8P(a0) + (52))) = (u8 *)((AV1_U8P(a0) + (244))); }

/* 0x001f8990 (40B) */
void av1_s6lf_001f8990_cfg_void_NuLF(u8 *a0) { s32 l0; s32 l1; u8 l2; s32 p3; (void)p3; l0 = *((s32 *)(AV1_U8P(a0) + (12))); l1 = *((s32 *)(AV1_U8P(l0) + (172))); p3 = l1; if ((l1) != (0)) { l2 = (AV1_U8P(l1))[1713]; if ((l2) != (0)) { (AV1_U8P(a0))[8] = 1; } p3 = 1; } }

/* 0x001f90f0 (28B) */
s32 av1_s6lf_001f90f0_cfg_s32_SuLF(u8 *a0) { u8 * sub0; u8 l1; s32 l2; sub0 = a0 + (16); l1 = (AV1_U8P(sub0))[264]; if ((l1) != (0)) {  } else { *((s32 *)(AV1_U8P(sub0) + (260))) = 0; } l2 = *((s32 *)(AV1_U8P(sub0) + (260))); return ((l2) != 0); }

/* 0x001f9870 (36B) */
void av1_s6lf_001f9870_v_o2_uI(u8 *a0) { *((u8 **)(AV1_U8P(a0) + (316))) = (u8 *)((AV1_U8P(a0) + (8))); *((u8 **)(AV1_U8P(a0) + (312))) = (u8 *)((AV1_U8P(a0) + (24))); *((u8 **)(AV1_U8P(a0) + (320))) = (u8 *)((AV1_U8P(a0) + (40))); *((u8 **)(AV1_U8P(a0) + (448))) = (u8 *)((AV1_U8P(a0) + (56))); }

/* 0x001fc3e0 (44B) */
s32 av1_s6lf_001fc3e0_cfg_s32_NuLR(u8 *a0) { s32 l0; s32 l1; s32 l2; l0 = *((s32 *)AV1_U8P(a0)); l1 = *((s32 *)(AV1_U8P(l0) + (17556))); if ((l1) != (0)) { return ((l1) + (496)); } l2 = *((s32 *)(AV1_U8P(l0) + (17560))); if ((l2) == (0)) { return 0; } return ((l2) + (496)); }

/* 0x001fc7a0 (64B) */
s32 av1_s6lf_001fc7a0_cfg_s32_NuLR(u8 *a0) { s32 l0; s32 l1; s32 l2; l0 = *((s32 *)AV1_U8P(a0)); l1 = *((s32 *)(AV1_U8P(l0) + (15932))); if ((l1) == (0)) { return 0; } l2 = *((s32 *)(AV1_U8P(a0) + (156))); *((u8 **)(AV1_U8P(a0) + (8))) = (u8 *)((AV1_U8P(a0) + (184))); *((s32 *)(AV1_U8P(a0) + (252))) = 1; *((s32 *)(AV1_U8P(a0) + (16))) = ((l2) + (24)); *((s32 *)(AV1_U8P(a0) + (12))) = 0; return 1; }

/* 0x00204a90 (20B) */
void av1_s6lf_00204a90_v_o1_uI(u8 *a0) { *((u8 **)(AV1_U8P(a0) + (12))) = (u8 *)((AV1_U8P(a0) + (184))); *((u8 **)(AV1_U8P(a0) + (152))) = (u8 *)((AV1_U8P(a0) + (200))); }

/* 0x00204ab8 (12B) */
void av1_s6lf_00204ab8_v_o1_uI(u8 *a0, f32 f0, f32 f1) { *((f32 *)(AV1_U8P(a0) + (296))) = f0; *((f32 *)(AV1_U8P(a0) + (300))) = f1; }

/* 0x002068b0 (28B) */
void av1_s6lf_002068b0_v_o3_uI(u8 *a0) { *((u8 **)(AV1_U8P(a0) + (24))) = (u8 *)((AV1_U8P(a0) + (184))); *((u8 **)(AV1_U8P(a0) + (28))) = (u8 *)((AV1_U8P(a0) + (200))); *((u8 **)(AV1_U8P(a0) + (152))) = (u8 *)((AV1_U8P(a0) + (160))); }

/* 0x00207090 (28B) */
void av1_s6lf_00207090_v_o3_uI(u8 *a0) { *((f32 *)(AV1_U8P(a0) + (652))) = *((f32 *)(AV1_U8P(a0) + (640))); *((f32 *)(AV1_U8P(a0) + (656))) = *((f32 *)(AV1_U8P(a0) + (644))); *((f32 *)(AV1_U8P(a0) + (660))) = *((f32 *)(AV1_U8P(a0) + (648))); }

/* 0x00208040 (60B) */
f32 av1_s6lf_00208040_cfg_f32_NuLF(u8 *a0, f32 f0) { f32 l0; f32 pf1; l0 = *((f32 *)(AV1_U8P(a0) + (20))); pf1 = l0; if ((l0) != (0.0f)) { *((f32 *)(AV1_U8P(a0) + (20))) = ((l0) - (f0)); if ((((l0) - (f0))) < (0.0f)) { *((f32 *)(AV1_U8P(a0) + (20))) = 0.0f; *((s32 *)(AV1_U8P(a0) + (16))) = 0; } pf1 = ((l0) - (f0)); } return pf1; }

/* 0x00208e40 (20B) */
void av1_s6lf_00208e40_v_o1_uI(u8 *a0) { *((u8 **)(AV1_U8P(a0) + (28))) = (u8 *)((AV1_U8P(a0) + (160))); *((u8 **)(AV1_U8P(a0) + (156))) = (u8 *)((AV1_U8P(a0) + (176))); }

/* 0x00209d08 (48B) */
void * av1_s6lf_00209d08_p_o0_uI(u8 *a0) { *((s32 *)(AV1_U8P(a0) + (4))) = 0; *((u8 **)(a0)) = AV1_U8P(av1_s6lf_g_00401ab0_u8_a16_g0); *((s32 *)(AV1_U8P(a0) + (8))) = 0; *((s32 *)(AV1_U8P(a0) + (12))) = 0; *((s32 *)(AV1_U8P(a0) + (16))) = 0; *((s32 *)(AV1_U8P(a0) + (20))) = 0; *((s32 *)(AV1_U8P(a0) + (24))) = 0; (AV1_U8P(a0))[28] = 0; return a0; }

/* 0x0020c258 (24B) */
void * av1_s6lf_0020c258_p_o0_uI(u8 *a0, s32 a1) { *((s32 *)AV1_U8P(a0)) = a1; *((u8 **)(AV1_U8P(a0) + (16))) = AV1_U8P(av1_s6lf_g_00408e68_u8_a16_g0); return a0; }

/* 0x0020d418 (12B) */
void av1_s6lf_0020d418_v_o0_uI(s32 a0, s32 a1, s32 a2) { (AV1_U8P(((a0) + (a1))))[77] = a2; }

/* 0x0020e090 (20B) */
void av1_s6lf_0020e090_v_o0_sI(u8 *a0) { *((s32 *)(AV1_U8P(a0) + (220))) = ((s32)(*((s32 *)(AV1_U8P(a0) + (220)))) & (s32)(-2)); }

/* 0x0020e4d8 (8B) */
Av1U128 av1_s6lf_0020e4d8_q_o0_uI(u8 *a0) { return *((Av1U128 *)(AV1_U8P(a0) + (64))); }

/* 0x0020e510 (8B) */
Av1U128 av1_s6lf_0020e510_q_o0_uI(u8 *a0) { return *((Av1U128 *)(AV1_U8P(a0) + (128))); }

/* 0x00210be0 (20B) */
void av1_s6lf_00210be0_v_o0_uI(u8 *a0, u8 *a1) { *(AV1_U8P(a0)) = 1; *((f32 *)(AV1_U8P(a0) + (20))) = *((f32 *)AV1_U8P(a1)); }

/* 0x00211160 (28B) */
void av1_s6lf_00211160_v_o0_uI(u8 *a0, u8 *a1) { *(AV1_U8P(a0)) = 1; *((Av1U128 *)(AV1_U8P(a0) + (32))) = *((Av1U128 *)AV1_U8P(a1)); *((Av1U128 *)(AV1_U8P(a0) + (48))) = *((Av1U128 *)(AV1_U8P(a1) + (16))); }

/* 0x00211428 (20B) */
void av1_s6lf_00211428_v_o0_uI(u8 *a0, u8 *a1) { *(AV1_U8P(a0)) = 1; *((f32 *)(AV1_U8P(a0) + (20))) = *((f32 *)AV1_U8P(a1)); }

/* 0x002119c0 (20B) */
void av1_s6lf_002119c0_v_o0_uI(u8 *a0, u8 *a1) { *(AV1_U8P(a0)) = 1; *((f32 *)(AV1_U8P(a0) + (20))) = *((f32 *)AV1_U8P(a1)); }

/* 0x00211c00 (28B) */
void av1_s6lf_00211c00_v_o0_uI(u8 *a0, u8 *a1) { *(AV1_U8P(a0)) = 1; *((Av1U128 *)(AV1_U8P(a0) + (32))) = *((Av1U128 *)AV1_U8P(a1)); *((Av1U128 *)(AV1_U8P(a0) + (48))) = *((Av1U128 *)(AV1_U8P(a1) + (16))); }

/* 0x002146c0 (16B) */
s32 av1_s6lf_002146c0_s32_o0_uL(s32 a0) { s32 l0; l0 = av1_s6lf_g_003e410c_s32_g0; av1_s6lf_g_003e410c_s32_g0 = a0; return l0; }

/* 0x002146d0 (16B) */
s32 av1_s6lf_002146d0_s32_o0_uL(s32 a0) { s32 l0; l0 = av1_s6lf_g_003e4704_s32_g0; av1_s6lf_g_003e4704_s32_g0 = a0; return l0; }

/* 0x00214d00 (20B) */
void * av1_s6lf_00214d00_p_o0_uI(u8 *a0) { *((u8 **)(a0)) = AV1_U8P(av1_s6lf_g_0040d250_u8_a16_g0); return a0; }

/* 0x00214d98 (20B) */
void * av1_s6lf_00214d98_p_o0_uI(u8 *a0) { *((u8 **)(a0)) = AV1_U8P(av1_s6lf_g_0040d268_u8_a16_g0); return a0; }

/* 0x00215d78 (16B) */
s32 av1_s6lf_00215d78_s32_o0_uL(s32 a0) { s32 l0; l0 = av1_s6lf_g_003e4a98_s32_g0; av1_s6lf_g_003e4a98_s32_g0 = a0; return l0; }

/* 0x00215ec0 (32B) */
void av1_s6lf_00215ec0_cfg_void_NuLF(u8 *a0, s32 a1, s32 a2) { u8 * p0; (void)p0; p0 = AV1_U8P(4259840); if ((a0) != (0)) { *((s32 *)(AV1_U8P(a0) + (8))) = a2; *((s32 *)AV1_U8P(a0)) = a1; *((u8 **)(AV1_U8P(a0) + (4))) = AV1_U8P(av1_s6lf_g_0040d3d8_u8_a16_g0); p0 = AV1_U8P(av1_s6lf_g_0040d3d8_u8_a16_g0); } }

/* 0x00215ee0 (28B) */
void av1_s6lf_00215ee0_cfg_void_NuLF(u8 *a0, s32 a1) { u8 * p0; (void)p0; p0 = AV1_U8P(4259840); if ((a0) != (0)) { *((s32 *)AV1_U8P(a0)) = a1; *((u8 **)(AV1_U8P(a0) + (4))) = AV1_U8P(av1_s6lf_g_0040d3f0_u8_a16_g0); p0 = AV1_U8P(av1_s6lf_g_0040d3f0_u8_a16_g0); } }

/* 0x002161a0 (32B) */
void * av1_s6lf_002161a0_p_o3_uI(u8 *a0, s32 a1, s32 a2, s32 a3) { *((s32 *)AV1_U8P(a0)) = a1; *((u8 **)(AV1_U8P(a0) + (4))) = AV1_U8P(av1_s6lf_g_0040d3c0_u8_a16_g0); *((s32 *)(AV1_U8P(a0) + (8))) = a2; *((s32 *)(AV1_U8P(a0) + (12))) = a3; return a0; }

/* 0x00216230 (28B) */
void * av1_s6lf_00216230_p_o1_uI(u8 *a0, s32 a1, s32 a2) { *((u8 **)(AV1_U8P(a0) + (4))) = AV1_U8P(av1_s6lf_g_0040d3d8_u8_a16_g0); *((s32 *)AV1_U8P(a0)) = a1; *((s32 *)(AV1_U8P(a0) + (8))) = a2; return a0; }

/* 0x002162c0 (24B) */
void * av1_s6lf_002162c0_p_o0_uI(u8 *a0, s32 a1) { *((s32 *)AV1_U8P(a0)) = a1; *((u8 **)(AV1_U8P(a0) + (4))) = AV1_U8P(av1_s6lf_g_0040d3f0_u8_a16_g0); return a0; }

/* 0x00216378 (20B) */
void * av1_s6lf_00216378_p_o0_uI(u8 *a0) { *((u8 **)(a0)) = AV1_U8P(av1_s6lf_g_0040d408_u8_a16_g0); return a0; }

/* 0x00216410 (20B) */
void * av1_s6lf_00216410_p_o0_uI(u8 *a0) { *((u8 **)(a0)) = AV1_U8P(av1_s6lf_g_0040d420_u8_a16_g0); return a0; }

/* 0x002164a0 (24B) */
void * av1_s6lf_002164a0_p_o0_uI(u8 *a0, s32 a1) { *((s32 *)AV1_U8P(a0)) = a1; *((u8 **)(AV1_U8P(a0) + (4))) = AV1_U8P(av1_s6lf_g_0040d438_u8_a16_g0); return a0; }

/* 0x00216a38 (32B) */
void av1_s6lf_00216a38_cfg_void_NuLF(u8 *a0, s32 a1, s32 a2) { u8 * p0; (void)p0; p0 = AV1_U8P(4259840); if ((a0) != (0)) { *((s32 *)(AV1_U8P(a0) + (8))) = a2; *((s32 *)AV1_U8P(a0)) = a1; *((u8 **)(AV1_U8P(a0) + (4))) = AV1_U8P(av1_s6lf_g_0040d5b8_u8_a16_g0); p0 = AV1_U8P(av1_s6lf_g_0040d5b8_u8_a16_g0); } }

/* 0x00216a80 (28B) */
void av1_s6lf_00216a80_cfg_void_NuLF(u8 *a0, s32 a1) { u8 * p0; (void)p0; p0 = AV1_U8P(4259840); if ((a0) != (0)) { *((s32 *)AV1_U8P(a0)) = a1; *((u8 **)(AV1_U8P(a0) + (4))) = AV1_U8P(av1_s6lf_g_0040d588_u8_a16_g0); p0 = AV1_U8P(av1_s6lf_g_0040d588_u8_a16_g0); } }

/* 0x00216aa0 (28B) */
void av1_s6lf_00216aa0_cfg_void_NuLF(u8 *a0, s32 a1) { u8 * p0; (void)p0; p0 = AV1_U8P(4259840); if ((a0) != (0)) { *((s32 *)AV1_U8P(a0)) = a1; *((u8 **)(AV1_U8P(a0) + (4))) = AV1_U8P(av1_s6lf_g_0040d578_u8_a16_g0); p0 = AV1_U8P(av1_s6lf_g_0040d578_u8_a16_g0); } }

/* 0x00216ac0 (28B) */
void av1_s6lf_00216ac0_cfg_void_NuLF(u8 *a0, s32 a1) { u8 * p0; (void)p0; p0 = AV1_U8P(4259840); if ((a0) != (0)) { *((s32 *)AV1_U8P(a0)) = a1; *((u8 **)(AV1_U8P(a0) + (4))) = AV1_U8P(av1_s6lf_g_0040d568_u8_a16_g0); p0 = AV1_U8P(av1_s6lf_g_0040d568_u8_a16_g0); } }

/* 0x00216ae0 (28B) */
void av1_s6lf_00216ae0_cfg_void_NuLF(u8 *a0, s32 a1) { u8 * p0; (void)p0; p0 = AV1_U8P(4259840); if ((a0) != (0)) { *((s32 *)AV1_U8P(a0)) = a1; *((u8 **)(AV1_U8P(a0) + (4))) = AV1_U8P(av1_s6lf_g_0040d558_u8_a16_g0); p0 = AV1_U8P(av1_s6lf_g_0040d558_u8_a16_g0); } }

/* 0x00224a40 (12B) */
f32 av1_s6lf_00224a40_f_o0_uL(u8 *a0, f32 f0) { f32 l0; l0 = *((f32 *)(AV1_U8P(a0) + (40))); *((f32 *)(AV1_U8P(a0) + (40))) = f0; return l0; }

/* 0x00224c58 (12B) */
void av1_s6lf_00224c58_v_o1_uI(u8 *a0, f32 f0, f32 f1) { *((f32 *)(AV1_U8P(a0) + (28))) = f0; *((f32 *)(AV1_U8P(a0) + (32))) = f1; }

/* 0x00227330 (20B) */
void av1_s6lf_00227330_v_o2_uI(u8 *a0) { *((s32 *)(AV1_U8P(a0) + (212))) = 0; *((s32 *)(AV1_U8P(a0) + (216))) = 0; *((s32 *)(AV1_U8P(a0) + (220))) = 0; *((s32 *)(AV1_U8P(a0) + (224))) = 0; }

/* 0x00227490 (20B) */
void av1_s6lf_00227490_v_o0_uI(u8 *a0) { *((f32 *)(AV1_U8P(a0) + (220))) = 0.00100000005f; }

/* 0x00228e80 (16B) */
void av1_s6lf_00228e80_v_o1_uI(u8 *a0, u8 *a1) { *((Av1U128 *)(AV1_U8P(a0) + (48))) = *((Av1U128 *)AV1_U8P(a1)); *((s32 *)(AV1_U8P(a0) + (16))) = 0; }

/* 0x00228e90 (20B) */
void av1_s6lf_00228e90_v_o1_uI(u8 *a0, u8 *a1) { *((Av1U128 *)(AV1_U8P(a0) + (64))) = *((Av1U128 *)AV1_U8P(a1)); *((s32 *)(AV1_U8P(a0) + (16))) = 1; }

/* 0x00228ea8 (12B) */
void av1_s6lf_00228ea8_v_o0_uI(u8 *a0, u8 *a1) { *((Av1U128 *)(AV1_U8P(a0) + (32))) = *((Av1U128 *)AV1_U8P(a1)); }

/* 0x00228eb8 (12B) */
void av1_s6lf_00228eb8_v_o0_uI(u8 *a0, u8 *a1) { *((Av1U128 *)(AV1_U8P(a0) + (80))) = *((Av1U128 *)AV1_U8P(a1)); }

/* 0x0022ce70 (64B) */
const s8 * av1_s6lf_0022ce70_skipws(const s8 *s) { while (*s == ' ' || *s == '\t') { s++; } return s; }

/* 0x0022f8c8 (24B) */
f32 av1_s6lf_0022f8c8_f_o0_uI(f32 f0) { return ((1.0f) / (f0)); }

/* 0x0022f9c0 (32B) */
void * av1_s6lf_0022f9c0_cfg_ptr_NuLR(u8 *a0) { u8 l0; l0 = (AV1_U8P(a0))[64]; if ((l0) == (0)) { return av1_s6lf_g_00428328_u8_a16_g0; } return av1_s6lf_g_00428320_u8_a16_g0; }

/* 0x0022fa18 (32B) */
void * av1_s6lf_0022fa18_cfg_ptr_NuLR(u8 *a0) { u8 l0; l0 = (AV1_U8P(a0))[64]; if ((l0) == (0)) { return av1_s6lf_g_00428338_u8_a16_g0; } return av1_s6lf_g_00428330_u8_a16_g0; }

/* 0x0022fa70 (32B) */
void * av1_s6lf_0022fa70_cfg_ptr_NuLR(u8 *a0) { u8 l0; l0 = (AV1_U8P(a0))[64]; if ((l0) == (0)) { return av1_s6lf_g_00428348_u8_a16_g0; } return av1_s6lf_g_00428340_u8_a16_g0; }

/* 0x0022fac8 (32B) */
void * av1_s6lf_0022fac8_cfg_ptr_NuLR(u8 *a0) { u8 l0; l0 = (AV1_U8P(a0))[64]; if ((l0) == (0)) { return av1_s6lf_g_00428358_u8_a16_g0; } return av1_s6lf_g_00428350_u8_a16_g0; }

/* 0x0022fc28 (32B) */
void * av1_s6lf_0022fc28_cfg_ptr_NuLR(u8 *a0) { u8 l0; l0 = (AV1_U8P(a0))[68]; if ((l0) == (0)) { return av1_s6lf_g_00428388_u8_a16_g0; } return av1_s6lf_g_00428378_u8_a16_g0; }

/* 0x00233d48 (12B) */
void av1_s6lf_00233d48_v_o1_uI(u8 *a0) { *((s32 *)(AV1_U8P(a0) + (4344))) = 0; *((s32 *)(AV1_U8P(a0) + (4348))) = 0; }

/* 0x00248b00 (28B) */
s32 av1_s6lf_00248b00_s32_o0_uI(u8 *a0) { return *((s32 *)AV1_U8P(((*((s32 *)(AV1_U8P(*((s32 *)(AV1_U8P(a0) + (8)))) + (44)))) + (((s32)(*((s32 *)(AV1_U8P(a0) + (12)))) << 2))))); }

/* 0x0024e9c8 (24B) */
void av1_s6lf_0024e9c8_v_o1_uI_st(s32 a0, s32 a1) { av1_s6lf_gs_0024e9c8_003e5700_g0.f_132 = a0; av1_s6lf_gs_0024e9c8_003e5700_g0.f_136 = ((s32)(a1) << 1); }

/* 0x002501b8 (20B) */
void av1_s6lf_002501b8_v_o1_uI_st(s32 a0, s32 a1) { av1_s6lf_gs_002501b8_003e5700_g0.f_140 = a0; av1_s6lf_gs_002501b8_003e5700_g0.f_144 = a1; }

/* 0x002501d0 (28B) */
void av1_s6lf_002501d0_v_o1_uI_st(s32 a0, s32 a1) { av1_s6lf_gs_002501d0_003e5700_g0.f_72 = ((a1) != 0 ? (a1) : (a0)); av1_s6lf_gs_002501d0_003e5700_g0.f_76 = a0; }

/* 0x002503f0 (32B) */
void av1_s6lf_002503f0_cfg_void_NuLF(s32 a0) { if ((a0) != (0)) { av1_s6lf_g_003e5738_s32_g0 = 3; return; } av1_s6lf_g_003e5738_s32_g0 = 2; }

/* 0x00250598 (20B) */
f32 av1_s6lf_00250598_f_o0_uI(void) { return 1.33333337f; }

/* 0x002529e0 (28B) */
void av1_s6lf_002529e0_cfg_void_NuLF(u8 *a0, s32 a1) { if ((a1) != (0)) { *((s32 *)(AV1_U8P(a0) + (2148))) = 3; return; } *((s32 *)(AV1_U8P(a0) + (2148))) = 2; }

/* 0x00253cd0 (20B) */
u16 av1_s6lf_00253cd0_u16_o0_uI(u8 *a0, s32 a1) { return *((u16 *)AV1_U8P(((((s32)(a1) << 1)) + (*((s32 *)(AV1_U8P(a0) + (44))))))); }

/* 0x00254878 (24B) */
void av1_s6lf_00254878_v_o1_uI_st(s32 a0) { av1_s6lf_gs_00254878_004374b0_g0.f_52 = 1; av1_s6lf_gs_00254878_004374b0_g0.f_46 = a0; }

/* 0x00254ef0 (60B) */
void av1_s6lf_00254ef0_gllflag(s32 en) { u8 *n = av1_s6lf_g_00437580_u8_ptr_g0; while (n != NULL) { if (en != 0) { *(u16 *)(n + (14)) |= 0x2U; } else { *(u16 *)(n + (14)) &= 0xfffdU; } n = *(u8 *const *)(n + (0)); } }

/* 0x00258298 (36B) */
void * av1_s6lf_00258298_p_o0_uI(u8 *a0) { *((s32 *)AV1_U8P(a0)) = 0; *((u8 **)(AV1_U8P(a0) + (24))) = AV1_U8P(av1_s6lf_g_0040f988_u8_a16_g0); *((s32 *)(AV1_U8P(a0) + (4))) = 0; *((s32 *)(AV1_U8P(a0) + (8))) = 0; *((s32 *)(AV1_U8P(a0) + (20))) = 0; return a0; }

/* 0x0025a390 (56B) */
void av1_s6lf_0025a390_swap128(Av1U128 *a, Av1U128 *b, u32 count) { while (count-- != 0U) { Av1U128 t = *a; *a++ = *b; *b++ = t; } }

/* 0x002626c8 (16B) */
void av1_s6lf_002626c8_v_o2_uI(u8 *a0, f32 f0, f32 f1, f32 f2) { *((f32 *)(AV1_U8P(a0) + (216))) = f0; *((f32 *)(AV1_U8P(a0) + (220))) = f1; *((f32 *)(AV1_U8P(a0) + (224))) = f2; }

/* 0x00262918 (24B) */
void av1_s6lf_00262918_v_o1_uI(s32 a0, s32 a1, f32 f0, f32 f1) { *((f32 *)(AV1_U8P(((((a1) * (96))) + (a0))) + (392))) = f0; *((f32 *)(AV1_U8P(((((a1) * (96))) + (a0))) + (396))) = f1; }

/* 0x00267d38 (28B) */
s32 av1_s6lf_00267d38_cfg_s32_NuLR(s32 a0, u8 *a1) { (void)a0; if ((a1) == (0)) { return 0; } (AV1_U8P(a1))[244] = 1; return 1; }

/* 0x00267d58 (24B) */
s32 av1_s6lf_00267d58_cfg_s32_NuLR(s32 a0, u8 *a1) { (void)a0; if ((a1) == (0)) { return 0; } (AV1_U8P(a1))[244] = 0; return 1; }

/* 0x00267d70 (20B) */
s32 av1_s6lf_00267d70_cfg_s32_NuLF(s32 a0, u8 *a1) { u8 l0; s32 p1; (void)a0; p1 = 1; if ((a1) != (0)) { l0 = (AV1_U8P(a1))[244]; p1 = l0; } return p1; }

/* 0x00267d90 (24B) */
s32 av1_s6lf_00267d90_cfg_s32_NuLR(s32 a0, u8 *a1, f32 f0) { (void)a0; if ((a1) == (0)) { return 0; } *((f32 *)(AV1_U8P(a1) + (304))) = f0; return 1; }

/* 0x00274000 (28B) */
void av1_s6lf_00274000_v_o1_uI(u8 *a0, s32 a1) { *((s32 *)(AV1_U8P(a0) + (20))) = ((a1) - (((*((s32 *)(AV1_U8P(a0) + (16)))) - (*((s32 *)(AV1_U8P(a0) + (20))))))); *((s32 *)(AV1_U8P(a0) + (16))) = a1; }

/* 0x0027b5a0 (28B) */
s32 av1_s6lf_0027b5a0_cfg_s32_NuLF(u8 *a0, s32 a1) { s32 l0; s32 p1; s32 p2; l0 = *((s32 *)(AV1_U8P(a0) + (396))); p1 = l0; p2 = 0; if ((l0) != (0)) { p1 = ((a1) != 0); p2 = ((a1) != 0); } (AV1_U8P(a0))[416] = p2; return p1; }

/* 0x0027b940 (24B) */
void av1_s6lf_0027b940_v_o2_uI(u8 *a0) { *((s32 *)(AV1_U8P(a0) + (396))) = 0; *((s32 *)(AV1_U8P(a0) + (404))) = 0; *((s32 *)(AV1_U8P(a0) + (400))) = 0; *((s32 *)(AV1_U8P(a0) + (408))) = 0; (AV1_U8P(a0))[416] = 0; }

/* 0x00282738 (48B) */
void * av1_s6lf_00282738_p_o0_uI(u8 *a0) { *((s32 *)(AV1_U8P(a0) + (4))) = 0; *((u8 **)(a0)) = AV1_U8P(av1_s6lf_g_00410240_u8_a16_g0); *((s32 *)(AV1_U8P(a0) + (8))) = 0; *((s32 *)(AV1_U8P(a0) + (12))) = 0; *((s32 *)(AV1_U8P(a0) + (16))) = 0; *((s32 *)(AV1_U8P(a0) + (20))) = 0; *((s32 *)(AV1_U8P(a0) + (24))) = 0; (AV1_U8P(a0))[28] = 0; return a0; }

/* 0x00287848 (72B) */
void av1_s6lf_00287848_v_o3_uI(u8 *a0) { *((s32 *)AV1_U8P(a0)) = 0; *((s32 *)(AV1_U8P(a0) + (8))) = 0; *((s32 *)(AV1_U8P(a0) + (16))) = 17; *((s32 *)(AV1_U8P(a0) + (20))) = 0; *((s32 *)(AV1_U8P(a0) + (24))) = 0; *((f32 *)(AV1_U8P(a0) + (28))) = 0.0170000009f; *((s32 *)(AV1_U8P(a0) + (32))) = 0; *((s32 *)(AV1_U8P(a0) + (36))) = 0; *((f32 *)(AV1_U8P(a0) + (40))) = 0.0170000009f; *((s32 *)(AV1_U8P(a0) + (44))) = 0; *((s32 *)(AV1_U8P(a0) + (48))) = 0; *((s32 *)(AV1_U8P(a0) + (60))) = 3; }

/* 0x0028b9a8 (36B) */
s32 av1_s6lf_0028b9a8_cfg_s32_NuLF_st(s32 a0) { s32 l0; s32 l1; s32 p2; l0 = av1_s6lf_gs_0028b9a8_00441178_g0.f_52; p2 = l0; if ((l0) == (a0)) { l1 = *((s32 *)AV1_U8P(l0)); av1_s6lf_gs_0028b9a8_00441178_g0.f_52 = l1; p2 = l1; } return p2; }

/* 0x0028b9d0 (36B) */
s32 av1_s6lf_0028b9d0_cfg_s32_NuLF_st(s32 a0) { s32 l0; s32 l1; s32 p2; l0 = av1_s6lf_gs_0028b9d0_00441178_g0.f_60; p2 = l0; if ((l0) == (a0)) { l1 = *((s32 *)AV1_U8P(l0)); av1_s6lf_gs_0028b9d0_00441178_g0.f_60 = l1; p2 = l1; } return p2; }

/* 0x0028c068 (20B) */
void av1_s6lf_0028c068_v_o0_uI(s32 a0) { av1_s6lf_g_00441200_s32_g0 = (s32)(((u32)(av1_s6lf_g_00441200_s32_g0) | (u32)(a0))); }

/* 0x0028c080 (40B) */
void av1_s6lf_0028c080_v_o0_uL(void) { s32 l0; s32 l1; l0 = *((s32 *)AV1_U8P(av1_s6lf_g_00441200_u8_a16_g0)); l1 = *((s32 *)(AV1_U8P(av1_s6lf_g_00441200_u8_a16_g0) + (16))); *((s32 *)(AV1_U8P((AV1_U8P(av1_s6lf_g_00441200_u8_a16_g0) + (((s32)(l1) << 2)))) + (4))) = l0; *((s32 *)(AV1_U8P(av1_s6lf_g_00441200_u8_a16_g0) + (16))) = ((l1) + (1)); }

/* 0x0028d6d8 (20B) */
s32 av1_s6lf_0028d6d8_cfg_s32_NuLF(u8 *a0) { u16 l0; s32 p1; p1 = 0; if ((a0) != (0)) { l0 = *((u16 *)AV1_U8P(a0)); p1 = l0; } return p1; }

/* 0x0028d6f0 (20B) */
s32 av1_s6lf_0028d6f0_cfg_s32_NuLF(u8 *a0) { u16 l0; s32 p1; p1 = 0; if ((a0) != (0)) { l0 = *((u16 *)(AV1_U8P(a0) + (2))); p1 = l0; } return p1; }

/* 0x0028d9e0 (28B) */
void av1_s6lf_0028d9e0_cfg_void_NuLF(u8 *a0) { s32 l0; if ((a0) != (0)) { l0 = *((s32 *)(AV1_U8P(a0) + (16))); *((s32 *)(AV1_U8P(a0) + (16))) = (s32)(((u32)(l0) | 0x2U)); } }

/* 0x0028db08 (28B) */
s32 av1_s6lf_0028db08_s32_o3_uI_st(s32 a0, s32 a1) { av1_s6lf_gs_0028db08_00441200_g0.f_20 = a0; av1_s6lf_gs_0028db08_00441200_g0.f_24 = a0; av1_s6lf_gs_0028db08_00441200_g0.f_28 = a1; return 1; }

/* 0x0028de58 (36B) */
void av1_s6lf_0028de58_v_o0_uI_st(s32 a0) { av1_s6lf_gs_0028de58_00441200_g0.f_24 = ((av1_s6lf_gs_0028de58_00441200_g0.f_24) + (a0)); av1_s6lf_gs_0028de58_00441200_g0.f_28 = ((av1_s6lf_gs_0028de58_00441200_g0.f_28) - (a0)); }

/* 0x0028e668 (56B) */
s32 av1_s6lf_0028e668_cfg_s32_NuLF(u8 *a0, s32 a1) { u16 l0; s32 l1; s32 l2; s32 l3; l0 = *((u16 *)(AV1_U8P(a0) + (2))); if ((((u32)(l0) & 0x4U)) != (0)) { l1 = *((s32 *)(AV1_U8P(a0) + (120))); l2 = *((s32 *)AV1_U8P(((l1) + (((s32)(a1) << 2))))); return l2; } if ((a1) == (0)) { l3 = *((s32 *)(AV1_U8P(a0) + (120))); return l3; } return 0; }

/* 0x0028f870 (36B) */
void av1_s6lf_0028f870_v_o2_uI(u8 *a0) { *((s32 *)(AV1_U8P(a0) + (4))) = 0; *((s32 *)(AV1_U8P(a0) + (12))) = 0; *((s32 *)(AV1_U8P(a0) + (16))) = 0; *((s32 *)(AV1_U8P(a0) + (8))) = 0; *((s32 *)AV1_U8P(a0)) = 0; (AV1_U8P(a0))[44] = 0; *((s32 *)(AV1_U8P(a0) + (20))) = 0; (AV1_U8P(a0))[52] = 0; }

/* 0x00297c80 (28B) */
void * av1_s6lf_00297c80_p_o0_uI(u8 *a0) { *((s32 *)(AV1_U8P(a0) + (4))) = 0; *((u8 **)(a0)) = AV1_U8P(av1_s6lf_g_00410f30_u8_a16_g0); *((s32 *)(AV1_U8P(a0) + (8))) = 0; return a0; }

/* 0x00297dd8 (20B) */
void av1_s6lf_00297dd8_v_o0_uI(u8 *a0, s32 a1, s32 a2) { *((s32 *)AV1_U8P(((((s32)(a1) << 2)) + (*((s32 *)(AV1_U8P(a0) + (8))))))) = a2; }

/* 0x00298878 (52B) */
s32 av1_s6lf_00298878_ll1(const u8 *a0, s32 key) { const u8 *n = *(const u8 *const *)(a0 + (8)); while (n != NULL) { if (*(const s32 *)(n + (0)) == key) { return 1; } n = *(const u8 *const *)(n + (8)); } return 0; }

/* 0x00298c38 (52B) */
s32 av1_s6lf_00298c38_slotins(s32 *arr, s32 val, u32 count) { u32 i; for (i = 0U; i < count; i++, arr++) { if (*arr == 0) { *arr = val; return 1; } } return 0; }

/* 0x00298c70 (24B) */
s32 av1_s6lf_00298c70_s32_o0_uI(u8 *a0, s32 a1) { return *((s32 *)AV1_U8P(((((s32)(((u32)(a1) & 0xffffU)) << 2)) + (*((s32 *)(AV1_U8P(a0) + (4))))))); }

/* 0x00298c88 (52B) */
s32 av1_s6lf_00298c88_pop16(u16 x) { s32 sum = 0; u32 i; for (i = 0U; i < 16U; i++) { sum += (x & 1U); x >>= 1; } return sum; }

/* 0x00298d60 (52B) */
const void * av1_s6lf_00298d60_lln(const u8 *a0, s32 key) { const u8 *n = *(const u8 *const *)(a0 + (4)); while (n != NULL) { if (*(const s32 *)(n + (0)) == key) { return n; } n = *(const u8 *const *)(n + (8)); } return NULL; }

/* 0x0029d8a0 (60B) */
s32 av1_s6lf_0029d8a0_gll(u16 key) { const u8 *n = av1_s6lf_g_004412dc_u8_ptr_g0; while (n != NULL) { if (*(const u16 *)(n + (8)) == key) { return 1; } n = *(const u8 *const *)(n + (132)); } return 0; }

/* 0x0029fee0 (32B) */
s32 av1_s6lf_0029fee0_cfg_s32_NuLR(void) { s32 l0; l0 = av1_s6lf_g_00441300_s32_g0; if ((l0) != (0)) { return ((l0) + (24)); } return 0; }

/* 0x002a1478 (32B) */
void av1_s6lf_002a1478_v_o2_uI_p4_3(u8 *a0, s32 a1, s32 a2, s32 a3) { (AV1_U8P(a0))[20] = 1; *((s32 *)(AV1_U8P(a0) + (12))) = a3; *((s32 *)(AV1_U8P(a0) + (4))) = a1; *((s32 *)(AV1_U8P(a0) + (16))) = a1; *((s32 *)AV1_U8P(a0)) = 0; *((s32 *)(AV1_U8P(a0) + (8))) = a2; }

/* 0x002a16d8 (44B) */
const void * av1_s6lf_002a16d8_llf(const u8 *a0, s32 key) { const u8 *n = *(const u8 *const *)(a0 + (0)); while (n != NULL && *(const s32 *)(n + (4)) != key) { n = *(const u8 *const *)(n + (0)); } return n; }

/* 0x002a44c8 (60B) */
s32 av1_s6lf_002a44c8_gll(u16 key) { const u8 *n = av1_s6lf_g_00440ddc_u8_ptr_g0; while (n != NULL) { if (*(const u16 *)(n + (196)) == key) { return 1; } n = *(const u8 *const *)(n + (192)); } return 0; }

/* 0x002ac778 (48B) */
void av1_s6lf_002ac778_v_o0_uI(s32 a0, s32 a1, s32 a2) { *(AV1_U8P((AV1_U8P(av1_s6lf_g_004410b0_u8_a16_g0) + (((a0) * (12)))))) = 1; *((s32 *)(AV1_U8P((AV1_U8P(av1_s6lf_g_004410b0_u8_a16_g0) + (((a0) * (12))))) + (4))) = a1; *((s32 *)(AV1_U8P((AV1_U8P(av1_s6lf_g_004410b0_u8_a16_g0) + (((a0) * (12))))) + (8))) = a2; }

/* 0x002ac7a8 (44B) */
void av1_s6lf_002ac7a8_v_o0_uI(s32 a0) { *(AV1_U8P((AV1_U8P(av1_s6lf_g_004410b0_u8_a16_g0) + (((a0) * (12)))))) = 0; *((s32 *)(AV1_U8P((AV1_U8P(av1_s6lf_g_004410b0_u8_a16_g0) + (((a0) * (12))))) + (4))) = 0; *((s32 *)(AV1_U8P((AV1_U8P(av1_s6lf_g_004410b0_u8_a16_g0) + (((a0) * (12))))) + (8))) = 0; }

/* 0x002ad0c0 (40B) */
s32 av1_s6lf_002ad0c0_cfg_s32_NuLF(void) { f32 l0; s32 p1; l0 = av1_s6lf_g_00441120_f32_g0; p1 = 1; if ((l0) == (0.0f)) { p1 = 0; } return p1; }

/* 0x002ae1c8 (32B) */
s32 av1_s6lf_002ae1c8_cfg_s32_NuLF(void) { s32 l0; l0 = av1_s6lf_g_00440f64_s32_g0; if ((l0) == (0)) { return 0; } return ((l0) + (16)); }

/* 0x002aec80 (40B) */
s32 av1_s6lf_002aec80_cfg_s32_NuLR_st(void) { s32 l0; s32 l1; l0 = av1_s6lf_gs_002aec80_00440f30_g0.f_48; if ((l0) != (0)) { l1 = *((s32 *)AV1_U8P(l0)); av1_s6lf_gs_002aec80_00440f30_g0.f_48 = l1; return ((l0) + (176)); } return 0; }

/* 0x002b03a0 (16B) */
void av1_s6lf_002b03a0_v_o0_uI(void) { av1_s6lf_g_0044116c_u8_g0 = 1; }

/* 0x002b2d18 (72B) */
void av1_s6lf_002b2d18_gll_and(u16 key) { u8 *n = av1_s6lf_g_002b2d18_00441420_g0; while (n != NULL) { if (*(const u16 *)(n + (18)) == key) { *(u32 *)(n + (8)) &= 0xffffffbfU; } n = *(u8 *const *)(n + (0)); } }

/* 0x002b2d60 (64B) */
void av1_s6lf_002b2d60_gll_or(u16 key) { u8 *n = av1_s6lf_g_002b2d60_00441420_g0; while (n != NULL) { if (*(const u16 *)(n + (18)) == key) { *(u32 *)(n + (8)) |= 0x40U; } n = *(u8 *const *)(n + (0)); } }

/* 0x002b8088 (20B) */
void * av1_s6lf_002b8088_p_o1_uI(u8 *a0) { *((s32 *)AV1_U8P(a0)) = 256; *((s32 *)(AV1_U8P(a0) + (4))) = 256; return a0; }

/* 0x002b80f0 (16B) */
s32 av1_s6lf_002b80f0_s32_o0_uL(u8 *a0) { s32 l0; l0 = *((s32 *)(AV1_U8P(a0) + (4))); *((s32 *)(AV1_U8P(a0) + (4))) = ((l0) + (1)); return l0; }

/* 0x002b8100 (36B) */
s32 av1_s6lf_002b8100_cfg_s32_NuLR(s32 a0, s32 a1) { s32 l0; s32 l1; l0 = *((s32 *)(AV1_U8P(((a0) + (((s32)(a1) << 2)))) + (240))); if ((l0) != (0)) { l1 = *((s32 *)(AV1_U8P(l0) + (24))); return l1; } return 0; }

/* 0x002b8ca8 (28B) */
s32 av1_s6lf_002b8ca8_cfg_s32_NuLF(s32 a0, s32 a1, s32 a2) { s32 l0; l0 = *((s32 *)(AV1_U8P(((a0) + (((s32)(a1) << 2)))) + (240))); if ((l0) == (0)) {  } else { (AV1_U8P(l0))[5] = a2; } return l0; }

/* 0x002b94d8 (28B) */
s32 av1_s6lf_002b94d8_cfg_s32_NuLF(s32 a0, s32 a1, s32 a2) { s32 l0; l0 = *((s32 *)(AV1_U8P(((a0) + (((s32)(a1) << 2)))) + (240))); if ((l0) == (0)) {  } else { (AV1_U8P(l0))[6] = a2; } return l0; }

/* 0x002b94f8 (28B) */
s32 av1_s6lf_002b94f8_cfg_s32_NuLF(s32 a0, s32 a1, s32 a2) { s32 l0; l0 = *((s32 *)(AV1_U8P(((a0) + (((s32)(a1) << 2)))) + (240))); if ((l0) == (0)) {  } else { (AV1_U8P(l0))[7] = a2; } return l0; }

/* 0x002b9518 (36B) */
s32 av1_s6lf_002b9518_cfg_s32_NuLR(s32 a0, s32 a1) { s32 l0; s8 l1; l0 = *((s32 *)(AV1_U8P(((a0) + (((s32)(a1) << 2)))) + (240))); if ((l0) != (0)) { l1 = *((s8 *)(AV1_U8P(l0) + (6))); return (s32)(l1); } return -1; }

/* 0x002b9540 (36B) */
s32 av1_s6lf_002b9540_cfg_s32_NuLR(s32 a0, s32 a1) { s32 l0; s8 l1; l0 = *((s32 *)(AV1_U8P(((a0) + (((s32)(a1) << 2)))) + (240))); if ((l0) != (0)) { l1 = *((s8 *)(AV1_U8P(l0) + (7))); return (s32)(l1); } return -1; }

/* 0x002b9910 (68B) */
s32 av1_s6lf_002b9910_cfg_s32_NuIF(u8 *a0, s32 a1, u8 *a2) { s32 p0; s32 p1; (void)p1; p1 = *((s32 *)(AV1_U8P(((a0) + (((s32)(a1) << 2)))) + (240))); if ((*((s32 *)(AV1_U8P(((a0) + (((s32)(a1) << 2)))) + (240)))) != (0)) { p0 = *((s32 *)(AV1_U8P(*((s32 *)(AV1_U8P(((a0) + (((s32)(a1) << 2)))) + (240)))) + (28))); if ((*((s32 *)(AV1_U8P(*((s32 *)(AV1_U8P(*((s32 *)(AV1_U8P(((a0) + (((s32)(a1) << 2)))) + (240)))) + (28)))) + (56)))) != (0)) { *((s32 *)AV1_U8P(a2)) = ((*((s32 *)AV1_U8P(a2))) + (4)); p0 = ((*((s32 *)AV1_U8P(a2))) + (4)); } p1 = p0; } *((s32 *)(AV1_U8P(a0) + (272))) = (s32)(((u32)(*((s32 *)(AV1_U8P(a0) + (272)))) | 0x1U)); return 0; }

/* 0x002b9958 (80B) */
s32 av1_s6lf_002b9958_cfg_s32_NuIF(u8 *a0, s32 a1, u8 *a2) { s32 p0; s32 p1; (void)p1; p1 = *((s32 *)(AV1_U8P(((a0) + (((s32)(a1) << 2)))) + (240))); if ((*((s32 *)(AV1_U8P(((a0) + (((s32)(a1) << 2)))) + (240)))) != (0)) { p0 = *((s32 *)(AV1_U8P(*((s32 *)(AV1_U8P(((a0) + (((s32)(a1) << 2)))) + (240)))) + (28))); if ((*((s32 *)(AV1_U8P(*((s32 *)(AV1_U8P(*((s32 *)(AV1_U8P(((a0) + (((s32)(a1) << 2)))) + (240)))) + (28)))) + (56)))) != (0)) { *((s32 *)AV1_U8P(a2)) = ((*((s32 *)AV1_U8P(a2))) + (4)); p0 = ((*((s32 *)AV1_U8P(a2))) + (4)); } p1 = p0; } *((s32 *)(AV1_U8P(a0) + (272))) = (s32)(((u32)(*((s32 *)(AV1_U8P(a0) + (272)))) & (u32)(0xfffffffeU))); return 0; }

/* 0x002b99a8 (80B) */
s32 av1_s6lf_002b99a8_cfg_s32_NuLF(s32 a0, s32 a1, u8 *a2) { s32 l0; s32 l1; s32 l2; s32 l3; s32 l4; u8 l5; u8 l6; s32 p7; s32 p8; (void)p8; l0 = *((s32 *)(AV1_U8P(((a0) + (((s32)(a1) << 2)))) + (240))); if ((l0) != (0)) { l2 = *((s32 *)(AV1_U8P(l0) + (28))); l3 = *((s32 *)(AV1_U8P(l2) + (56))); if ((l3) != (0)) { l4 = *((s32 *)AV1_U8P(a2)); *((s32 *)AV1_U8P(a2)) = ((l4) + (4)); l5 = (AV1_U8P(l0))[8]; p7 = l5; } else { l6 = (AV1_U8P(l0))[8]; p7 = l6; } (AV1_U8P(l0))[8] = ((p7) + (-1)); p8 = ((p7) + (-1)); } else { l1 = *((s32 *)AV1_U8P(a2)); *((s32 *)AV1_U8P(a2)) = ((l1) + (4)); p8 = ((l1) + (4)); } return 0; }

/* 0x002b9be8 (68B) */
s32 av1_s6lf_002b9be8_cfg_s32_NuLF(s32 a0, s32 a1, u8 *a2) { s32 l0; s32 l1; s32 l2; s32 l3; s32 p4; s32 p5; s32 l6; (void)p5; l0 = *((s32 *)(AV1_U8P(((a0) + (((s32)(a1) << 2)))) + (240))); p5 = l0; if ((l0) != (0)) { l1 = *((s32 *)(AV1_U8P(l0) + (28))); l2 = *((s32 *)(AV1_U8P(l1) + (56))); p4 = l1; if ((l2) != (0)) { l3 = *((s32 *)AV1_U8P(a2)); *((s32 *)AV1_U8P(a2)) = ((l3) + (4)); p4 = ((l3) + (4)); } p5 = p4; } l6 = *((s32 *)(AV1_U8P(((a0) + (((s32)(a1) << 2)))) + (240))); *((s32 *)(AV1_U8P(l6) + (12))) = 0; return 1; }

/* 0x002ba0b0 (56B) */
s32 av1_s6lf_002ba0b0_cfg_s32_NuLF(s32 a0, s32 a1, u8 *a2) { s32 l0; s32 l1; s32 l2; s32 l3; s32 p4; s32 p5; (void)p5; l0 = *((s32 *)(AV1_U8P(((a0) + (((s32)(a1) << 2)))) + (240))); p5 = l0; if ((l0) != (0)) { l1 = *((s32 *)(AV1_U8P(l0) + (28))); l2 = *((s32 *)(AV1_U8P(l1) + (56))); p4 = l1; if ((l2) != (0)) { l3 = *((s32 *)AV1_U8P(a2)); *((s32 *)AV1_U8P(a2)) = ((l3) + (4)); p4 = ((l3) + (4)); } p5 = p4; } return 0; }

/* 0x002ba4e0 (56B) */
s32 av1_s6lf_002ba4e0_cfg_s32_NuLF(s32 a0, s32 a1, u8 *a2) { s32 l0; s32 l1; s32 l2; s32 l3; s32 p4; s32 p5; (void)p5; l0 = *((s32 *)(AV1_U8P(((a0) + (((s32)(a1) << 2)))) + (240))); p5 = l0; if ((l0) != (0)) { l1 = *((s32 *)(AV1_U8P(l0) + (28))); l2 = *((s32 *)(AV1_U8P(l1) + (56))); p4 = l1; if ((l2) != (0)) { l3 = *((s32 *)AV1_U8P(a2)); *((s32 *)AV1_U8P(a2)) = ((l3) + (4)); p4 = ((l3) + (4)); } p5 = p4; } return 0; }

/* 0x002ba518 (56B) */
s32 av1_s6lf_002ba518_cfg_s32_NuLF(s32 a0, s32 a1, u8 *a2) { s32 l0; s32 l1; s32 l2; s32 l3; s32 p4; s32 p5; (void)p5; l0 = *((s32 *)(AV1_U8P(((a0) + (((s32)(a1) << 2)))) + (240))); p5 = l0; if ((l0) != (0)) { l1 = *((s32 *)(AV1_U8P(l0) + (28))); l2 = *((s32 *)(AV1_U8P(l1) + (56))); p4 = l1; if ((l2) != (0)) { l3 = *((s32 *)AV1_U8P(a2)); *((s32 *)AV1_U8P(a2)) = ((l3) + (4)); p4 = ((l3) + (4)); } p5 = p4; } return 0; }

/* 0x002ba628 (56B) */
s32 av1_s6lf_002ba628_cfg_s32_NuLF(s32 a0, s32 a1, u8 *a2) { s32 l0; s32 l1; s32 l2; s32 l3; s32 p4; s32 p5; (void)p5; l0 = *((s32 *)(AV1_U8P(((a0) + (((s32)(a1) << 2)))) + (240))); p5 = l0; if ((l0) != (0)) { l1 = *((s32 *)(AV1_U8P(l0) + (28))); l2 = *((s32 *)(AV1_U8P(l1) + (56))); p4 = l1; if ((l2) != (0)) { l3 = *((s32 *)AV1_U8P(a2)); *((s32 *)AV1_U8P(a2)) = ((l3) + (4)); p4 = ((l3) + (4)); } p5 = p4; } return 0; }

/* 0x002bb1e0 (56B) */
s32 av1_s6lf_002bb1e0_cfg_s32_NuLF(s32 a0, s32 a1, u8 *a2) { s32 l0; s32 l1; s32 l2; s32 l3; s32 p4; s32 p5; (void)p5; l0 = *((s32 *)(AV1_U8P(((a0) + (((s32)(a1) << 2)))) + (240))); p5 = l0; if ((l0) != (0)) { l1 = *((s32 *)(AV1_U8P(l0) + (28))); l2 = *((s32 *)(AV1_U8P(l1) + (56))); p4 = l1; if ((l2) != (0)) { l3 = *((s32 *)AV1_U8P(a2)); *((s32 *)AV1_U8P(a2)) = ((l3) + (4)); p4 = ((l3) + (4)); } p5 = p4; } return 0; }

/* 0x002bb218 (80B) */
s32 av1_s6lf_002bb218_cfg_s32_NuIF(u8 *a0, s32 a1, u8 *a2) { s32 p0; s32 p1; (void)p1; p1 = *((s32 *)(AV1_U8P(((a0) + (((s32)(a1) << 2)))) + (240))); if ((*((s32 *)(AV1_U8P(((a0) + (((s32)(a1) << 2)))) + (240)))) != (0)) { p0 = *((s32 *)(AV1_U8P(*((s32 *)(AV1_U8P(((a0) + (((s32)(a1) << 2)))) + (240)))) + (28))); if ((*((s32 *)(AV1_U8P(*((s32 *)(AV1_U8P(*((s32 *)(AV1_U8P(((a0) + (((s32)(a1) << 2)))) + (240)))) + (28)))) + (56)))) != (0)) { *((s32 *)AV1_U8P(a2)) = ((*((s32 *)AV1_U8P(a2))) + (4)); p0 = ((*((s32 *)AV1_U8P(a2))) + (4)); } p1 = p0; } *((s32 *)(AV1_U8P(a0) + (292))) = (s32)(((u32)(*((s32 *)(AV1_U8P(a0) + (292)))) & (u32)(0xfffffffeU))); return 0; }

/* 0x002bb2f8 (84B) */
s32 av1_s6lf_002bb2f8_cfg_s32_NuLF(u8 *a0, s32 a1, u8 *a2) { s32 l0; s32 l1; s32 l2; s32 l3; s32 l4; s32 l5; l0 = *((s32 *)(AV1_U8P(((a0) + (((s32)(a1) << 2)))) + (240))); if ((l0) != (0)) { l1 = *((s32 *)(AV1_U8P(l0) + (28))); l2 = *((s32 *)(AV1_U8P(l1) + (56))); if ((l2) != (0)) { l3 = *((s32 *)AV1_U8P(a2)); *((s32 *)AV1_U8P(a2)) = ((l3) + (4)); } } l4 = *((s32 *)(AV1_U8P(a0) + (260))); l5 = *((s32 *)(AV1_U8P((AV1_U8P(a0) + (((s32)(a1) << 2)))) + (240))); *((s32 *)(AV1_U8P(l5) + (20))) = (s32)(((u32)(l4) & (u32)(16777216))); return 0; }

/* 0x002bdf98 (72B) */
void av1_s6lf_002bdf98_v_o0_uL(s32 a0, s32 a1, s32 a2) { s32 l0; u8 l1; s32 l2; s8 l3; s32 l4; l0 = *((s32 *)(AV1_U8P(((a0) + (((s32)(a1) << 2)))) + (240))); l1 = (AV1_U8P(l0))[8]; l2 = *((s32 *)(AV1_U8P(l0) + (52))); (AV1_U8P(l0))[8] = ((l1) + (1)); *(AV1_U8P(((l2) + (((s32)(((s32)(((l1) + (1))) << 24)) >> 24))))) = 1; l3 = *((s8 *)(AV1_U8P(l0) + (8))); l4 = *((s32 *)(AV1_U8P(l0) + (48))); *((s32 *)AV1_U8P(((((s32)(l3) << 2)) + (l4)))) = a2; }

/* 0x002bdfe0 (72B) */
void av1_s6lf_002bdfe0_v_o0_uL(s32 a0, s32 a1, f32 f0) { s32 l0; u8 l1; s32 l2; s8 l3; s32 l4; l0 = *((s32 *)(AV1_U8P(((a0) + (((s32)(a1) << 2)))) + (240))); l1 = (AV1_U8P(l0))[8]; l2 = *((s32 *)(AV1_U8P(l0) + (52))); (AV1_U8P(l0))[8] = ((l1) + (1)); *(AV1_U8P(((l2) + (((s32)(((s32)(((l1) + (1))) << 24)) >> 24))))) = 2; l3 = *((s8 *)(AV1_U8P(l0) + (8))); l4 = *((s32 *)(AV1_U8P(l0) + (48))); *((f32 *)AV1_U8P(((((s32)(l3) << 2)) + (l4)))) = f0; }

/* 0x002be8c8 (36B) */
s32 av1_s6lf_002be8c8_cfg_s32_NuLR(s32 a0, s32 a1) { s32 l0; s16 l1; l0 = *((s32 *)(AV1_U8P(((a0) + (((s32)(a1) << 2)))) + (240))); if ((l0) != (0)) { l1 = *((s16 *)(AV1_U8P(l0) + (10))); return (s32)(l1); } return (s32)(0xffffU); }

/* 0x002bfd28 (44B) */
s32 av1_s6lf_002bfd28_cfg_s32_NuLR(u8 *a0, s32 a1) { u16 l0; s32 l1; l0 = *((u16 *)AV1_U8P(a0)); if ((((u32)(((u32)(a1) & 0xffU)) < (u32)(l0))) != (0)) { l1 = *((s32 *)(AV1_U8P(a0) + (12))); return ((l1) + (((((u32)(a1) & 0xffU)) * (224)))); } return 0; }

/* 0x002c1580 (48B) */
u32 av1_s6lf_002c1580_u32_o0_uI(u8 *a0) { return ((u32)(((s32)(((((f32)(*((u16 *)(AV1_U8P(a0) + (8)))))) * (10.000001f))))) & 0xffffU); }

/* 0x002c1660 (48B) */
u32 av1_s6lf_002c1660_u32_o0_uI(u8 *a0) { return ((u32)(((s32)(((((f32)(*((u16 *)AV1_U8P(a0))))) * (0.100000001f))))) & 0xffffU); }

/* 0x002c1858 (32B) */
void av1_s6lf_002c1858_v_o0_uI(u8 *a0, f32 f0) { *((u16 *)(AV1_U8P(a0) + (6))) = ((s32)(((f0) * (256.0f)))); }

/* 0x002c1878 (36B) */
void av1_s6lf_002c1878_v_o0_uI(u8 *a0, f32 f0) { *((u16 *)(AV1_U8P(a0) + (4))) = ((s32)(((f0) * (32767.0f)))); }

/* 0x002c1950 (68B) */
s32 av1_s6lf_002c1950_cfg_s32_NuIF(u8 *a0) { s32 p0; (void)p0; if ((a0) != (0)) { p0 = ((u32)(*((s32 *)(AV1_U8P(a0) + (8)))) & 0x2U); if ((((u32)(*((s32 *)(AV1_U8P(a0) + (8)))) & 0x2U)) != (0)) { if ((*((s16 *)(AV1_U8P(a0) + (2)))) > 0) { if ((*((s32 *)(AV1_U8P(a0) + (12)))) != (0)) { return 0; } } p0 = *((s16 *)(AV1_U8P(a0) + (2))); } } *((s32 *)(AV1_U8P(a0) + (12))) = *((s32 *)(AV1_U8P(a0) + (16))); return 1; }

/* 0x002c2848 (24B) */
s32 av1_s6lf_002c2848_cfg_s32_NuLR(u8 *a0) { s32 l0; if ((a0) != (0)) { l0 = *((s32 *)(AV1_U8P(a0) + (8))); return ((l0) == 0); } return 1; }

/* 0x002c2d00 (52B) */
s32 av1_s6lf_002c2d00_s32_o0_uI(u8 *a0, s32 a1) { return ((*((s32 *)(AV1_U8P(*((s32 *)AV1_U8P(*((s32 *)AV1_U8P(*((s32 *)AV1_U8P(((((a1) * (80))) + (*((s32 *)(AV1_U8P(a0) + (12)))))))))))) + (40)))) + (((*((s32 *)(AV1_U8P(*((s32 *)AV1_U8P(*((s32 *)AV1_U8P(*((s32 *)AV1_U8P(((((a1) * (80))) + (*((s32 *)(AV1_U8P(a0) + (12)))))))))))) + (44)))) * (*((s32 *)(AV1_U8P(*((s32 *)AV1_U8P(((((a1) * (80))) + (*((s32 *)(AV1_U8P(a0) + (12)))))))) + (4))))))); }

/* 0x002c3738 (44B) */
void av1_s6lf_002c3738_v_o2_uI(u8 *a0, s32 a1, s32 a2) { *((s32 *)(AV1_U8P(a0) + (8))) = a1; *((s32 *)(AV1_U8P(a0) + (16))) = 32; *((s32 *)(AV1_U8P(a0) + (20))) = -1; *((s32 *)AV1_U8P(a0)) = 0; *((s32 *)(AV1_U8P(a0) + (24))) = 0; *((s32 *)(AV1_U8P(a0) + (28))) = 0; *((s32 *)(AV1_U8P(a0) + (12))) = 0; *((s32 *)(AV1_U8P(a0) + (160))) = a2; }

/* 0x002c38b8 (32B) */
s32 av1_s6lf_002c38b8_cfg_s32_NuLF(u8 *a0, u8 *a1) { s32 l0; s32 l1; *((s32 *)(AV1_U8P(a1) + (8))) = 0; l0 = *((s32 *)(AV1_U8P(a0) + (4))); *((s32 *)(AV1_U8P(a1) + (12))) = l0; l1 = *((s32 *)(AV1_U8P(a0) + (4))); if ((l1) == (0)) {  } else { *((u8 **)(AV1_U8P(l1) + (8))) = AV1_U8P(a1); } *((u8 **)(AV1_U8P(a0) + (4))) = AV1_U8P(a1); return l1; }

/* 0x002c5a80 (16B) */
void av1_s6lf_002c5a80_v_o0_uI(u8 *a0, u8 *a1) { *((s32 *)(AV1_U8P(a1) + (32))) = *((s32 *)AV1_U8P(a0)); *((u8 **)(a0)) = AV1_U8P(a1); }

/* 0x002c5e70 (44B) */
u32 av1_s6lf_002c5e70_u32_o0_uL(u8 *a0) { s32 l0; l0 = *((s32 *)AV1_U8P(a0)); *((s32 *)AV1_U8P(a0)) = ((((l0) * (0x343fdU))) + (0x269ec3U)); return ((u32)(((u32)(((((l0) * (0x343fdU))) + (0x269ec3U))) >> 16)) & 0x7fffU); }

/* 0x002c6028 (28B) */
void * av1_s6lf_002c6028_p_o0_uI(u8 *a0) { *((s32 *)AV1_U8P(a0)) = 0; *((u8 **)(AV1_U8P(a0) + (4))) = AV1_U8P(av1_s6lf_g_004117a0_u8_a16_g0); *((s32 *)(AV1_U8P(a0) + (8))) = 0; return a0; }

/* 0x002c6338 (56B) */
s32 av1_s6lf_002c6338_cfg_s32_NuLF(u8 *a0, s32 a1) { s32 l0; s32 l1; s32 l2; l0 = *((s32 *)(AV1_U8P(a0) + (8))); if ((l0) != (0)) { if ((a1) >= 0) { l1 = *((s32 *)AV1_U8P(a0)); if ((((s32)(a1) < (s32)(l1))) != (0)) { l2 = *((s32 *)AV1_U8P(((((s32)(a1) << 3)) + (l0)))); return l2; } } } return 0; }

/* 0x002cdd80 (20B) */
void av1_s6lf_002cdd80_v_o3_uI(u8 *a0, s32 a1) { *((s32 *)AV1_U8P(a0)) = a1; *((u8 **)(AV1_U8P(a0) + (4))) = (u8 *)((AV1_U8P(a1) + (28))); (AV1_U8P(a0))[52] = 0; }

/* 0x002cf820 (16B) */
s32 av1_s6lf_002cf820_s32_o0_uI(s32 a0, Av1U128 a1, Av1U128 a2, u8 *a3, u8 *a4) { (void)a0; *((Av1U128 *)AV1_U8P(a3)) = a1; *((Av1U128 *)AV1_U8P(a4)) = a2; return 1; }

/* 0x002d4190 (24B) */
f32 av1_s6lf_002d4190_f_o0_uI(u8 *a0, s32 a1) { return *((f32 *)(AV1_U8P(((((a1) * (48))) + (*((s32 *)(AV1_U8P(a0) + (36)))))) + (36))); }

/* 0x002d7fd8 (36B) */
void * av1_s6lf_002d7fd8_p_o0_uI(u8 *a0) { *((u8 **)(AV1_U8P(a0) + (8))) = AV1_U8P(av1_s6lf_g_00413280_u8_a16_g0); *((s32 *)(AV1_U8P(a0) + (4))) = (s32)(0xbadbadU); *(AV1_U8P(a0)) = 0; return a0; }

/* 0x002d84d0 (24B) */
void * av1_s6lf_002d84d0_p_o0_uI(u8 *a0) { *(AV1_U8P(a0)) = 0; *((u8 **)(AV1_U8P(a0) + (4))) = AV1_U8P(av1_s6lf_g_00413478_u8_a16_g0); return a0; }

/* 0x002d8da8 (28B) */
s32 av1_s6lf_002d8da8_cfg_s32_NuLR(u8 *a0, s32 a1) { if ((((u32)(a1) < 0x2U)) == (0)) { return 11; } *((s32 *)(AV1_U8P(a0) + (12))) = a1; return 0; }

/* 0x002da0d8 (24B) */
void * av1_s6lf_002da0d8_p_o0_uI(u8 *a0, s32 a1) { *((s32 *)AV1_U8P(a0)) = a1; *((u8 **)(AV1_U8P(a0) + (4))) = AV1_U8P(av1_s6lf_g_00413378_u8_a16_g0); return a0; }

/* 0x002da998 (68B) */
void av1_s6lf_002da998_v_o2_uI(u8 *a0) { (AV1_U8P(a0))[3] = 0; (AV1_U8P(a0))[5] = 0; (AV1_U8P(a0))[7] = 0; (AV1_U8P(a0))[9] = 0; (AV1_U8P(a0))[27] = 0; (AV1_U8P(a0))[29] = 0; (AV1_U8P(a0))[31] = 0; (AV1_U8P(a0))[33] = 0; (AV1_U8P(a0))[11] = 0; (AV1_U8P(a0))[13] = 0; (AV1_U8P(a0))[15] = 0; (AV1_U8P(a0))[17] = 0; (AV1_U8P(a0))[21] = 0; (AV1_U8P(a0))[19] = 0; (AV1_U8P(a0))[25] = 0; (AV1_U8P(a0))[23] = 0; }

/* 0x002de840 (64B) */
void av1_s6lf_002de840_cfg_void_NuLF(u8 *a0, s32 a1) { s32 l0; u16 l1; s32 l2; s32 l3; u16 l4; if ((a1) != (0)) { l0 = *((s32 *)(AV1_U8P(a0) + (164))); l1 = *((u16 *)(AV1_U8P(l0) + (154))); *((u16 *)(AV1_U8P(l0) + (154))) = ((u32)(l1) | 0xfU); l2 = *((s32 *)(AV1_U8P(a0) + (164))); *((f32 *)(AV1_U8P(l2) + (164))) = 1.0f; return; } l3 = *((s32 *)(AV1_U8P(a0) + (164))); l4 = *((u16 *)(AV1_U8P(l3) + (154))); *((u16 *)(AV1_U8P(l3) + (154))) = ((u32)(l4) & 0xfff7U); }

/* 0x002ded58 (28B) */
void * av1_s6lf_002ded58_p_o0_uI(u8 *a0, s32 a1) { *((s32 *)(AV1_U8P(a0) + (4))) = a1; *((s32 *)AV1_U8P(a0)) = 0; *((u8 **)(AV1_U8P(a0) + (8))) = AV1_U8P(av1_s6lf_g_00414320_u8_a16_g0); return a0; }

/* 0x002df5d8 (36B) */
void * av1_s6lf_002df5d8_p_o0_uI(u8 *a0) { *((s32 *)AV1_U8P(a0)) = 0; *((u8 **)(AV1_U8P(a0) + (64))) = AV1_U8P(av1_s6lf_g_004142d8_u8_a16_g0); *((s32 *)(AV1_U8P(a0) + (4))) = 0; *((s32 *)(AV1_U8P(a0) + (8))) = 0; *((s32 *)(AV1_U8P(a0) + (12))) = 0; return a0; }

/* 0x002dfb48 (92B) */
s32 av1_s6lf_002dfb48_cfg_s32_NuLF(u8 *a0, u8 *a1) { s32 l0; s32 l1; s32 l2; s32 l3; s32 l4; s32 l5; u8 l6; u8 l7; s32 l8; l0 = *((s32 *)(AV1_U8P(a0) + (12))); if ((l0) != (0)) { if ((a1) != (0)) { l1 = *((s32 *)(AV1_U8P(a1) + (12))); if ((l1) != (0)) { l2 = *((s32 *)(AV1_U8P(l0) + (64))); l3 = *((s32 *)(AV1_U8P(l1) + (64))); l4 = *((s32 *)(AV1_U8P(l2) + (216))); l5 = *((s32 *)(AV1_U8P(l3) + (216))); l6 = (AV1_U8P(l4))[200]; l7 = (AV1_U8P(l5))[200]; if ((l6) == (l7)) { l8 = *((s32 *)AV1_U8P(a0)); *((s32 *)AV1_U8P(a1)) = l8; *((u8 **)(a0)) = AV1_U8P(a1); return 1; } } } } return 0; }

/* 0x002eeab8 (28B) */
s32 av1_s6lf_002eeab8_cfg_s32_NuLR(u8 *a0) { s32 l0; s32 l1; l0 = *((s32 *)(AV1_U8P(a0) + (476))); if ((l0) == (0)) { return 0; } l1 = *((s32 *)(AV1_U8P(l0) + (28))); return l1; }

/* 0x002ef968 (32B) */
s32 av1_s6lf_002ef968_cfg_s32_NuLF(u8 *a0) { s32 l0; s32 l1; s32 l2; l0 = *((s32 *)(AV1_U8P(a0) + (440))); l1 = *((s32 *)(AV1_U8P(a0) + (456))); l2 = *((s32 *)(AV1_U8P(l0) + (12))); if ((((u32)(l1) < (u32)(l2))) == (0)) {  } else { *((s32 *)(AV1_U8P(l0) + (12))) = l1; } return ((u32)(l1) < (u32)(l2)); }

/* 0x002eff30 (20B) */
s32 av1_s6lf_002eff30_s32_o0_uI(u8 *a0, s32 a1) { return *((s32 *)AV1_U8P(((((s32)(a1) << 2)) + (*((s32 *)(AV1_U8P(a0) + (444))))))); }

/* 0x002f4a28 (40B) */
void * av1_s6lf_002f4a28_p_o2_uI(u8 *a0) { *((u8 **)(AV1_U8P(a0) + (4))) = AV1_U8P(av1_s6lf_g_00413ed8_u8_a16_g0); *((s32 *)AV1_U8P(a0)) = 0; *((s32 *)(AV1_U8P(a0) + (12))) = 0; *((s32 *)(AV1_U8P(a0) + (8))) = 0; *((s32 *)(AV1_U8P(a0) + (16))) = 7; return a0; }

/* 0x002f5120 (60B) */
s32 av1_s6lf_002f5120_cfg_s32_NuLF(u8 *a0, s32 a1) { s32 l0; s32 l1; s32 l2; l0 = *((s32 *)(AV1_U8P(a0) + (12))); if ((l0) != (0)) { if ((a1) >= 0) { l1 = *((s32 *)AV1_U8P(a0)); if ((((s32)(a1) < (s32)(l1))) != (0)) { l2 = *((s32 *)AV1_U8P(((((a1) * (12))) + (l0)))); return l2; } } } return 0; }

/* 0x002f5610 (40B) */
void av1_s6lf_002f5610_cfg_void_NuLF(u8 *a0, s32 a1) { s32 l0; u16 l1; u16 l2; l0 = *((s32 *)(AV1_U8P(a0) + (164))); if ((a1) != (0)) { l1 = *((u16 *)(AV1_U8P(l0) + (2))); *((u16 *)(AV1_U8P(l0) + (2))) = ((u32)(l1) | 0x1U); return; } l2 = *((u16 *)(AV1_U8P(l0) + (2))); *((u16 *)(AV1_U8P(l0) + (2))) = ((u32)(l2) & 0xfffeU); }

/* 0x002f78f0 (24B) */
s32 av1_s6lf_002f78f0_cfg_s32_NuLF(u8 *a0) { u8 l0; s32 l1; s32 p2; l0 = (AV1_U8P(a0))[452]; p2 = 0; if ((l0) != (0)) { l1 = *((s32 *)(AV1_U8P(a0) + (440))); p2 = l1; } return p2; }

/* 0x002f7928 (8B) */
Av1U128 av1_s6lf_002f7928_q_o0_uI(u8 *a0) { return *((Av1U128 *)(AV1_U8P(a0) + (128))); }

/* 0x002f9460 (32B) */
Av1U128 av1_s6lf_002f9460_q_o2_uI(u8 *a0) { *((Av1U128 *)(AV1_U8P(a0) + (1024))) = ((Av1U128)0); *((Av1U128 *)(AV1_U8P(a0) + (976))) = ((Av1U128)0); *((Av1U128 *)(AV1_U8P(a0) + (992))) = ((Av1U128)0); *((Av1U128 *)(AV1_U8P(a0) + (1008))) = ((Av1U128)0); (AV1_U8P(a0))[1048] = 0; *((s32 *)(AV1_U8P(a0) + (1044))) = 0; return ((Av1U128)0); }

/* 0x002fdde8 (48B) */
void * av1_s6lf_002fdde8_p_o0_uI(u8 *a0) { *((s32 *)(AV1_U8P(a0) + (4))) = 0; *((u8 **)(a0)) = AV1_U8P(av1_s6lf_g_00414718_u8_a16_g0); *((s32 *)(AV1_U8P(a0) + (8))) = 0; *((s32 *)(AV1_U8P(a0) + (12))) = 0; *((s32 *)(AV1_U8P(a0) + (16))) = 0; *((s32 *)(AV1_U8P(a0) + (20))) = 0; *((s32 *)(AV1_U8P(a0) + (24))) = 0; (AV1_U8P(a0))[28] = 0; return a0; }

/* 0x002fe9c8 (24B) */
s32 av1_s6lf_002fe9c8_cfg_s32_NuLF(u8 *a0) { u8 l0; s32 l1; s32 p2; l0 = (AV1_U8P(a0))[8]; p2 = 0; if ((l0) != (0)) { l1 = *((s32 *)(AV1_U8P(a0) + (4))); p2 = l1; } return p2; }

/* 0x0030ba50 (36B) */
s32 av1_s6lf_0030ba50_cfg_s32_NuLR(u8 *a0) { s32 l0; s32 l1; l0 = *((s32 *)AV1_U8P(a0)); if ((l0) != (0)) { l1 = *((s32 *)AV1_U8P(l0)); *((s32 *)AV1_U8P(a0)) = ((l0) + (4)); return l1; } return (s32)(0x7fffffffU); }

/* 0x0030ba78 (36B) */
f32 av1_s6lf_0030ba78_cfg_f32_NuLR(u8 *a0) { s32 l0; f32 l1; f32 l2; l0 = *((s32 *)AV1_U8P(a0)); if ((l0) != (0)) { l2 = *((f32 *)AV1_U8P(l0)); *((s32 *)AV1_U8P(a0)) = ((l0) + (4)); return l2; } l1 = av1_s6lf_g_0042b190_f32_g0; return l1; }

/* 0x0030bee0 (8B) */
void av1_s6lf_0030bee0_v_o0_uI(u8 *a0, Av1U128 a1) { *((Av1U128 *)(AV1_U8P(a0) + (64))) = a1; }

/* 0x0030d1f8 (32B) */
s32 av1_s6lf_0030d1f8_cfg_s32_NuLR(u8 *a0) { u8 l0; u8 l1; l0 = (AV1_U8P(a0))[1312]; if ((l0) == (0)) { return 0; } l1 = (AV1_U8P(a0))[1302]; return ((l1) == 0); }

/* 0x0030d390 (52B) */
s32 av1_s6lf_0030d390_cfg_s32_NuLF(u8 *a0) { s32 l0; u8 l1; s32 l2; l0 = *((s32 *)(AV1_U8P(a0) + (612))); if ((l0) != (-1)) { return l0; } l1 = (AV1_U8P(a0))[646]; if ((l1) != (0)) { l2 = *((s32 *)(AV1_U8P(a0) + (1092))); return ((l2) != 0 ? (0) : (5)); } return 0; }

/* 0x0030f130 (8B) */
void av1_s6lf_0030f130_v_o0_uI(u8 *a0, Av1U128 a1) { *((Av1U128 *)(AV1_U8P(a0) + (1600))) = a1; }

/* 0x003247e8 (32B) */
void * av1_s6lf_003247e8_p_o0_uI(u8 *a0) { *((s32 *)(AV1_U8P(a0) + (4))) = 0; *((u8 **)(a0)) = AV1_U8P(av1_s6lf_g_004151a0_u8_a16_g0); *((s32 *)(AV1_U8P(a0) + (8))) = 0; *((s32 *)(AV1_U8P(a0) + (12))) = 0; return a0; }

/* 0x00324e20 (16B) */
void av1_s6lf_00324e20_v_o2_uI(u8 *a0) { (AV1_U8P(a0))[650] = 0; *((s32 *)(AV1_U8P(a0) + (540))) = 0; *((s32 *)(AV1_U8P(a0) + (544))) = 0; }

/* 0x0032b8e0 (20B) */
s32 av1_s6lf_0032b8e0_cfg_s32_NuLF(u8 *a0, s32 a1) { s32 l0; l0 = *((s32 *)(AV1_U8P(a0) + (980))); if ((l0) != (0)) {  } else { *((s32 *)(AV1_U8P(a0) + (980))) = a1; } return l0; }

/* 0x0032d7c8 (20B) */
s32 av1_s6lf_0032d7c8_cfg_s32_NuLF(u8 *a0) { u8 l0; l0 = (AV1_U8P(a0))[646]; if ((l0) == (0)) {  } else { (AV1_U8P(a0))[628] = 0; } return (s32)(l0); }

/* 0x0032ef30 (52B) */
s32 av1_s6lf_0032ef30_cfg_s32_NuLF(u8 *a0) { s32 l0; u8 l1; s32 l2; l0 = *((s32 *)(AV1_U8P(a0) + (612))); if ((l0) != (-1)) { return l0; } l1 = (AV1_U8P(a0))[646]; if ((l1) != (0)) { l2 = *((s32 *)(AV1_U8P(a0) + (1092))); return ((l2) != 0 ? (0) : (5)); } return 0; }

/* 0x0032f820 (24B) */
void av1_s6lf_0032f820_v_o0_uI(u8 *a0) { *((s32 *)(AV1_U8P(a0) + (352))) = (s32)(((u32)(*((s32 *)(AV1_U8P(a0) + (352)))) & (u32)(0xffffffU))); }

/* 0x00331a28 (80B) */
s32 av1_s6lf_00331a28_s32_o0_uI(u8 *a0, u8 *a1) { *((f32 *)AV1_U8P(a1)) = *((f32 *)AV1_U8P(a0)); *((f32 *)(AV1_U8P(a1) + (4))) = *((f32 *)(AV1_U8P(a0) + (12))); *((f32 *)(AV1_U8P(a1) + (8))) = *((f32 *)(AV1_U8P(a0) + (24))); *((f32 *)(AV1_U8P(a1) + (12))) = *((f32 *)(AV1_U8P(a0) + (4))); *((f32 *)(AV1_U8P(a1) + (16))) = *((f32 *)(AV1_U8P(a0) + (16))); *((f32 *)(AV1_U8P(a1) + (20))) = *((f32 *)(AV1_U8P(a0) + (28))); *((f32 *)(AV1_U8P(a1) + (24))) = *((f32 *)(AV1_U8P(a0) + (8))); *((f32 *)(AV1_U8P(a1) + (28))) = *((f32 *)(AV1_U8P(a0) + (20))); *((f32 *)(AV1_U8P(a1) + (32))) = *((f32 *)(AV1_U8P(a0) + (32))); return 1; }

/* 0x00333648 (28B) */
void av1_s6lf_00333648_v_o2_uI(u8 *a0) { *((f32 *)(AV1_U8P(a0) + (12))) = 1.0f; *((s32 *)(AV1_U8P(a0) + (4))) = 0; *((s32 *)(AV1_U8P(a0) + (8))) = 0; *((s32 *)AV1_U8P(a0)) = 0; }

/* 0x00334288 (72B) */
void * av1_s6lf_00334288_p_o2_uI(u8 *a0) { *((u8 **)(AV1_U8P(a0) + (44))) = AV1_U8P(av1_s6lf_g_004198b0_u8_a16_g0); *((s32 *)AV1_U8P(a0)) = 0; *((s32 *)(AV1_U8P(a0) + (4))) = 0; *((s32 *)(AV1_U8P(a0) + (8))) = 0; *((s32 *)(AV1_U8P(a0) + (12))) = 0; (AV1_U8P(a0))[18] = 0; (AV1_U8P(a0))[19] = 0; *((s32 *)(AV1_U8P(a0) + (20))) = 0; *((s32 *)(AV1_U8P(a0) + (24))) = 0; *((s32 *)(AV1_U8P(a0) + (32))) = 0; *((s32 *)(AV1_U8P(a0) + (36))) = 0; *((s32 *)(AV1_U8P(a0) + (40))) = 0; (AV1_U8P(a0))[16] = 4; return a0; }

/* 0x00334ea0 (16B) */
s32 av1_s6lf_00334ea0_sbit4(const u8 *a0) { s32 v = *(const u8 *)(a0 + (16)) & 0x2; return v != 0; }

/* 0x003350b8 (24B) */
void * av1_s6lf_003350b8_p_o0_uI(u8 *a0) { *((s32 *)AV1_U8P(a0)) = 0; *((u8 **)(AV1_U8P(a0) + (16440))) = AV1_U8P(av1_s6lf_g_00419770_u8_a16_g0); return a0; }

/* 0x00335b88 (12B) */
void av1_s6lf_00335b88_v_o1_uI(u8 *a0, s32 a1, s32 a2) { *((s32 *)(AV1_U8P(a0) + (2164))) = a1; *((s32 *)(AV1_U8P(a0) + (2160))) = a2; }

/* 0x00335ba0 (48B) */
s32 av1_s6lf_00335ba0_cfg_s32_NuLF(u8 *a0, s32 a1) { s32 l0; s32 l1; s32 l2; l0 = *((s32 *)(AV1_U8P(a0) + (2164))); *((s32 *)(AV1_U8P(a0) + (2168))) = a1; if ((((s32)(a1) < (s32)(l0))) == (0)) {  } else { *((s32 *)(AV1_U8P(a0) + (2168))) = l0; } l1 = *((s32 *)(AV1_U8P(a0) + (2168))); l2 = *((s32 *)(AV1_U8P(a0) + (2160))); if ((((s32)(l2) < (s32)(l1))) == (0)) {  } else { *((s32 *)(AV1_U8P(a0) + (2168))) = l2; } return ((s32)(l2) < (s32)(l1)); }

/* 0x003362c0 (24B) */
void av1_s6lf_003362c0_v_o1_uI(s32 a0, s32 a1, f32 f0, f32 f1) { *((f32 *)(AV1_U8P(((((a1) * (1408))) + (a0))) + (1824))) = f0; *((f32 *)(AV1_U8P(((((a1) * (1408))) + (a0))) + (1828))) = f1; }

/* 0x00336cf0 (20B) */
void av1_s6lf_00336cf0_cfg_void_NuLF(u8 *a0, s32 a1, s32 a2, s32 a3) { *((s32 *)(AV1_U8P(a0) + (156))) = a3; if ((a1) != (0)) { *((s32 *)(AV1_U8P(a0) + (184))) = a1; } *((s32 *)(AV1_U8P(a0) + (188))) = a2; }

/* 0x00336f88 (32B) */
void av1_s6lf_00336f88_cfg_void_NuLFD(u8 *a0) { s32 l0; s32 l1; l0 = *((s32 *)(AV1_U8P(a0) + (132))); *((s32 *)(AV1_U8P(a0) + (136))) = l0; if ((l0) != (0)) { l1 = *((s32 *)AV1_U8P(l0)); if ((l1) == (0)) {  } else { *((s32 *)(AV1_U8P(a0) + (132))) = l1; } } }

/* 0x00337260 (32B) */
s32 av1_s6lf_00337260_cfg_s32_NuLR(u8 *a0) { s32 l0; l0 = *((s32 *)(AV1_U8P(a0) + (20))); if ((l0) <= 0) { return 0; } *((s32 *)(AV1_U8P(a0) + (20))) = ((l0) + (-1)); return 1; }

/* 0x003392a8 (12B) */
void av1_s6lf_003392a8_v_o1_uI(u8 *a0, s32 a1, s32 a2) { *((s32 *)(AV1_U8P(a0) + (1164))) = a2; *((s32 *)(AV1_U8P(a0) + (1168))) = a1; }

/* 0x003392b8 (12B) */
void av1_s6lf_003392b8_v_o1_uI(u8 *a0, s32 a1, s32 a2) { *((s32 *)(AV1_U8P(a0) + (1172))) = a2; *((s32 *)(AV1_U8P(a0) + (1176))) = a1; }

/* 0x003392c8 (12B) */
void av1_s6lf_003392c8_v_o1_uI(u8 *a0, s32 a1, s32 a2) { *((s32 *)(AV1_U8P(a0) + (1180))) = a2; *((s32 *)(AV1_U8P(a0) + (1184))) = a1; }

/* 0x003392d8 (12B) */
void av1_s6lf_003392d8_v_o1_uI(u8 *a0, s32 a1, s32 a2) { *((s32 *)(AV1_U8P(a0) + (1188))) = a2; *((s32 *)(AV1_U8P(a0) + (1192))) = a1; }

/* 0x003392e8 (12B) */
void av1_s6lf_003392e8_v_o1_uI(u8 *a0, s32 a1, s32 a2) { *((s32 *)(AV1_U8P(a0) + (1196))) = a2; *((s32 *)(AV1_U8P(a0) + (1200))) = a1; }

/* 0x003392f8 (12B) */
void av1_s6lf_003392f8_v_o1_uI(u8 *a0, s32 a1, s32 a2) { *((s32 *)(AV1_U8P(a0) + (1204))) = a2; *((s32 *)(AV1_U8P(a0) + (1208))) = a1; }

/* 0x00339308 (12B) */
void av1_s6lf_00339308_v_o1_uI(u8 *a0, s32 a1, s32 a2) { *((s32 *)(AV1_U8P(a0) + (1212))) = a2; *((s32 *)(AV1_U8P(a0) + (1216))) = a1; }

/* 0x00339318 (12B) */
void av1_s6lf_00339318_v_o1_uI(u8 *a0, s32 a1, s32 a2) { *((s32 *)(AV1_U8P(a0) + (1220))) = a2; *((s32 *)(AV1_U8P(a0) + (1224))) = a1; }

/* 0x00339598 (36B) */
void * av1_s6lf_00339598_p_o0_uI(u8 *a0) { *((s32 *)AV1_U8P(a0)) = 0; *((u8 **)(AV1_U8P(a0) + (16))) = AV1_U8P(av1_s6lf_g_004180b0_u8_a16_g0); *((s32 *)(AV1_U8P(a0) + (4))) = 0; *((s32 *)(AV1_U8P(a0) + (8))) = 0; *((s32 *)(AV1_U8P(a0) + (12))) = 0; return a0; }

/* 0x0033b8c0 (16B) */
void av1_s6lf_0033b8c0_v_o0_uI(s32 a0) { *((s32 *)(AV1_U8P(((a0) + (0x8000U))) + (13112))) = 0; }

/* 0x0033bdf0 (16B) */
void av1_s6lf_0033bdf0_v_o0_uI(s32 a0, s32 a1) { *((s32 *)(AV1_U8P(((a0) + (0x8000U))) + (13048))) = a1; }

/* 0x0033bf08 (28B) */
void av1_s6lf_0033bf08_v_o2_uI(s32 a0, f32 f0, f32 f1, f32 f2, f32 f3) { *((f32 *)(AV1_U8P(((a0) + (0x8000U))) + (13004))) = f0; *((f32 *)(AV1_U8P(((a0) + (0x8000U))) + (13008))) = f1; *((f32 *)(AV1_U8P(((a0) + (0x8000U))) + (13012))) = f2; *((f32 *)(AV1_U8P(((a0) + (0x8000U))) + (13016))) = f3; }

/* 0x0033bf28 (28B) */
void av1_s6lf_0033bf28_v_o2_uI(s32 a0, f32 f0, f32 f1, f32 f2, f32 f3) { *((f32 *)(AV1_U8P(((a0) + (0x8000U))) + (13020))) = f0; *((f32 *)(AV1_U8P(((a0) + (0x8000U))) + (13024))) = f1; *((f32 *)(AV1_U8P(((a0) + (0x8000U))) + (13028))) = f2; *((f32 *)(AV1_U8P(((a0) + (0x8000U))) + (13032))) = f3; }

/* 0x0033bf60 (28B) */
void av1_s6lf_0033bf60_v_o2_uI(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4) { (AV1_U8P(((a0) + (0x8000U))))[13064] = a1; (AV1_U8P(((a0) + (0x8000U))))[13065] = a2; (AV1_U8P(((a0) + (0x8000U))))[13066] = a3; (AV1_U8P(((a0) + (0x8000U))))[13067] = a4; }

/* 0x0033bf80 (24B) */
void av1_s6lf_0033bf80_v_o2_uI(s32 a0, f32 f0, f32 f1, f32 f2) { *((f32 *)(AV1_U8P(((a0) + (0x8000U))) + (13068))) = f0; *((f32 *)(AV1_U8P(((a0) + (0x8000U))) + (13072))) = f1; *((f32 *)(AV1_U8P(((a0) + (0x8000U))) + (13080))) = f2; }

/* 0x0033bf98 (16B) */
void av1_s6lf_0033bf98_v_o0_uI(s32 a0, f32 f0) { *((f32 *)(AV1_U8P(((a0) + (0x8000U))) + (13076))) = f0; }

/* 0x0033bfa8 (16B) */
void av1_s6lf_0033bfa8_v_o0_uI(s32 a0, s32 a1) { *((s32 *)(AV1_U8P(((a0) + (0x8000U))) + (13084))) = a1; }

/* 0x0033c080 (28B) */
void av1_s6lf_0033c080_v_o2_uI(s32 a0, f32 f0, f32 f1, f32 f2, f32 f3) { *((f32 *)(AV1_U8P(((a0) + (0x8000U))) + (13088))) = f0; *((f32 *)(AV1_U8P(((a0) + (0x8000U))) + (13092))) = f1; *((f32 *)(AV1_U8P(((a0) + (0x8000U))) + (13096))) = f2; *((f32 *)(AV1_U8P(((a0) + (0x8000U))) + (13100))) = f3; }

/* 0x0033c310 (20B) */
void av1_s6lf_0033c310_v_o1_uI(s32 a0, s32 a1, s32 a2) { *((s32 *)(AV1_U8P(((a0) + (0x8000U))) + (13104))) = a1; *((s32 *)(AV1_U8P(((a0) + (0x8000U))) + (13108))) = a2; }

/* 0x0033c3e0 (36B) */
s32 av1_s6lf_0033c3e0_cfg_s32_NuLR(s32 a0) { s32 l0; s32 l1; l0 = *((s32 *)(AV1_U8P(((a0) + (0x8000U))) + (12996))); if ((l0) != (0)) { l1 = *((s32 *)(AV1_U8P(l0) + (20))); return l1; } return 0; }

/* 0x0033c408 (16B) */
void av1_s6lf_0033c408_v_o0_uI(s32 a0, s32 a1) { *((s32 *)(AV1_U8P(((a0) + (0x8000U))) + (12960))) = a1; }

/* 0x0033c428 (24B) */
s32 av1_s6lf_0033c428_s32_o0_uL(s32 a0) { s32 l0; l0 = *((s32 *)(AV1_U8P(((a0) + (0x8000U))) + (12964))); *((s32 *)(AV1_U8P(((a0) + (0x8000U))) + (12964))) = (-0x7fffffff - 1); return l0; }

/* 0x0033c500 (16B) */
void av1_s6lf_0033c500_v_o0_uI(s32 a0, s32 a1) { *((s32 *)(AV1_U8P(((a0) + (0x8000U))) + (13052))) = a1; }

/* 0x0033c510 (16B) */
void av1_s6lf_0033c510_v_o0_uI(s32 a0, f32 f0) { *((f32 *)(AV1_U8P(((a0) + (0x8000U))) + (13056))) = f0; }

/* 0x0033c838 (16B) */
void av1_s6lf_0033c838_v_o0_uI(s32 a0, s32 a1) { (AV1_U8P(((a0) + (0x8000U))))[13045] = a1; }

/* 0x0033c848 (16B) */
void av1_s6lf_0033c848_v_o0_uI(s32 a0, f32 f0) { *((f32 *)(AV1_U8P(((a0) + (0x8000U))) + (13060))) = f0; }

/* 0x00340248 (12B) */
void av1_s6lf_00340248_v_o1_uI(u8 *a0, f32 f0, f32 f1) { *((f32 *)(AV1_U8P(a0) + (36))) = f0; *((f32 *)(AV1_U8P(a0) + (40))) = f1; }

/* 0x00340258 (20B) */
void av1_s6lf_00340258_v_o0_uI(u8 *a0, u8 *a1, u8 *a2) { *((f32 *)AV1_U8P(a1)) = *((f32 *)(AV1_U8P(a0) + (36))); *((f32 *)AV1_U8P(a2)) = *((f32 *)(AV1_U8P(a0) + (40))); }

/* 0x003402e0 (12B) */
void av1_s6lf_003402e0_v_o1_uI(u8 *a0, f32 f0, f32 f1) { *((f32 *)(AV1_U8P(a0) + (60))) = f0; *((f32 *)(AV1_U8P(a0) + (64))) = f1; }

/* 0x003402f0 (12B) */
void av1_s6lf_003402f0_v_o1_uI(u8 *a0, f32 f0, f32 f1) { *((f32 *)(AV1_U8P(a0) + (68))) = f0; *((f32 *)(AV1_U8P(a0) + (72))) = f1; }

/* 0x00340300 (20B) */
void av1_s6lf_00340300_v_o0_uI(u8 *a0, u8 *a1, u8 *a2) { *((f32 *)AV1_U8P(a1)) = *((f32 *)(AV1_U8P(a0) + (68))); *((f32 *)AV1_U8P(a2)) = *((f32 *)(AV1_U8P(a0) + (72))); }

/* 0x00340318 (12B) */
void av1_s6lf_00340318_v_o1_uI(u8 *a0, f32 f0, f32 f1) { *((f32 *)(AV1_U8P(a0) + (52))) = f0; *((f32 *)(AV1_U8P(a0) + (56))) = f1; }

/* 0x003404c8 (20B) */
void av1_s6lf_003404c8_v_o2_uI(u8 *a0, f32 f0, f32 f1, f32 f2, f32 f3) { *((f32 *)(AV1_U8P(a0) + (80))) = f3; *((f32 *)(AV1_U8P(a0) + (84))) = f0; *((f32 *)(AV1_U8P(a0) + (88))) = f1; *((f32 *)(AV1_U8P(a0) + (92))) = f2; }

/* 0x00340618 (20B) */
void av1_s6lf_00340618_v_o2_uI(u8 *a0, f32 f0, f32 f1, f32 f2, f32 f3) { *((f32 *)(AV1_U8P(a0) + (96))) = f3; *((f32 *)(AV1_U8P(a0) + (100))) = f0; *((f32 *)(AV1_U8P(a0) + (104))) = f1; *((f32 *)(AV1_U8P(a0) + (108))) = f2; }

/* 0x00340970 (36B) */
void av1_s6lf_00340970_v_o3_uI(u8 *a0, f32 f0, f32 f1, f32 f2, f32 f3) { *((f32 *)(AV1_U8P(a0) + (136))) = f0; *((f32 *)(AV1_U8P(a0) + (140))) = f1; *((f32 *)(AV1_U8P(a0) + (168))) = f2; *((f32 *)(AV1_U8P(a0) + (172))) = f1; *((f32 *)(AV1_U8P(a0) + (200))) = f2; *((f32 *)(AV1_U8P(a0) + (204))) = f3; *((f32 *)(AV1_U8P(a0) + (232))) = f0; *((f32 *)(AV1_U8P(a0) + (236))) = f3; }

/* 0x00340f98 (12B) */
void av1_s6lf_00340f98_v_o1_uI(u8 *a0, s32 a1, s32 a2) { (AV1_U8P(a0))[282] = a1; (AV1_U8P(a0))[283] = a2; }

/* 0x00340fb0 (20B) */
void av1_s6lf_00340fb0_v_o2_uI(u8 *a0, s32 a1, s32 a2, s32 a3, s32 a4) { (AV1_U8P(a0))[280] = a1; (AV1_U8P(a0))[281] = a2; (AV1_U8P(a0))[282] = a3; (AV1_U8P(a0))[283] = a4; }

/* 0x00341910 (36B) */
void av1_s6lf_00341910_v_o2_uI(u8 *a0, f32 f0, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, f32 f7) { *((f32 *)(AV1_U8P(a0) + (240))) = f0; *((f32 *)(AV1_U8P(a0) + (244))) = f1; *((f32 *)(AV1_U8P(a0) + (248))) = f2; *((f32 *)(AV1_U8P(a0) + (252))) = f3; *((f32 *)(AV1_U8P(a0) + (256))) = f4; *((f32 *)(AV1_U8P(a0) + (260))) = f5; *((f32 *)(AV1_U8P(a0) + (264))) = f6; *((f32 *)(AV1_U8P(a0) + (268))) = f7; }

/* 0x00343008 (20B) */
s32 av1_s6lf_00343008_cfg_s32_NuLF(u8 *a0) { s32 l0; s32 l1; l0 = *((s32 *)(AV1_U8P(a0) + (5872))); if ((l0) == (0)) {  } else { *((s32 *)(AV1_U8P(a0) + (5876))) = l0; } l1 = *((s32 *)(AV1_U8P(a0) + (5876))); return l1; }

/* 0x00343398 (28B) */
void * av1_s6lf_00343398_p_o0_uI(u8 *a0) { *((s32 *)AV1_U8P(a0)) = 0; *((u8 **)(AV1_U8P(a0) + (8))) = AV1_U8P(av1_s6lf_g_00419698_u8_a16_g0); *((s32 *)(AV1_U8P(a0) + (4))) = 0; return a0; }

/* 0x003457c8 (24B) */
void av1_s6lf_003457c8_v_o0_uI(u8 *a0, f32 f0) { *((f32 *)(AV1_U8P(a0) + (452))) = ((f0) + (1.0f)); }

/* 0x00345820 (12B) */
void av1_s6lf_00345820_v_o1_uI(u8 *a0, f32 f0, f32 f1) { *((f32 *)(AV1_U8P(a0) + (472))) = f0; *((f32 *)(AV1_U8P(a0) + (476))) = f1; }

/* 0x00345830 (32B) */
void av1_s6lf_00345830_clamps(u8 *a0, s32 v) { if (v < 1) { v = 1; } if (v > 8) { v = 8; } *(s32 *)(a0 + (480)) = v; }

/* 0x00345ba8 (24B) */
void * av1_s6lf_00345ba8_p_o0_uI(u8 *a0) { *((s32 *)(AV1_U8P(a0) + (4))) = 0; *((u8 **)(AV1_U8P(a0) + (8))) = AV1_U8P(av1_s6lf_g_00416020_u8_a16_g0); return a0; }

/* 0x00348368 (16B) */
void av1_s6lf_00348368_v_o0_uI(s32 a0, s32 a1) { *((s32 *)(AV1_U8P(((a0) + (0x8000U))) + (13116))) = a1; }

/* 0x0034bde8 (44B) */
void * av1_s6lf_0034bde8_p_o0_uI(u8 *a0, s32 a1) { *((s32 *)AV1_U8P(a0)) = a1; *((u8 **)(AV1_U8P(a0) + (68))) = AV1_U8P(av1_s6lf_g_0041a3c0_u8_a16_g0); *((Av1U128 *)(AV1_U8P(a0) + (48))) = ((Av1U128)0); *((Av1U128 *)(AV1_U8P(a0) + (16))) = ((Av1U128)0); *((s32 *)(AV1_U8P(a0) + (32))) = 0; *((s32 *)(AV1_U8P(a0) + (64))) = 0; return a0; }

/* 0x0034c190 (32B) */
void * av1_s6lf_0034c190_p_o0_uI(u8 *a0, s32 a1) { *((s32 *)AV1_U8P(a0)) = a1; (AV1_U8P(a0))[4] = 0; *((u8 **)(AV1_U8P(a0) + (12))) = AV1_U8P(av1_s6lf_g_0041a3e0_u8_a16_g0); *((s32 *)(AV1_U8P(a0) + (8))) = 0; return a0; }

/* 0x0034c238 (24B) */
s32 av1_s6lf_0034c238_s32_o0_uI(u8 *a0, s32 a1) { return *((s32 *)(AV1_U8P(((((s32)(a1) << 4)) + (*((s32 *)(AV1_U8P(*((s32 *)(AV1_U8P(a0) + (8)))) + (20)))))) + (12))); }

/* 0x0034c3a8 (24B) */
f32 av1_s6lf_0034c3a8_f_o0_uI(u8 *a0) { return ((f32)((AV1_U8P(a0))[16])); }

/* 0x0034f9e0 (68B) */
void * av1_s6lf_0034f9e0_p_o3_uI(u8 *a0, u8 *a1, s32 a2) { *(AV1_U8P(a0)) = 0; (AV1_U8P(a0))[1] = 0; *((f32 *)(AV1_U8P(a0) + (4))) = 1.0f; *((s32 *)(AV1_U8P(a0) + (8))) = 0; *((s32 *)(AV1_U8P(a0) + (12))) = 0; *((s32 *)(AV1_U8P(a0) + (16))) = *((s32 *)(AV1_U8P(a1) + (12))); (AV1_U8P(a0))[20] = 0; (AV1_U8P(a0))[21] = 1; *((u8 **)(AV1_U8P(a0) + (24))) = AV1_U8P(a1); *((s32 *)(AV1_U8P(a0) + (28))) = 0; *((s32 *)(AV1_U8P(a0) + (32))) = a2; return a0; }

/* 0x00350030 (20B) */
void av1_s6lf_00350030_v_o2_uI(u8 *a0, s32 a1, s32 a2) { *((s32 *)(AV1_U8P(a0) + (112))) = 1; *((s32 *)(AV1_U8P(a0) + (152))) = a1; *((s32 *)(AV1_U8P(a0) + (176))) = a2; }

/* 0x00350a48 (32B) */
s32 av1_s6lf_00350a48_cfg_s32_NuLR(u8 *a0) { s32 l0; l0 = *((s32 *)(AV1_U8P(a0) + (40))); if ((l0) != (0)) { return 0; } *((s32 *)(AV1_U8P(a0) + (40))) = 1; return 1; }

/* 0x003523d8 (20B) */
void av1_s6lf_003523d8_v_o0_uL(s32 a0, u8 *a1) { s32 l0; s32 l1; (void)a0; l0 = *((s32 *)(AV1_U8P(a1) + (16))); l1 = *((s32 *)(AV1_U8P(a1) + (20))); *((s32 *)(AV1_U8P(a1) + (20))) = l0; *((s32 *)(AV1_U8P(a1) + (16))) = l1; }

/* 0x003523f0 (24B) */
s32 av1_s6lf_003523f0_s32_o0_uI(s32 a0) { return *((s32 *)AV1_U8P((AV1_U8P(av1_s6lf_g_003e72d8_u8_a16_g0) + (((s32)(a0) << 2))))); }

/* 0x00352ae0 (12B) */
void av1_s6lf_00352ae0_v_o0_uI(u8 *a0, Av1U128 a1) { *((Av1U128 *)(AV1_U8P(a0) + (96))) = a1; *((s32 *)(AV1_U8P(a0) + (128))) = 0; }

/* 0x00352b58 (12B) */
void av1_s6lf_00352b58_v_o1_uI(u8 *a0) { *((s32 *)(AV1_U8P(a0) + (128))) = 0; *((s32 *)(AV1_U8P(a0) + (132))) = 0; }

/* 0x00352b68 (8B) */
Av1U128 av1_s6lf_00352b68_q_o0_uI(u8 *a0) { return *((Av1U128 *)(AV1_U8P(a0) + (144))); }

/* 0x00353678 (32B) */
u32 av1_s6lf_00353678_cfg_u32_NuLR(u8 *a0) { u8 l0; s32 l1; l0 = (AV1_U8P(a0))[13]; if ((l0) != (0)) { l1 = *((s32 *)(AV1_U8P(a0) + (20))); return (u32)(l1); } return (u32)(0xffffffffU); }

/* 0x00355688 (12B) */
void * av1_s6lf_00355688_p_o0_uI(u8 *a0, s32 a1) { *((s32 *)AV1_U8P(a0)) = a1; return a0; }

/* 0x00355f58 (36B) */
void av1_s6lf_00355f58_cfg_void_NuIF(u8 *a0, s32 a1, s32 a2) { if ((a2) != (0)) { *((s32 *)AV1_U8P(a0)) = (s32)(((u32)(*((s32 *)AV1_U8P(a0))) | (u32)(a1))); return; } *((s32 *)AV1_U8P(a0)) = (s32)(((u32)(*((s32 *)AV1_U8P(a0))) & (u32)((~(u32)(a1))))); }

/* 0x003644b8 (32B) */
void av1_s6lf_003644b8_cfg_void_NuLF(u8 *a0, s32 a1) { s32 l0; if ((a1) == (2)) { *((s32 *)(AV1_U8P(a0) + (20))) = -1; return; } l0 = *((s32 *)(AV1_U8P(a0) + (12))); *((s32 *)(AV1_U8P(a0) + (20))) = l0; }

/* 0x003644d8 (52B) */
s32 av1_s6lf_003644d8_cfg_s32_NuLR(u8 *a0) { s32 l0; s32 l1; s32 l2; l0 = *((s32 *)(AV1_U8P(a0) + (20))); l1 = *((s32 *)(AV1_U8P(a0) + (12))); *((s32 *)(AV1_U8P(a0) + (20))) = ((l0) + (1)); if ((((s32)(((l0) + (1))) < (s32)(l1))) != (0)) { l2 = *((s32 *)(AV1_U8P(a0) + (8))); return ((l2) + (((((l0) + (1))) * (92)))); } return 0; }

/* 0x00364a78 (32B) */
void * av1_s6lf_00364a78_p_o3_uI(u8 *a0, s32 a1, Av1U128 a2, f32 f0) { *((s32 *)AV1_U8P(a0)) = a1; *((u8 **)(AV1_U8P(a0) + (4))) = AV1_U8P(av1_s6lf_g_0041cf10_u8_a16_g0); *((Av1U128 *)(AV1_U8P(a0) + (16))) = a2; *((f32 *)(AV1_U8P(a0) + (32))) = f0; return a0; }

/* 0x00366140 (84B) */
void * av1_s6lf_00366140_p_o0_uL(u8 *a0, u8 *a1, s32 a2, s32 a3) { f32 l0; f32 l1; f32 l2; l0 = *((f32 *)(AV1_U8P(a1) + (16))); l1 = *((f32 *)AV1_U8P(a1)); l2 = *((f32 *)(AV1_U8P(a1) + (4))); *((f32 *)AV1_U8P(a0)) = ((l1) + (((((f32)(a2))) * (l0)))); *((f32 *)(AV1_U8P(a0) + (4))) = ((l2) + (((((f32)(a3))) * (l0)))); *((f32 *)(AV1_U8P(a0) + (8))) = ((((l1) + (((((f32)(a2))) * (l0))))) + (l0)); *((f32 *)(AV1_U8P(a0) + (12))) = ((((l2) + (((((f32)(a3))) * (l0))))) + (l0)); return a0; }

