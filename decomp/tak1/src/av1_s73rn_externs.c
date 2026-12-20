#include "ps2_types.h"

/* Host extern shims for Sprint 7.3 Renderer / Scene / Scripts (av1_s73rn_*). */

#if !defined(__mips__)
#include <string.h>
#define AV1_S73RN_PTR32_CAP 4096U
#define AV1_S73RN_PTR32_MAGIC 0xA1730000U
#define AV1_S73RN_FN32_CAP 1024U
#define AV1_S73RN_FN32_MAGIC 0xB1730000U

typedef void (*Av1S73RnAnyFn)(void);

typedef struct {
    uintptr_t key;
    u32 tag;
    const void *val;
} Av1S73RnPtr32Slot;

typedef struct {
    uintptr_t key;
    u32 tag;
    Av1S73RnAnyFn fn;
} Av1S73RnFn32Slot;

static Av1S73RnPtr32Slot g_av1_s73rn_ptr32_tbl[AV1_S73RN_PTR32_CAP];
static u32 g_av1_s73rn_ptr32_cursor = 0U;
static Av1S73RnFn32Slot g_av1_s73rn_fn32_tbl[AV1_S73RN_FN32_CAP];
static u32 g_av1_s73rn_fn32_cursor = 0U;

void av1_s73rn_ptr32_write(void *base, s32 off, const void *val);
void *av1_s73rn_ptr32_read(const void *base, s32 off);
void *av1_s73rn_ptr_read(const void *base, s32 off);
void av1_s73rn_fn32_write(void *base, s32 off, Av1S73RnAnyFn fn);
Av1S73RnAnyFn av1_s73rn_fn32_read(const void *base, s32 off);

void av1_s73rn_ptr32_write(void *base, s32 off, const void *val) {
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
        for (probe = 0U; probe < AV1_S73RN_PTR32_CAP; probe++) {
            idx = (u32)(((key >> 2) ^ (key >> 14)) + probe) & (AV1_S73RN_PTR32_CAP - 1U);
            if (g_av1_s73rn_ptr32_tbl[idx].key == key) {
                g_av1_s73rn_ptr32_tbl[idx].key = 0U;
                g_av1_s73rn_ptr32_tbl[idx].tag = 0U;
                g_av1_s73rn_ptr32_tbl[idx].val = NULL;
                break;
            }
            if (g_av1_s73rn_ptr32_tbl[idx].key == 0U) {
                break;
            }
        }
        memset(dst, 0, 4U);
        return;
    }

    memcpy(&cur_tag, dst, 4U);
    if ((cur_tag & 0xffff0000U) == AV1_S73RN_PTR32_MAGIC) {
        idx = cur_tag & (AV1_S73RN_PTR32_CAP - 1U);
        if (g_av1_s73rn_ptr32_tbl[idx].tag == cur_tag &&
            g_av1_s73rn_ptr32_tbl[idx].key == key) {
            g_av1_s73rn_ptr32_tbl[idx].val = val;
            return;
        }
    }

    chosen = AV1_S73RN_PTR32_CAP;
    for (probe = 0U; probe < AV1_S73RN_PTR32_CAP; probe++) {
        idx = (u32)(((key >> 2) ^ (key >> 14)) + probe) & (AV1_S73RN_PTR32_CAP - 1U);
        if (g_av1_s73rn_ptr32_tbl[idx].key == key) {
            chosen = idx;
            break;
        }
        if (chosen == AV1_S73RN_PTR32_CAP && g_av1_s73rn_ptr32_tbl[idx].key == 0U) {
            chosen = idx;
        }
    }
    if (chosen == AV1_S73RN_PTR32_CAP) {
        chosen = g_av1_s73rn_ptr32_cursor & (AV1_S73RN_PTR32_CAP - 1U);
        g_av1_s73rn_ptr32_cursor++;
    }
    cur_tag = AV1_S73RN_PTR32_MAGIC | chosen;
    g_av1_s73rn_ptr32_tbl[chosen].key = key;
    g_av1_s73rn_ptr32_tbl[chosen].tag = cur_tag;
    g_av1_s73rn_ptr32_tbl[chosen].val = val;
    memcpy(dst, &cur_tag, 4U);
}

void *av1_s73rn_ptr32_read(const void *base, s32 off) {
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
    if ((lo & 0xffff0000U) == AV1_S73RN_PTR32_MAGIC) {
        u32 idx = lo & (AV1_S73RN_PTR32_CAP - 1U);
        if (g_av1_s73rn_ptr32_tbl[idx].tag == lo &&
            g_av1_s73rn_ptr32_tbl[idx].key == key) {
            return (void *)(uintptr_t)g_av1_s73rn_ptr32_tbl[idx].val;
        }
    }
    return NULL;
}

void *av1_s73rn_ptr_read(const void *base, s32 off) {
    return av1_s73rn_ptr32_read(base, off);
}

void av1_s73rn_fn32_write(void *base, s32 off, Av1S73RnAnyFn fn) {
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
        for (probe = 0U; probe < AV1_S73RN_FN32_CAP; probe++) {
            idx = (u32)(((key >> 2) ^ (key >> 14)) + probe) & (AV1_S73RN_FN32_CAP - 1U);
            if (g_av1_s73rn_fn32_tbl[idx].key == key) {
                g_av1_s73rn_fn32_tbl[idx].key = 0U;
                g_av1_s73rn_fn32_tbl[idx].tag = 0U;
                g_av1_s73rn_fn32_tbl[idx].fn = NULL;
                break;
            }
            if (g_av1_s73rn_fn32_tbl[idx].key == 0U) {
                break;
            }
        }
        memset(dst, 0, 4U);
        return;
    }

    memcpy(&cur_tag, dst, 4U);
    if ((cur_tag & 0xffff0000U) == AV1_S73RN_FN32_MAGIC) {
        idx = cur_tag & (AV1_S73RN_FN32_CAP - 1U);
        if (g_av1_s73rn_fn32_tbl[idx].tag == cur_tag &&
            g_av1_s73rn_fn32_tbl[idx].key == key) {
            g_av1_s73rn_fn32_tbl[idx].fn = fn;
            return;
        }
    }

    chosen = AV1_S73RN_FN32_CAP;
    for (probe = 0U; probe < AV1_S73RN_FN32_CAP; probe++) {
        idx = (u32)(((key >> 2) ^ (key >> 14)) + probe) & (AV1_S73RN_FN32_CAP - 1U);
        if (g_av1_s73rn_fn32_tbl[idx].key == key) {
            chosen = idx;
            break;
        }
        if (chosen == AV1_S73RN_FN32_CAP && g_av1_s73rn_fn32_tbl[idx].key == 0U) {
            chosen = idx;
        }
    }
    if (chosen == AV1_S73RN_FN32_CAP) {
        chosen = g_av1_s73rn_fn32_cursor & (AV1_S73RN_FN32_CAP - 1U);
        g_av1_s73rn_fn32_cursor++;
    }
    cur_tag = AV1_S73RN_FN32_MAGIC | chosen;
    g_av1_s73rn_fn32_tbl[chosen].key = key;
    g_av1_s73rn_fn32_tbl[chosen].tag = cur_tag;
    g_av1_s73rn_fn32_tbl[chosen].fn = fn;
    memcpy(dst, &cur_tag, 4U);
}

Av1S73RnAnyFn av1_s73rn_fn32_read(const void *base, s32 off) {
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
    if ((lo & 0xffff0000U) == AV1_S73RN_FN32_MAGIC) {
        u32 idx = lo & (AV1_S73RN_FN32_CAP - 1U);
        if (g_av1_s73rn_fn32_tbl[idx].tag == lo &&
            g_av1_s73rn_fn32_tbl[idx].key == key) {
            return g_av1_s73rn_fn32_tbl[idx].fn;
        }
    }
    return NULL;
}
#endif

/* Extern globals (Wave 1) */
OPENTAK_ALIGNED(8) u8 av1_s73rn_g_00441178[256] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73rn_g_00441200[256] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73rn_g_0044129c[64] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73rn_g_00440c80[256] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73rn_g_004412d0[256] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73rn_g_00441308[256] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73rn_g_00441360[256] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73rn_g_00441380[256] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73rn_g_004413a0[256] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73rn_g_00440d10[1024] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73rn_g_004413d8[256] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73rn_g_0044111c[64] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73rn_g_00440f40[64] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73rn_g_00441158[64] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73rn_g_00441420[64] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73rn_g_00441408[256] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73rn_g_0042ad84[64] = { 0U };
OPENTAK_ALIGNED(8) const u8 av1_s73rn_vt_00411010[64] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73rn_g_0042b988[64] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73rn_g_002c33a8[64] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73rn_g_002c33f8[64] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73rn_g_004283ac[64] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73rn_g_0043f9f0[64] = { 0U };
u8 av1_s73rn_gp_00429828 = 0U;
u32 av1_s73rn_gp_0042cdd8 = 0U;
u32 av1_s73rn_g_0042cdd4[4] = { 0U, 0U, 0U, 0U };
void *av1_s73rn_gp_004283ac = NULL;

/* Extern function shims (Wave 1) */
void *av1_s73rn_c_0028ba78_pi(s32 a0) { (void)a0; return NULL; }
void av1_s73rn_c_0028b818_vp(void *p) { (void)p; }
void *av1_s73rn_c_0028baa0_pv(void) { return NULL; }
u32 av1_s73rn_c_00381438_up(const char *s) {
    u32 n = 0U;
    if (s != NULL) { while (s[n] != '\0') { n++; } }
    return n;
}
void av1_s73rn_c_0021d098_vp(void *p) { (void)p; }
void av1_s73rn_c_00380e38_vpui(void *dst, u32 c, u32 n) {
#if !defined(__mips__)
    if (dst != NULL && n > 0U) { memset(dst, (int)c, n); }
#else
    (void)dst; (void)c; (void)n;
#endif
}
void *av1_s73rn_c_0028cfa0_ppp(void *a0, void *a1) { (void)a0; (void)a1; return NULL; }
void av1_s73rn_c_0028bc20_v8(void *a0, u32 a1, void *a2, s32 a3, s32 a4, s32 a5, void *a6, s32 a7) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7;
}
void av1_s73rn_c_0028dd98_vp(void *p) { (void)p; }
void av1_s73rn_c_0028de58_vp(void *p) { (void)p; }
void av1_s73rn_c_0028f870_vpi(void *p, s32 v) { (void)p; (void)v; }
void av1_s73rn_c_0021d2b8_vp(void *p) { (void)p; }
void av1_s73rn_c_0029cf48_vp(void *p) { (void)p; }
void av1_s73rn_c_0029ff00_vp(void *p) { (void)p; }
void av1_s73rn_c_002a05c0_vp(void *p) { (void)p; }
void av1_s73rn_c_002a0f28_vp(void *p) { (void)p; }
void av1_s73rn_c_002a1108_vp(void *p) { (void)p; }
void av1_s73rn_c_002a1420_vp(void *p) { (void)p; }
void av1_s73rn_c_002b08b0_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73rn_c_002b2da0_vp(void *p) { (void)p; }
s32 av1_s73rn_c_002ad0c0_iv(void) { return 0; }
void *av1_s73rn_c_002c32b0_pp(void *p) { (void)p; return NULL; }
void av1_s73rn_c_00288480_vp(void *p) { (void)p; }
void av1_s73rn_c_0034df28_vpf(void *p, f32 f) { (void)p; (void)f; }
void av1_s73rn_c_0034e128_vp(void *p) { (void)p; }
void av1_s73rn_c_0034ed70_v6(void *a0, f32 f, const void *a2, const void *a3, u32 a4, u32 a5) {
    (void)a0; (void)f; (void)a2; (void)a3; (void)a4; (void)a5;
}
void *av1_s73rn_c_0021d208_pu(u32 n) { (void)n; return NULL; }
void av1_s73rn_c_0038131c_vpp(char *dst, const char *src) { (void)dst; (void)src; }
void av1_s73rn_c_002c48b0_v8(void *a0, void *a1, void *a2, void *a3, void *a4, u16 a5, void *a6, u16 a7) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7;
}
void av1_s73rn_c_0022b4a0_v7(void *a0, void *a1, u32 a2, void *a3, s32 a4, s32 a5, s32 a6) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
}
void av1_s73rn_c_0022b270_v7(void *a0, void *a1, u32 a2, void *a3, s32 a4, s32 a5, s32 a6) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
}
void av1_s73rn_c_0022ba38_v7(void *a0, void *a1, u32 a2, void *a3, s32 a4, s32 a5, s32 a6) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
}
void av1_s73rn_c_0022bcd8_v7(void *a0, void *a1, u32 a2, void *a3, s32 a4, s32 a5, s32 a6) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
}
f32 av1_s73rn_c_002c5f68_ff(f32 x) { (void)x; return 0.0f; }
u32 av1_s73rn_c_002c5e70_uv(void) { return 0U; }
void av1_s73rn_c_002c8df0_vp(void *p) { (void)p; }
void *av1_s73rn_c_00350020_pv(void) { return NULL; }
void av1_s73rn_c_0034fed0_vpp(void *a0, void *a1) { (void)a0; (void)a1; }

/* Extern globals and function shims (Wave 2) */
OPENTAK_ALIGNED(8) u8 av1_s73rn_g_0042cdf0[64] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73rn_g_004415f8[64] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73rn_g_00441020[256] = { 0U };
OPENTAK_ALIGNED(8) u8 av1_s73rn_g_004442a8[64] = { 0U };
OPENTAK_ALIGNED(8) const u8 av1_s73rn_vt_004117f0[64] = { 0U };
OPENTAK_ALIGNED(8) const u8 av1_s73rn_vt_00411840[64] = { 0U };
u32 av1_s73rn_g_0042c820 = 0U;
u32 av1_s73rn_g_0042c824 = 0U;
void *av1_s73rn_gp_0042b988 = NULL;

void av1_s73rn_c_002b8838_vpui(void *a0, s32 a1, u32 a2) { (void)a0; (void)a1; (void)a2; }
void *av1_s73rn_c_0021ca78_puii(u32 a0, s32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; return NULL; }
u32 av1_s73rn_c_002126d0_uf(f32 x) { (void)x; return 0U; }
s32 av1_s73rn_c_002c5ee0_ipii(void *p, s32 a, s32 b) { (void)p; (void)a; (void)b; return 0; }
void av1_s73rn_c_002c1858_vpf(void *p, f32 f) { (void)p; (void)f; }
u32 av1_s73rn_c_002878b0_upuu(const char *s, u32 len, u32 seed) { (void)s; (void)len; (void)seed; return 0U; }
s32 av1_s73rn_c_00385390_ippu(const char *a, const char *b, u32 n) { (void)a; (void)b; (void)n; return -1; }
void av1_s73rn_c_002bfc70_vp(void *p) { (void)p; }
void av1_s73rn_c_002bf1d8_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void *av1_s73rn_c_002bfd28_ppi(void *a0, s32 a1) { (void)a0; (void)a1; return NULL; }
void *av1_s73rn_c_002c03d0_pp(void *a0) { (void)a0; return NULL; }
void av1_s73rn_c_002c12f0_vp(void *a0) { (void)a0; }
void av1_s73rn_c_002c1bc0_vpuii(void *a0, u32 a1, s32 a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
u32 av1_s73rn_c_002c1580_up(void *a0) { (void)a0; return 0U; }
void av1_s73rn_c_002c1628_vpu(void *a0, u32 a1) { (void)a0; (void)a1; }
s32 av1_s73rn_c_00381740_ippu(const char *a, const char *b, u32 n) { (void)a; (void)b; (void)n; return -1; }
void av1_s73rn_c_002bf6f8_v5(void *a0, void *a1, void *a2, u32 a3, u32 a4) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4;
}
s32 av1_s73rn_c_002c2848_ip(void *a0) { (void)a0; return 0; }
void av1_s73rn_c_002c1478_vppi(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s73rn_c_002c3378_v_ext(void) { }
f32 av1_s73rn_c_002c3378_ff(f32 x) { (void)x; return 0.0f; }
s32 av1_s73rn_c_0034dea0_ipp(void *a0, void *a1) { (void)a0; (void)a1; return 0; }
s32 av1_s73rn_c_00288340_ip(void *a0) { (void)a0; return 0; }
s32 av1_s73rn_c_00287fe0_ipfp(void *a0, f32 f, void *a2) { (void)a0; (void)f; (void)a2; return 0; }
s32 av1_s73rn_c_00288208_ipfpp(void *a0, f32 f, void *a2) { (void)a0; (void)f; (void)a2; return 0; }
void av1_s73rn_c_00288420_vpff(void *a0, f32 a1, f32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s73rn_c_002c3848_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73rn_c_002c38d8_vpp(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73rn_c_002c3920_v5(void *a0, void *a1, void *a2, void *a3, void *a4) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4;
}

