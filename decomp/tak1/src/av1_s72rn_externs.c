#include "ps2_types.h"

/* Host extern shims for Sprint 7.2 Renderer / Scene / Scripts (av1_s72rn_*). */

#if !defined(__mips__)
#include <string.h>
#define AV1_S72RN_PTR32_CAP 4096U
#define AV1_S72RN_PTR32_MAGIC 0xA1720000U

typedef struct {
    uintptr_t key;
    u32 tag;
    const void *val;
} Av1S72RnPtr32Slot;

static Av1S72RnPtr32Slot g_av1_s72rn_ptr32_tbl[AV1_S72RN_PTR32_CAP];
static u32 g_av1_s72rn_ptr32_cursor = 0U;

void av1_s72rn_ptr32_write(void *base, s32 off, const void *val);
void *av1_s72rn_ptr32_read(const void *base, s32 off);
void *av1_s72rn_ptr_read(const void *base, s32 off);

void av1_s72rn_ptr32_write(void *base, s32 off, const void *val) {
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
        for (probe = 0U; probe < AV1_S72RN_PTR32_CAP; probe++) {
            idx = (u32)(((key >> 2) ^ (key >> 14)) + probe) & (AV1_S72RN_PTR32_CAP - 1U);
            if (g_av1_s72rn_ptr32_tbl[idx].key == key) {
                g_av1_s72rn_ptr32_tbl[idx].key = 0U;
                g_av1_s72rn_ptr32_tbl[idx].tag = 0U;
                g_av1_s72rn_ptr32_tbl[idx].val = NULL;
                break;
            }
            if (g_av1_s72rn_ptr32_tbl[idx].key == 0U) {
                break;
            }
        }
        memset(dst, 0, 4U);
        return;
    }

    memcpy(&cur_tag, dst, 4U);
    if ((cur_tag & 0xffff0000U) == AV1_S72RN_PTR32_MAGIC) {
        idx = cur_tag & (AV1_S72RN_PTR32_CAP - 1U);
        if (g_av1_s72rn_ptr32_tbl[idx].tag == cur_tag &&
            g_av1_s72rn_ptr32_tbl[idx].key == key) {
            g_av1_s72rn_ptr32_tbl[idx].val = val;
            return;
        }
    }

    chosen = AV1_S72RN_PTR32_CAP;
    for (probe = 0U; probe < AV1_S72RN_PTR32_CAP; probe++) {
        idx = (u32)(((key >> 2) ^ (key >> 14)) + probe) & (AV1_S72RN_PTR32_CAP - 1U);
        if (g_av1_s72rn_ptr32_tbl[idx].key == key) {
            chosen = idx;
            break;
        }
        if (chosen == AV1_S72RN_PTR32_CAP && g_av1_s72rn_ptr32_tbl[idx].key == 0U) {
            chosen = idx;
        }
    }
    if (chosen == AV1_S72RN_PTR32_CAP) {
        chosen = g_av1_s72rn_ptr32_cursor & (AV1_S72RN_PTR32_CAP - 1U);
        g_av1_s72rn_ptr32_cursor++;
    }
    cur_tag = AV1_S72RN_PTR32_MAGIC | chosen;
    g_av1_s72rn_ptr32_tbl[chosen].key = key;
    g_av1_s72rn_ptr32_tbl[chosen].tag = cur_tag;
    g_av1_s72rn_ptr32_tbl[chosen].val = val;
    memcpy(dst, &cur_tag, 4U);
}

void *av1_s72rn_ptr32_read(const void *base, s32 off) {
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
    if ((lo & 0xffff0000U) == AV1_S72RN_PTR32_MAGIC) {
        u32 idx = lo & (AV1_S72RN_PTR32_CAP - 1U);
        if (g_av1_s72rn_ptr32_tbl[idx].tag == lo &&
            g_av1_s72rn_ptr32_tbl[idx].key == key) {
            return (void *)(uintptr_t)g_av1_s72rn_ptr32_tbl[idx].val;
        }
    }
    return NULL;
}

void *av1_s72rn_ptr_read(const void *base, s32 off) {
    return av1_s72rn_ptr32_read(base, off);
}
#endif

/* Extern globals and function shims */
u8 av1_s72rn_g_0044111c[64] = { 0U };
u8 av1_s72rn_g_00441344[64] = { 0U };
u8 av1_s72rn_g_00441568[64] = { 0U };
u8 av1_s72rn_g_00440c98[64] = { 0U };
u8 av1_s72rn_g_0044140c[64] = { 0U };
u8 av1_s72rn_g_00440dcc[64] = { 0U };
u8 av1_s72rn_g_004412e8[64] = { 0U };
u8 av1_s72rn_g_00440d10[1024] = { 0U };
u8 av1_s72rn_g_00441408[256] = { 0U };
u8 av1_s72rn_g_004376a0[256] = { 0U };
const char av1_s72rn_g_004294a0[64] = { 0 };
u8 av1_s72rn_g_0042b988[64] = { 0U };
u8 av1_s72rn_g_0042cdf0[64] = { 0U };
u8 av1_s72rn_g_004283ac[64] = { 0U };
const u8 av1_s72rn_vt_00411010[64] = { 0U };

u32 av1_s72rn_c_002c18e8_up(void *p) { (void)p; return 0U; }
u32 av1_s72rn_c_002c1950_upp(void *p, void *q) { (void)p; (void)q; return 0U; }
s32 av1_s72rn_c_002c5ee0_ipii(void *p, s32 a, s32 b) { (void)p; (void)a; (void)b; return 0; }
f32 av1_s72rn_c_002c5fe8_fp(void *p) { (void)p; return 0.0f; }
u32 av1_s72rn_c_002126d0_uf(f32 x) { (void)x; return 0U; }
void av1_s72rn_c_002c1858_vpf(void *p, f32 f) { (void)p; (void)f; }
u32 av1_s72rn_c_00381438_up(const char *s) {
    u32 n = 0U;
    if (s != NULL) { while (s[n] != '\0') { n++; } }
    return n;
}
u32 av1_s72rn_c_002878b0_upuu(const char *s, u32 len, u32 seed) {
    (void)s; (void)len; (void)seed;
    return 0U;
}

/* Wave 1B externs */
u8 av1_s72rn_g_00440d1c[64] = { 0U };
u8 av1_s72rn_g_00440f40[64] = { 0U };
u8 av1_s72rn_g_0042ad84[64] = { 0U };
u8 av1_s72rn_g_00441148[64] = { 0U };
u8 av1_s72rn_g_00441308[64] = { 0U };
u8 av1_s72rn_g_00440f30[128] = { 0U };
u8 av1_s72rn_g_004412dc[64] = { 0U };
u8 av1_s72rn_g_00440c80[64] = { 0U };
u8 av1_s72rn_g_00440c8c[64] = { 0U };
u8 av1_s72rn_g_00441360[64] = { 0U };
u8 av1_s72rn_g_00441380[64] = { 0U };
u8 av1_s72rn_g_004413a0[64] = { 0U };
u8 av1_s72rn_g_004413d8[64] = { 0U };
u8 av1_s72rn_g_00441158[64] = { 0U };
u8 av1_s72rn_g_0044129c[64] = { 0U };
u8 av1_s72rn_g_0043f9a0[128] = { 0U };
const u8 av1_s72rn_vt_00411820[64] = { 0U };
const u8 av1_s72rn_ro_0042a0c8[16] = { 0U };
u8 av1_s72rn_g_002c33a8[64] = { 0U };
u8 av1_s72rn_g_002c33f8[64] = { 0U };

void av1_s72rn_c_002a2e30_v9u(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u32 a7, u32 a8) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7; (void)a8;
}
void av1_s72rn_c_002a8638_v9u(u32 a0, u32 a1, u32 a2, u32 a3, u32 a4, u32 a5, u32 a6, u16 a7, u32 a8) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7; (void)a8;
}
void av1_s72rn_c_00218260_vp(void *p) { (void)p; }
void av1_s72rn_c_002183c8_vp(void *p) { (void)p; }
void av1_s72rn_c_00218490_vp(void *p) { (void)p; }
f32 av1_s72rn_c_00349948_fp(void *p) { (void)p; return 0.0f; }
u32 av1_s72rn_c_002c5e70_up(void *p) { (void)p; return 0U; }
void av1_s72rn_c_00355698_vpi(void *p, s32 a1) { (void)p; (void)a1; }
void av1_s72rn_c_00394920_vpi(void *p, s32 a1) { (void)p; (void)a1; }
void av1_s72rn_c_00394918_vpi(void *p, s32 a1) { (void)p; (void)a1; }
void av1_s72rn_c_0021d348_vp(void *p) { (void)p; }
void av1_s72rn_c_0021d098_vp(void *p) { (void)p; }
s32 av1_s72rn_c_002ad0c0_iv(void) { return 0; }
void av1_s72rn_c_003821d0_vpppp(void *dst, const void *fmt, void *a0, void *a1) {
    (void)dst; (void)fmt; (void)a0; (void)a1;
}
void av1_s72rn_c_0023e978_vp(void *p) { (void)p; }
void av1_s72rn_c_0029cf48_vp(void *p) { (void)p; }
void av1_s72rn_c_0029ff00_vp(void *p) { (void)p; }
void av1_s72rn_c_002b79a8_vp(void *p) { (void)p; }
void av1_s72rn_c_0022ba38_vpupppii(void *a0, u32 a1, void *a2, void *a3, s32 a4, s32 a5) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
}
void av1_s72rn_c_0022b4a0_vpupppii(void *a0, u32 a1, void *a2, void *a3, s32 a4, s32 a5) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
}
void av1_s72rn_c_0022bcd8_vpupppii(void *a0, u32 a1, void *a2, void *a3, s32 a4, s32 a5) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
}
u32 av1_s72rn_c_00384098_uv(void) { return 0U; }
s32 av1_s72rn_c_002cdb38_ipppp(void *a0, void *a1, void *a2, void *a3) {
    (void)a0; (void)a1; (void)a2; (void)a3; return 0;
}
s32 av1_s72rn_c_002c70b0_ippppi(void *a0, void *a1, void *a2, void *a3, s32 a4) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; return 0;
}
void av1_s72rn_c_0028bc20_vpuiiiiiii(void *a0, u32 a1, void *a2, s32 a3, s32 a4, s32 a5, void *a6, s32 a7) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7;
}
void av1_s72rn_c_0034ed70_vp1(void *a0, void *a1, const void *a2, const void *a3, u32 a4, u32 a5) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5;
}
void av1_s72rn_c_002c48b0_vpuppp(void *a0, u32 a1, u32 a2, u32 a3, u32 a4, u16 a5, u32 a6, u16 a7) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7;
}
void av1_s72rn_c_0021b0d0_vpppp(void *a0, void *a1, void *a2, void *a3) {
    (void)a0; (void)a1; (void)a2; (void)a3;
}
void av1_s72rn_c_002a0f28_vp(void *p) { (void)p; }
void av1_s72rn_c_002a1108_vp(void *p) { (void)p; }
void av1_s72rn_c_002a1420_vp(void *p) { (void)p; }
void av1_s72rn_c_002a73b0_vp(void *p) { (void)p; }
void av1_s72rn_c_002ac058_vu(u32 h) { (void)h; }
s32 av1_s72rn_c_00380bf0_ippi(const void *a, const void *b, s32 n) { (void)a; (void)b; (void)n; return 0; }
void *av1_s72rn_c_0028d5c0_puipp(u16 a0, void *a1, void *a2, void *a3) {
    (void)a0; (void)a1; (void)a2; (void)a3; return NULL;
}
void av1_s72rn_c_002a05c0_vu(u32 h) { (void)h; }
void av1_s72rn_c_002b2da0_vu(u32 h) { (void)h; }
void av1_s72rn_c_00287848_vp(void *p) { (void)p; }
void av1_s72rn_c_002b04a0_vpfp(void *a0, f32 f, void *a2) { (void)a0; (void)f; (void)a2; }
u8 av1_s72rn_g_00441178[256] = { 0U };
u8 av1_s72rn_g_004412d0[256] = { 0U };

/* Additional Wave 1B fixes */
s32 av1_s72rn_c_002183c8_ip(void *p) { (void)p; return 0; }
s32 av1_s72rn_c_00218490_ip(void *p) { (void)p; return 0; }
void av1_s72rn_c_0022ba38_vpupppiii(void *a0, u32 a1, void *a2, void *a3, s32 a4, s32 a5, s32 a6) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
}
void av1_s72rn_c_0022b4a0_vpupppiii(void *a0, u32 a1, void *a2, void *a3, s32 a4, s32 a5, s32 a6) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
}
void av1_s72rn_c_0022bcd8_vpupppiii(void *a0, u32 a1, void *a2, void *a3, s32 a4, s32 a5, s32 a6) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
}
void av1_s72rn_c_002c1478_vpui(void *a0, u32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
