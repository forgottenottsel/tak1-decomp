#include "ps2_types.h"

/* Host extern shims for Tak 1 Sprint 7.3 World / Stage / HUD / UI units (av1_s73wh_*). */

#if !defined(__mips__)
#include <stdint.h>
#include <string.h>

typedef struct {
    uintptr_t slot;
    const void *ptr;
    u32 tag32;
    u8 used;
} Av1S73whPtr32Entry;

#define AV1_S73WH_PTR32_CAP   4096U
#define AV1_S73WH_PTR32_PROBE 64U
static Av1S73whPtr32Entry av1_s73wh_ptr32_tab[AV1_S73WH_PTR32_CAP];
static u32 av1_s73wh_ptr32_evict_seq = 0U;

void av1_s73wh_ptr32_write(void *base, s32 off, const void *val) {
    uintptr_t slot;
    u32 lo;
    u32 idx;
    u32 first_free = AV1_S73WH_PTR32_CAP;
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
    idx = (u32)((slot ^ (slot >> 12)) & (AV1_S73WH_PTR32_CAP - 1U));
    for (step = 0U; step < AV1_S73WH_PTR32_PROBE; step++) {
        u32 i = (idx + step) & (AV1_S73WH_PTR32_CAP - 1U);
        if (!av1_s73wh_ptr32_tab[i].used) {
            first_free = i;
            break;
        }
        if (av1_s73wh_ptr32_tab[i].slot == slot) {
            if (val == NULL) {
                av1_s73wh_ptr32_tab[i].ptr = NULL;
                av1_s73wh_ptr32_tab[i].tag32 = 0U;
            } else {
                av1_s73wh_ptr32_tab[i].ptr = val;
                av1_s73wh_ptr32_tab[i].tag32 = lo;
            }
            return;
        }
    }
    if (val != NULL) {
        u32 target;
        if (first_free < AV1_S73WH_PTR32_CAP) {
            target = first_free;
        } else {
            target = (idx + (av1_s73wh_ptr32_evict_seq++ & (AV1_S73WH_PTR32_PROBE - 1U))) & (AV1_S73WH_PTR32_CAP - 1U);
        }
        av1_s73wh_ptr32_tab[target].slot = slot;
        av1_s73wh_ptr32_tab[target].ptr = val;
        av1_s73wh_ptr32_tab[target].tag32 = lo;
        av1_s73wh_ptr32_tab[target].used = 1U;
    }
}

static const Av1S73whPtr32Entry *av1_s73wh_ptr32_find(uintptr_t slot, u32 lo) {
    u32 idx = (u32)((slot ^ (slot >> 12)) & (AV1_S73WH_PTR32_CAP - 1U));
    u32 step;
    for (step = 0U; step < AV1_S73WH_PTR32_PROBE; step++) {
        u32 i = (idx + step) & (AV1_S73WH_PTR32_CAP - 1U);
        if (!av1_s73wh_ptr32_tab[i].used) {
            break;
        }
        if (av1_s73wh_ptr32_tab[i].slot == slot && av1_s73wh_ptr32_tab[i].tag32 == lo) {
            return &av1_s73wh_ptr32_tab[i];
        }
    }
    return NULL;
}

u8 *av1_s73wh_ptr32_read(const void *base, s32 off) {
    uintptr_t slot;
    u32 lo = 0U;
    const Av1S73whPtr32Entry *e;
    if (base == NULL) {
        return NULL;
    }
    slot = (uintptr_t)((const u8 *)base + off);
    memcpy(&lo, (const u8 *)base + off, sizeof(lo));
    if (lo == 0U) {
        return NULL;
    }
    e = av1_s73wh_ptr32_find(slot, lo);
    if (e != NULL) {
        return (u8 *)(uintptr_t)e->ptr;
    }
    return NULL;
}

const u8 *av1_s73wh_cptr_read(const void *base, s32 off) {
    uintptr_t slot;
    u32 lo = 0U;
    const Av1S73whPtr32Entry *e;
    if (base == NULL) {
        return NULL;
    }
    slot = (uintptr_t)((const u8 *)base + off);
    memcpy(&lo, (const u8 *)base + off, sizeof(lo));
    if (lo == 0U) {
        return NULL;
    }
    e = av1_s73wh_ptr32_find(slot, lo);
    if (e != NULL) {
        return (const u8 *)e->ptr;
    }
    return NULL;
}
#endif

const u8 av1_s73wh_vt_00413398[4] = { 0U };
const u8 av1_s73wh_vt_00414248[4] = { 0U };
const u8 av1_s73wh_vt_004176f0[4] = { 0U };
const u8 av1_s73wh_vt_00417a20[4] = { 0U };
const u8 av1_s73wh_vt_00418f28[4] = { 0U };
u32 av1_s73wh_g_0042ad48 = 0U;
u32 av1_s73wh_g_0042ad4c = 0U;
void *av1_s73wh_g_0042ad84 = NULL;
void *av1_s73wh_g_0042a8fc = NULL;
u8 av1_s73wh_g_0042b198[16] OPENTAK_ALIGNED(8) = { 0U };
char *av1_s73wh_g_0042b7fc = NULL;
void *av1_s73wh_g_0042b8a4 = NULL;
s8 av1_s73wh_g_0042b8a8 = 0;
void *av1_s73wh_g_0042b8e8 = NULL;
u8 av1_s73wh_g_0042b8f8[16] OPENTAK_ALIGNED(8) = { 0U };
void *av1_s73wh_g_0042cf24 = NULL;
void *av1_s73wh_g_0042d2c4 = NULL;
typedef struct { void *ptr; u8 pad[12]; } Av1S73whPtr16;
Av1S73whPtr16 av1_s73wh_g_0042d2c8 = { NULL, { 0U } };
u8 av1_s73wh_g_00446140[16] OPENTAK_ALIGNED(8) = { 0U };

void *av1_s73wh_c_0021ca78(s32 size, s32 align, s32 flags) { (void)size; (void)align; (void)flags; return NULL; }
void av1_s73wh_c_0021d098(void *p) { (void)p; }
void *av1_s73wh_c_0021d158(s32 sz) { (void)sz; return NULL; }
void av1_s73wh_c_0021d348(void *p) { (void)p; }
void av1_s73wh_c_00220980(s32 id) { (void)id; }
void av1_s73wh_c_00220ae0(s32 id) { (void)id; }
void *av1_s73wh_c_00288550(void) { return NULL; }
s32 av1_s73wh_c_0028c110(void *p, s32 a1, s32 a2) { (void)p; (void)a1; (void)a2; return 0; }
void av1_s73wh_c_0028cfa0(void *p, s32 a1) { (void)p; (void)a1; }
void *av1_s73wh_c_002a0288(void) { return NULL; }
void *av1_s73wh_c_002be098_p(void *self, void *ctx) { (void)self; (void)ctx; return NULL; }
s32 av1_s73wh_c_002be098_i(void *self, void *ctx) { (void)self; (void)ctx; return 0; }
f32 av1_s73wh_c_002be0f8(void *self, void *ctx) { (void)self; (void)ctx; return 0.0f; }
void av1_s73wh_c_002bdf98(void *self, void *ctx, s32 v) { (void)self; (void)ctx; (void)v; }
void av1_s73wh_c_002bdfe0(void *self, void *ctx, f32 v) { (void)self; (void)ctx; (void)v; }
void av1_s73wh_c_002c0568(void *p, void *out) { (void)p; (void)out; }
s32 av1_s73wh_c_002c0900(void *p, void *ctx, const char *s) { (void)p; (void)ctx; (void)s; return 0; }
s32 av1_s73wh_c_002dcd88(void *p, const char *s, u8 *out) { (void)p; (void)s; if (out != NULL) { *out = 0U; } return 0; }
u8 *av1_s73wh_c_002dcdb8(void *p, u8 idx) { (void)p; (void)idx; return NULL; }
void av1_s73wh_c_002dd3f0(void *p, s32 m) { (void)p; (void)m; }
void av1_s73wh_c_002de940(void *p, void *a1, void *a2) { (void)p; (void)a1; (void)a2; }
void av1_s73wh_c_002dee40(void *p, void *a1) { (void)p; (void)a1; }
s32 av1_s73wh_c_002dfb48(void *p, void *a1) { (void)p; (void)a1; return 0; }
s32 av1_s73wh_c_002dfad8(void *p, s32 a1) { (void)p; (void)a1; return 0; }
void av1_s73wh_c_002e56b0(void *p, void *a1) { (void)p; (void)a1; }
void av1_s73wh_c_002e77c8(void *p, s32 a1) { (void)p; (void)a1; }
void av1_s73wh_c_002e8578(void *p, f32 f, s32 v) { (void)p; (void)f; (void)v; }
s32 av1_s73wh_c_002eea88(void *p, s32 a1) { (void)p; (void)a1; return 0; }
s32 av1_s73wh_c_002ef470(void *p, void *sub, s32 a2) { (void)p; (void)sub; (void)a2; return 0; }
void av1_s73wh_c_002eff58(void *p) { (void)p; }
void av1_s73wh_c_002eff90(void *p) { (void)p; }
void *av1_s73wh_c_002fd680(void *p) { (void)p; return NULL; }
void av1_s73wh_c_002fece0(void *p) { (void)p; }
s32 av1_s73wh_c_0030baa0(void *p, void *a, void *b) { (void)p; (void)a; (void)b; return 0; }
s32 av1_s73wh_c_0030b9d0(void *p) { (void)p; return 0; }
void av1_s73wh_c_0030bee8(void *p) { (void)p; }
void av1_s73wh_c_0030bf08(void *p, s32 a1, s32 a2) { (void)p; (void)a1; (void)a2; }
void *av1_s73wh_c_0031eaf0(void *p, void *a1) { (void)p; (void)a1; return NULL; }
void av1_s73wh_c_0032ee80(void *p) { (void)p; }
void *av1_s73wh_c_003310b8(s32 size) { (void)size; return NULL; }
void av1_s73wh_c_00331128(const char *s) { (void)s; }
s32 av1_s73wh_c_003311c0(const char *s) { (void)s; return 0; }
u8 *av1_s73wh_c_003312c8(const char *s) { (void)s; return NULL; }
void av1_s73wh_c_003376c0(void *p) { (void)p; }
void av1_s73wh_c_0033f410(void *p) { (void)p; }
void av1_s73wh_c_0033f8b8(void *p) { (void)p; }
void av1_s73wh_c_0033f990(void *p) { (void)p; }
void av1_s73wh_c_0033ff18(void *p) { (void)p; }
void av1_s73wh_c_00340028(void *p, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) { (void)p; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; }
void av1_s73wh_c_003402f0(void *p, f32 a, f32 b) { (void)p; (void)a; (void)b; }
void av1_s73wh_c_00340318(void *p, f32 a, f32 b) { (void)p; (void)a; (void)b; }
void av1_s73wh_c_00341d70(void *p) { (void)p; }
s32 av1_s73wh_c_00343040(void *p) { (void)p; return 0; }
s32 av1_s73wh_c_003431d8(void *p) { (void)p; return 0; }
void av1_s73wh_c_00343398(void *p) { (void)p; }
s32 av1_s73wh_c_003436a0(void *p) { (void)p; return 0; }
void av1_s73wh_c_00343b40(void *p) { (void)p; }
void av1_s73wh_c_00343d20(void *p) { (void)p; }
void av1_s73wh_c_00345770(void *p, f32 a) { (void)p; (void)a; }
void av1_s73wh_c_003457c8(void *p, f32 a) { (void)p; (void)a; }
void av1_s73wh_c_00345810(void *p, f32 a) { (void)p; (void)a; }
void av1_s73wh_c_00380c84(void *dst, const void *src, s32 len) { (void)dst; (void)src; (void)len; }
void av1_s73wh_c_00380e38(void *dst, s32 val, s32 len) { (void)dst; (void)val; (void)len; }
s32 av1_s73wh_c_003811d0(const char *a, const char *b) { (void)a; (void)b; return 0; }
s32 av1_s73wh_c_00381438(const char *s) { (void)s; return 0; }
void av1_s73wh_c_00381908(void *dst, const void *src, s32 len) { (void)dst; (void)src; (void)len; }
s32 av1_s73wh_c_00384098(void) { return 0; }
