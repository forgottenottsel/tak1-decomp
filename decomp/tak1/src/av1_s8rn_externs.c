#include "ps2_types.h"

/* Host extern shims for Sprint 8 Renderer (av1_s8rn_*). */

#if !defined(__mips__)
#include <string.h>
#define AV1_S8RN_PTR32_CAP 4096U
#define AV1_S8RN_PTR32_MAGIC 0xA1800000U
#define AV1_S8RN_FN32_CAP 1024U
#define AV1_S8RN_FN32_MAGIC 0xB1800000U

typedef void (*Av1S8RnAnyFn)(void);

typedef struct {
    uintptr_t key;
    u32 tag;
    const void *val;
} Av1S8RnPtr32Slot;

typedef struct {
    uintptr_t key;
    u32 tag;
    Av1S8RnAnyFn fn;
} Av1S8RnFn32Slot;

static Av1S8RnPtr32Slot g_av1_s8rn_ptr32_tbl[AV1_S8RN_PTR32_CAP];
static u32 g_av1_s8rn_ptr32_cursor = 0U;
static Av1S8RnFn32Slot g_av1_s8rn_fn32_tbl[AV1_S8RN_FN32_CAP];
static u32 g_av1_s8rn_fn32_cursor = 0U;

void av1_s8rn_ptr32_write(void *base, s32 off, const void *val);
void *av1_s8rn_ptr32_read(const void *base, s32 off);
void av1_s8rn_fn32_write(void *base, s32 off, Av1S8RnAnyFn fn);
Av1S8RnAnyFn av1_s8rn_fn32_read(const void *base, s32 off);

void av1_s8rn_ptr32_write(void *base, s32 off, const void *val) {
    u8 *dst;
    uintptr_t key;
    u32 cur_tag = 0U;
    u32 idx;
    u32 probe;
    u32 chosen;

    if (base == NULL) {
        return;
    }
    dst = (u8 *)base + (s64)off;
    key = (uintptr_t)dst;

    if (val == NULL) {
        for (probe = 0U; probe < AV1_S8RN_PTR32_CAP; probe++) {
            idx = (u32)(((key >> 2) ^ (key >> 14)) + probe) & (AV1_S8RN_PTR32_CAP - 1U);
            if (g_av1_s8rn_ptr32_tbl[idx].key == key) {
                g_av1_s8rn_ptr32_tbl[idx].key = 0U;
                g_av1_s8rn_ptr32_tbl[idx].tag = 0U;
                g_av1_s8rn_ptr32_tbl[idx].val = NULL;
                break;
            }
            if (g_av1_s8rn_ptr32_tbl[idx].key == 0U) {
                break;
            }
        }
        memset(dst, 0, 4U);
        return;
    }

    memcpy(&cur_tag, dst, 4U);
    if ((cur_tag & 0xffff0000U) == AV1_S8RN_PTR32_MAGIC) {
        idx = cur_tag & (AV1_S8RN_PTR32_CAP - 1U);
        if (g_av1_s8rn_ptr32_tbl[idx].tag == cur_tag &&
            g_av1_s8rn_ptr32_tbl[idx].key == key) {
            g_av1_s8rn_ptr32_tbl[idx].val = val;
            return;
        }
    }

    chosen = AV1_S8RN_PTR32_CAP;
    for (probe = 0U; probe < AV1_S8RN_PTR32_CAP; probe++) {
        idx = (u32)(((key >> 2) ^ (key >> 14)) + probe) & (AV1_S8RN_PTR32_CAP - 1U);
        if (g_av1_s8rn_ptr32_tbl[idx].key == key) {
            chosen = idx;
            break;
        }
        if (chosen == AV1_S8RN_PTR32_CAP && g_av1_s8rn_ptr32_tbl[idx].key == 0U) {
            chosen = idx;
        }
    }
    if (chosen == AV1_S8RN_PTR32_CAP) {
        chosen = g_av1_s8rn_ptr32_cursor & (AV1_S8RN_PTR32_CAP - 1U);
        g_av1_s8rn_ptr32_cursor++;
    }
    cur_tag = AV1_S8RN_PTR32_MAGIC | chosen;
    g_av1_s8rn_ptr32_tbl[chosen].key = key;
    g_av1_s8rn_ptr32_tbl[chosen].tag = cur_tag;
    g_av1_s8rn_ptr32_tbl[chosen].val = val;
    memcpy(dst, &cur_tag, 4U);
}

void *av1_s8rn_ptr32_read(const void *base, s32 off) {
    const u8 *src;
    uintptr_t key;
    u32 lo = 0U;

    if (base == NULL) {
        return NULL;
    }
    src = (const u8 *)base + (s64)off;
    key = (uintptr_t)src;
    memcpy(&lo, src, sizeof(lo));
    if (lo == 0U) {
        return NULL;
    }
    if ((lo & 0xffff0000U) == AV1_S8RN_PTR32_MAGIC) {
        u32 idx = lo & (AV1_S8RN_PTR32_CAP - 1U);
        if (g_av1_s8rn_ptr32_tbl[idx].tag == lo &&
            g_av1_s8rn_ptr32_tbl[idx].key == key) {
            return (void *)(uintptr_t)g_av1_s8rn_ptr32_tbl[idx].val;
        }
    }
    return NULL;
}

void av1_s8rn_fn32_write(void *base, s32 off, Av1S8RnAnyFn fn) {
    u8 *dst;
    uintptr_t key;
    u32 cur_tag = 0U;
    u32 idx;
    u32 probe;
    u32 chosen;

    if (base == NULL) {
        return;
    }
    dst = (u8 *)base + (s64)off;
    key = (uintptr_t)dst;

    if (fn == NULL) {
        for (probe = 0U; probe < AV1_S8RN_FN32_CAP; probe++) {
            idx = (u32)(((key >> 2) ^ (key >> 14)) + probe) & (AV1_S8RN_FN32_CAP - 1U);
            if (g_av1_s8rn_fn32_tbl[idx].key == key) {
                g_av1_s8rn_fn32_tbl[idx].key = 0U;
                g_av1_s8rn_fn32_tbl[idx].tag = 0U;
                g_av1_s8rn_fn32_tbl[idx].fn = NULL;
                break;
            }
            if (g_av1_s8rn_fn32_tbl[idx].key == 0U) {
                break;
            }
        }
        memset(dst, 0, 4U);
        return;
    }

    memcpy(&cur_tag, dst, 4U);
    if ((cur_tag & 0xffff0000U) == AV1_S8RN_FN32_MAGIC) {
        idx = cur_tag & (AV1_S8RN_FN32_CAP - 1U);
        if (g_av1_s8rn_fn32_tbl[idx].tag == cur_tag &&
            g_av1_s8rn_fn32_tbl[idx].key == key) {
            g_av1_s8rn_fn32_tbl[idx].fn = fn;
            return;
        }
    }

    chosen = AV1_S8RN_FN32_CAP;
    for (probe = 0U; probe < AV1_S8RN_FN32_CAP; probe++) {
        idx = (u32)(((key >> 2) ^ (key >> 14)) + probe) & (AV1_S8RN_FN32_CAP - 1U);
        if (g_av1_s8rn_fn32_tbl[idx].key == key) {
            chosen = idx;
            break;
        }
        if (chosen == AV1_S8RN_FN32_CAP && g_av1_s8rn_fn32_tbl[idx].key == 0U) {
            chosen = idx;
        }
    }
    if (chosen == AV1_S8RN_FN32_CAP) {
        chosen = g_av1_s8rn_fn32_cursor & (AV1_S8RN_FN32_CAP - 1U);
        g_av1_s8rn_fn32_cursor++;
    }
    cur_tag = AV1_S8RN_FN32_MAGIC | chosen;
    g_av1_s8rn_fn32_tbl[chosen].key = key;
    g_av1_s8rn_fn32_tbl[chosen].tag = cur_tag;
    g_av1_s8rn_fn32_tbl[chosen].fn = fn;
    memcpy(dst, &cur_tag, 4U);
}

Av1S8RnAnyFn av1_s8rn_fn32_read(const void *base, s32 off) {
    const u8 *src;
    uintptr_t key;
    u32 lo = 0U;

    if (base == NULL) {
        return NULL;
    }
    src = (const u8 *)base + (s64)off;
    key = (uintptr_t)src;
    memcpy(&lo, src, sizeof(lo));
    if (lo == 0U) {
        return NULL;
    }
    if ((lo & 0xffff0000U) == AV1_S8RN_FN32_MAGIC) {
        u32 idx = lo & (AV1_S8RN_FN32_CAP - 1U);
        if (g_av1_s8rn_fn32_tbl[idx].tag == lo &&
            g_av1_s8rn_fn32_tbl[idx].key == key) {
            return g_av1_s8rn_fn32_tbl[idx].fn;
        }
    }
    return NULL;
}

/* Host scratchpad & globals */
OPENTAK_ALIGNED(16) u8 av1_s8rn_host_spad[16384] = { 0U };
u32 av1_s8rn_g_70002080 = 0U;
u32 av1_s8rn_g_70002084 = 0U;
u8 av1_s8rn_g_700023d0[64] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8rn_g_003e5700[256] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8rn_g_004374b0[256] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8rn_g_00441188[256] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8rn_g_004412d0[256] = { 0U };
f32 av1_s8rn_gp_00428218 = 0.0f;
f32 av1_s8rn_gp_0042821c = 0.0f;
f32 av1_s8rn_gp_00428220 = 0.0f;
f32 av1_s8rn_gp_00428224 = 0.0f;
f32 av1_s8rn_gp_00428228 = 0.0f;
f32 av1_s8rn_gp_0042822c = 0.0f;
f32 av1_s8rn_gp_0042818c = 0.0f;
f32 av1_s8rn_gp_00428190 = 0.0f;
u32 av1_s8rn_gp_00428ad0 = 0U;
void *av1_s8rn_gp_00428ad4 = NULL;
void *av1_s8rn_gp_00429668 = NULL;
void *av1_s8rn_gp_00429b78 = NULL;
u8 av1_s8rn_gp_00429bfc = 0U;
OPENTAK_ALIGNED(8) u8 av1_s8rn_g_0044117c[64] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8rn_g_0044119c[64] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8rn_g_00440c80[128] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8rn_g_00440f30[512] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s8rn_g_004412a8[128] = { 0U };
struct { void *f0; u8 f4; u8 pad5[11]; } av1_s8rn_g_0042cb64 = { NULL, 0U, { 0U } };
s32 av1_s8rn_gp_00428ae0 = 0;
s32 av1_s8rn_gp_00428ae8[2] = { 0 };
u8 av1_s8rn_gp_00428af8[4] = { 0U };
u8 av1_s8rn_gp_00428afb = 0U;

/* Host function shims */
void *av1_s8rn_c_0021ca78_puu(u32 a0, u32 a1, u32 a2) { (void)a0; (void)a1; (void)a2; return NULL; }
u32 av1_s8rn_c_0021d098_up(void *p) { (void)p; return 0U; }
void *av1_s8rn_c_0021d158_pu(u32 n) { (void)n; return NULL; }
void av1_s8rn_c_0021d2b8_vp(void *p) { (void)p; }
void av1_s8rn_c_0021d348_vp(void *p) { (void)p; }
void av1_s8rn_c_0021f030_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s8rn_c_0021f078_vppii(void *a0, void *a1, s32 a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
void av1_s8rn_c_0021f1c8_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void *av1_s8rn_c_0021f320_pp(void *a0) { (void)a0; return NULL; }
void av1_s8rn_c_0021f390_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s8rn_c_0022bfe8_viipp(void *a0, s32 a1, void *a2, void *a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
void *av1_s8rn_c_0023e8c8_v4(void *a0, void *a1, void *a2, void *a3) { (void)a0; (void)a1; (void)a2; (void)a3; return NULL; }
void av1_s8rn_c_00253438_vi(s32 a0) { (void)a0; }
void av1_s8rn_c_00286bd8_vppu(void *a0, void *a1, u32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s8rn_c_0028b400_vv(void) {}
void av1_s8rn_c_0028b628_v7(void *a0, u32 a1, void *a2, s32 a3, s32 a4, s32 a5, u32 a6) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
}
void av1_s8rn_c_0028b9d0_vp(void *a0) { (void)a0; }
void *av1_s8rn_c_0028ba78_pi(s32 a0) { (void)a0; return NULL; }
void *av1_s8rn_c_0028baa0_pv(void) { return NULL; }
s32 av1_s8rn_c_0028bc20_i8(void *a0, u32 a1, void *a2, s32 a3, s32 a4, s32 a5, void *a6, s32 a7) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7; return 0;
}
s32 av1_s8rn_c_0028bca0_iv(void) { return 0; }
s32 av1_s8rn_c_0028bd78_iup(u32 a0, void *a1) { (void)a0; (void)a1; return 0; }
u32 av1_s8rn_c_0028c0d0_up(void *a0) { (void)a0; return 0U; }
void av1_s8rn_c_0028d090_vpu(void *a0, u32 a1) { (void)a0; (void)a1; }
void *av1_s8rn_c_0028d5c0_p4(u32 a0, const char *a1, void *a2, s32 a3) {
    (void)a0; (void)a1; (void)a2; (void)a3; return NULL;
}
u32 av1_s8rn_c_0028d600_iuup(u32 a0, u32 a1, void *a2) { (void)a0; (void)a1; (void)a2; return 0U; }
s32 av1_s8rn_c_0028e390_vp(void *a0) { (void)a0; return 0; }
s32 av1_s8rn_c_0028e3a0_vp(void *a0) { (void)a0; return 0; }
s32 av1_s8rn_c_0028e668_ipi(void *a0, s32 a1) { (void)a0; (void)a1; return 0; }
void av1_s8rn_c_0028f398_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void *av1_s8rn_c_002982a8_vp(void *a0) { (void)a0; return NULL; }
void av1_s8rn_c_002984d0_vppp(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
s32 av1_s8rn_c_00298878_ipp(void *a0, void *a1) { (void)a0; (void)a1; return 0; }
void av1_s8rn_c_002988b0_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s8rn_c_00298da0_vppp(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
void av1_s8rn_c_00298f80_vp(void *a0) { (void)a0; }
void av1_s8rn_c_0029a8d0_vp(void *a0) { (void)a0; }
void av1_s8rn_c_0029aa40_vp(void *a0) { (void)a0; }
void av1_s8rn_c_0029d7b8_vu(u32 a0) { (void)a0; }
s32 av1_s8rn_c_0029d8a0_iu(u32 a0) { (void)a0; return 0; }
void av1_s8rn_c_0029ff90_vp(void *a0) { (void)a0; }
void av1_s8rn_c_0029ffd0_vp(void *a0) { (void)a0; }
void av1_s8rn_c_002a0f28_vp(void *a0) { (void)a0; }
void av1_s8rn_c_002a1420_vp(void *a0) { (void)a0; }
void av1_s8rn_c_002a2cd0_vui(u32 a0, s32 a1) { (void)a0; (void)a1; }
void av1_s8rn_c_002a8b38_vp(void *a0) { (void)a0; }
void av1_s8rn_c_002a8ba0_vp(void *a0) { (void)a0; }
void av1_s8rn_c_002aa0b8_vp(void *a0) { (void)a0; }
void av1_s8rn_c_002ae3e8_vpii(void *a0, s32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s8rn_c_002ae948_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s8rn_c_002b2cd8_vp(void *a0) { (void)a0; }
void av1_s8rn_c_002b2d18_vi(s32 a0) { (void)a0; }
void av1_s8rn_c_002b2d60_vi(s32 a0) { (void)a0; }
void av1_s8rn_c_00377868_vp(void *a0) { (void)a0; }
void av1_s8rn_c_00380d34_vppi(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s8rn_c_00380e38_vpii(void *a0, s32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s8rn_c_00380ef8_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s8rn_c_0038131c_vpp(char *dst, const char *src) { (void)dst; (void)src; }
u32 av1_s8rn_c_00381438_up(const char *s) {
    u32 n = 0U;
    if (s != NULL) { while (s[n] != '\0') { n++; } }
    return n;
}
s32 av1_s8rn_c_00381740_ippi(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; return 0; }
void av1_s8rn_c_00381908_vppi(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s8rn_c_00383070_vppp(char *dst, const void *fmt, void *ap) { (void)dst; (void)fmt; (void)ap; }
void av1_s8rn_c_00385348_vp(void *a0) { (void)a0; }
char *av1_s8rn_c_003854b0_ppp(void *a0, void *a1) { (void)a0; (void)a1; return NULL; }
void av1_s8rn_c_0038b6e0_vi(s32 a0) { (void)a0; }
void av1_s8rn_c_003949b0_vv(void) {}
s32 av1_s8rn_c_0021c400_iv(void) { return 0; }
void av1_s8rn_c_002212a0_vii(s32 a0, s32 a1) { (void)a0; (void)a1; }
s32 av1_s8rn_c_0022ce28_ii(s32 c, void *tbl) { (void)c; (void)tbl; return 0; }
void *av1_s8rn_c_00257d70_pi(s32 a0) { (void)a0; return NULL; }
void av1_s8rn_c_0026d978_vppp(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
void av1_s8rn_c_0026fd00_vp(void *a0) { (void)a0; }
void av1_s8rn_c_00377398_vp(void *a0) { (void)a0; }
void av1_s8rn_c_00377418_vp(void *a0) { (void)a0; }
u8 av1_s8rn_g_004373e0[64] = { 0U };
s32 av1_s8rn_c_002126d0_if(f32 x) { return (s32)x; }
void av1_s8rn_c_00246880_vp(void *a0) { (void)a0; }
u32 av1_s8rn_c_0024bc68_uuu(void *a0, u32 a1, u32 a2) { (void)a0; (void)a1; (void)a2; return 0U; }
void av1_s8rn_c_002548c0_vv(void) {}
void av1_s8rn_c_0025ab20_vv(void) {}
void av1_s8rn_c_0025bcf8_vp(void *a0) { (void)a0; }
void av1_s8rn_c_0025beb8_vp(void *a0) { (void)a0; }
void av1_s8rn_c_00253a48_vu(u32 a0) { (void)a0; }
u8 av1_s8rn_g_0040f678[32] = { 0U };
u8 av1_s8rn_g_004102f0[64] = { 0U };
u8 av1_s8rn_g_00410420[64] = { 0U };
u8 av1_s8rn_g_00429020[8] = "tables/";
const char av1_s8rn_g_00429028[] = ".tbd";
f32 av1_s8rn_g_0043f9bc = 0.0f;
void av1_s8rn_c_002174f0_vpi(const void *a0, u32 a1) { (void)a0; (void)a1; }
void av1_s8rn_c_00222528_vv(void) {}
void av1_s8rn_c_002269d0_v4(void *a0, void *a1, void *a2, void *a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
const char *av1_s8rn_c_0022ce70_pp(const char *s) { return s; }
void av1_s8rn_c_00252c58_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
u32 av1_s8rn_c_0025ab70_uv(void) { return 0U; }
void av1_s8rn_c_0025abc8_vui(u32 a0, s32 a1) { (void)a0; (void)a1; }
void av1_s8rn_c_0025ae58_vp(void *a0) { (void)a0; }
void av1_s8rn_c_0025c428_v7(u32 a0, s32 a1, u32 a2, s32 a3, s32 a4, void *a5, s32 a6) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
}
void av1_s8rn_c_00258298_vp(void *a0) { (void)a0; }
void av1_s8rn_c_002582c0_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s8rn_c_0025d278_vp(void *a0) { (void)a0; }
void av1_s8rn_c_0025d288_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s8rn_c_00277c88_vp(void *a0) { (void)a0; }
void av1_s8rn_c_0027b940_vp(void *a0) { (void)a0; }
void av1_s8rn_c_00282908_vp(void *a0) { (void)a0; }
void av1_s8rn_c_00282918_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s8rn_c_00282968_vp(void *a0) { (void)a0; }
void av1_s8rn_c_00282978_vpi(void *a0, s32 a1) { (void)a0; (void)a1; }
s32 av1_s8rn_c_002c6828_ip(void *a0, const char *s) { (void)a0; (void)s; return 0; }
const char av1_s8rn_g_0040f308[] = "";
const char av1_s8rn_g_0040f358[] = "";
const char av1_s8rn_g_0040f3a0[] = "";
const char av1_s8rn_g_0040f3f0[] = "";
const char av1_s8rn_g_0040f438[] = "";
const char av1_s8rn_g_00429678[] = "\\";
const char av1_s8rn_g_00429680[] = ".";
s32 av1_s8rn_gp_00428034 = 0;
void (*av1_s8rn_gp_00428054)(void) = NULL;
void av1_s8rn_c_002174f0_vp4(const void *a0, ...) { (void)a0; }
void av1_s8rn_c_00222388_vv(void) {}
void av1_s8rn_c_002227b0_vv(void) {}
void av1_s8rn_c_0036a7d0_vv(void) {}
void av1_s8rn_c_0036c8b8_vi(s32 a0) { (void)a0; }
void av1_s8rn_c_0036cbb0_vv(void) {}
void av1_s8rn_c_0036cc80_vv(void) {}
void av1_s8rn_c_0036ccb0_vv(void) {}
const char av1_s8rn_g_00428570[] = ".var";
s32 av1_s8rn_c_0022d1b0_ip(const char *s) { (void)s; return 0; }
void av1_s8rn_c_0022ceb0_vp(char *s) { (void)s; }
void *av1_s8rn_c_0025dbb0_ppp(void *a0, void *a1) { (void)a0; (void)a1; return NULL; }
void av1_s8rn_c_0025e300_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
s32 av1_s8rn_c_0025e460_i4(void *a0, void *a1, void *a2, void *a3) { (void)a0; (void)a1; (void)a2; (void)a3; return 0; }
void *av1_s8rn_c_0025e540_ppp(void *a0, void *a1) { (void)a0; (void)a1; return NULL; }
void av1_s8rn_c_0028b818_vp(void *a0) { (void)a0; }
s32 av1_s8rn_c_00287628_ip(const char *path) { (void)path; return 0; }
void av1_s8rn_c_002876a8_vp(char *path) { (void)path; }
#endif
