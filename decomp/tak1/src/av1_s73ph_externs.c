#include "ps2_types.h"

/* Host extern shims for Sprint 7.3 Engine & Physics units (av1_s73ph_*). */

#if !defined(__mips__)
#include <stdint.h>
#include <string.h>

typedef struct {
    uintptr_t key;
    u32 p32;
    const void *val;
} Av1S73PhPtr32Slot;

#define AV1_S73PH_PTR32_CAP 4096U
static Av1S73PhPtr32Slot av1_s73ph_ptr32_table[AV1_S73PH_PTR32_CAP];
static u32 av1_s73ph_ptr32_cursor = 0U;

static void av1_s73ph_ptr32_put(uintptr_t key, u32 p32, const void *val) {
    u32 idx = (u32)((key >> 2) ^ (key >> 14)) & (AV1_S73PH_PTR32_CAP - 1U);
    u32 probe;
    for (probe = 0U; probe < AV1_S73PH_PTR32_CAP; probe++) {
        u32 slot = (idx + probe) & (AV1_S73PH_PTR32_CAP - 1U);
        if (av1_s73ph_ptr32_table[slot].key == key || av1_s73ph_ptr32_table[slot].key == 0U) {
            av1_s73ph_ptr32_table[slot].key = key;
            av1_s73ph_ptr32_table[slot].p32 = p32;
            av1_s73ph_ptr32_table[slot].val = val;
            return;
        }
    }
    {
        u32 slot = av1_s73ph_ptr32_cursor & (AV1_S73PH_PTR32_CAP - 1U);
        av1_s73ph_ptr32_cursor++;
        av1_s73ph_ptr32_table[slot].key = key;
        av1_s73ph_ptr32_table[slot].p32 = p32;
        av1_s73ph_ptr32_table[slot].val = val;
    }
}

static int av1_s73ph_ptr32_lookup(const void *base, s32 off, void **out_val, u32 *out_raw32) {
    const u8 *src = (const u8 *)base + (s64)off;
    uintptr_t key = (uintptr_t)src;
    u32 raw32 = 0U;
    u32 idx = (u32)((key >> 2) ^ (key >> 14)) & (AV1_S73PH_PTR32_CAP - 1U);
    u32 probe;
    memcpy(&raw32, src, sizeof(raw32));
    *out_raw32 = raw32;
    if (raw32 == 0U) {
        return 0;
    }
    for (probe = 0U; probe < AV1_S73PH_PTR32_CAP; probe++) {
        u32 slot = (idx + probe) & (AV1_S73PH_PTR32_CAP - 1U);
        if (av1_s73ph_ptr32_table[slot].key == key) {
            if (av1_s73ph_ptr32_table[slot].p32 == raw32) {
                *out_val = (void *)(uintptr_t)av1_s73ph_ptr32_table[slot].val;
                return 1;
            }
            break;
        }
        if (av1_s73ph_ptr32_table[slot].key == 0U) {
            break;
        }
    }
    return 0;
}

void av1_s73ph_ptr32_write(void *base, s32 off, const void *val);
void *av1_s73ph_ptr32_read(const void *base, s32 off);
void *av1_s73ph_ptr_read(const void *base, s32 off);

void av1_s73ph_ptr32_write(void *base, s32 off, const void *val) {
    u8 *dst;
    u32 p32;
    if (base == NULL) {
        return;
    }
    dst = (u8 *)base + (s64)off;
    p32 = (val != NULL) ? (((u32)(uintptr_t)val) | 1U) : 0U;
    memcpy(dst, &p32, sizeof(p32));
    av1_s73ph_ptr32_put((uintptr_t)dst, p32, val);
}

void *av1_s73ph_ptr32_read(const void *base, s32 off) {
    void *v = NULL;
    u32 raw32 = 0U;
    if (base == NULL) {
        return NULL;
    }
    if (av1_s73ph_ptr32_lookup(base, off, &v, &raw32)) {
        return v;
    }
    return NULL;
}

void *av1_s73ph_ptr_read(const void *base, s32 off) {
    void *v = NULL;
    u32 raw32 = 0U;
    if (base == NULL) {
        return NULL;
    }
    if (av1_s73ph_ptr32_lookup(base, off, &v, &raw32)) {
        return v;
    }
    return NULL;
}

OPENTAK_ALIGNED(16) u8 av1_s73ph_host_spr[16384] = { 0U };

#endif

/* Globals */
u32   av1_s73ph_gp_00428034 = 0U;
u32   av1_s73ph_gp_00428040 = 0U;
void (*av1_s73ph_gp_00428050)(void) = NULL;
void (*av1_s73ph_gp_00428054)(void) = NULL;
u32   av1_s73ph_gp_00428060 = 0U;
u32   av1_s73ph_gp_00428064 = 0U;
f32   av1_s73ph_gp_0042818c = 0.0f;
f32   av1_s73ph_gp_00428190 = 0.0f;
f32   av1_s73ph_gp_00428218 = 0.0f;
f32   av1_s73ph_gp_0042821c = 0.0f;
f32   av1_s73ph_gp_00428220 = 0.0f;
f32   av1_s73ph_gp_00428224 = 0.0f;
f32   av1_s73ph_gp_00428228 = 0.0f;
f32   av1_s73ph_gp_0042822c = 0.0f;
u32   av1_s73ph_gp_00428668 = 0U;
s32   av1_s73ph_gp_004289e0 = 0;
u32   av1_s73ph_gp_00428a78 = 0U;
f32   av1_s73ph_gp_00428aa8 = 0.0f;
f32   av1_s73ph_gp_00428aac = 0.0f;
f32   av1_s73ph_gp_00428ab0 = 0.0f;
f32   av1_s73ph_gp_00428ab4 = 0.0f;
f32   av1_s73ph_g_00428aac[3] = { 0.0f, 0.0f, 0.0f };
s32   av1_s73ph_gp_00428abc = 0;
s32   av1_s73ph_gp_00428ad0 = 0;
void *av1_s73ph_gp_00428ad4 = NULL;
s32   av1_s73ph_gp_00428ae0 = 0;
s32   av1_s73ph_gp_00428ae8[4] = { 0, 0, 0, 0 };
u8    av1_s73ph_gp_00428af8[4] = { 0U, 0U, 0U, 0U };
u8    av1_s73ph_gp_00428afb = 0U;
u8    av1_s73ph_g_0042cb70 = 0U;
s32   av1_s73ph_gp_00428afc = 0;
void *av1_s73ph_gp_00428b10 = NULL;
s32   av1_s73ph_gp_00428b14 = 0;
void *av1_s73ph_gp_00428b18 = NULL;
s32   av1_s73ph_gp_00428b1c = 0;
s32   av1_s73ph_gp_0042cb8c = 0;
u64   av1_s73ph_gp_0042cc30 = 0ULL;
u32   av1_s73ph_gp_0042cc40 = 0U;
u32   av1_s73ph_gp_0042cc48[32] = { 0U };
s32   av1_s73ph_gp_0042cc54 = 0;
u32   av1_s73ph_gp_0042cca8 = 0U;
void *av1_s73ph_g_0042ccb0 = NULL;
s32   av1_s73ph_g_0042ccb4 = 0;
s32   av1_s73ph_g_0042ccb8 = 0;
u32   av1_s73ph_g_0042ccc8 = 0U;
f32   av1_s73ph_g_0042d2a0[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
f32   av1_s73ph_gp_0042d2a0 = 0.0f;
f32   av1_s73ph_gp_0042d2a4 = 0.0f;
f32   av1_s73ph_gp_0042d2a8 = 0.0f;
f32   av1_s73ph_gp_0042d2ac = 0.0f;
f32   av1_s73ph_g_0042d2ac = 0.0f;
f32   av1_s73ph_g_0042d2b0[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
f32   av1_s73ph_gp_0042d2b0 = 0.0f;
f32   av1_s73ph_gp_0042d2b4 = 0.0f;
f32   av1_s73ph_gp_0042d2b8 = 0.0f;
void *av1_s73ph_g_0042cbe8[4] = { NULL, NULL, NULL, NULL };
void *av1_s73ph_g_0042cca4[4] = { NULL, NULL, NULL, NULL };
OPENTAK_ALIGNED(16) u8 av1_s73ph_g_00436930[1536] = { 0U };
OPENTAK_ALIGNED(16) u8 av1_s73ph_g_00436ef0[4096] = { 0U };
OPENTAK_ALIGNED(16) u8 av1_s73ph_g_00436f30[4096] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_00437758[64] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_0044f870[64] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_0045ed90[4096] = { 0U };
void *av1_s73ph_g_004283ac = NULL;
u32   av1_s73ph_gp_00428a6c = 0U;
u32   av1_s73ph_gp_00428a70 = 0U;
u32   av1_s73ph_gp_00428a74 = 0U;
u32   av1_s73ph_gp_00428a7c = 0U;
s32   av1_s73ph_gp_00428a80 = 0;
u32   av1_s73ph_gp_00428a84 = 0U;
u32   av1_s73ph_gp_00428a88 = 0U;
void *av1_s73ph_g_0042cc08[4] = { NULL, NULL, NULL, NULL };
u32   av1_s73ph_g_004285bc = 0U;
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_00428fe8[16] = { 0U };
void *av1_s73ph_g_004290bc = NULL;
f32   av1_s73ph_g_0042b844 = 6.28318548f;
f32   av1_s73ph_g_0042d2bc = 0.0f;
f32   av1_s73ph_g_0042d2c0 = 0.0f;
OPENTAK_ALIGNED(8)  f32 av1_s73ph_g_0045f590[16] = { 0.0f };
OPENTAK_ALIGNED(8)  s16 av1_s73ph_g_0045f5d0[32] = { 0 };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_0041e8a9[256] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_00428478[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_00428490[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_00428498[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_004284a8[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_004284b8[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_004284e8[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_004284f8[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_00428568[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_00428570[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_00428578[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_00428580[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_00428c28[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_00428c38[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_00428c48[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_00428c50[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_00428f18[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_00428f20[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_00428f30[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_00428f40[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_00428f50[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_00428f58[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_00428f68[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_00428f78[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_00428f88[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_00428f98[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_00428fa0[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_00428fb0[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_00428fc0[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_00428fd0[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_00428ff8[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_00429008[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_00429020[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_00429028[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_00436770[256] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_003e58e0[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_0042cba0[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_00428468[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_00428560[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_00428ed0[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_00428fd8[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_003e5700[256] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_004371b0[384] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_00437330[1024] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_004374b0[256] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_004374e8[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_004374ec[16] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_00437580[64] = { 0U };
OPENTAK_ALIGNED(8)  u8 av1_s73ph_g_0043f910[256] = { 0U };
f32 av1_s73ph_g_0043f9bc[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
f32 av1_s73ph_g_0043f9c4[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
const u8 av1_s73ph_ro_00223130[16] = { 0U };
const u8 av1_s73ph_ro_00408e68[16] = { 0U };
const u8 av1_s73ph_ro_0040e2d0[16] = { 0U };
const u8 av1_s73ph_ro_0040e2e8[16] = { 0U };
const u8 av1_s73ph_ro_0040e300[16] = { 0U };
const u8 av1_s73ph_ro_0040f010[16] = { 0U };
const u8 av1_s73ph_ro_0040f028[16] = { 0U };
const u8 av1_s73ph_ro_0040f040[16] = { 0U };
const u8 av1_s73ph_ro_0040f308[16] = { 0U };
const u8 av1_s73ph_ro_0040f358[16] = { 0U };
const u8 av1_s73ph_ro_0040f3a0[16] = { 0U };
const u8 av1_s73ph_ro_0040f3f0[16] = { 0U };
const u8 av1_s73ph_ro_0040f438[16] = { 0U };
const u8 av1_s73ph_ro_0040f678[16] = { 0U };
const u8 av1_s73ph_ro_0040f988[16] = { 0U };
const u8 av1_s73ph_ro_00410090[16] = { 0U };
const u8 av1_s73ph_ro_004100d8[16] = { 0U };
const u8 av1_s73ph_ro_004100f8[16] = { 0U };
const u8 av1_s73ph_ro_00410118[16] = { 0U };
const u8 av1_s73ph_ro_004102c0[16] = { 0U };
const u8 av1_s73ph_ro_004102f0[16] = { 0U };
const u8 av1_s73ph_ro_004103d8[16] = { 0U };
const u8 av1_s73ph_ro_00410420[16] = { 0U };
const u8 av1_s73ph_ro_00429470[16] = { 0U };

/* External function shims */
void *av1_s73ph_c_0021ca78_piii(u32 a0, u32 a1, u32 a2) { (void)a0; (void)a1; (void)a2; return NULL; }
void *av1_s73ph_c_0021cd30_piii(void *a0, u32 a1, u32 a2) { (void)a0; (void)a1; (void)a2; return NULL; }
void  av1_s73ph_c_0021d098_vp(void *a0) { (void)a0; }
void *av1_s73ph_c_0021d158_pi(s32 a0) { (void)a0; return NULL; }
void *av1_s73ph_c_0021d208_pi(s32 a0) { (void)a0; return NULL; }
void  av1_s73ph_c_0021d2b8_vp(void *a0) { (void)a0; }
void  av1_s73ph_c_0021d348_vp(void *a0) { (void)a0; }
void  av1_s73ph_c_00222528_v0(void) {}
void  av1_s73ph_c_00222688_v0(void) {}
void  av1_s73ph_c_002227b0_v0(void) {}
void  av1_s73ph_c_002229e8_v0(void) {}
void  av1_s73ph_c_002233a0_v0(void) {}
s32   av1_s73ph_c_002235a0_ip(const void *a0) { (void)a0; return 0; }
void  av1_s73ph_c_00223680_v0(void) {}
void  av1_s73ph_c_0022a6e0_vpp(void *a0, const void *a1, ...) { (void)a0; (void)a1; }
void  av1_s73ph_c_0022a780_vppp(void *a0, const void *a1, ...) { (void)a0; (void)a1; }
void  av1_s73ph_c_0022a950_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void  av1_s73ph_c_0022ad28_vp3(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
void *av1_s73ph_c_0022af58_pp2(void *a0, void *a1) { (void)a0; (void)a1; return NULL; }
void  av1_s73ph_c_0022c040_ip_pad(void) {}
s32   av1_s73ph_c_0022c040_ip(void *a0, const void *a1) { (void)a0; (void)a1; return -1; }
s32   av1_s73ph_c_0022ce28_ipp(s32 a0, const void *a1) { (void)a0; (void)a1; return 0; }
s32   av1_s73ph_c_0022d6c0_ip(void *a0) { (void)a0; return 0; }
void  av1_s73ph_c_0023e978_vp(void *a0) { (void)a0; }
void  av1_s73ph_c_00241290_vp(void *a0) { (void)a0; }
void  av1_s73ph_c_00243ab0_vp(void *a0) { (void)a0; }
s32   av1_s73ph_c_0024d540_ip(void *a0) { (void)a0; return 0; }
s32   av1_s73ph_c_0024d570_i0(void) { return 0; }
void  av1_s73ph_c_0024d578_viii(s32 a0, s32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void  av1_s73ph_c_0024d6c0_v7(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; }
void  av1_s73ph_c_0024d818_v0(void) {}
void  av1_s73ph_c_00252c58_vis(void *a0, s16 a1) { (void)a0; (void)a1; }
void  av1_s73ph_c_00253438_vi(s32 a0) { (void)a0; }
void  av1_s73ph_c_00253b30_v0(void) {}
void  av1_s73ph_c_00253ec8_vp(void *a0) { (void)a0; }
s32   av1_s73ph_c_00254680_ipp4(void *a0, void *a1, s16 a2, s16 a3) { (void)a0; (void)a1; (void)a2; (void)a3; return 0; }
void  av1_s73ph_c_00254ac8_v0(void) {}
void  av1_s73ph_c_00257688_viii(s32 a0, s32 a1, s32 a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
void  av1_s73ph_c_00258298_vp(void *a0) { (void)a0; }
void  av1_s73ph_c_002582c0_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void  av1_s73ph_c_0025eaa8_vp3(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
void  av1_s73ph_c_0025f798_vp3(const void *a0, const void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
void *av1_s73ph_c_0025f888_pp2(void *a0, void *a1) { (void)a0; (void)a1; return NULL; }
void  av1_s73ph_c_002626d8_f2pp(f32 a0, f32 a1, void *a2, void *a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
void  av1_s73ph_c_00262738_f4p3(f32 a0, f32 a1, f32 a2, f32 a3, void *p0, void *p1, void *p2) { (void)a0; (void)a1; (void)a2; (void)a3; (void)p0; (void)p1; (void)p2; }
void *av1_s73ph_c_00266730_p3(void *a0, s32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; return NULL; }
void  av1_s73ph_c_0026c540_vp(void *a0) { (void)a0; }
void  av1_s73ph_c_00272998_vp(void *a0) { (void)a0; }
void  av1_s73ph_c_0027d390_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void  av1_s73ph_c_002b28c0_v7(void *a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, void *t2) { (void)a0; (void)a1; (void)a2; (void)a3; (void)t0; (void)t1; (void)t2; }
void *av1_s73ph_c_002d2be0_pp(void *a0) { (void)a0; return NULL; }
s32   av1_s73ph_c_002d2fc8_ippi(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; return 0; }
void *av1_s73ph_c_00377398_pp(void *a0) { (void)a0; return NULL; }
void *av1_s73ph_c_00377418_pp(void *a0) { (void)a0; return NULL; }
s32   av1_s73ph_c_00385298_ipp(const void *a0, const void *a1) { (void)a0; (void)a1; return 1; }
u32   av1_s73ph_c_0025a8c0_u0(void) { return 0U; }
void  av1_s73ph_c_0025ae58_vp(void *a0) { (void)a0; }
void  av1_s73ph_c_0025bf80_vp(void *a0) { (void)a0; }
u64   av1_s73ph_c_0025c3f8_u5(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; return 0ULL; }
void  av1_s73ph_c_0025d278_vp(void *a0) { (void)a0; }
void  av1_s73ph_c_0025d288_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void  av1_s73ph_c_00268f78_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void  av1_s73ph_c_002695f0_vp2(void *a0, void *a1) { (void)a0; (void)a1; }
void  av1_s73ph_c_0026aff0_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void  av1_s73ph_c_0026d978_vppp(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
void  av1_s73ph_c_00271318_vp(void *a0) { (void)a0; }
void  av1_s73ph_c_00272c58_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void  av1_s73ph_c_002747a0_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void  av1_s73ph_c_0027c238_fpp(f32 a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
s32   av1_s73ph_c_0027e368_ippp(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; return 0; }
void  av1_s73ph_c_0027f688_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void  av1_s73ph_c_0027fda0_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void  av1_s73ph_c_00282450_vpppp(void *a0, s32 a1, void *a2, void *a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
void  av1_s73ph_c_00282908_vp(void *a0) { (void)a0; }
void  av1_s73ph_c_00282968_vp(void *a0) { (void)a0; }
void  av1_s73ph_c_002829c8_vp5(void *a0, const void *a1, s32 a2, s32 a3, s32 a4) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; }
void *av1_s73ph_c_0028e020_piu(void *a0, u32 a1) { (void)a0; (void)a1; return NULL; }
void  av1_s73ph_c_002ae3e8_vpii(void *a0, s32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void  av1_s73ph_c_002ae948_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void  av1_s73ph_c_00380e38_vpii(void *a0, s32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void  av1_s73ph_c_00380ef8_vpp(void *a0, const void *a1) { (void)a0; (void)a1; }
s32   av1_s73ph_c_003811d0_ipp(const void *a0, const void *a1) { (void)a0; (void)a1; return 0; }
void  av1_s73ph_c_0038131c_vpp(void *a0, const void *a1) { (void)a0; (void)a1; }
s32   av1_s73ph_c_00381438_ip(const void *a0) { (void)a0; return 0; }
s32   av1_s73ph_c_003821d0_vppp(void *a0, const void *a1, ...) { (void)a0; (void)a1; return 0; }
void  av1_s73ph_c_00390218_v0(void) {}
void  av1_s73ph_c_00390260_v0(void) {}
void  av1_s73ph_c_00393cf0_vi(u32 a0) { (void)a0; }
void  av1_s73ph_c_003949b0_v0(void) {}
void  av1_s73ph_c_00396fe8_v5(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; }
void  av1_s73ph_c_00398068_viii(s32 a0, s32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void  av1_s73ph_c_002174f0_vp(const void *a0, ...) { (void)a0; }
void  av1_s73ph_c_00220980_vi(s32 a0) { (void)a0; }
void  av1_s73ph_c_00220ae0_vi(s32 a0) { (void)a0; }
void  av1_s73ph_c_0022a730_vppp(void *a0, const void *a1, ...) { (void)a0; (void)a1; }
s32   av1_s73ph_c_0022a7d8_ip2(void *a0, void *a1) { (void)a0; (void)a1; return 0; }
void *av1_s73ph_c_0022aae0_pp2(void *a0, const void *a1) { (void)a0; (void)a1; return NULL; }
s32   av1_s73ph_c_0022ad68_ipp(void *a0, const void *a1) { (void)a0; (void)a1; return 0; }
void  av1_s73ph_c_0022adc8_vp2(void *a0, const void *a1) { (void)a0; (void)a1; }
const char *av1_s73ph_c_0022ce70_pp(const char *a0, const char *a1) { (void)a0; (void)a1; return a0; }
void *av1_s73ph_c_0022ec28_p3(void *a0, const char *a1, s32 a2) { (void)a0; (void)a1; (void)a2; return NULL; }
void  av1_s73ph_c_0022ee80_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void *av1_s73ph_c_0022efe8_p2(void *a0, void *a1) { (void)a0; (void)a1; return NULL; }
void  av1_s73ph_c_002324b8_vp(void *a0) { (void)a0; }
void  av1_s73ph_c_00246880_vp(void *a0) { (void)a0; }
void  av1_s73ph_c_00248b80_vp(void *a0) { (void)a0; }
void  av1_s73ph_c_0024b350_vp3(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
s32   av1_s73ph_c_0024b828_ip2(void *a0, void *a1) { (void)a0; (void)a1; return 0; }
u32   av1_s73ph_c_0024bc68_u3(void *a0, u32 a1, u32 a2) { (void)a0; (void)a1; (void)a2; return 0U; }
void  av1_s73ph_c_0024c1b0_vp3(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void  av1_s73ph_c_002548c0_v0(void) {}
void  av1_s73ph_c_00256f20_vp(void *a0) { (void)a0; }
void  av1_s73ph_c_0025ab20_v0(void) {}
void  av1_s73ph_c_0025bcf8_vp(void *a0) { (void)a0; }
void  av1_s73ph_c_0025c428_v8(u16 a0, s32 a1, s32 a2, s32 a3, s32 t0, void *t1, s32 t2) { (void)a0; (void)a1; (void)a2; (void)a3; (void)t0; (void)t1; (void)t2; }
void  av1_s73ph_c_0025dc70_vp3(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
void  av1_s73ph_c_00268098_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void  av1_s73ph_c_002681f8_vp(void *a0) { (void)a0; }
void  av1_s73ph_c_00268208_vp(void *a0) { (void)a0; }
s32   av1_s73ph_c_00268218_ip4(void *a0, void *a1, void *a2, void *a3) { (void)a0; (void)a1; (void)a2; (void)a3; return 0; }
void *av1_s73ph_c_00269100_p2(void *a0, void *a1) { (void)a0; (void)a1; return NULL; }
void  av1_s73ph_c_0026d020_vpf3(void *a0, f32 a1, f32 a2, f32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
void  av1_s73ph_c_0026d198_vp3(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void  av1_s73ph_c_00285580_vp(void *a0) { (void)a0; }
void *av1_s73ph_c_002c4608_p3(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; return NULL; }
void  av1_s73ph_c_002c6828_vp2(void *a0, const void *a1) { (void)a0; (void)a1; }
s32   av1_s73ph_c_002c6b10_ip3(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; return 0; }
void  av1_s73ph_c_00380d34_vppi(void *a0, const void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
s32   av1_s73ph_c_00382258_ipp3(const void *a0, const void *a1, ...) { (void)a0; (void)a1; return 0; }
void  av1_s73ph_c_0038b6e0_vi(s32 a0) { (void)a0; }
void  av1_s73ph_c_002269d0_vp4(void *a0, const void *a1, void *a2, void *a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
void  av1_s73ph_c_0022f660_vp(const void *a0) { (void)a0; }
void  av1_s73ph_c_002324b8_vp_w5(void *a0) { (void)a0; }
void  av1_s73ph_c_0023e240_vp(void *a0) { (void)a0; }
void  av1_s73ph_c_00245cc0_vp(void *a0) { (void)a0; }
void  av1_s73ph_c_0024f668_v4(s32 a0, s32 a1, s32 a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
void  av1_s73ph_c_002507c0_vf3(f32 a0, f32 a1, f32 a2) { (void)a0; (void)a1; (void)a2; }
s16   av1_s73ph_c_00253cd0_spi(void *a0, s32 a1) { (void)a0; (void)a1; return 0; }
void  av1_s73ph_c_002583e0_v8(void *a0, s32 a1, s16 a2, u8 a3, u8 a4, u8 a5, u8 a6, s32 a7) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7;
}
s32   av1_s73ph_c_00258438_i4(void *a0, s32 a1, const void *a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; return 0; }
void  av1_s73ph_c_00258550_vpppf(void *a0, void *a1, void *a2, f32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
s32   av1_s73ph_c_00258f30_ippi(void *a0, const void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; return 0; }
s32   av1_s73ph_c_0025c840_iu(u16 a0) { (void)a0; return 0; }
s32   av1_s73ph_c_0025c9a0_iu(u16 a0) { (void)a0; return 0; }
s32   av1_s73ph_c_00267d70_ipp(void *a0, void *a1) { (void)a0; (void)a1; return 0; }
void  av1_s73ph_c_00269388_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void  av1_s73ph_c_0026d258_vp3(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void  av1_s73ph_c_0026f968_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void *av1_s73ph_c_002743a0_pp2(void *a0, void *a1) { (void)a0; (void)a1; return NULL; }
void  av1_s73ph_c_00277c88_vp(void *a0) { (void)a0; }
void  av1_s73ph_c_0027b940_vp(void *a0) { (void)a0; }
void  av1_s73ph_c_00282918_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void  av1_s73ph_c_00282978_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void  av1_s73ph_c_00286768_vp(void *a0) { (void)a0; }
void *av1_s73ph_c_0028c110_pii(const void *a0, s32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; return NULL; }
void *av1_s73ph_c_0028d5c0_p4(s32 a0, const void *a1, void *a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; return NULL; }
void  av1_s73ph_c_002b2cd8_vp(void *a0) { (void)a0; }
void  av1_s73ph_c_002b2d18_vi(s32 a0) { (void)a0; }
void  av1_s73ph_c_002b2d60_vi(s32 a0) { (void)a0; }
void  av1_s73ph_c_002b2da0_vp(void *a0) { (void)a0; }
void  av1_s73ph_c_002b2e10_vi(s32 a0) { (void)a0; }
#if defined(__mips__)
typedef unsigned int Av1S73PhExtU128 __attribute__((mode(TI)));
void  av1_s73ph_c_002855b0_v3(Av1S73PhExtU128 a0, Av1S73PhExtU128 a1, void *a2) { (void)a0; (void)a1; (void)a2; }
#else
void  av1_s73ph_c_002855b0_v3(const void *a0, const void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
#endif
