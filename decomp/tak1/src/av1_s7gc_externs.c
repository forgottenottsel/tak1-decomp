#include "ps2_types.h"

/* Host extern shims for Tak 1 Sprint 7 GameCore & Cutscene units (av1_s7gc_*). */

typedef struct {
    u32 f0;
    u32 f4;
    u8 pad8[0xd];
    u8 f15;
    u8 pad16[16];
} Av1S7Gc00434930;

typedef struct {
    u32 lo;
    u32 hi;
} Av1S7ExtU64Pair;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
} Av1S7Ext4095A0;

typedef struct {
    u8 c[8];
} Av1S7ExtStr8;

typedef struct {
    u32 f0;
    u8 f4;
} Av1S7ExtG421AE0;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
} Av1S7ExtG421AE8;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    s32 f10;
    u32 f14;
    u32 f18;
} Av1S7Ext3DED38;

Av1S7Ext3DED38 av1_s7gc_ro_003ded38[0x36] = { { 0U, 0U, 0U, 0U, 0, 0U, 0U } };
u8 av1_s7gc_ro_00151de8[4] = { 0U };
u8 av1_s7gc_ro_003f01f8[4] = { 0U };
u8 av1_s7gc_ro_003f3a58[4] = { 0U };
u8 av1_s7gc_ro_003f3a70[4] = { 0U };
u8 av1_s7gc_ro_00400a50[4] = { 0U };
u8 av1_s7gc_ro_00400b18[4] = { 0U };
u8 av1_s7gc_ro_00400b38[4] = { 0U };
u8 av1_s7gc_ro_00400be0[4] = { 0U };
u8 av1_s7gc_g_003ff5b0[4] = { 0U };
u8 av1_s7gc_g_00404ca8[4] = { 0U };
u8 av1_s7gc_g_00405860[4] = { 0U };
u8 av1_s7gc_g_00420f48[4] = { 0U };
u8 av1_s7gc_g_00420f58[4] = { 0U };
u8 *av1_s7gc_g_00421628 = NULL;
Av1S7ExtG421AE0 av1_s7gc_g_00421ae0 = { 0U, 0U };
Av1S7ExtG421AE8 av1_s7gc_g_00421ae8 = { 0U, 0U, 0U };
u8 av1_s7gc_g_00421c18[4] = { 0U };
u8 *av1_s7gc_g_00421f38 = NULL;
u8 av1_s7gc_g_00422ef8[4] = { 0U };
u8 av1_s7gc_g_00422fa0[4] = { 0U };
u8 av1_s7gc_g_00423130[4] = { 0U };
u8 av1_s7gc_g_00423150[4] = { 0U };
u8 av1_s7gc_g_00423160[4] = { 0U };
u8 *av1_s7gc_g_00429030 = NULL;
u8 *av1_s7gc_g_0042a8f8 = NULL;
u8 *av1_s7gc_g_0042a8fc = NULL;
u8 *av1_s7gc_g_0042ad84 = NULL;
u8 *av1_s7gc_g_0042b988 = NULL;
u8 *av1_s7gc_g_0045ec88[4] = { NULL };
s32 av1_s7gc_gp_00420b00 = 0;
u32 av1_s7gc_g_0042c820 = 0U;
u32 av1_s7gc_g_0042c824 = 0U;
u32 av1_s7gc_g_0042c8a0 = 0U;
u32 av1_s7gc_g_0042c8a4 = 0U;
u32 av1_s7gc_g_0042c990 = 0U;
u32 av1_s7gc_g_0042c994 = 0U;
u8 av1_s7gc_g_0042cf10[4] = { 0U };
u32 av1_s7gc_g_00434934 = 0U;
u8 av1_s7gc_g_00444350[4] = { 0U };
u8 av1_s7gc_g_00400e28[4] = { 0U };
u8 av1_s7gc_g_00400ee8[4] = { 0U };
u8 av1_s7gc_g_00414798[4] = { 0U };
u8 av1_s7gc_g_00414858[4] = { 0U };
Av1S7ExtU64Pair av1_s7gc_g_00420f80 = { 0U, 0U };
Av1S7ExtU64Pair av1_s7gc_g_00420f88 = { 0U, 0U };
Av1S7ExtStr8 av1_s7gc_g_00422160 = { { 0U } };
u8 av1_s7gc_g_00422168[8] = { 0U };
u32 av1_s7gc_g_0042c670 = 0U;
u8 *av1_s7gc_g_00440f64 = NULL;
Av1S7Ext4095A0 av1_s7gc_ro_004095a0[250] = { { 0U, 0U, 0U, 0U, 0U } };
u8 av1_s7gc_ro_003ff940[4] = { 0U };
u8 av1_s7gc_ro_003ff960[4] = { 0U };
u8 av1_s7gc_ro_003ffa08[4] = { 0U };
u8 *av1_s7gc_gp_00421628 = NULL;
u8 *av1_s7gc_gp_00421be8 = NULL;
u8 *av1_s7gc_gp_00421f38 = NULL;
u8 *av1_s7gc_gp_0042ad84 = NULL;
Av1S7Gc00434930 av1_s7gc_g_00434930 = { 0U, 0U, { 0 }, 0U, { 0 } };

void *av1_s7gc_c_00107fd8_pp(void *a0) { (void)a0; return NULL; }
void av1_s7gc_c_001080e0_vp(void *a0) { (void)a0; }
s32 av1_s7gc_c_0010b390_piii(void *a0, s32 a1, s32 a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; return 0; }
s32 av1_s7gc_c_0010cc10_i0(void) { return 0; }
void *av1_s7gc_c_0010fad8_ppu(void *a0, u32 a1) { (void)a0; (void)a1; return NULL; }
void av1_s7gc_c_0011a348_vp(void *a0) { (void)a0; }
void av1_s7gc_c_0011c640_vp(void *a0) { (void)a0; }
void av1_s7gc_c_001228b8_p(void *a0) { (void)a0; }
void av1_s7gc_c_00122938_p(void *a0) { (void)a0; }
void av1_s7gc_c_00122ed8_vi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s7gc_c_00122ee0_vi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s7gc_c_00122ee8_viii(void *a0, s32 a1, s32 a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
void av1_s7gc_c_001237a0_vpppuu(void *a0, void *a1, void *a2, u32 a3, u32 a4) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4;
}
void av1_s7gc_c_0012ce48_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s7gc_c_0012da80_vi(s32 a0) { (void)a0; }
void av1_s7gc_c_0012f4d0_vp(void *a0) { (void)a0; }
void av1_s7gc_c_00138ac0_v0(void) { }
void *av1_s7gc_c_00139320_p0(void) { return NULL; }
void av1_s7gc_c_0013d4c8_v0(void) { }
s32 av1_s7gc_c_0013fed0_i(void *a0) { (void)a0; return 0; }
void av1_s7gc_c_0013fed8_vp(void *a0) { (void)a0; }
void av1_s7gc_c_00140518_vp(void *a0) { (void)a0; }
u32 av1_s7gc_c_001404b0_up(void *a0) { (void)a0; return 0U; }
void av1_s7gc_c_001404b8_vp(void *a0) { (void)a0; }
s32 av1_s7gc_c_00140578_ip(void *a0) { (void)a0; return 0; }
s32 av1_s7gc_c_00140670_ipu(void *a0, u32 a1) { (void)a0; (void)a1; return 0; }
s32 av1_s7gc_c_00140670_ips(void *a0, s32 a1) { (void)a0; (void)a1; return 0; }
void av1_s7gc_c_00140670_vpi(void *a0, u32 a1) { (void)a0; (void)a1; }
void av1_s7gc_c_00140840_vpi(void *a0, u32 a1) { (void)a0; (void)a1; }
void av1_s7gc_c_00140a80_vp(void *a0) { (void)a0; }
void av1_s7gc_c_00141180_vp(void *a0) { (void)a0; }
s32 av1_s7gc_c_00141438_ip(void *a0) { (void)a0; return 0; }
s32 av1_s7gc_c_001415f8_ippp(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; return 0; }
s32 av1_s7gc_c_001415f8_ipuu(void *a0, u32 a1, u32 a2) { (void)a0; (void)a1; (void)a2; return 0; }
s32 av1_s7gc_c_00141638_ipuu(void *a0, u32 a1, u32 a2) { (void)a0; (void)a1; (void)a2; return 0; }
s32 av1_s7gc_c_00141678_ip(void *a0) { (void)a0; return 0; }
s32 av1_s7gc_c_00141878_ip(void *a0) { (void)a0; return 0; }
void av1_s7gc_c_00141998_vi(s32 a0) { (void)a0; }
u32 av1_s7gc_c_00141e38_up(void *a0) { (void)a0; return 0U; }
u32 av1_s7gc_c_00141ef0_up(void *a0) { (void)a0; return 0U; }
void av1_s7gc_c_001429a0_vp(void *a0) { (void)a0; }
void av1_s7gc_c_00142a48_vpu(void *a0, u32 a1) { (void)a0; (void)a1; }
void av1_s7gc_c_00143360_vps(void *a0, s32 a1) { (void)a0; (void)a1; }
s32 av1_s7gc_c_001438d0_i(void *a0) { (void)a0; return 0; }
void av1_s7gc_c_00143928_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
s32 av1_s7gc_c_00143df0_ipi(void *a0, s32 a1) { (void)a0; (void)a1; return 0; }
void *av1_s7gc_c_00144710_pp(void *a0) { (void)a0; return NULL; }
void *av1_s7gc_c_0014b808_pp(void *a0) { (void)a0; return NULL; }
void av1_s7gc_c_0014c2c8_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s7gc_c_0014f450_p(void *a0) { (void)a0; }
void av1_s7gc_c_0014f6d8_vp(void *a0) { (void)a0; }
void av1_s7gc_c_001515b0_vp(void *a0) { (void)a0; }
void *av1_s7gc_c_00151640_ppu(void *a0, u32 a1) { (void)a0; (void)a1; return NULL; }
void *av1_s7gc_c_0014fbf8_vp(void *a0) { (void)a0; return NULL; }
void *av1_s7gc_c_0014fc30_vp(void *a0) { (void)a0; return NULL; }
void av1_s7gc_c_00151530_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void *av1_s7gc_c_00151690_ppi(void *a0, s32 a1) { (void)a0; (void)a1; return NULL; }
void av1_s7gc_c_00151730_vp(void *a0) { (void)a0; }
u32 av1_s7gc_c_001517a8_p(void *a0) { (void)a0; return 0U; }
u32 av1_s7gc_c_00151828_pi(void *a0) { (void)a0; return 0U; }
u32 av1_s7gc_c_00151828_pip(void *a0, void *a1) { (void)a0; (void)a1; return 0U; }
u32 av1_s7gc_c_00151868_pi(void *a0, s32 a1) { (void)a0; (void)a1; return 0U; }
void *av1_s7gc_c_00151cc8_p0(void) { return NULL; }
void *av1_s7gc_c_00151d68_pp(void *a0, void *a1) { (void)a0; (void)a1; return NULL; }
void av1_s7gc_c_00151db0_vp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s7gc_c_001b93c0_pi(void *a0, s32 a1) { (void)a0; (void)a1; }
s32 av1_s7gc_c_001b9440_ip(void *a0) { (void)a0; return 0; }
void av1_s7gc_c_001c21a8_pi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s7gc_c_001c42c8_vi(s32 a0) { (void)a0; }
void av1_s7gc_c_001e5fb0_vi(s32 a0) { (void)a0; }
void av1_s7gc_c_0020d418_vpii(void *a0, s32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s7gc_c_002174f0_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s7gc_c_0021d098_vp(void *a0) { (void)a0; }
void *av1_s7gc_c_0021d158_pi(s32 a0) { (void)a0; return NULL; }
void *av1_s7gc_c_0021d208_pi(s32 a0) { (void)a0; return NULL; }
void av1_s7gc_c_0021d2b8_vp(void *a0) { (void)a0; }
void av1_s7gc_c_0021d348_vp(void *a0) { (void)a0; }
void av1_s7gc_c_00254bf8_v8i(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7;
}
void av1_s7gc_c_00254cf8_v0(void) { }
s32 av1_s7gc_c_002878b0_ipui(void *a0, u32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; return 0; }
void av1_s7gc_c_002884e8_v0(void) { }
void av1_s7gc_c_002889f0_vpppiiii(void *a0, void *a1, void *a2, s32 a3, s32 a4, s32 a5, s32 a6) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
}
void *av1_s7gc_c_0028e020_ppi(void *a0, s32 a1) { (void)a0; (void)a1; return NULL; }
void *av1_s7gc_c_00298c70_pup(u32 a0, void *a1) { (void)a0; (void)a1; return NULL; }
void av1_s7gc_c_002aa0b8_vp(void *a0) { (void)a0; }
void av1_s7gc_c_002bdf98_ppi(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s7gc_c_002bdfe0_ppf(void *a0, void *a1, f32 a2) { (void)a0; (void)a1; (void)a2; }
s32 av1_s7gc_c_002be098_i0(void) { return 0; }
s32 av1_s7gc_c_002be098_ipp(void *a0, void *a1) { (void)a0; (void)a1; return 0; }
void *av1_s7gc_c_002be098_pp(void *a0, void *a1) { (void)a0; (void)a1; return NULL; }
void av1_s7gc_c_002c3688_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
s32 *av1_s7gc_c_002c4808_pppii(void *a0, s32 a1, s32 a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; return NULL; }
s32 av1_s7gc_c_002c4db0_ippi(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; return 0; }
u32 av1_s7gc_c_002c72c8_iuu(s32 a0, u32 a1) { (void)a0; (void)a1; return 0U; }
void av1_s7gc_c_002cdd80_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s7gc_c_002c7398_vu(u32 a0) { (void)a0; }
void av1_s7gc_c_002df280_vp(void *a0) { (void)a0; }
void av1_s7gc_c_002ee030_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s7gc_c_002ee298_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
s32 av1_s7gc_c_002fb5b8_i0(void) { return 0; }
void av1_s7gc_c_002fbaa8_vpu(void *a0, u32 a1) { (void)a0; (void)a1; }
s32 av1_s7gc_c_001847c0_ip(void *a0) { (void)a0; return 0; }
void av1_s7gc_c_0020d3f0_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s7gc_c_0020d410_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s7gc_c_00267cf8_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
u32 av1_s7gc_c_0028e0b0_u0(void) { return 0U; }
u32 av1_s7gc_c_002c7210_upuuu(u32 a0, u32 a1, u32 a2, u32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; return 0U; }
void av1_s7gc_c_0030ba78_vppp(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
s8 *av1_s7gc_c_0030baa0_pppp(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; return NULL; }
void *av1_s7gc_c_0030bb68_pp(void *a0) { (void)a0; return NULL; }
void av1_s7gc_c_0030d298_v0(void) { }
void av1_s7gc_c_0030d8d0_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s7gc_c_00324cb8_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s7gc_c_0033aaa8_fpi(f32 a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s7gc_c_0033b0f8_fpi(f32 a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s7gc_c_0033b310_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
s32 av1_s7gc_c_0033b3e0_ip(void *a0) { (void)a0; return 0; }
void av1_s7gc_c_003355d8_vp(void *a0) { (void)a0; }
void *av1_s7gc_c_00336790_pp(void *a0) { (void)a0; return NULL; }
void av1_s7gc_c_00339a40_vp(void *a0) { (void)a0; }
void av1_s7gc_c_0033b5d0_vp(void *a0) { (void)a0; }
void *av1_s7gc_c_0033b5d0_pp(void *a0) { (void)a0; return NULL; }
void av1_s7gc_c_0033bc00_vppi(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s7gc_c_0033bd40_vp(void *a0) { (void)a0; }
void av1_s7gc_c_0033bfb8_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
s32 av1_s7gc_c_0033c3e0_ip(void *a0) { (void)a0; return 0; }
void av1_s7gc_c_0033c630_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s7gc_c_0033d468_vp(void *a0) { (void)a0; }
void av1_s7gc_c_0033d9c0_vp(void *a0) { (void)a0; }
void av1_s7gc_c_0033f410_vp(void *a0) { (void)a0; }
void av1_s7gc_c_0033f5a8_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s7gc_c_00340200_vpiiii(void *a0, s32 a1, s32 a2, s32 a3, s32 a4) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; }
void av1_s7gc_c_00343a58_vp(void *a0) { (void)a0; }
void av1_s7gc_c_00343d20_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s7gc_c_0034ab30_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s7gc_c_0034b260_vppi(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s7gc_c_003636e8_v0(void) { }
void av1_s7gc_c_00380c84_vppi(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s7gc_c_00380d34_vppi(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s7gc_c_00380e38_vpii(void *a0, s32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s7gc_c_00380ef8_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s7gc_c_003836b8_vpiip(void *a0, s32 a1, s32 a2, void *a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
s32 av1_s7gc_c_00385298_ipp(const void *a0, const void *a1) { (void)a0; (void)a1; return 0; }
