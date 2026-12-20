#include "ps2_types.h"

/* Host extern shims for Sprint 8 Physics / Collision units (av1_s8ph_*). */

#if !defined(__mips__)
#include <stdint.h>
#include <string.h>

typedef struct {
    uintptr_t key;
    u32 p32;
    const void *val;
} Av1S8PhPtr32Slot;

#define AV1_S8PH_PTR32_CAP 4096U
static Av1S8PhPtr32Slot av1_s8ph_ptr32_table[AV1_S8PH_PTR32_CAP];
static u32 av1_s8ph_ptr32_cursor = 0U;

static void av1_s8ph_ptr32_put(uintptr_t key, u32 p32, const void *val) {
    u32 idx = (u32)((key >> 2) ^ (key >> 14)) & (AV1_S8PH_PTR32_CAP - 1U);
    u32 probe;
    for (probe = 0U; probe < AV1_S8PH_PTR32_CAP; probe++) {
        u32 slot = (idx + probe) & (AV1_S8PH_PTR32_CAP - 1U);
        if (av1_s8ph_ptr32_table[slot].key == key || av1_s8ph_ptr32_table[slot].key == 0U) {
            av1_s8ph_ptr32_table[slot].key = key;
            av1_s8ph_ptr32_table[slot].p32 = p32;
            av1_s8ph_ptr32_table[slot].val = val;
            return;
        }
    }
    {
        u32 slot = av1_s8ph_ptr32_cursor & (AV1_S8PH_PTR32_CAP - 1U);
        av1_s8ph_ptr32_cursor++;
        av1_s8ph_ptr32_table[slot].key = key;
        av1_s8ph_ptr32_table[slot].p32 = p32;
        av1_s8ph_ptr32_table[slot].val = val;
    }
}

static int av1_s8ph_ptr32_lookup(const void *base, s32 off, void **out_val, u32 *out_raw32) {
    const u8 *src = (const u8 *)base + (s64)off;
    uintptr_t key = (uintptr_t)src;
    u32 raw32 = 0U;
    u32 idx = (u32)((key >> 2) ^ (key >> 14)) & (AV1_S8PH_PTR32_CAP - 1U);
    u32 probe;
    memcpy(&raw32, src, sizeof(raw32));
    *out_raw32 = raw32;
    if (raw32 == 0U) {
        return 0;
    }
    for (probe = 0U; probe < AV1_S8PH_PTR32_CAP; probe++) {
        u32 slot = (idx + probe) & (AV1_S8PH_PTR32_CAP - 1U);
        if (av1_s8ph_ptr32_table[slot].key == key) {
            if (av1_s8ph_ptr32_table[slot].p32 == raw32) {
                *out_val = (void *)(uintptr_t)av1_s8ph_ptr32_table[slot].val;
                return 1;
            }
            break;
        }
        if (av1_s8ph_ptr32_table[slot].key == 0U) {
            break;
        }
    }
    return 0;
}

void av1_s8ph_ptr32_write(void *base, s32 off, const void *val);
void *av1_s8ph_ptr32_read(const void *base, s32 off);

void av1_s8ph_ptr32_write(void *base, s32 off, const void *val) {
    u8 *dst;
    u32 p32;
    if (base == NULL) {
        return;
    }
    dst = (u8 *)base + (s64)off;
    p32 = (val != NULL) ? (((u32)(uintptr_t)val) | 1U) : 0U;
    memcpy(dst, &p32, sizeof(p32));
    av1_s8ph_ptr32_put((uintptr_t)dst, p32, val);
}

void *av1_s8ph_ptr32_read(const void *base, s32 off) {
    void *v = NULL;
    u32 raw32 = 0U;
    if (base == NULL) {
        return NULL;
    }
    if (av1_s8ph_ptr32_lookup(base, off, &v, &raw32)) {
        return v;
    }
    return NULL;
}

/* Globals and RTTI storage */
void (*av1_s8ph_g_003e410c)(void) = NULL;
void (*av1_s8ph_g_003e4704)(void) = NULL;
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_003e4ec0[8] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_003e4ec8[8] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_003e4ed0[8] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_003e4ed8[8] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_003e4ee0[8] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_003e4ee8[8] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_003e4ef0[8] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_003e4ef8[8] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_003e4f00[8] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_003e4f08[8] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_003e4f10[8] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_003e4f18[8] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_003e4f20[8] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_003e4f28[8] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_003e4f30[8] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_003e4f38[8] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_003e4f40[8] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0042d290[8] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0042d298[8] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_00435290[16] = { 0U };
u32 av1_s8ph_g_004352a0 = 0U;
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_004352a8[16] = { 0U };
void *av1_s8ph_g_004352c8 = NULL;
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0045ecb0[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0045ecc0[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0045ecd0[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0045ece0[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0045ecf0[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0045ed00[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0045ed10[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0045ed20[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0045ed30[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0045ed40[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0045ed50[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0045ed60[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0045ed70[16] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0045ed80[16] = { 0U };

const u8 av1_s8ph_ro_0040d280[16] = { 0U };
const u8 av1_s8ph_ro_0040d290[16] = { 0U };
const u8 av1_s8ph_ro_0040d3a0[16] = { 0U };
const u8 av1_s8ph_ro_0040d448[24] = { 0U };
const u8 av1_s8ph_ro_0040d460[24] = { 0U };
const u8 av1_s8ph_ro_0040d478[24] = { 0U };
const u8 av1_s8ph_ro_0040d490[16] = { 0U };
const u8 av1_s8ph_ro_0040d4a0[16] = { 0U };
const u8 av1_s8ph_ro_0040d4b0[16] = { 0U };
const u8 av1_s8ph_ro_0040d4d0[8] = { 0U };
const u8 av1_s8ph_ro_0040d4d8[8] = { 0U };
const u8 av1_s8ph_ro_0040d4e0[8] = { 0U };
const u8 av1_s8ph_ro_0040d4e8[8] = { 0U };
const u8 av1_s8ph_ro_0040d4f0[8] = { 0U };
const u8 av1_s8ph_ro_0040d4f8[8] = { 0U };
const u8 av1_s8ph_ro_0040d500[8] = { 0U };
const u8 av1_s8ph_ro_0040d508[8] = { 0U };
const u8 av1_s8ph_ro_0040d510[8] = { 0U };
const u8 av1_s8ph_ro_0040d518[8] = { 0U };
const u8 av1_s8ph_ro_0040d520[8] = { 0U };
const u8 av1_s8ph_ro_0040d528[8] = { 0U };
const u8 av1_s8ph_ro_0040d530[8] = { 0U };
const u8 av1_s8ph_ro_0040d538[8] = { 0U };
const u8 av1_s8ph_ro_0040d540[8] = { 0U };
const u8 av1_s8ph_ro_0040d548[8] = { 0U };
const u8 av1_s8ph_ro_0040d550[8] = { 0U };
const u8 av1_s8ph_ro_0040d598[16] = { 0U };
const u8 av1_s8ph_ro_0040d5c8[24] = { 0U };
const u8 av1_s8ph_ro_0040d5e0[24] = { 0U };
const u8 av1_s8ph_ro_0040d5f8[24] = { 0U };
const u8 av1_s8ph_ro_0040d610[24] = { 0U };
const u8 av1_s8ph_ro_0040d628[24] = { 0U };
const u8 av1_s8ph_ro_0040d640[24] = { 0U };
const u8 av1_s8ph_ro_0040d658[24] = { 0U };

/* External function shims */
void *av1_s8ph_c_00212a78_p0(void);
void *av1_s8ph_c_00212b58_pp0(void);
s32   av1_s8ph_c_00213140_i3(s32 a0, s32 a1, s32 a2);
void  av1_s8ph_c_00215ec0_vppp(void *a0, const void *a1, void *a2);
void  av1_s8ph_c_00215ee0_vpp(void *a0, const void *a1);
void *av1_s8ph_c_00216520_p3(void *a0, void *a1, s32 a2);
s32   av1_s8ph_c_00216b00_i6(void *a0, void *(*a1)(void), s32 a2, void *a3, void *(*a4)(void), void *a5);
void *av1_s8ph_c_00380c84_p3(void *dst, const void *src, u32 n);
void  av1_s8ph_c_00380e38_vpii(void *dst, s32 val, u32 n);
s32   av1_s8ph_c_003811d0_ipp(const char *a, const char *b);
void  av1_s8ph_c_003830d0_v0(void);
void *av1_s8ph_c_003830d0_p0(void);
void *av1_s8ph_c_00383240_pu(u32 sz);
void  av1_s8ph_c_00383290_vp(void *p);

void *av1_s8ph_c_00212a78_p0(void) { return NULL; }
void *av1_s8ph_c_00212b58_pp0(void) { return NULL; }
s32   av1_s8ph_c_00213140_i3(s32 a0, s32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; return 0; }
void  av1_s8ph_c_00215ec0_vppp(void *a0, const void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
void  av1_s8ph_c_00215ee0_vpp(void *a0, const void *a1) { (void)a0; (void)a1; }
void *av1_s8ph_c_00216520_p3(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; return NULL; }
s32   av1_s8ph_c_00216b00_i6(void *a0, void *(*a1)(void), s32 a2, void *a3, void *(*a4)(void), void *a5) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; return 0;
}
void *av1_s8ph_c_00380c84_p3(void *dst, const void *src, u32 n) {
    if (dst != NULL && src != NULL && n > 0U) { memcpy(dst, src, n); }
    return dst;
}
void  av1_s8ph_c_00380e38_vpii(void *dst, s32 val, u32 n) {
    if (dst != NULL && n > 0U) { memset(dst, val, n); }
}
s32   av1_s8ph_c_003811d0_ipp(const char *a, const char *b) {
    if (a == NULL || b == NULL) { return 0; }
    return strcmp(a, b);
}
void  av1_s8ph_c_003830d0_v0(void) {}
void *av1_s8ph_c_003830d0_p0(void) { return NULL; }
void *av1_s8ph_c_00383240_pu(u32 sz) { (void)sz; return NULL; }
void  av1_s8ph_c_00383290_vp(void *p) { (void)p; }

void *av1_s8ph_gp_00427cd8 = NULL;
s32 av1_s8ph_gp_00427cdc = 0;
void *av1_s8ph_gp_00427ce0 = NULL;
s32 av1_s8ph_gp_00427ce4 = 0;
s32 av1_s8ph_gp_00427cec = 0;
void *av1_s8ph_gp_00427e0c = NULL;
void *av1_s8ph_gp_00427e14 = NULL;
void *av1_s8ph_gp_00427e18 = NULL;
void *av1_s8ph_gp_00427e40 = NULL;
void *av1_s8ph_gp_00427e48[2] = { NULL, NULL };
void *av1_s8ph_gp_00427e50 = NULL;
u8 av1_s8ph_gp_00427e5a = 0U;
void *av1_s8ph_gp_00427e88 = NULL;

void *av1_s8ph_g_003e53c0 = NULL;
void *av1_s8ph_g_003e53c4 = NULL;
void *av1_s8ph_g_003e53c8 = NULL;
void *av1_s8ph_g_003e53cc = NULL;
void *av1_s8ph_g_003e53d8 = NULL;
u32 av1_s8ph_g_003e53e8 = 0U;
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_003e54f0[16] = { 0U };
void *av1_s8ph_g_003e5550[4] = { NULL, NULL, NULL, NULL };
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0042cad0[32] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0042cae0[32] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0042caf0[32] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0042cb00[32] = { 0U };
void *av1_s8ph_g_0042cb10 = NULL;
void *av1_s8ph_g_0042cb24 = NULL;
void *av1_s8ph_g_0042cb2c = NULL;
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0042cb30[32] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_00435300[256] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8ph_g_00435400[256] = { 0U };

void  av1_s8ph_c_00217798_vpp(void *a0, void *a1);
void  av1_s8ph_c_00217c88_v0(void);
void  av1_s8ph_c_00218330_ip(void *a0, void *a1);
s32   av1_s8ph_c_00218a68_vp(void *a0);
void  av1_s8ph_c_00218d50_vp(void *a0);
void *av1_s8ph_c_00218e28_p4(void *a0, void *a1, u8 a2, s32 a3);
void  av1_s8ph_c_002194c0_vp(void *a0);
void *av1_s8ph_c_0021b3e0_p0(void);
s32   av1_s8ph_c_0021b438_ip(void *a0);
void  av1_s8ph_c_0021b658_vp(void *a0);
void  av1_s8ph_c_0021c0a8_vp(void *a0);
void  av1_s8ph_c_0021c0f8_vppi(void *a0, void *a1, s32 a2);
void *av1_s8ph_c_0021cd30_pppi(void *a0, void *a1, s32 a2);
void  av1_s8ph_c_0021d098_vp(void *a0);
void  av1_s8ph_c_0021d2b8_vp(void *a0);
void  av1_s8ph_c_0021d3d8_v0(void);
void *av1_s8ph_c_0021d5a0_pp(void *a0);
void *av1_s8ph_c_0021d778_p4(void *a0, void *a1, u32 a2, u16 a3);
void *av1_s8ph_c_0021e0e8_pp(void *a0, void *a1);
void  av1_s8ph_c_0021e990_v5(void *a0, s32 a1, s32 a2, s32 a3, s32 a4);
u8    av1_s8ph_c_0021ebe0_up(void *a0);
void  av1_s8ph_c_0021ecb0_vppp(void *a0, void *a1, void *a2);
s32   av1_s8ph_c_0021eda0_ip(void *a0);
u8    av1_s8ph_c_0021eef0_up(void *a0);
void  av1_s8ph_c_0021f1c8_vpp(void *a0, void *a1);
void  av1_s8ph_c_0021f4f0_v0(void);
void  av1_s8ph_c_002202a8_v0(void);
void  av1_s8ph_c_002204c0_v0(void);
void  av1_s8ph_c_002213c8_vu(u8 a0);
s32   av1_s8ph_c_002213f0_i0(void);
s32   av1_s8ph_c_00221558_ip(void *a0);
s32   av1_s8ph_c_002215d8_i0(void);
s32   av1_s8ph_c_00221618_i0(void);
void  av1_s8ph_c_00221778_vpp(void *a0, void *a1);
void  av1_s8ph_c_00221820_vpp(void *a0, void *a1);
void  av1_s8ph_c_002218f0_vpp(void *a0, void *a1);
void  av1_s8ph_c_002219c0_vpp(void *a0, void *a1);
void  av1_s8ph_c_00221a50_vp(void *a0);
void  av1_s8ph_c_00221d70_vpp(void *a0, void *a1);
void  av1_s8ph_c_002220e4_vp(void *a0);
void  av1_s8ph_c_0038131c_vpp(void *a0, void *a1);

void  av1_s8ph_c_00217798_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void  av1_s8ph_c_00217c88_v0(void) {}
void  av1_s8ph_c_00218330_ip(void *a0, void *a1) { (void)a0; (void)a1; }
s32   av1_s8ph_c_00218a68_vp(void *a0) { (void)a0; return 0; }
void  av1_s8ph_c_00218d50_vp(void *a0) { (void)a0; }
void *av1_s8ph_c_00218e28_p4(void *a0, void *a1, u8 a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; return NULL; }
void  av1_s8ph_c_002194c0_vp(void *a0) { (void)a0; }
void *av1_s8ph_c_0021b3e0_p0(void) { return NULL; }
s32   av1_s8ph_c_0021b438_ip(void *a0) { (void)a0; return 0; }
void  av1_s8ph_c_0021b658_vp(void *a0) { (void)a0; }
void  av1_s8ph_c_0021c0a8_vp(void *a0) { (void)a0; }
void  av1_s8ph_c_0021c0f8_vppi(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void *av1_s8ph_c_0021cd30_pppi(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; return NULL; }
void  av1_s8ph_c_0021d098_vp(void *a0) { (void)a0; }
void  av1_s8ph_c_0021d2b8_vp(void *a0) { (void)a0; }
void  av1_s8ph_c_0021d3d8_v0(void) {}
void *av1_s8ph_c_0021d5a0_pp(void *a0) { (void)a0; return NULL; }
void *av1_s8ph_c_0021d778_p4(void *a0, void *a1, u32 a2, u16 a3) { (void)a0; (void)a1; (void)a2; (void)a3; return NULL; }
void *av1_s8ph_c_0021e0e8_pp(void *a0, void *a1) { (void)a0; (void)a1; return NULL; }
void  av1_s8ph_c_0021e990_v5(void *a0, s32 a1, s32 a2, s32 a3, s32 a4) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; }
u8    av1_s8ph_c_0021ebe0_up(void *a0) { (void)a0; return 0U; }
void  av1_s8ph_c_0021ecb0_vppp(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
s32   av1_s8ph_c_0021eda0_ip(void *a0) { (void)a0; return 0; }
u8    av1_s8ph_c_0021eef0_up(void *a0) { (void)a0; return 0U; }
void  av1_s8ph_c_0021f1c8_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void  av1_s8ph_c_0021f4f0_v0(void) {}
void  av1_s8ph_c_002202a8_v0(void) {}
void  av1_s8ph_c_002204c0_v0(void) {}
void  av1_s8ph_c_002213c8_vu(u8 a0) { (void)a0; }
s32   av1_s8ph_c_002213f0_i0(void) { return 0; }
s32   av1_s8ph_c_00221558_ip(void *a0) { (void)a0; return 0; }
s32   av1_s8ph_c_002215d8_i0(void) { return 0; }
s32   av1_s8ph_c_00221618_i0(void) { return 0; }
void  av1_s8ph_c_00221778_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void  av1_s8ph_c_00221820_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void  av1_s8ph_c_002218f0_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void  av1_s8ph_c_002219c0_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void  av1_s8ph_c_00221a50_vp(void *a0) { (void)a0; }
void  av1_s8ph_c_00221d70_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void  av1_s8ph_c_002220e4_vp(void *a0) { (void)a0; }
void  av1_s8ph_c_0038131c_vpp(void *a0, void *a1) { (void)a0; (void)a1; }

const u8 av1_s8ph_ro_003fc0b0[256] = { 0U };
const u8 av1_s8ph_ro_00401620[16] = { 0U };
const u8 av1_s8ph_ro_004017d8[16] = { 0U };
const u8 av1_s8ph_ro_004019c0[16] = { 0U };
const u8 av1_s8ph_ro_00401a40[16] = { 0U };
const u8 av1_s8ph_ro_00401bb0[16] = { 0U };
const u8 av1_s8ph_ro_00402af8[16] = { 0U };
const u8 av1_s8ph_ro_00402b28[16] = { 0U };
const u8 av1_s8ph_ro_00403e70[16] = { 0U };
const u8 av1_s8ph_ro_00411728[16] = { 0U };
const f32 av1_s8ph_ro_0042b844 = 0.0f;

s32  av1_s8ph_c_00122c08_i3(void *a0, u32 a1, u8 a2);
s32  av1_s8ph_c_00122d18_i3(void *a0, u32 a1, u8 a2);
s32  av1_s8ph_c_00122e28_i3(void *a0, u32 a1, u8 a2);
void av1_s8ph_c_0014fbf8_vp(void *a0);
void *av1_s8ph_c_00151690_pi(void *a0, s32 a1);
void av1_s8ph_c_001be308_vpi(void *a0, s32 a1);
void av1_s8ph_c_001be468_vpi(void *a0, s32 a1);
void av1_s8ph_c_001c19a0_v6(void *a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
void av1_s8ph_c_001c8f28_vppp(void *a0, void *a1, void *a2);
void av1_s8ph_c_001dc768_vppp(void *a0, void *a1, void *a2);
void av1_s8ph_c_001e0548_vp(void *a0);
void av1_s8ph_c_001f1d90_vp(void *a0);
void av1_s8ph_c_001f22e8_v0(void);
void av1_s8ph_c_001f2348_vf(f32 a0);
void av1_s8ph_c_001f9218_vppp(void *a0, void *a1, void *a2);
void av1_s8ph_c_00208d90_vppp(void *a0, void *a1, void *a2);
void av1_s8ph_c_00209d08_vp(void *a0);
s32  av1_s8ph_c_0021ff30_i0(void);
void av1_s8ph_c_00268f78_vi(void *a0, s32 a1);

extern u8    av1_s8ph_g_002147c0[16];
extern u8    av1_s8ph_g_0042cb14;
extern void *av1_s8ph_g_0042cb40[4];
extern u64   av1_s8ph_g_0042cb48[2];
extern s32   av1_s8ph_g_0042cb60[4];
extern s32   av1_s8ph_g_00435618[320];
extern s32   av1_s8ph_g_00436610[15];
extern s32   av1_s8ph_gp_00427dcc;
extern void *av1_s8ph_gp_00427dd0;
extern u32   av1_s8ph_gp_00427e54;
extern u16   av1_s8ph_gp_00427e58;
extern s32   av1_s8ph_gp_00427e98;
extern u8    av1_s8ph_gp_00427f19;
extern const u8 av1_s8ph_gp_00427e70[8];

OPENTAK_ALIGNED(8) u8 av1_s8ph_g_002147c0[16] = { 0U };
u8    av1_s8ph_g_0042cb14 = 0U;
void *av1_s8ph_g_0042cb40[4] = { NULL, NULL, NULL, NULL };
u64   av1_s8ph_g_0042cb48[2] = { 0ULL, 0ULL };
s32   av1_s8ph_g_0042cb60[4] = { 0, 0, 0, 0 };
s32   av1_s8ph_g_00435618[320] = { 0 };
s32   av1_s8ph_g_00436610[15] = { 0 };
s32   av1_s8ph_gp_00427dcc = 0;
void *av1_s8ph_gp_00427dd0 = NULL;
u32   av1_s8ph_gp_00427e54 = 0U;
u16   av1_s8ph_gp_00427e58 = 0U;
s32   av1_s8ph_gp_00427e98 = 0;
u8    av1_s8ph_gp_00427f19 = 0U;
OPENTAK_ALIGNED(8) const u8 av1_s8ph_gp_00427e70[8] = { 0U };

s32   av1_s8ph_c_00213610_i0(void);
void  av1_s8ph_c_00213b08_vpp(void *a0, void *a1);
s32   av1_s8ph_c_002142b8_ipp(void *a0, void *a1);
void  av1_s8ph_c_00214698_v0(void);
void *av1_s8ph_c_00214740_p0(void);
void *av1_s8ph_c_00214778_pi(s32 a0);
void  av1_s8ph_c_002148c0_vp(void *a0);
void  av1_s8ph_c_002149b8_vip(s32 a0, void *a1);
void *av1_s8ph_c_00215a28_pp(void *a0, void *a1);
void *av1_s8ph_c_00215da8_p0(void);
void  av1_s8ph_c_0021d158_v0(void);
s32   av1_s8ph_c_00221518_ip(void *a0);
void *av1_s8ph_c_00383240_pp(void *a0);
void  av1_s8ph_c_00383290_v0(void);

s32   av1_s8ph_c_00213610_i0(void) { return 0; }
void  av1_s8ph_c_00213b08_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
s32   av1_s8ph_c_002142b8_ipp(void *a0, void *a1) { (void)a0; (void)a1; return 0; }
void  av1_s8ph_c_00214698_v0(void) {}
void *av1_s8ph_c_00214740_p0(void) { return NULL; }
void *av1_s8ph_c_00214778_pi(s32 a0) { (void)a0; return NULL; }
void  av1_s8ph_c_002148c0_vp(void *a0) { (void)a0; }
void  av1_s8ph_c_002149b8_vip(s32 a0, void *a1) { (void)a0; (void)a1; }
void *av1_s8ph_c_00215a28_pp(void *a0, void *a1) { (void)a0; (void)a1; return NULL; }
void *av1_s8ph_c_00215da8_p0(void) { return NULL; }
void  av1_s8ph_c_0021d158_v0(void) {}
s32   av1_s8ph_c_00221518_ip(void *a0) { (void)a0; return 0; }
void *av1_s8ph_c_00383240_pp(void *a0) { (void)a0; return NULL; }
void  av1_s8ph_c_00383290_v0(void) {}

s32  av1_s8ph_c_00122c08_i3(void *a0, u32 a1, u8 a2) { (void)a0; (void)a1; (void)a2; return 0; }
s32  av1_s8ph_c_00122d18_i3(void *a0, u32 a1, u8 a2) { (void)a0; (void)a1; (void)a2; return 0; }
s32  av1_s8ph_c_00122e28_i3(void *a0, u32 a1, u8 a2) { (void)a0; (void)a1; (void)a2; return 0; }
void av1_s8ph_c_0014fbf8_vp(void *a0) { (void)a0; }
void *av1_s8ph_c_00151690_pi(void *a0, s32 a1) { (void)a0; (void)a1; return NULL; }
void av1_s8ph_c_001be308_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s8ph_c_001be468_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s8ph_c_001c19a0_v6(void *a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; }
void av1_s8ph_c_001c8f28_vppp(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
void av1_s8ph_c_001dc768_vppp(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
void av1_s8ph_c_001e0548_vp(void *a0) { (void)a0; }
void av1_s8ph_c_001f1d90_vp(void *a0) { (void)a0; }
void av1_s8ph_c_001f22e8_v0(void) {}
void av1_s8ph_c_001f2348_vf(f32 a0) { (void)a0; }
void av1_s8ph_c_001f9218_vppp(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
void av1_s8ph_c_00208d90_vppp(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
void av1_s8ph_c_00209d08_vp(void *a0) { (void)a0; }
s32  av1_s8ph_c_0021ff30_i0(void) { return 0; }
void av1_s8ph_c_00268f78_vi(void *a0, s32 a1) { (void)a0; (void)a1; }
#endif
