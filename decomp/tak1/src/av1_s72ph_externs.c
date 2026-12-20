#include "ps2_types.h"

/* Host extern shims for Sprint 7.2 Engine & Physics units (av1_s72ph_*). */

#if !defined(__mips__)
#include <string.h>

typedef struct {
    uintptr_t key;
    u32 p32;
    const void *val;
} Av1S72PhPtr32Slot;

#define AV1_S72PH_PTR32_CAP 4096U
static Av1S72PhPtr32Slot av1_s72ph_ptr32_table[AV1_S72PH_PTR32_CAP];
static u32 av1_s72ph_ptr32_cursor = 0U;

static void av1_s72ph_ptr32_put(uintptr_t key, u32 p32, const void *val) {
    u32 idx = (u32)((key >> 2) ^ (key >> 14)) & (AV1_S72PH_PTR32_CAP - 1U);
    u32 probe;
    for (probe = 0U; probe < AV1_S72PH_PTR32_CAP; probe++) {
        u32 slot = (idx + probe) & (AV1_S72PH_PTR32_CAP - 1U);
        if (av1_s72ph_ptr32_table[slot].key == key || av1_s72ph_ptr32_table[slot].key == 0U) {
            av1_s72ph_ptr32_table[slot].key = key;
            av1_s72ph_ptr32_table[slot].p32 = p32;
            av1_s72ph_ptr32_table[slot].val = val;
            return;
        }
    }
    {
        u32 slot = av1_s72ph_ptr32_cursor & (AV1_S72PH_PTR32_CAP - 1U);
        av1_s72ph_ptr32_cursor++;
        av1_s72ph_ptr32_table[slot].key = key;
        av1_s72ph_ptr32_table[slot].p32 = p32;
        av1_s72ph_ptr32_table[slot].val = val;
    }
}

static int av1_s72ph_ptr32_lookup(const void *base, s32 off, void **out_val, u32 *out_raw32) {
    const u8 *src = (const u8 *)base + (s64)off;
    uintptr_t key = (uintptr_t)src;
    u32 raw32 = 0U;
    u32 idx = (u32)((key >> 2) ^ (key >> 14)) & (AV1_S72PH_PTR32_CAP - 1U);
    u32 probe;
    memcpy(&raw32, src, sizeof(raw32));
    *out_raw32 = raw32;
    for (probe = 0U; probe < AV1_S72PH_PTR32_CAP; probe++) {
        u32 slot = (idx + probe) & (AV1_S72PH_PTR32_CAP - 1U);
        if (av1_s72ph_ptr32_table[slot].key == key) {
            if (av1_s72ph_ptr32_table[slot].p32 == raw32) {
                *out_val = (void *)(uintptr_t)av1_s72ph_ptr32_table[slot].val;
                return 1;
            }
            break;
        }
        if (av1_s72ph_ptr32_table[slot].key == 0U) {
            break;
        }
    }
    return 0;
}

void av1_s72ph_ptr32_write(void *base, s32 off, const void *val);
void *av1_s72ph_ptr32_read(const void *base, s32 off);
void *av1_s72ph_ptr_read(const void *base, s32 off);

void av1_s72ph_ptr32_write(void *base, s32 off, const void *val) {
    u8 *dst;
    u32 p32;
    if (base == NULL) {
        return;
    }
    dst = (u8 *)base + (s64)off;
    p32 = (u32)(uintptr_t)val;
    memcpy(dst, &p32, sizeof(p32));
    av1_s72ph_ptr32_put((uintptr_t)dst, p32, val);
}

void *av1_s72ph_ptr32_read(const void *base, s32 off) {
    void *v = NULL;
    u32 raw32 = 0U;
    if (base == NULL) {
        return NULL;
    }
    if (av1_s72ph_ptr32_lookup(base, off, &v, &raw32)) {
        return v;
    }
    if (raw32 == 0U) {
        return NULL;
    }
    return NULL;
}

void *av1_s72ph_ptr_read(const void *base, s32 off) {
    void *v = NULL;
    u32 raw32 = 0U;
    if (base == NULL) {
        return NULL;
    }
    if (av1_s72ph_ptr32_lookup(base, off, &v, &raw32)) {
        return v;
    }
    if (raw32 == 0U) {
        return NULL;
    }
    return NULL;
}

u8 av1_s72ph_host_spr[16384] = { 0U };

#endif

/* Globals and host extern shims */
u8  av1_s72ph_g_003e5700[256] = { 0U };
f32 av1_s72ph_g_00428aac[3] = { 0.0f, 0.0f, 0.0f };
s32 av1_s72ph_g_004285bc = 0;
u8  av1_s72ph_g_00437330[1024] = { 0U };
u8  av1_s72ph_g_004374b0[256] = { 0U };
u8  av1_s72ph_g_00437580[64] = { 0U };
u8  av1_s72ph_g_00441118[16] = { 0U };
u8  av1_s72ph_g_004442a8[64] = { 0U };
u8  av1_s72ph_g_70000000[16384] = { 0U };

void *av1_s72ph_gp_0042806c = NULL;
void *av1_s72ph_gp_00428070 = NULL;
void *av1_s72ph_gp_00428074 = NULL;
u32   av1_s72ph_gp_00428210 = 0U;
void *av1_s72ph_gp_004283ac = NULL;
void *av1_s72ph_gp_004285bc = NULL;
void *av1_s72ph_gp_004285c0 = NULL;
s32   av1_s72ph_gp_004289e4 = 0;
u32   av1_s72ph_gp_00428a78 = 0U;
f32   av1_s72ph_gp_00428aa8 = 0.0f;
u8    av1_s72ph_gp_00428ac4 = 0U;
void *av1_s72ph_gp_00428b10 = NULL;

const u8 av1_s72ph_ro_00408eb0[16] = { 0U };
const u8 av1_s72ph_ro_0040d3c0[16] = { 0U };
const u8 av1_s72ph_ro_0040d5a8[16] = { 0U };
const u8 av1_s72ph_ro_0040df30[16] = { 0U };
const u8 av1_s72ph_ro_0040e620[16] = { 0U };
const u8 av1_s72ph_ro_0040e788[16] = { 0U };
const u8 av1_s72ph_ro_0040e9c8[16] = { 0U };
const u8 av1_s72ph_ro_0040ea10[16] = { 0U };
const u8 av1_s72ph_ro_0040ea58[16] = { 0U };
const u8 av1_s72ph_ro_00428468[16] = { 0U };
const u8 av1_s72ph_ro_00428578[16] = { 0U };
const u8 av1_s72ph_ro_00428580[16] = { 0U };
const u8 av1_s72ph_ro_00428588[16] = { 0U };
const u8 av1_s72ph_ro_004285c8[16] = { 0U };
const u8 av1_s72ph_ro_00428628[16] = { 0U };
const u8 av1_s72ph_ro_004288c8[16] = { 0U };

f64   av1_s72ph_c_00212798_pf(f32 a0) { (void)a0; return 0.0; }
void *av1_s72ph_c_00212b58_p0(void) { return NULL; }
f32   av1_s72ph_c_00214640_fp(void *a0) { (void)a0; return 0.0f; }
void *av1_s72ph_c_0021d158_pi(s32 a0) { (void)a0; return NULL; }
void *av1_s72ph_c_0021d208_ret(s32 a0) { (void)a0; return NULL; }
void  av1_s72ph_c_0021d2b8_vp(void *a0) { (void)a0; }
void  av1_s72ph_c_0021d348_vp(void *a0) { (void)a0; }
void  av1_s72ph_c_0021f1c8_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void  av1_s72ph_c_00223568_vi(s32 a0) { (void)a0; }
void  av1_s72ph_c_00223af8_vp(void *a0) { (void)a0; }
void *av1_s72ph_c_00226b80_pp(void *a0) { (void)a0; return NULL; }
void *av1_s72ph_c_0022aa80_pp(void *a0, const void *a1) { (void)a0; (void)a1; return NULL; }
void  av1_s72ph_c_0022adc8_vpp(void *a0, const void *a1) { (void)a0; (void)a1; }
void *av1_s72ph_c_0022cf20_ppp(void *a0, void *a1) { (void)a0; (void)a1; return NULL; }
void *av1_s72ph_c_0022d2f0_p9(void *a0, void *a1, void *a2, void *a3, const void *a4, void *a5, void *a6, void *a7, void *a8) {
    (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7; (void)a8;
    return a0;
}
void *av1_s72ph_c_0022d378_p10(void *a0, void *a1, void *a2, void *a3, const void *a4, void *a5, void *a6, u32 a7, void *a8, void *a9) {
    (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7; (void)a8; (void)a9;
    return a0;
}
s32   av1_s72ph_c_0022d6c0_ip(void *a0) { (void)a0; return 0; }
void  av1_s72ph_c_0022d870_viipp(void *a0, s32 a1, void *a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
void *av1_s72ph_c_0022de00_vipppp(void *a0, s32 a1, void *a2, void *a3, void *a4, void *a5) { (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; return a0; }
void *av1_s72ph_c_0022df60_p5(void *a0, void *a1, void *a2, void *a3, void *a4) {
    (void)a1; (void)a2; (void)a3; (void)a4;
    return a0;
}
s32   av1_s72ph_c_0022f070_ipp(void *a0, void *a1) { (void)a0; (void)a1; return 0; }
s32   av1_s72ph_c_0022f2b0_ipp(void *a0, const void *a1) { (void)a0; (void)a1; return -1; }
void  av1_s72ph_c_0022f380_vppp(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
s32   av1_s72ph_c_0022f730_ip(void) { return 0; }
void  av1_s72ph_c_002308a8_vp(void *a0) { (void)a0; }
void  av1_s72ph_c_0023e978_vp(void *a0) { (void)a0; }
void  av1_s72ph_c_00241290_vp(void *a0) { (void)a0; }
void *av1_s72ph_c_00245ee8_vpppp(void *a0, void *a1, void *a2, void *a3) { (void)a0; (void)a1; (void)a2; (void)a3; return NULL; }
void  av1_s72ph_c_00246508_vppp(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
void  av1_s72ph_c_00248c90_vp(void *a0) { (void)a0; }
void *av1_s72ph_c_0024b518_vppppp(void *a0, void *a1, void *a2, void *a3, void *a4) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; return NULL; }
void  av1_s72ph_c_0024be98_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void *av1_s72ph_c_0024c1a0_vp(void *a0) { return a0; }
s32   av1_s72ph_c_0024d540_ip(void *a0) { (void)a0; return 0; }
s32   av1_s72ph_c_0024d570_i0(void) { return 0; }
void  av1_s72ph_c_0024d998_vii(s32 a0, s32 a1) { (void)a0; (void)a1; }
void  av1_s72ph_c_0024f668_vpppp(void *a0, void *a1, void *a2, void *a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
f32   av1_s72ph_c_00250598_f0(void) { return 0.0f; }
void  av1_s72ph_c_00252c30_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void  av1_s72ph_c_00252e90_vpu(void *a0, u16 a1) { (void)a0; (void)a1; }
void  av1_s72ph_c_0025ac08_iu(u16 a0, s32 a1) { (void)a0; (void)a1; }
void  av1_s72ph_c_0025adc0_vip(s32 a0, void *a1) { (void)a0; (void)a1; }
void *av1_s72ph_c_0025b0d0_pppp(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; return NULL; }
void *av1_s72ph_c_0025d3d8_p4(void *a0, void *a1, void *a2, void *a3) { (void)a1; (void)a2; (void)a3; return a0; }
f32   av1_s72ph_c_00271858_fpf(void *a0, f32 a1) { (void)a0; (void)a1; return 0.0f; }
s32   av1_s72ph_c_0028c110_ipii(void *a0, s32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; return 0; }
void *av1_s72ph_c_0028c110_ppp(void *a0, s32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; return NULL; }
void *av1_s72ph_c_0028d5c0_pipii(s32 a0, const void *a1, s32 a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; return NULL; }
void *av1_s72ph_c_0028d5c0_pippp(s32 a0, const void *a1, void *a2, void *a3) { (void)a0; (void)a1; (void)a2; (void)a3; return NULL; }
void  av1_s72ph_c_002c3920_vpiiii(void *a0, s32 a1, s32 a2, s32 a3, s32 a4) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; }
s32   av1_s72ph_c_002f49d8_ip(void *a0) { (void)a0; return -1; }
void  av1_s72ph_c_00343ab0_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void  av1_s72ph_c_00377330_vp(void *a0) { (void)a0; }
s32   av1_s72ph_c_003811d0_ipp(const void *a0, const void *a1) { (void)a0; (void)a1; return 0; }
void  av1_s72ph_c_0038131c_vpp(void *a0, const void *a1) { (void)a0; (void)a1; }
s32   av1_s72ph_c_00381438_ip(const void *a0) { (void)a0; return 0; }
void  av1_s72ph_c_00381908_vppi(void *a0, const void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
s32   av1_s72ph_c_003821d0_vppp(void *a0, const void *a1, ...) { (void)a0; (void)a1; return 0; }
void *av1_s72ph_c_00383178_pp(const void *a0) { (void)a0; return NULL; }
s32   av1_s72ph_c_00385298_ipp(const char *a0, const char *a1) { (void)a0; (void)a1; return -1; }
void  av1_s72ph_c_003949b0_v0(void) {}

/* Unmatched S7.2 targets moved to extern shims so callers still link */
void av1_s72ph_0022d480(void *self, const char *s);
void av1_s72ph_002468a8(void *self, s32 a1);

void av1_s72ph_0022d480(void *self, const char *s) {
    (void)self;
    (void)s;
}

void av1_s72ph_002468a8(void *self, s32 a1) {
    (void)self;
    (void)a1;
}
