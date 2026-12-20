#include "ps2_types.h"

/* Host extern shims for Tak 1 Sprint 7.2 GameCore & Cutscene units (av1_s72gc_*). */

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
    u32 fc;
    s32 f10;
    u32 f14;
    u32 f18;
} Av1S72Gc3DED38;

typedef struct {
    const void *name;
    void (*fn)(void);
} Av1S72Gc3E2310;

typedef struct {
    u32 f0;
    s32 f4;
    s32 f8;
    u8 padc[4];
    s16 f10;
    s16 pad12;
} Av1S72Gc00434930;

typedef struct {
    u32 f0;
    u32 pad[4];
} Av1S72GcLuiU32;

Av1S72Gc3DED38 av1_s72gc_ro_003ded38[0x36] = { { 0U, 0U, 0U, 0U, 0, 0U, 0U } };
Av1S72Gc3E2310 av1_s72gc_ro_003e2310[8] = { { NULL, NULL } };
u8 av1_s72gc_ro_003efe70[4] = { 0U };
u8 av1_s72gc_ro_003f0ed0[4] = { 0U };
u8 av1_s72gc_ro_00401078[4] = { 0U };
u8 av1_s72gc_ro_00406090[4] = { 0U };
u8 av1_s72gc_ro_00407b38[4] = { 0U };
u8 av1_s72gc_ro_00408c80[4] = { 0U };
u8 av1_s72gc_ro_00408ee8[4] = { 0U };
u8 av1_s72gc_ro_00413518[4] = { 0U };
u8 av1_s72gc_ro_00420c78[4] = { 0U };
u8 av1_s72gc_ro_00420c88[4] = { 0U };
u8 av1_s72gc_ro_00421050[4] = { 0U };
u8 av1_s72gc_ro_00421b50[4] = { 0U };
u8 av1_s72gc_ro_00422788[4] = { 0U };

u8 *av1_s72gc_gp_00421628 = NULL;
u8 av1_s72gc_gp_00421634 = 0U;
u8 av1_s72gc_gp_00421635 = 0U;
u8 *av1_s72gc_gp_00421f38 = NULL;
u8 *av1_s72gc_g_00421f38 = NULL;
Av1S72GcLuiU32 av1_s72gc_lui_004345a0 = { 0U, { 0U } };
Av1S72GcLuiU32 av1_s72gc_lui_00434934 = { 0U, { 0U } };
Av1S72Gc00434930 av1_s72gc_g_00434930 = { 0U, 0, 0, { 0U }, 0, 0 };
u32 av1_s72gc_g_00434934 = 0U;

s32 av1_s72gc_c_0010b390_piii(void *a0, s32 a1, s32 a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; return 0; }
void av1_s72gc_c_0010bab8_vpu(void *a0, u32 a1) { (void)a0; (void)a1; }
void av1_s72gc_c_0010d008_vpp(void *a0, u8 *a1) { (void)a0; (void)a1; }
void av1_s72gc_c_00114230_vpu(void *a0, u32 a1) { (void)a0; (void)a1; }
s32 av1_s72gc_c_00121418_ip(void *a0) { (void)a0; return 0; }
void av1_s72gc_c_00123248_vpu(void *a0, u32 a1) { (void)a0; (void)a1; }
void av1_s72gc_c_00123278_vp(void *a0) { (void)a0; }
void av1_s72gc_c_00123920_vppp(void *a0, const void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
void av1_s72gc_c_00123fa0_vpu(void *a0, u32 a1) { (void)a0; (void)a1; }
void av1_s72gc_c_001242c0_vpu(void *a0, u32 a1) { (void)a0; (void)a1; }
void av1_s72gc_c_00138808_vpuu(void *a0, u32 a1, u32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s72gc_c_0013d530_vpu(void *a0, u32 a1) { (void)a0; (void)a1; }
void av1_s72gc_c_0013dc50_vpu(void *a0, u32 a1) { (void)a0; (void)a1; }
void av1_s72gc_c_00140410_vp(void *a0) { (void)a0; }
u32 av1_s72gc_c_001404b0_up(void *a0) { (void)a0; return 0U; }
void av1_s72gc_c_00140518_vp(void *a0) { (void)a0; }
void av1_s72gc_c_001408c0_vpu(void *a0, u32 a1) { (void)a0; (void)a1; }
s32 av1_s72gc_c_00141438_ip(void *a0) { (void)a0; return 0; }
s32 av1_s72gc_c_00141678_ip(void *a0) { (void)a0; return 0; }
s32 av1_s72gc_c_00141878_ip(void *a0) { (void)a0; return 0; }
void av1_s72gc_c_00143928_vps(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s72gc_c_0014f968_vp(void *a0) { (void)a0; }
void av1_s72gc_c_001bea38_vpf(void *a0, f32 f1) { (void)a0; (void)f1; }
void av1_s72gc_c_001c34d0_vp(void *a0) { (void)a0; }
void av1_s72gc_c_0021d2b8_vp(void *a0) { (void)a0; }
void av1_s72gc_c_00287fb8_vpu(const void *a0, u32 a1) { (void)a0; (void)a1; }
void *av1_s72gc_c_00287fe0_vpuff(const void *a0, u32 a1, f32 f1, f32 f2) { (void)a0; (void)a1; (void)f1; (void)f2; return NULL; }
void *av1_s72gc_c_0028c110_ppu(void *a0, u32 a1, u32 a2) { (void)a0; (void)a1; (void)a2; return NULL; }
void av1_s72gc_c_0028d940_vpu(void *a0, u32 a1) { (void)a0; (void)a1; }
void av1_s72gc_c_0028e3b0_vp(void *a0) { (void)a0; }
void *av1_s72gc_c_002a8610_pppppu(void *a0, void *a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7; (void)a8; return NULL; }
void av1_s72gc_c_002a8ba0_vp(void *a0) { (void)a0; }
void av1_s72gc_c_002aa0b8_vp(void *a0) { (void)a0; }
void av1_s72gc_c_002ae948_vpu(void *a0, u32 a1) { (void)a0; (void)a1; }
void av1_s72gc_c_002b8128_vpupuu(void *a0, u32 a1, void *a2, u32 a3, u32 a4) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; }
void *av1_s72gc_c_002be098_ppp(void *a0, void *a1) { (void)a0; (void)a1; return NULL; }
f32 av1_s72gc_c_002be0f8_fpp(void *a0, void *a1) { (void)a0; (void)a1; return 0.0f; }
void av1_s72gc_c_00334750_vpff(void *a0, f32 f1, f32 f2) { (void)a0; (void)f1; (void)f2; }
void av1_s72gc_c_00334b58_vpu(void *a0, u32 a1) { (void)a0; (void)a1; }
void av1_s72gc_c_00334bb8_vpu(void *a0, u32 a1) { (void)a0; (void)a1; }
void av1_s72gc_c_0033b730_vpu(void *a0, u32 a1) { (void)a0; (void)a1; }
void av1_s72gc_c_0033b8c0_vp(void *a0) { (void)a0; }
void av1_s72gc_c_0033bd40_vp(void *a0) { (void)a0; }
void av1_s72gc_c_0033f4a0_vpu(void *a0, u32 a1) { (void)a0; (void)a1; }
void av1_s72gc_c_00340ea8_vp(void *a0) { (void)a0; }
void av1_s72gc_c_00340f18_vp(void *a0) { (void)a0; }
void av1_s72gc_c_00340fc8_vpu(void *a0, u32 a1) { (void)a0; (void)a1; }
const void *av1_s72gc_c_00343040_pps(const void *a0, s32 a1) { (void)a0; (void)a1; return NULL; }
void av1_s72gc_c_00343ab0_vpu(void *a0, u32 a1) { (void)a0; (void)a1; }
void av1_s72gc_c_00380e38_vpui(void *a0, s32 a1, u32 a2) { (void)a0; (void)a1; (void)a2; }
s32 av1_s72gc_c_003811d0_ipp(const void *a0, const void *a1) { (void)a0; (void)a1; return 0; }
s32 av1_s72gc_c_00385298_ipp(const void *a0, const void *a1) { (void)a0; (void)a1; return 0; }
