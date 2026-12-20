#include "ps2_types.h"

#if !defined(__mips__)
#include <stdint.h>
#include <string.h>
/* Audio G8 / G8_snas batch externs */
void *av1_s73as_0042bb54 = NULL;
void *av1_s73as_0042bfac = NULL;
s32 av1_s73as_0042bfb8 = 0;
s32 av1_s73as_0042cfdc = 0;
s32 av1_s73as_0042cfe0 = 0;
void *av1_s73as_0042b9b0 = NULL;
f32 av1_s73as_0042bb2c = 1.0f;
f32 av1_s73as_0042bb30 = 0.0f;
f32 av1_s73as_0042bb34 = 1.0f;
s32 av1_s73as_0042b9c0 = 0;

void av1_s73as_0021d348(void *p) { (void)p; }
u32 av1_s73as_00358620(void *p) { (void)p; return 0xffffU; }
void *av1_s73as_0034f9e0(void *dst, void *a1, u32 a2) { (void)a1; (void)a2; return dst; }
void av1_s73as_00358758(void *p, u32 a1) { (void)p; (void)a1; }
void av1_s73as_00357fe0(void *p, void *a1) { (void)p; (void)a1; }
f32 av1_s73as_0037d440(f32 x, f32 y) { (void)x; (void)y; return 1.0f; }
void av1_s73as_0034f940(void *p, s32 v) { (void)p; (void)v; }
void av1_s73as_0034f6f8(void) {}
void av1_s73as_00356130(s32 *l, s32 *r, f32 a, f32 b) { (void)l; (void)r; (void)a; (void)b; }
void av1_s73as_003587b8(u32 a0, u32 a1, void *a2, s32 l, s32 r, s32 p) {
    (void)a0; (void)a1; (void)a2; (void)l; (void)r; (void)p;
}
#endif

#if defined(__mips__)
void av1_s73as_ptr32_write(void *base, s32 off, const void *val);
void *av1_s73as_ptr32_read(const void *base, s32 off);
void *av1_s73as_ptr_read(const void *base, s32 off);
const void *av1_s73as_cptr_read(const void *base, s32 off);
#else
void av1_s73as_ptr32_write(void *base, s32 off, const void *val);
void *av1_s73as_ptr32_read(const void *base, s32 off);
void *av1_s73as_ptr_read(const void *base, s32 off);
const void *av1_s73as_cptr_read(const void *base, s32 off);

typedef struct {
    uintptr_t key;
    const void *val;
    u32 lo;
    u8 valid;
} av1_s73as_ptr32_slot;

#define AV1_S73AS_PTR32_SLOTS 16384U

static av1_s73as_ptr32_slot av1_s73as_ptr32_tab[AV1_S73AS_PTR32_SLOTS];

static u32 av1_s73as_ptr32_hash(uintptr_t key)
{
    uintptr_t x;
    x = key ^ (key >> 16);
    x = x ^ (x >> 7);
    return (u32)(x & (AV1_S73AS_PTR32_SLOTS - 1U));
}

void av1_s73as_ptr32_write(void *base, s32 off, const void *val)
{
    u32 lo;
    u32 idx;
    uintptr_t key;
    u8 *dst;

    if (base == NULL) {
        return;
    }
    dst = (u8 *)base + off;
    key = (uintptr_t)dst;
    idx = av1_s73as_ptr32_hash(key);
    if (val == NULL) {
        lo = 0U;
        memcpy(dst, &lo, sizeof(lo));
        if (av1_s73as_ptr32_tab[idx].valid != 0U &&
            av1_s73as_ptr32_tab[idx].key == key) {
            av1_s73as_ptr32_tab[idx].valid = 0U;
            av1_s73as_ptr32_tab[idx].val = NULL;
            av1_s73as_ptr32_tab[idx].lo = 0U;
        }
        return;
    }
    lo = (u32)(uintptr_t)val;
    if (lo == 0U) {
        lo = 1U;
    }
    memcpy(dst, &lo, sizeof(lo));
    av1_s73as_ptr32_tab[idx].key = key;
    av1_s73as_ptr32_tab[idx].val = val;
    av1_s73as_ptr32_tab[idx].lo = lo;
    av1_s73as_ptr32_tab[idx].valid = 1U;
}

void *av1_s73as_ptr32_read(const void *base, s32 off)
{
    u32 lo;
    u32 idx;
    uintptr_t key;
    const u8 *src;

    if (base == NULL) {
        return NULL;
    }
    lo = 0U;
    src = (const u8 *)base + off;
    memcpy(&lo, src, sizeof(lo));
    if (lo == 0U) {
        return NULL;
    }
    key = (uintptr_t)src;
    idx = av1_s73as_ptr32_hash(key);
    if (av1_s73as_ptr32_tab[idx].valid != 0U &&
        av1_s73as_ptr32_tab[idx].key == key &&
        av1_s73as_ptr32_tab[idx].lo == lo) {
        return (void *)(uintptr_t)av1_s73as_ptr32_tab[idx].val;
    }
    return NULL;
}

void *av1_s73as_ptr_read(const void *base, s32 off)
{
    return av1_s73as_ptr32_read(base, off);
}

const void *av1_s73as_cptr_read(const void *base, s32 off)
{
    return (const void *)av1_s73as_ptr32_read(base, off);
}

/* Host-safe dummy MMIO / scratchpad / uncached regions */
OPENTAK_ALIGNED(16) u8 av1_s73as_mmio_dummy[4096];
OPENTAK_ALIGNED(16) u8 av1_s73as_scratch_dummy[16384];

/* External globals & data buffers (consistent across all tak1_s73_*.c) */
s32 av1_s73as_003e7ba0 = 0;
s32 av1_s73as_003e7ba8 = -1;
s32 av1_s73as_003e7bac = -1;
s32 av1_s73as_003e7bb0 = 0;
s32 av1_s73as_003e7b90 = 0;
OPENTAK_ALIGNED(8) u8 av1_s73as_003e8d50[256];
OPENTAK_ALIGNED(8) u8 av1_s73as_003e95c8[256];
OPENTAK_ALIGNED(8) u8 av1_s73as_0045c180[256];
OPENTAK_ALIGNED(8) u8 av1_s73as_003e9a10[256];

typedef struct {
    u64 lo;
    u64 hi;
} Av1S73AsU128;

const char av1_s73as_str_0041d1e8[] = "N cmd wait\n";
const char av1_s73as_str_00419a20[] = "Master dialog volume changed from %3.2f to %3.2f\n";
const char av1_s73as_str_0042b9d0[] = "VAGp";

OPENTAK_ALIGNED(8) const u8 av1_s73as_ro_00419f80[16] = {0};
OPENTAK_ALIGNED(8) const u8 av1_s73as_ro_0041a428[16] = {0};
OPENTAK_ALIGNED(8) const u8 av1_s73as_ro_0041a1e0[16] = {0};
OPENTAK_ALIGNED(8) const u8 av1_s73as_ro_00419ef0[16] = {0};
OPENTAK_ALIGNED(8) const u8 av1_s73as_ro_0041c6b0[16] = {0};
OPENTAK_ALIGNED(8) const u8 av1_s73as_ro_0041c6d8[16] = {0};
OPENTAK_ALIGNED(8) const u8 av1_s73as_ro_0041cd68[16] = {0};

s32 av1_s73as_0042b9c4 = 0;
s32 av1_s73as_0042b9bc = 0;
s32 av1_s73as_0042b9b4 = 0;
s32 av1_s73as_0042b9b8 = 0;

/* External stubs (host-safe no-ops when called without retail ELF) */
void av1_s73as_0021d2b8(void *p) { (void)p; }
void av1_s73as_00375ea8(void *obj, s32 arg1) { (void)obj; (void)arg1; }
s32 av1_s73as_0036fe48(void *obj) { (void)obj; return 0; }
s32 av1_s73as_0036fce8(void *obj) { (void)obj; return 0; }
s32 av1_s73as_0038b460(void *param) { (void)param; return 1; }
s32 av1_s73as_0038b480(s32 sid) { (void)sid; return 1; }
s32 av1_s73as_0038e098(void *a0, s32 a1, s32 a2, s32 a3, s32 t0, void *t1, s32 t2, s32 t3, s32 s0_arg) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)t0; (void)t1; (void)t2; (void)t3; (void)s0_arg;
    return 0;
}
void av1_s73as_0038d258(const char *fmt) { (void)fmt; }
void av1_s73as_00390260(void) {}
void av1_s73as_00393cf0(s32 mode) { (void)mode; }
void av1_s73as_00392b28(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, void *t1) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)t0; (void)t1;
}
void av1_s73as_00350d18(void *p) { (void)p; }
void av1_s73as_00285628(Av1S73AsU128 a0, f32 f, s32 mode) { (void)a0; (void)f; (void)mode; }
void *av1_s73as_00353ee0(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; return NULL; }
void *av1_s73as_003538e8(void *p) { return p; }
void av1_s73as_0035a5c0(void *p, f32 v) { (void)p; (void)v; }
void av1_s73as_0035a248(void *p, s32 mode) { (void)p; (void)mode; }
void av1_s73as_0033f4a0(void *p, s32 flags) { (void)p; (void)flags; }
void av1_s73as_00353780(void *p, void *a1) { (void)p; (void)a1; }
void av1_s73as_00352f70(void *p) { (void)p; }
void *av1_s73as_003534d0(void *p) { (void)p; return NULL; }
void *av1_s73as_00350020(void *p) { (void)p; return NULL; }
void av1_s73as_0038131c(char *dst, const char *src) {
    if (dst != NULL && src != NULL) { strcpy(dst, src); }
}
s32 av1_s73as_00381438(const char *s) {
    return (s != NULL) ? (s32)strlen(s) : 0;
}
void av1_s73as_0034e768(void *p, void *a1, char *dst) { (void)p; (void)a1; (void)dst; }
void av1_s73as_0023e978(void *p, s32 n) { (void)p; (void)n; }
void av1_s73as_00380e38(void *dst, s32 c, u32 n) {
    if (dst != NULL && n != 0U) { memset(dst, c, n); }
}
void av1_s73as_0034fa28(void *p, s32 mode) { (void)p; (void)mode; }
s32 av1_s73as_00385298(const char *a, const char *b) {
    return (a != NULL && b != NULL) ? (s32)strcmp(a, b) : 1;
}
void *av1_s73as_00352408(void *s, void *a2) { (void)s; (void)a2; return NULL; }
void *av1_s73as_00352458(void *s, void *cur) { (void)s; (void)cur; return NULL; }
s32 av1_s73as_003526d8(void *s, void *a1, void *a2) { (void)s; (void)a1; (void)a2; return 0; }
s32 av1_s73as_00358950(void *a0, s32 ch, s32 z) { (void)a0; (void)ch; (void)z; return 0; }
void av1_s73as_003589d8(void *a0, s32 ch, s32 a2, s32 a3, s32 t0) {
    (void)a0; (void)ch; (void)a2; (void)a3; (void)t0;
}
void av1_s73as_00357d80(s32 a0) { (void)a0; }
s32 av1_s73as_0035ef20(void *a0, void *sp) { (void)a0; (void)sp; return 0; }
s32 av1_s73as_0035d9e8(void *a0) { (void)a0; return 0; }
void av1_s73as_00363ce0(void *p) { (void)p; }
void av1_s73as_00363c70(void *p, s32 z) { (void)p; (void)z; }
void av1_s73as_00363d78(void *p) { (void)p; }
f32 av1_s73as_00349a50(void *p) { (void)p; return 0.0f; }
s32 av1_s73as_00212798(f32 f) { return (s32)f; }
void av1_s73as_002174f0(const char *fmt, s32 a1, s32 a2) { (void)fmt; (void)a1; (void)a2; }
void av1_s73as_0034e260(void *p, f32 v) { (void)p; (void)v; }
s32 av1_s73as_00353ed0(void *p) { (void)p; return 0; }
void *av1_s73as_003538f0(void *p) { (void)p; return NULL; }
u32 av1_s73as_00384098(void) { return 1U; }
s32 av1_s73as_003535e0(void *p) { (void)p; return 0; }
void av1_s73as_00362bd0(void *p) { (void)p; }
s32 av1_s73as_00355f48(void *p, s32 flag) { (void)p; (void)flag; return 0; }
s32 av1_s73as_00381740(const char *a, const char *b, u32 n) {
    return (a != NULL && b != NULL) ? (s32)strncmp(a, b, n) : 1;
}
void av1_s73as_00355f58(void *p, s32 flag, s32 val) { (void)p; (void)flag; (void)val; }

/* Sprint 7.3 SDK additional externs */
const char av1_s73as_str_0041d1f8[] = "S cmd wait\n";
const char av1_s73as_str_0041d838[] = "mpeg";
OPENTAK_ALIGNED(8) const u8 av1_s73as_ctype_0041e8a9[256] = {0};
OPENTAK_ALIGNED(8) u8 av1_s73as_003e7b50[32] = {0};
OPENTAK_ALIGNED(8) u8 av1_s73as_003e7b60[32] = {0};
OPENTAK_ALIGNED(8) u8 av1_s73as_003e7bd4[256] = {0};
OPENTAK_ALIGNED(8) u8 av1_s73as_003e7c00[256] = {0};
OPENTAK_ALIGNED(8) u8 av1_s73as_003e8d80[256] = {0};
OPENTAK_ALIGNED(8) u8 av1_s73as_003e9730[256] = {0};
OPENTAK_ALIGNED(8) u8 av1_s73as_003f99c0[64] = {0};
OPENTAK_ALIGNED(8) u8 av1_s73as_00456b90[4096] = {0};
OPENTAK_ALIGNED(8) u8 av1_s73as_00469860[64] = {0};
OPENTAK_ALIGNED(8) u8 av1_s73as_004698a0[96] = {0};
OPENTAK_ALIGNED(8) u8 av1_s73as_00469900[64] = {0};
s32 av1_s73as_003e7ba4 = 0;
s32 av1_s73as_003e7bbc = 0;

void av1_s73as_0036afa8(s32 a0) { (void)a0; }
s32 av1_s73as_0036b2c0(s32 a0) { (void)a0; return 0; }
void av1_s73as_0036d300(s32 a0) { (void)a0; }
void av1_s73as_0036fa70(void *p) { (void)p; }
void av1_s73as_00370208(void *p, const char *s, s32 v) { (void)p; (void)s; (void)v; }
void av1_s73as_00375200(void *p, s32 a1, s32 a2, s32 a3) { (void)p; (void)a1; (void)a2; (void)a3; }
void av1_s73as_00375310(void *p, s32 a1, s32 a2) { (void)p; (void)a1; (void)a2; }
void av1_s73as_00376438(void) {}
s32 av1_s73as_00376710(void) { return 0; }
void av1_s73as_0037a808(void *p) { (void)p; }
void av1_s73as_0036a8f8(void) {}
void av1_s73as_0036ac00(void) {}
void av1_s73as_0024ce68(void) {}
void av1_s73as_00257f38(void *p) { (void)p; }
void av1_s73as_0037b258(void *p) { (void)p; }
void av1_s73as_0037b488(void *p) { (void)p; }
void av1_s73as_0038b1e0(u32 a0, void (*fn)(void), void *a2) { (void)a0; (void)fn; (void)a2; }
void av1_s73as_0038b470(s32 sid) { (void)sid; }
void av1_s73as_0038b4a0(s32 sid) { (void)sid; }
s32 av1_s73as_0038b510(void *buf) { (void)buf; return 0; }
s32 av1_s73as_0038b770(void *buf, s32 a1, s32 a2) { (void)buf; (void)a1; (void)a2; return 0; }
void av1_s73as_0038d5c8(u32 a0, void (*fn)(void), s32 a2) { (void)a0; (void)fn; (void)a2; }
void av1_s73as_0038d798(u32 a0, void *a1, s32 a2, s32 a3, s32 t0, s32 t1) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)t0; (void)t1;
}
void *av1_s73as_0038dc40(void *a0) { (void)a0; return NULL; }
void *av1_s73as_0038ddc8(void *a0, void *a1) { (void)a0; (void)a1; return NULL; }

/* Batch 295 / 296 SDK externs & globals */
const char av1_s73as_str_0041d060[] = "release\n";
OPENTAK_ALIGNED(8) u8 av1_s73as_003e5700[256] = {0};
OPENTAK_ALIGNED(8) u8 av1_s73as_00456840[64] = {0};
OPENTAK_ALIGNED(8) u8 av1_s73as_0045e3c0[1024] = {0};
OPENTAK_ALIGNED(8) u8 av1_s73as_0044e7c0[256] = {0};
OPENTAK_ALIGNED(8) u8 av1_s73as_00440f30[256] = {0};
OPENTAK_ALIGNED(8) u8 av1_s73as_0041e178[64] = {0};
OPENTAK_ALIGNED(8) u8 av1_s73as_0041e1c0[64] = {0};
OPENTAK_ALIGNED(8) u8 av1_s73as_0041e1d8[64] = {0};
OPENTAK_ALIGNED(8) u8 av1_s73as_0042c2bc_buf[32] = {0};
s32 av1_s73as_0042c2bc = 0;
void *av1_s73as_0042c2c0 = NULL;
void *av1_s73as_0042c2c4 = NULL;
u8 av1_s73as_0042c1f4 = 0U;
void *av1_s73as_0042b988 = NULL;
void *av1_s73as_0042cff0 = NULL;
void *av1_s73as_0042cff8 = NULL;
u32 av1_s73as_0042cff0_val = 0U;
void *av1_s73as_003ea4dc = NULL;
s32 av1_s73as_003ea840 = -1;
s32 av1_s73as_003ea844 = 0;
s32 av1_s73as_003eb56c = 0;
s32 av1_s73as_003eace0 = 0;

void *av1_s73as_0021ca78(s32 sz, s32 align, s32 flag) { (void)sz; (void)align; (void)flag; return NULL; }
void *av1_s73as_00380c84(void *dst, const void *src, s32 len) { (void)src; (void)len; return dst; }
void av1_s73as_0021d098(void *p) { (void)p; }
void av1_s73as_0037c040(u32 x) { (void)x; }
void av1_s73as_00368d30(void *p) { (void)p; }
void av1_s73as_00368b60(void *p) { (void)p; }
void av1_s73as_0024dd30(void) {}
void av1_s73as_0036c018(s32 x) { (void)x; }
void av1_s73as_0024da40(void) {}
void av1_s73as_003696e0(void *p, s32 a1) { (void)p; (void)a1; }
void av1_s73as_00377ce8(void *p, u32 a1, s32 a2, s32 a3, s32 a4) {
    (void)p; (void)a1; (void)a2; (void)a3; (void)a4;
}
void av1_s73as_0038b6e0(s32 x) { (void)x; }
s32 av1_s73as_0038b820(void *pkt, s32 ch) { (void)pkt; (void)ch; return 0; }
s32 av1_s73as_0038b800(s32 id) { (void)id; return -1; }
void av1_s73as_0034b4c0(void *p) { (void)p; }
void av1_s73as_0034b4f8(void *p) { (void)p; }
void *av1_s73as_00368800(void *p) { (void)p; return NULL; }
void av1_s73as_00368818(void *p, s32 a1) { (void)p; (void)a1; }
f32 av1_s73as_00349948(void *p) { (void)p; return 0.0f; }
s32 av1_s73as_003688d0(void *p, s32 a1, f32 f) { (void)p; (void)a1; (void)f; return 0; }
void av1_s73as_0035c078(s32 x) { (void)x; }
void av1_s73as_0035e2e0(s32 x) { (void)x; }
void av1_s73as_00361ae0(void *p) { (void)p; }
void av1_s73as_0035da78(s32 x) { (void)x; }
void av1_s73as_0036a2e0(s32 x) { (void)x; }
void av1_s73as_00360cb0(s32 a0, s32 a1, u32 a2, s32 a3, u32 a4) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4;
}
void av1_s73as_0036a358(void *a0, void *a1, s32 a2, s32 a3, s32 t0, s32 t1) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)t0; (void)t1;
}
void av1_s73as_0036a790(void *p) { (void)p; }
void av1_s73as_0036a870(s32 a0, s32 a1) { (void)a0; (void)a1; }
void av1_s73as_0037c640(void *p, void *a1, u32 a2) { (void)p; (void)a1; (void)a2; }
void av1_s73as_003780c0(void *p, s32 a1) { (void)p; (void)a1; }
void av1_s73as_00377b00(void *p, s32 a1) { (void)p; (void)a1; }
void av1_s73as_00257de8(void *p) { (void)p; }
void av1_s73as_0037c260(void *p, void *a1) { (void)p; (void)a1; }
void av1_s73as_00396fe8(u32 a0, s32 a1, s32 a2, void *a3, s32 t0) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)t0;
}
s32 av1_s73as_003688a8(const char *s) { (void)s; return 1; }
void av1_s73as_003689f8(void *a0, void *a1, void *a2, void *a3, void *t0) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)t0;
}
void av1_s73as_003685f0(void) {}
void av1_s73as_00368720(void) {}
void av1_s73as_00369d90(void *a0, void *a1, void *a2, void *a3, void *t0) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)t0;
}
void av1_s73as_00369e40(void *a0, u32 a1) { (void)a0; (void)a1; }
void *av1_s73as_00378210(void *a0, void *a1) { (void)a0; (void)a1; return NULL; }
void *av1_s73as_0037c660(void *a0, void *a1) { (void)a0; (void)a1; return NULL; }
void av1_s73as_0037c388(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s73as_00381ae0(void) {}
char *av1_s73as_0038102c(const char *s, s32 c) { (void)s; (void)c; return NULL; }
void *av1_s73as_003840c8(void *reent, u32 a1, s32 a2) { (void)reent; (void)a1; (void)a2; return NULL; }
void *av1_s73as_00385030(void *reent, void *a1, u32 a2, s32 a3) { (void)reent; (void)a1; (void)a2; (void)a3; return NULL; }
void *av1_s73as_00214640(void *p) { return p; }
void av1_s73as_00385f38(void *reent, void *p) { (void)reent; (void)p; }
void *av1_s73as_003857f0(void *reent, u32 sz) { (void)reent; (void)sz; return NULL; }
void *av1_s73as_003863a0(void *reent, void *p, u32 sz) { (void)reent; (void)p; (void)sz; return NULL; }
s32 av1_s73as_0038bb20(s32 a0) { (void)a0; return -1; }
s32 av1_s73as_0038bb28(s32 a0, void *a1, u32 a2) { (void)a0; (void)a1; (void)a2; return -1; }
s32 av1_s73as_0038baa8(s32 a0, void *a1, u32 a2) { (void)a0; (void)a1; (void)a2; return -1; }
s32 av1_s73as_0038bbe0(s32 a0, void *a1) { (void)a0; (void)a1; return -1; }
s32 av1_s73as_0038bb30(const char *p) { (void)p; return -1; }
s32 av1_s73as_0038ba28(s32 a0, s32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; return -1; }
/* Batch ee29_g0 externs & globals */
const char av1_s73as_str_0041db00[] = "skiped macroblock in I picure is not allowed";
const char av1_s73as_str_0041dbd8[] = "odd number of field pictures";
const char av1_s73as_str_0041dbf8[] = "unknown picture sutructure";
OPENTAK_ALIGNED(8) u8 av1_s73as_003e91c0[64] = {0};
OPENTAK_ALIGNED(8) u8 av1_s73as_0045a3d0[64] = {0};
OPENTAK_ALIGNED(8) u8 av1_s73as_0045a400[320] = {0};
OPENTAK_ALIGNED(8) u8 av1_s73as_0045a540[320] = {0};
void *av1_s73as_0045a3e8 = NULL;
void (*av1_s73as_00456884)(void *) = NULL;
void *av1_s73as_00456888 = NULL;
s32 av1_s73as_0045a3d0_val = -1;
s32 av1_s73as_003e7b94 = 0;
s32 av1_s73as_003e7bd4_val = 0;

void *av1_s73as_0036bcd8(void *a0) { (void)a0; return NULL; }
void av1_s73as_0038c4c8(void) {}
s32 av1_s73as_003905a0(s32 a0, void *a1, void (*a2)(void)) { (void)a0; (void)a1; (void)a2; return -1; }
void *av1_s73as_0038c420(s32 a0, s32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; return NULL; }
void av1_s73as_0038c488(void *p) { (void)p; }
void av1_s73as_0038d5f8(u32 a0) { (void)a0; }
void av1_s73as_00376368(s32 a0, s32 a1) { (void)a0; (void)a1; }
void av1_s73as_00373980(void *p) { (void)p; }
void av1_s73as_00373950(void *p, void *a1) { (void)p; (void)a1; }
s32 av1_s73as_00372c48(void *p) { (void)p; return 0; }
#endif
