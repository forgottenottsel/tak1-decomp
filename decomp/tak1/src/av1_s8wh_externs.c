#include "ps2_types.h"

/* Host extern shims for Tak 1 Sprint 8 World / HUD units (av1_s8wh_*). */

#if !defined(__mips__)
#include <stdint.h>
#include <string.h>

typedef struct {
    uintptr_t slot;
    const void *ptr;
    u32 tag32;
    u8 used;
} Av1S8whPtr32Entry;

#define AV1_S8WH_PTR32_CAP   4096U
#define AV1_S8WH_PTR32_PROBE 64U
static Av1S8whPtr32Entry av1_s8wh_ptr32_tab[AV1_S8WH_PTR32_CAP];
static u32 av1_s8wh_ptr32_evict_seq = 0U;

void av1_s8wh_ptr32_write(void *base, s32 off, const void *val) {
    uintptr_t slot;
    u32 lo;
    u32 idx;
    u32 first_free = AV1_S8WH_PTR32_CAP;
    u32 step;
    if (base == NULL) {
        return;
    }
    slot = (uintptr_t)((const u8 *)base + off);
    lo = (u32)(uintptr_t)val;
    if (val != NULL && lo == 0U) {
        lo = 1U;
    }
    memcpy((u8 *)base + off, &lo, sizeof(lo));
    idx = (u32)((slot ^ (slot >> 12)) & (AV1_S8WH_PTR32_CAP - 1U));
    for (step = 0U; step < AV1_S8WH_PTR32_PROBE; step++) {
        u32 i = (idx + step) & (AV1_S8WH_PTR32_CAP - 1U);
        if (!av1_s8wh_ptr32_tab[i].used) {
            first_free = i;
            break;
        }
        if (av1_s8wh_ptr32_tab[i].slot == slot) {
            if (val == NULL) {
                av1_s8wh_ptr32_tab[i].ptr = NULL;
                av1_s8wh_ptr32_tab[i].tag32 = 0U;
            } else {
                av1_s8wh_ptr32_tab[i].ptr = val;
                av1_s8wh_ptr32_tab[i].tag32 = lo;
            }
            return;
        }
    }
    if (val != NULL) {
        u32 target;
        if (first_free < AV1_S8WH_PTR32_CAP) {
            target = first_free;
        } else {
            target = (idx + (av1_s8wh_ptr32_evict_seq++ & (AV1_S8WH_PTR32_PROBE - 1U))) & (AV1_S8WH_PTR32_CAP - 1U);
        }
        av1_s8wh_ptr32_tab[target].slot = slot;
        av1_s8wh_ptr32_tab[target].ptr = val;
        av1_s8wh_ptr32_tab[target].tag32 = lo;
        av1_s8wh_ptr32_tab[target].used = 1U;
    }
}

static const Av1S8whPtr32Entry *av1_s8wh_ptr32_find(uintptr_t slot, u32 lo) {
    u32 idx = (u32)((slot ^ (slot >> 12)) & (AV1_S8WH_PTR32_CAP - 1U));
    u32 step;
    for (step = 0U; step < AV1_S8WH_PTR32_PROBE; step++) {
        u32 i = (idx + step) & (AV1_S8WH_PTR32_CAP - 1U);
        if (!av1_s8wh_ptr32_tab[i].used) {
            break;
        }
        if (av1_s8wh_ptr32_tab[i].slot == slot && av1_s8wh_ptr32_tab[i].tag32 == lo) {
            return &av1_s8wh_ptr32_tab[i];
        }
    }
    return NULL;
}

u8 *av1_s8wh_ptr32_read(const void *base, s32 off) {
    uintptr_t slot;
    u32 lo = 0U;
    const Av1S8whPtr32Entry *e;
    if (base == NULL) {
        return NULL;
    }
    slot = (uintptr_t)((const u8 *)base + off);
    memcpy(&lo, (const u8 *)base + off, sizeof(lo));
    if (lo == 0U) {
        return NULL;
    }
    e = av1_s8wh_ptr32_find(slot, lo);
    if (e != NULL) {
        return (u8 *)(uintptr_t)e->ptr;
    }
    return NULL;
}

const u8 *av1_s8wh_cptr_read(const void *base, s32 off) {
    uintptr_t slot;
    u32 lo = 0U;
    const Av1S8whPtr32Entry *e;
    if (base == NULL) {
        return NULL;
    }
    slot = (uintptr_t)((const u8 *)base + off);
    memcpy(&lo, (const u8 *)base + off, sizeof(lo));
    if (lo == 0U) {
        return NULL;
    }
    e = av1_s8wh_ptr32_find(slot, lo);
    if (e != NULL) {
        return (const u8 *)e->ptr;
    }
    return NULL;
}
#endif

/* Globals & vtables */
const u8 av1_s8wh_vt_00411010[4] = { 0U };
const u8 av1_s8wh_vt_00411728[4] = { 0U };
const u8 av1_s8wh_vt_004127d8[4] = { 0U };
const u8 av1_s8wh_vt_00413f88[4] = { 0U };
const u8 av1_s8wh_vt_00414628[4] = { 0U };
const u8 av1_s8wh_vt_004146a8[4] = { 0U };
const u8 av1_s8wh_vt_00415838[4] = { 0U };
const u8 av1_s8wh_vt_00415900[4] = { 0U };
const u8 av1_s8wh_vt_00415920[4] = { 0U };
const u8 av1_s8wh_vt_004159c8[4] = { 0U };
const char av1_s8wh_str_00412c68[] = "atstream:%s!9124";
const char av1_s8wh_str_00429f68[] = "dbl";
const char av1_s8wh_str_0042ae90[] = "static";
const char av1_s8wh_str_0042ae98[] = "dynamic";
u32 av1_s8wh_g_003e5bb0[64] = { 0U };
void *av1_s8wh_g_004283ac = NULL;
void *av1_s8wh_g_00429030 = NULL;
u8 av1_s8wh_g_00429c78[12] = { 0U };
s32 av1_s8wh_g_0042a1ec = 0;
f32 av1_s8wh_g_0042a2c8 = 0.0f;
void *av1_s8wh_g_0042a8fc = NULL;
s32 av1_s8wh_g_0042a900 = 0;
s32 av1_s8wh_g_0042a9a8 = -1;
u32 av1_s8wh_g_0042ac64 = 0U;
u32 av1_s8wh_g_0042ac68 = 0U;
u32 av1_s8wh_g_0042ac6c = 0U;
u32 av1_s8wh_g_0042ac70[4] = { 0U };
u32 av1_s8wh_g_0042ad48 = 0U;
u32 av1_s8wh_g_0042ad4c = 0U;
void *av1_s8wh_g_0042ad84 = NULL;
void *av1_s8wh_g_0042ae8c = NULL;
f32 av1_s8wh_g_0042b194[1] = { 0.0f };
f32 av1_s8wh_g_0042b844 = 0.0f;
void *av1_s8wh_g_0042b988 = NULL;
u32 av1_s8wh_g_0042c820 = 0U;
u32 av1_s8wh_g_0042c824[4] = { 0U };
u8 av1_s8wh_g_0042cda0[16] = { 0U };
u8 av1_s8wh_g_0042cde0[16] = { 0U };
u8 av1_s8wh_g_0042cdf0[16] = { 0U };
void *av1_s8wh_g_0042ce40[2] = { NULL };
void *av1_s8wh_g_0042ce44 = NULL;
f32 av1_s8wh_g_0042cea0[3] = { 0.0f, 0.0f, 0.0f };
s32 av1_s8wh_g_0042ceac = 0;
f32 av1_s8wh_g_0043f9bc = 0.0f;
u8 av1_s8wh_g_00440d10[540] = { 0U };
void *av1_s8wh_g_00440dcc[1] = { NULL };
u8 av1_s8wh_g_00440f30[96] = { 0U };
u8 av1_s8wh_g_0044111c[4] = { 0U };
u8 av1_s8wh_g_00441308[84] = { 0U };
u8 av1_s8wh_g_00441338[12] = { 0U };
u8 av1_s8wh_g_00441344[12] = { 0U };
u8 av1_s8wh_g_00441368[32] = { 0U };
u8 av1_s8wh_g_004413d8[64] = { 0U };
u8 av1_s8wh_g_00441408[32] = { 0U };
u8 av1_s8wh_g_70000008[16] = { 0U };

/* External function shims */
void *av1_s8wh_c_0021ca78(s32 sz, s32 align, s32 flags) { (void)sz; (void)align; (void)flags; return NULL; }
void av1_s8wh_c_0021d098(void *p) { (void)p; }
void *av1_s8wh_c_0021d208(s32 sz) { (void)sz; return NULL; }
void av1_s8wh_c_0021d2b8(void *p) { (void)p; }
void av1_s8wh_c_0021d348(void *p) { (void)p; }
void av1_s8wh_c_0022b4a0(void *g, void *p, s32 a2, void *out, s32 a4, s32 a5, void *a6) { (void)g; (void)p; (void)a2; (void)out; (void)a4; (void)a5; (void)a6; }
void av1_s8wh_c_0022ba38(void *g, void *p, s32 a2, void *out, s32 a4, s32 a5, void *a6) { (void)g; (void)p; (void)a2; (void)out; (void)a4; (void)a5; (void)a6; }
void av1_s8wh_c_0022bcd8(void *g, void *p, s32 a2, void *out, s32 a4, s32 a5, void *a6) { (void)g; (void)p; (void)a2; (void)out; (void)a4; (void)a5; (void)a6; }
s32 av1_s8wh_c_0029d110(void *p) { (void)p; return 0; }
void av1_s8wh_c_0029e360(void *a0, void *a1, void *a2, void *a3, s32 a4, u8 a5, s32 a6) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; }
void av1_s8wh_c_002a05c0(void *p) { (void)p; }
void av1_s8wh_c_002a0640(void) {}
void av1_s8wh_c_002ac058(void *p) { (void)p; }
s32 av1_s8wh_c_002ad0c0(void) { return 0; }
void av1_s8wh_c_002ad1c8(void *a0, u64 a1, u64 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s8wh_c_002b2da0(void *p) { (void)p; }
s32 av1_s8wh_c_002be098(const u8 *self, s32 idx) { (void)self; (void)idx; return 0; }
f32 av1_s8wh_c_002be0f8(const u8 *self, s32 idx) { (void)self; (void)idx; return 0.0f; }
void av1_s8wh_c_002bdfe0(void *self, s32 idx, f32 val) { (void)self; (void)idx; (void)val; }
void av1_s8wh_c_002c0568(void *p, void *out) { (void)p; (void)out; }
s32 av1_s8wh_c_002c0900(void *p, void *ctx, const char *s) { (void)p; (void)ctx; (void)s; return 0; }
void av1_s8wh_c_002c33a8(void) {}
void av1_s8wh_c_002c33f8(void) {}
void av1_s8wh_c_002c48b0(const void *a0, s32 a1, s32 a2, void *a3, void *a4, u16 a5, s32 a6, u16 a7) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7; }
void av1_s8wh_c_002c8df0(void *p) { (void)p; }
f32 av1_s8wh_c_002d27d0(void *p) { (void)p; return 0.0f; }
void av1_s8wh_c_002dc8b8(f32 f) { (void)f; }
s32 av1_s8wh_c_002dcd88(void *p, const char *s, u8 *out) { (void)p; (void)s; if (out != NULL) { *out = 0U; } return 0; }
u8 *av1_s8wh_c_002dcdb8(void *p, u8 idx) { (void)p; (void)idx; return NULL; }
void av1_s8wh_c_002dd3f0(void *p, s32 m) { (void)p; (void)m; }
s32 av1_s8wh_c_002dfad8(void *p, void *a1) { (void)p; (void)a1; return 0; }
void av1_s8wh_c_002dfc00(void *p) { (void)p; }
void av1_s8wh_c_002dffe0(void *p) { (void)p; }
f32 av1_s8wh_c_002e14e8(void *a0, void *a1, void *a2, void *a3, void *a4) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; return 0.0f; }
void av1_s8wh_c_002e85d0(void *p, f32 f) { (void)p; (void)f; }
void av1_s8wh_c_002e8de8(void *p, f32 f, void *a1) { (void)p; (void)f; (void)a1; }
void av1_s8wh_c_002e9bb8(void *p) { (void)p; }
void av1_s8wh_c_002e9c68(const void *p, void *a1, s32 a2) { (void)p; (void)a1; (void)a2; }
s32 av1_s8wh_c_002ef470(void *p, void *sub, s32 a2) { (void)p; (void)sub; (void)a2; return 0; }
void av1_s8wh_c_002fdde8(void *p) { (void)p; }
void av1_s8wh_c_0032bad0(void *p, void *a1) { (void)p; (void)a1; }
void av1_s8wh_c_0032d568(void) {}
void av1_s8wh_c_0034ed70(void *a0, void *a1, f32 f, void *a2, void *a3, void *a4, s32 a5) { (void)a0; (void)a1; (void)f; (void)a2; (void)a3; (void)a4; (void)a5; }
void av1_s8wh_c_00380e38(void *dst, s32 val, s32 len) { (void)dst; (void)val; (void)len; }
void av1_s8wh_c_0038131c(void *dst, const char *src) { (void)dst; (void)src; }
s32 av1_s8wh_c_00381438(const char *s) { (void)s; return 0; }
void av1_s8wh_c_00396cb8(void *p) { (void)p; }
void *av1_s8wh_c_0021f320(void *p) { (void)p; return NULL; }
void av1_s8wh_c_0021f390(void *a0, void *a1) { (void)a0; (void)a1; }
s32 av1_s8wh_c_00287fe0(void *a0, void *out, f32 f0, f32 f1) { (void)a0; (void)out; (void)f0; (void)f1; return 0; }
s32 av1_s8wh_c_00288208(void *a0, void *a1, void *out, f32 f0, f32 f1) { (void)a0; (void)a1; (void)out; (void)f0; (void)f1; return 0; }
s32 av1_s8wh_c_00288340(void *p) { (void)p; return 0; }
void av1_s8wh_c_00288420(void *p, f32 a, f32 b) { (void)p; (void)a; (void)b; }
void av1_s8wh_c_00288480(void *p) { (void)p; }
s32 av1_s8wh_c_002a27b8(void *a0, void *o0, void *o1) { (void)a0; (void)o0; (void)o1; return 0; }
void av1_s8wh_c_002b33d0(void *p) { (void)p; }
s32 av1_s8wh_c_002b4798(s32 a0, s32 a1, void *a2, void *a3, f32 f) { (void)a0; (void)a1; (void)a2; (void)a3; (void)f; return 0; }
void *av1_s8wh_c_002b8128(const void *a0, s32 a1, void *a2, s32 a3, s32 a4) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; return NULL; }
s32 av1_s8wh_c_002c1580(void *p) { (void)p; return 0; }
void av1_s8wh_c_002c1858(void *p, f32 f) { (void)p; (void)f; }
f32 av1_s8wh_c_002c5f90(void *g, f32 a, f32 b) { (void)g; (void)a; (void)b; return 0.0f; }
void av1_s8wh_c_002c6620(void *p) { (void)p; }
void av1_s8wh_c_002c9af8(void *a0, void *a1) { (void)a0; (void)a1; }
s32 av1_s8wh_c_002dae10(void *p) { (void)p; return 0; }
void av1_s8wh_c_002e64f8(void *p, void *a1) { (void)p; (void)a1; }
void av1_s8wh_c_002eea88(void *p, void *a1) { (void)p; (void)a1; }
s32 av1_s8wh_c_0030d3c8(void *p) { (void)p; return 0; }
void av1_s8wh_c_0031d428(void *p) { (void)p; }
void av1_s8wh_c_003215f0(void *p, void *a1) { (void)p; (void)a1; }
void av1_s8wh_c_00321740(void *p) { (void)p; }
s32 av1_s8wh_c_00322a90(void *p) { (void)p; return 0; }
void av1_s8wh_c_00324b80(void *p) { (void)p; }
void av1_s8wh_c_0032a6a8(u8 *self, f32 target, f32 dur, u8 flag) { (void)self; (void)target; (void)dur; (void)flag; }
void av1_s8wh_c_0032d7c8(void) {}
void av1_s8wh_c_0032ee80(void *p) { (void)p; }
f32 av1_s8wh_c_0037cdc8(f32 a, f32 b) { (void)a; (void)b; return 0.0f; }
f32 av1_s8wh_c_0037d440(f32 a, f32 b) { (void)a; (void)b; return 0.0f; }
s32 av1_s8wh_c_00385298(const char *a, const char *b) { (void)a; (void)b; return 0; }
void av1_s8wh_c_00394168(void) {}
s32 av1_s8wh_c_002d1ac8(void *p, f32 f) { (void)p; (void)f; return 0; }
u8 *av1_s8wh_c_002d64d8(u8 *dst, const u8 *src) { (void)src; return dst; }
s32 av1_s8wh_c_002f49d8(const u8 *self, s32 a, s32 b) { (void)self; (void)a; (void)b; return -1; }
s32 av1_s8wh_c_0032f180(void *p) { (void)p; return 0; }
void av1_s8wh_c_00220980(void *p) { (void)p; }
void av1_s8wh_c_00220ae0(void *p) { (void)p; }
void av1_s8wh_c_0022b270(void *g, void *p, s32 a2, void *out, s32 a4, s32 a5) { (void)g; (void)p; (void)a2; (void)out; (void)a4; (void)a5; }
void av1_s8wh_c_00267cf8(void *g, void *p) { (void)g; (void)p; }
void *av1_s8wh_c_0028c110(void *p, s32 a1, s32 a2) { (void)p; (void)a1; (void)a2; return NULL; }
void *av1_s8wh_c_0028d708(void *g, void *p, s32 a2) { (void)g; (void)p; (void)a2; return NULL; }
void av1_s8wh_c_0028d940(void *p, s32 a1) { (void)p; (void)a1; }
s32 av1_s8wh_c_002c32b0(u8 *self) { (void)self; return 0; }
void *av1_s8wh_c_002c4a70(void *buf, void *a0, void *a1, const char *s) { (void)a0; (void)a1; (void)s; return buf; }
f32 av1_s8wh_c_002c5f68(void *g, f32 f) { (void)g; (void)f; return 0.0f; }
f32 av1_s8wh_c_002d4e88(void *self, f32 f) { (void)self; (void)f; return 0.0f; }
s32 av1_s8wh_c_002d5018(void *self, f32 f) { (void)self; (void)f; return 0; }
u8 *av1_s8wh_c_002eeab8(u8 *self) { (void)self; return NULL; }
void av1_s8wh_c_003821d0(char *buf, const char *fmt) { (void)buf; (void)fmt; }
void av1_s8wh_c_0038c2e8(void *p) { (void)p; }
void av1_s8wh_c_0038c388(void *p) { (void)p; }
s32 av1_s8wh_c_0038f020(const char *s, s32 flags, s32 mode) { (void)s; (void)flags; (void)mode; return -1; }
void av1_s8wh_c_0038f698(s32 fd, const char *s, s32 len) { (void)fd; (void)s; (void)len; }
#if !defined(__mips__)
typedef struct OPENTAK_ALIGNED(16) { u64 lo; u64 hi; } av1_s8wh_ext_u128;
#else
typedef unsigned int av1_s8wh_ext_u128 __attribute__((mode(TI)));
#endif
av1_s8wh_ext_u128 av1_s8wh_c_002dce40(void *p, u8 idx) { av1_s8wh_ext_u128 z = { 0ULL, 0ULL }; (void)p; (void)idx; return z; }
av1_s8wh_ext_u128 av1_s8wh_c_002dce70(void *p, u8 idx) { av1_s8wh_ext_u128 z = { 0ULL, 0ULL }; (void)p; (void)idx; return z; }
void av1_s8wh_c_002dcea8(void *p, av1_s8wh_ext_u128 sub) { (void)p; (void)sub; }

/* Batch 5 globals, vtables, strings */
const u16 av1_s8wh_vt_00411c60[48] = { 0U };
const u8 av1_s8wh_vt_004136f8[4] = { 0U };
const u8 av1_s8wh_vt_00413f68[4] = { 0U };
const u8 av1_s8wh_vt_004140d8[4] = { 0U };
const u8 av1_s8wh_vt_004143e8[4] = { 0U };
const u8 av1_s8wh_vt_004144b8[4] = { 0U };
const u8 av1_s8wh_vt_004151c0[4] = { 0U };
const u8 av1_s8wh_vt_004151e0[4] = { 0U };
const u8 av1_s8wh_vt_00415288[4] = { 0U };
const u8 av1_s8wh_vt_00415450[4] = { 0U };
const u8 av1_s8wh_vt_00415ba8[4] = { 0U };
const char av1_s8wh_str_004145f8[] = "collisionType %d";
const char av1_s8wh_str_00414b50[] = "Worlds\\%s\\%s.env";
const char av1_s8wh_str_0042a218[] = "CIRCUIT";
const char av1_s8wh_str_0042b060[] = "cor %f";
const char av1_s8wh_str_0042b068[] = "cog %f";
const char av1_s8wh_str_0042b1a8[] = "1000";
const char av1_s8wh_str_0042b300[] = "From scratch";
void *av1_s8wh_g_0042a0c8 = NULL;
u32 av1_s8wh_g_0042c670 = 0U;
u32 av1_s8wh_g_0042c6c8 = 0U;
const char av1_s8wh_str_0042c830[] = "";
const char av1_s8wh_str_0042c840[] = "";
u8 av1_s8wh_g_0043f9a0[64] = { 0U };
void *av1_s8wh_g_00440e10 = NULL;
void *av1_s8wh_g_00440e18 = NULL;
u8 av1_s8wh_g_0044112c[4] = { 0U };
u8 av1_s8wh_g_00441380[36] = { 0U };
u8 av1_s8wh_g_004442a8[64] = { 0U };
u8 av1_s8wh_g_70000000[0x3000] = { 0U };

/* Batch 5 external function shims */
u64 av1_s8wh_c_00212798(f32 f) { (void)f; return 0ULL; }
void av1_s8wh_c_002174f0(const void *a0, void *a1) { (void)a0; (void)a1; }
void *av1_s8wh_c_0021d158(s32 sz) { (void)sz; return NULL; }
void av1_s8wh_c_0021f030(void *p, s32 a1) { (void)p; (void)a1; }
void av1_s8wh_c_0021f078(void *p, void *a1, s32 a2, s32 a3) { (void)p; (void)a1; (void)a2; (void)a3; }
void av1_s8wh_c_0023e918(void *a0, void *a1, void *a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
void *av1_s8wh_c_00267c70(void *g, s32 a1, void *a2, void *a3, f32 f0, f32 f1, f32 f2, f32 f3, f32 f4, f32 f5, f32 f6, void *a4, s32 a5, s32 a6) { (void)g; (void)a1; (void)a2; (void)a3; (void)f0; (void)f1; (void)f2; (void)f3; (void)f4; (void)f5; (void)f6; (void)a4; (void)a5; (void)a6; return NULL; }
void av1_s8wh_c_00267df8(void *g, void *p, f32 f) { (void)g; (void)p; (void)f; }
void *av1_s8wh_c_002878b0(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; return NULL; }
void *av1_s8wh_c_0028d5c0(s32 a0, const char *s, void *a2, s32 a3) { (void)a0; (void)s; (void)a2; (void)a3; return NULL; }
void av1_s8wh_c_002b2e78(void *p) { (void)p; }
s32 av1_s8wh_c_002b3728(void *p) { (void)p; return 0; }
s32 av1_s8wh_c_002b3760(void *p) { (void)p; return 0; }
void av1_s8wh_c_002b3998(void *p, f32 f0, f32 f1, f32 f2, f32 f3) { (void)p; (void)f0; (void)f1; (void)f2; (void)f3; }
void av1_s8wh_c_002bdf98(void *self, s32 idx, s32 val) { (void)self; (void)idx; (void)val; }
void av1_s8wh_c_002c3920(void *g, u32 cmd, void *buf, s32 a3, void *a4) { (void)g; (void)cmd; (void)buf; (void)a3; (void)a4; }
void av1_s8wh_c_002c3a80(void *g, u32 cmd, void *buf, void *a3, s32 a4) { (void)g; (void)cmd; (void)buf; (void)a3; (void)a4; }
void av1_s8wh_c_002c6b30(void *a0, const char *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void *av1_s8wh_c_002c7188(const char *s, void *p, s32 a2, void *a3) { (void)s; (void)p; (void)a2; (void)a3; return NULL; }
void av1_s8wh_c_002d2c28(void *p, const char *s, u32 a2, s32 a3) { (void)p; (void)s; (void)a2; (void)a3; }
void *av1_s8wh_c_002d57e8(void *p, const char *s, void *a2, void *a3, void *a4) { (void)p; (void)s; (void)a2; (void)a3; (void)a4; return NULL; }
void av1_s8wh_c_002dc3d0(void *p) { (void)p; }
void av1_s8wh_c_002ded58(void *p, void *parent) { (void)p; (void)parent; }
void av1_s8wh_c_002e51b0(void *p) { (void)p; }
void av1_s8wh_c_002e7788(void *p) { (void)p; }
s32 av1_s8wh_c_00313090(void *c8, void *tmp, f32 f0, f32 f1) { (void)c8; (void)tmp; (void)f0; (void)f1; return 0; }
f32 av1_s8wh_c_0031af28(void *c8, s32 item, f32 f0, f32 f1) { (void)c8; (void)item; (void)f0; (void)f1; return 0.0f; }
void av1_s8wh_c_00350058(void *a0, void *a1, av1_s8wh_ext_u128 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s8wh_c_003504a8(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s8wh_c_003508a0(void *a0, void *a1) { (void)a0; (void)a1; }
typedef struct { u8 r; u8 g; u8 b; u8 a; } av1_s8wh_ext_rgba;
void av1_s8wh_c2_002ad1c8(u32 a0, av1_s8wh_ext_rgba a1, av1_s8wh_ext_rgba a2, s32 a3, s32 a4, f32 f0, f32 f1, f32 f2) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)f0; (void)f1; (void)f2; }
u8 *av1_s8wh_c_002be150(const u8 *self) { (void)self; return NULL; }
u8 *av1_s8wh_c_002de880(u8 *self) { return self; }
void av1_s8wh_c3_0032bad0(void *p, void *a1, void *out) { (void)p; (void)a1; (void)out; }
void av1_s8wh_cv_003821d0(char *buf, const char *fmt, ...) { (void)buf; (void)fmt; }
const u8 av1_s8wh_vt_00412770[4] = { 0U };
void av1_s8wh_c2_00324b80(void *p, const char *s) { (void)p; (void)s; }

/* Batch 6 globals, vtables, strings */
const u8 av1_s8wh_vt_00408da8[4] = { 0U };
const u8 av1_s8wh_vt_00413158[4] = { 0U };
const u8 av1_s8wh_vt_00415c70[4] = { 0U };
const u8 av1_s8wh_vt_00415c90[4] = { 0U };
const u8 av1_s8wh_vt_00415d38[4] = { 0U };
const char av1_s8wh_str_0042a0c8[] = "CMP1";
const char av1_s8wh_str_0042a3f0[] = "var\\";
const char av1_s8wh_str_0042a3f8[] = "game.vap";
const char av1_s8wh_str_0042a948[] = "IRX\\SIO2MAN.IRX";
const char av1_s8wh_str_0042a958[] = "IRX\\MCMAN.IRX";
const char av1_s8wh_str_0042a968[] = "IRX\\MCSERV.IRX";
const char av1_s8wh_str_0042a978[] = "IRX\\PADMAN.IRX";
const char av1_s8wh_str_0042a988[] = "IRX\\LIBSD.IRX";
const char av1_s8wh_str_0042a998[] = "IRX\\SDRDRV.IRX";
s32 av1_s8wh_g_00428ad0 = 0;
void *av1_s8wh_g_00428ad4 = NULL;
av1_s8wh_ext_rgba av1_s8wh_g_00429d60 = { 0xffU, 0xffU, 0xffU, 0xffU };
void *av1_s8wh_g_0042a8f8 = NULL;
s32 av1_s8wh_g_0042ab68 = 0;
u64 av1_s8wh_g_0042b460 = 0ULL;
void *av1_s8wh_g_0042b430 = NULL;
u32 av1_s8wh_g_0042c690 = 0U;
u32 av1_s8wh_g_0042c6a0 = 0U;
u8 av1_s8wh_g_0042cdb0[16] = { 0U };
s32 av1_s8wh_g_0042cde8 = 0;
u8 av1_s8wh_g_004371b0[512] = { 0U };
u64 av1_s8wh_g_003e58b0[16] = { 0ULL };
u8 av1_s8wh_g_00441148[64] = { 0U };
u8 av1_s8wh_g_00441550[128] = { 0U };
u8 av1_s8wh_g_00446170[64] = { 0U };

/* Batch 6 external function shims */
void av1_s8wh_c_0021f1c8(void *p, void *a1) { (void)p; (void)a1; }
void av1_s8wh_c_0024ce68(void) {}
void av1_s8wh_c_00250410(void *p) { (void)p; }
void av1_s8wh_c_00252ed8(void *p) { (void)p; }
void *av1_s8wh_c_00254738(void *p) { (void)p; return NULL; }
void av1_s8wh_c_0025d288(void *p, s32 m) { (void)p; (void)m; }
void av1_s8wh_c_00289478(void *p) { (void)p; }
void *av1_s8wh_c_0028e648(void) { return NULL; }
void av1_s8wh_c_002978a8(void *p) { (void)p; }
void av1_s8wh_c_002a0990(void *p) { (void)p; }
void av1_s8wh_c_002a2f48(void *a0, void *a1, f32 f0, s32 a2, s32 a3, s32 a4, s32 a5, f32 f1, f32 f2, s32 a6, s32 a7, f32 f3, s32 a8) { (void)a0; (void)a1; (void)f0; (void)a2; (void)a3; (void)a4; (void)a5; (void)f1; (void)f2; (void)a6; (void)a7; (void)f3; (void)a8; }
void *av1_s8wh_c_002a43c8(void) { return NULL; }
void av1_s8wh_c_002aac90(void *p) { (void)p; }
void av1_s8wh_c_002adda0(void *p) { (void)p; }
void *av1_s8wh_c_002aedc0(void) { return NULL; }
void av1_s8wh_c_002b4460(void *p) { (void)p; }
void av1_s8wh_c_002b44f0(void *p) { (void)p; }
void *av1_s8wh_c_002b64b8(void *a0, void *a1, f32 f0, s32 a2, s32 a3, f32 f1, f32 f2, s32 a4, f32 f3, av1_s8wh_ext_rgba c) { (void)a0; (void)a1; (void)f0; (void)a2; (void)a3; (void)f1; (void)f2; (void)a4; (void)f3; (void)c; return NULL; }
s32 av1_s8wh_c_002b80f0(void *a0) { (void)a0; return 0; }
void av1_s8wh_c_002b8758(void *p, s32 a1, s32 a2, s32 a3) { (void)p; (void)a1; (void)a2; (void)a3; }
void av1_s8wh_c_002b8838(void *p, s32 a1, s32 a2) { (void)p; (void)a1; (void)a2; }
void av1_s8wh_c_002b88a8(void *p, s32 a1, s32 a2) { (void)p; (void)a1; (void)a2; }
void *av1_s8wh_c_002bfd28(void *p, u8 idx) { (void)p; (void)idx; return NULL; }
void *av1_s8wh_c_002c03d0(void *p) { (void)p; return NULL; }
void av1_s8wh_c_002c3688(void *p, void *a1) { (void)p; (void)a1; }
void av1_s8wh_c2_002c3920(void *g, u32 cmd, void *buf, void *a3, s32 a4, void *a5, void *a6) { (void)g; (void)cmd; (void)buf; (void)a3; (void)a4; (void)a5; (void)a6; }
void av1_s8wh_c2_002c3a80(void *g, u32 cmd, void *buf, void *s0, void *s2) { (void)g; (void)cmd; (void)buf; (void)s0; (void)s2; }
void *av1_s8wh_c_002c6f40(void *a0, void *a1, s32 n) { (void)a0; (void)a1; (void)n; return NULL; }
void av1_s8wh_c_002c7168(void *p) { (void)p; }
s32 av1_s8wh_c_002c71d0(void *a0, void *a1, s32 a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; return 0; }
void av1_s8wh_c_002cda38(void *a0, s32 a1, s32 a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
s32 av1_s8wh_c_002d1fc0(void *a0, void *a1, void *out) { (void)a0; (void)a1; (void)out; return 0; }
void av1_s8wh_c_002d2278(void *a0, void *a1, void *a2, void *a3, void *a4) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; }
void *av1_s8wh_c_002d2be0(void *p) { (void)p; return NULL; }
void *av1_s8wh_c_002d2fc8(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; return NULL; }
void av1_s8wh_c_002d79b0(void *p) { (void)p; }
void av1_s8wh_c_002d84d0(void *p) { (void)p; }
void av1_s8wh_c_002d8590(void *p, const char *s) { (void)p; (void)s; }
void av1_s8wh_c_002d8758(void *p) { (void)p; }
s32 av1_s8wh_c_002d9cc8(void *a0, void *a1, void *a2, void *out) { (void)a0; (void)a1; (void)a2; (void)out; return 0; }
s32 av1_s8wh_c_002d9dc8(void *a0, void *a1, void *a2, void *a3, void *a4) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; return 0; }
s32 av1_s8wh_c_002d9f78(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; return 0; }
void av1_s8wh_c_002dae18(void *p) { (void)p; }
void av1_s8wh_c_002dc908(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s8wh_c_002edbe8(void *p, void *a1, s32 a2) { (void)p; (void)a1; (void)a2; }
void av1_s8wh_c_002ee030(void *p, void *a1) { (void)p; (void)a1; }
void *av1_s8wh_c2_002be150(const u8 *self, s32 idx, u8 *flag) { (void)self; (void)idx; if (flag != NULL) { *flag = 0U; } return NULL; }
void *av1_s8wh_c2_002d2be0(void) { return NULL; }
void *av1_s8wh_c_002f5160(const char *s1, void *s2, s32 a2, s32 a3) { (void)s1; (void)s2; (void)a2; (void)a3; return NULL; }
void av1_s8wh_c_00324e20(void *p) { (void)p; }
void av1_s8wh_c_0032ec58(void *p, void *a1, void *a2) { (void)p; (void)a1; (void)a2; }
void av1_s8wh_c_0032ef68(void *p, void *a1, s32 a2, void *a3) { (void)p; (void)a1; (void)a2; (void)a3; }
void av1_s8wh_c_00348710(void *p) { (void)p; }
void av1_s8wh_c_0036dc70(void) {}
s32 av1_s8wh_c_00380bf0(const void *a, const void *b, s32 n) { (void)a; (void)b; (void)n; return 0; }
void av1_s8wh_c_00380c84(void *dst, const void *src, s32 n) { (void)dst; (void)src; (void)n; }
void av1_s8wh_c_00381908(void *dst, const void *src, s32 n) { (void)dst; (void)src; (void)n; }
void av1_s8wh_c_00383290(void *p) { (void)p; }
void av1_s8wh_c_003949b0(void) {}
void av1_s8wh_c_0022a418(void *p) { (void)p; }

/* Batch 7 globals, vtables, strings */
const u8 av1_s8wh_vt_00412058[32] = { 0U };
const char av1_s8wh_str_00412c50[] = "Can't open";
const char av1_s8wh_str_00415040[] = "ai_script_filename";
const char av1_s8wh_str_0042a0c0[] = "1.1.4";
f32 av1_s8wh_g_0042a2bc = 1e+38f;
const char av1_s8wh_str_0042b758[] = "ai_script";
const char av1_s8wh_str_0042b768[] = "file";
u32 av1_s8wh_g_0042c688 = 0U;
u32 av1_s8wh_g_0042c6c0 = 0U;
u32 av1_s8wh_g_0042c6d8 = 0U;
u8 av1_s8wh_g_0042cf10[64] = { 0U };
u8 av1_s8wh_g_00441360[32] = { 0U };

/* Batch 7 external function shims */
void *av1_s8wh_c_002178f0(void *p) { (void)p; return NULL; }
const char *av1_s8wh_c_0021a658(const char *s) { (void)s; return s; }
void av1_s8wh_c_00257e78(void *p) { (void)p; }
void av1_s8wh_c_0028e3b0(void *p) { (void)p; }
void av1_s8wh_c_002a08b0(void) {}
void av1_s8wh_c_002a0cf8(void) {}
s32 av1_s8wh_c_002a44c8(u32 v) { (void)v; return 0; }
void av1_s8wh_c_002aeb28(void *p, s32 a1) { (void)p; (void)a1; }
void av1_s8wh_c_002bf8b0(void *p) { (void)p; }
f32 av1_s8wh_c_002c3378(f32 f) { return f; }
s32 av1_s8wh_c_002c5780(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; return 0; }
s32 av1_s8wh_c_002c73f8(void *a0, void *a1, const char *s, s32 sz) { (void)a0; (void)a1; (void)s; (void)sz; return 0; }
s32 av1_s8wh_c_002c7880(void *a0, s32 n) { (void)a0; (void)n; return 0; }
s32 av1_s8wh_c_002c7bb0(void *a0) { (void)a0; return 0; }
s32 av1_s8wh_c_002ca898(void *a0) { (void)a0; return 0; }
s32 av1_s8wh_c_002caa48(void *a0, const char *s, s32 sz) { (void)a0; (void)s; (void)sz; return 0; }
s32 av1_s8wh_c_002caa70(void *a0, s32 n) { (void)a0; (void)n; return 0; }
void av1_s8wh_c_002cbf80(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s8wh_c_002cc270(void *a0, void *a1, u32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s8wh_c_002cd9b8(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
f32 av1_s8wh_c_002d27e8(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; return 0.0f; }
void av1_s8wh_c_002de4f8(void *self, void *a1, s32 idx) { (void)self; (void)a1; (void)idx; }
void av1_s8wh_c_002deb70(void *p, void *a1, f32 f) { (void)p; (void)a1; (void)f; }
void av1_s8wh_c_002deb90(void *p, void *a1, f32 f) { (void)p; (void)a1; (void)f; }
void av1_s8wh_c_002fec78(void *a0, const char *s, void *a2) { (void)a0; (void)s; (void)a2; }
void av1_s8wh_c_0030ba38(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; }
void av1_s8wh_c_0030ba40(void *a0) { (void)a0; }
void av1_s8wh_c_0030ba48(void *a0, const char *s) { (void)a0; (void)s; }
const char *av1_s8wh_c_0030baa0(void *a0, const char *s1, const char *s2) { (void)a0; (void)s1; (void)s2; return NULL; }
s32 av1_s8wh_c_00385390(const void *a, const void *b, s32 n) { (void)a; (void)b; (void)n; return 0; }
s32 av1_s8wh_c_0038ff48(const char *s, s32 a1, s32 a2) { (void)s; (void)a1; (void)a2; return -1; }

/* Batch 8 globals, vtables, strings */
const u8 av1_s8wh_vt_00414320[4] = { 0U };
u64 av1_s8wh_g_0042b070 = 0ULL;
const char av1_s8wh_str_0042b078[] = ".tbd";
u8 av1_s8wh_g_00440cd0[64] = { 0U };
u8 av1_s8wh_g_004458c0[4096] = { 0U };

/* Batch 8 external function shims */
void av1_s8wh_c_00257e10(void *p) { (void)p; }
void av1_s8wh_c_002a0a68(void *p, void *a1) { (void)p; (void)a1; }
s32 av1_s8wh_c_002a27e0(void *a0, void *o0, void *o1) { (void)a0; (void)o0; (void)o1; return 0; }
s32 av1_s8wh_c_002a2980(void *p) { (void)p; return 0; }
void *av1_s8wh_c_002a43f8(void *a0, void *a1) { (void)a0; (void)a1; return NULL; }
void av1_s8wh_c_002aa0b8(u32 h) { (void)h; }
void av1_s8wh_c_002b54a0(void *p, void *a1) { (void)p; (void)a1; }
void av1_s8wh_c_002b5690(void *p, void *a1) { (void)p; (void)a1; }
void av1_s8wh_c_002b79a8(void *p) { (void)p; }
f32 av1_s8wh_c_002b7f70(s32 a0, f32 f) { (void)a0; return f; }
void av1_s8wh_c_002c6828(void *p, const char *s) { (void)p; (void)s; }
void av1_s8wh_c_002c7d48(void *p) { (void)p; }
void av1_s8wh_c_002cba20(void *p) { (void)p; }
void av1_s8wh_c_002df488(void *p, void *a1, void *a2) { (void)p; (void)a1; (void)a2; }
void av1_s8wh_c_002df550(void *p) { (void)p; }
s32 av1_s8wh_c_002df748(void *p) { (void)p; return 0; }
void av1_s8wh_c_0032b900(void *p) { (void)p; }
void av1_s8wh_c_0036d838(s32 a0, s32 a1, void *a2) { (void)a0; (void)a1; (void)a2; }
void av1_s8wh_c_00380ef8(char *dst, const char *src) { (void)dst; (void)src; }

/* Batch 9 globals, vtables, strings */
const char av1_s8wh_str_00414088[] = "";
f32 av1_s8wh_g_0042a260 = 1e+38f;
void *av1_s8wh_g_00440fa8 = NULL;
u8 av1_s8wh_g_004415f8[256] = { 0U };

/* Batch 9 external function shims */
void *av1_s8wh_c_002b8c28(u32 id) { (void)id; return NULL; }
void av1_s8wh_c_002ded78(void *self, void *a1) { (void)self; (void)a1; }
void av1_s8wh_c_002dba68(void *a0, void *a1, void *a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
void av1_s8wh_c_002979e0(void *a0, void *a1, void *a2, s32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
s32 av1_s8wh_c_002dc598(void *self) { (void)self; return 0; }
void *av1_s8wh_c_002c2328(s32 a0, void *a1) { (void)a0; (void)a1; return NULL; }
void *av1_s8wh_c_002db498(void *a0) { (void)a0; return NULL; }
void av1_s8wh_c_002dd390(void *self) { (void)self; }
s32 av1_s8wh_c_0036dfa0(void *a0) { (void)a0; return 0; }
s32 av1_s8wh_c_0036e400(s32 a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; return 0; }
s32 av1_s8wh_c_0036e8a0(s32 a0, s32 a1) { (void)a0; (void)a1; return 0; }
s32 av1_s8wh_c_0036e538(s32 a0, s32 a1, s32 a2, s32 a3, s32 a4) { (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; return 0; }

/* Batch G8_2 extra globals and strings */
const char av1_s8wh_str_00414618[] = "%s%s.var";
const char *av1_s8wh_g_0042b080 = NULL;
f32 av1_s8wh_g_0042b840 = 3.1415927f;
void *av1_s8wh_c_002dc1e8(void *self, const void *a1) { (void)self; (void)a1; return NULL; }
