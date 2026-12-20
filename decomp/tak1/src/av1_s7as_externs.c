#include "ps2_types.h"
#include <stdint.h>
#include <string.h>

/* Host extern shims for Tak 1 Sprint 7.1 Audio & SDK Tail units. */

#define AV1_S7AS_PTR32_CAP 4096U
typedef struct Av1S7AsPtr32Slot {
    uintptr_t addr;
    const void *ptr;
    u8 used;
} Av1S7AsPtr32Slot;

static Av1S7AsPtr32Slot av1_s7as_ptr32_tab[AV1_S7AS_PTR32_CAP];

static u32 av1_s7as_ptr32_hash(uintptr_t addr) {
    u64 x = (u64)addr;
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    return (u32)(x & (AV1_S7AS_PTR32_CAP - 1U));
}

void av1_s7as_ptr32_write(void *base, s32 off, const void *p) {
    uintptr_t addr;
    u32 idx;
    u32 step;
    u32 lo;
    if (base == NULL) {
        return;
    }
    addr = (uintptr_t)((u8 *)base + off);
    lo = (p != NULL) ? (((u32)(uintptr_t)p) | 1U) : 0U;
    memcpy((u8 *)base + off, &lo, sizeof(lo));
    idx = av1_s7as_ptr32_hash(addr);
    for (step = 0U; step < AV1_S7AS_PTR32_CAP; step++) {
        Av1S7AsPtr32Slot *s = &av1_s7as_ptr32_tab[(idx + step) & (AV1_S7AS_PTR32_CAP - 1U)];
        if (s->used == 0U || s->addr == addr) {
            s->addr = addr;
            s->ptr = p;
            s->used = 1U;
            return;
        }
    }
    av1_s7as_ptr32_tab[idx].addr = addr;
    av1_s7as_ptr32_tab[idx].ptr = p;
    av1_s7as_ptr32_tab[idx].used = 1U;
}

void *av1_s7as_ptr32_read(const void *base, s32 off) {
    uintptr_t addr;
    u32 idx;
    u32 step;
    u32 lo = 0U;
    if (base == NULL) {
        return NULL;
    }
    memcpy(&lo, (const u8 *)base + off, sizeof(lo));
    if (lo == 0U) {
        return NULL;
    }
    addr = (uintptr_t)((const u8 *)base + off);
    idx = av1_s7as_ptr32_hash(addr);
    for (step = 0U; step < AV1_S7AS_PTR32_CAP; step++) {
        const Av1S7AsPtr32Slot *s = &av1_s7as_ptr32_tab[(idx + step) & (AV1_S7AS_PTR32_CAP - 1U)];
        if (s->used == 0U) {
            return NULL;
        }
        if (s->addr == addr) {
            return (void *)(uintptr_t)s->ptr;
        }
    }
    return NULL;
}

volatile u32 av1_s7as_mmio_dummy = 0U;
volatile u8 av1_s7as_mmio_dummy8 = 0U;
volatile u32 av1_s7as_scratch_dummy[16] = {0};

f32 av1_s7as_gp_0042bb2c = 1.0f;
f32 av1_s7as_gp_0042bb34 = 1.0f;
u32 av1_s7as_gp_0042b9c4 = 0U;
u32 av1_s7as_gp_0042b9b4 = 0U;
u32 av1_s7as_gp_0042b9b8 = 0U;
u32 av1_s7as_gp_0042b9bc = 0U;
static u8 *av1_s7as_gp_0042bb54_storage = NULL;
u8 **av1_s7as_gp_0042bb54 = &av1_s7as_gp_0042bb54_storage;
const char av1_s7as_0042b9d0[16] = "VAGp";
const char av1_s7as_str_0042b9d8[16] = "\\";

const u8 av1_s7as_ro_00419e38[16] = {0};
const u8 av1_s7as_ro_00419f18[16] = {0};
const u8 av1_s7as_ro_00419f80[16] = {0};
const u8 av1_s7as_ro_0041a178[16] = {0};
const u8 av1_s7as_ro_0041a1b0[16] = {0};
const u8 av1_s7as_ro_0041a428[16] = {0};
const u8 av1_s7as_ro_0041cd48[16] = {0};
const u8 av1_s7as_ro_0041cd88[16] = {0};
const u8 av1_s7as_ro_0041e178[16] = {0};
const u8 av1_s7as_ro_0041e1a8[16] = {0};
const u8 av1_s7as_ro_004338f0[16] = {0};
const u8 av1_s7as_0042c2f0[16] = {0};
const u8 av1_s7as_0042c2f8[16] = {0};
const char av1_s7as_str_0041d0d0[16] = "";
const char av1_s7as_str_0041d8c8[16] = "";
const char av1_s7as_str_0041d8f8[16] = "";
const char av1_s7as_str_0041d910[16] = "";
u32 av1_s7as_003e9c38[4] = {0};
u32 av1_s7as_003e9b18[4] = {0};
const char av1_s7as_str_0042c1f8[16] = "";
const char av1_s7as_str_0042c200[16] = "";
const char av1_s7as_str_0042c208[16] = "";
u32 av1_s7as_003e5700[32] = {0};
u32 av1_s7as_gp_0042cff0 = 0U;
u32 av1_s7as_00433a90[4] = {0};
u32 av1_s7as_00433b30[4] = {0};
u8 av1_s7as_003e99c3[16] = {0};
u8 av1_s7as_003e99c6[16] = {0};
u8 av1_s7as_003e99c7[16] = {0};
u8 *av1_s7as_gp_0042c2c4 = NULL;
u32 av1_s7as_gp_0042c2c0 = 0U;
s32 av1_s7as_003eb4b8[4] = {0};
s32 av1_s7as_003eb548[4] = {0};
u8 av1_s7as_0045d2c0[0x400] = {0};
u8 av1_s7as_004588e0[32] = {0};
u8 av1_s7as_00459230[32] = {0};
u32 av1_s7as_gp_0042c2b8 = 0U;
u32 av1_s7as_004588d0[4] = {0};

typedef struct Av1S7AsPadSlot {
    u8 *buf;
    u32 words[3];
    s32 active;
    u32 tail[2];
} Av1S7AsPadSlot;

typedef struct Av1S7AsCmdPair {
    u32 fn;
    u32 arg;
} Av1S7AsCmdPair;

typedef struct Av1S7AsG8Pair64 {
    s32 a;
    s32 b;
} Av1S7AsG8Pair64;

static u8 av1_s7as_pad_dummy[0x100] = {0};
Av1S7AsPadSlot av1_s7as_00456b90[2][4] = {
    { { av1_s7as_pad_dummy, {0}, 0, {0} } }
};

u32 av1_s7as_00456d80[8] = {0};
u8 av1_s7as_00456b40[32] = {0};
u32 av1_s7as_003e96e0[4] = {0};
u8 av1_s7as_00458900[0x800] = {0};
u32 av1_s7as_gp_0042c2c8 = 0U;
u8 *av1_s7as_gp_0042c2bc = NULL;
u32 av1_s7as_gp_004289fc = 0U;
const u8 av1_s7as_0041e1f0[16] = {0};
const u8 av1_s7as_0041e8a9[256] = {0};
u8 av1_s7as_0045a2c0[32] = {0};
s32 av1_s7as_003ea4b0[4] = {0};
s32 av1_s7as_003ea4b4[4] = {0};
u32 av1_s7as_0039c978[4] = {0};
static Av1S7AsCmdPair av1_s7as_cmd_dummy[16] = { {0, 0} };
Av1S7AsCmdPair *av1_s7as_0045a7e4[4] = { &av1_s7as_cmd_dummy[8] };
Av1S7AsCmdPair *av1_s7as_0045a7ec[4] = { av1_s7as_cmd_dummy };
s32 av1_s7as_003eb4b4[4] = {0};
s32 av1_s7as_003eb540[4] = {0};
s32 av1_s7as_003eb558[4] = {0};
u32 av1_s7as_003eb560[4] = {0};
u32 av1_s7as_0045a7d4[4] = {0};
s32 av1_s7as_003ea4b8[4] = {0};
s32 av1_s7as_003ea4c0[4] = {0};
u8 av1_s7as_0045d4e8[16] = {0};
u8 av1_s7as_0045d968[16] = {0};
u8 av1_s7as_0045d9e8[16] = {0};
Av1S7AsG8Pair64 av1_s7as_00440c20[2] = { {0, 0}, {0, 0} };
s32 av1_s7as_00440c24[4] = {0};
u8 av1_s7as_00441338[16] = {0};
u32 av1_s7as_003e9a10[16] = {0};
u32 av1_s7as_003e9a04[4] = {0};
const char av1_s7as_003902c0[] = "";

u8 *av1_s7as_0036d300_ext(s32 port, s32 slot) { (void)port; (void)slot; return av1_s7as_pad_dummy; }

void av1_s7as_0033a8e8_ext(void *p, s32 flags) { (void)p; (void)flags; }
void av1_s7as_0033f4a0_ext(void *p, s32 flags) { (void)p; (void)flags; }
void av1_s7as_00343ab0_ext(void *p, s32 flags) { (void)p; (void)flags; }
void av1_s7as_0034b940_ext(void *p, void *obj) { (void)p; (void)obj; }
void av1_s7as_0034b978_ext(void *p) { (void)p; }
s32 av1_s7as_0034cfb8_ext(void *p) { (void)p; return 0; }
void av1_s7as_0034dc60_ext(void *p) { (void)p; }
void av1_s7as_0034dd20_ext(void *p, s32 flags) { (void)p; (void)flags; }
void av1_s7as_0034de08_ext(void *p, void *obj) { (void)p; (void)obj; }
void av1_s7as_0034e768_ext(void *p, void *a1, char *dst) { (void)p; (void)a1; (void)dst; }
void av1_s7as_0034e840_ext(void *p) { (void)p; }
void *av1_s7as_0034ef40_ext(void *node, s32 key) { (void)node; (void)key; return NULL; }
s32 av1_s7as_0034f6c0_ext(void *p) { (void)p; return 0; }
s32 av1_s7as_0034f750_ext(void *p, f32 v) { (void)p; (void)v; return 0; }
s32 av1_s7as_0034f830_ext(void *p, f32 v) { (void)p; (void)v; return 0; }
void av1_s7as_0034f940_ext(void *p, u32 a1) { (void)p; (void)a1; }
void av1_s7as_00350990_ext(void *a0, void **ptr) { (void)a0; (void)ptr; }
void *av1_s7as_00350b38_ext(void *a0, void *a1) { (void)a0; (void)a1; return NULL; }
void av1_s7as_00350d18_ext(void *p, s32 flags) { (void)p; (void)flags; }
s32 av1_s7as_00352408_ext(void *p, u32 id) { (void)p; (void)id; return 0; }
void av1_s7as_00353480_ext(void *p) { (void)p; }
void *av1_s7as_003535c0_ext(void *p) { (void)p; return NULL; }
s32 av1_s7as_003535e0_ext(void *node) { (void)node; return 0; }
void av1_s7as_003536f0_ext(void *p) { (void)p; }
void *av1_s7as_003538e8_ext(void *p) { (void)p; return NULL; }
f32 av1_s7as_00353ae8_ext(void *p) { (void)p; return 0.0f; }
f32 av1_s7as_00353b38_ext(void *p) { (void)p; return 0.0f; }
void *av1_s7as_00353ee0_ext(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; return NULL; }
void *av1_s7as_003543e0_ext(void *a0, void *a1) { (void)a0; (void)a1; return NULL; }
void *av1_s7as_00354400_ext(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; return NULL; }
void av1_s7as_003553c8_ext(void) {}
void av1_s7as_00355698_ext(void *node, s32 mode) { (void)node; (void)mode; }
void *av1_s7as_003556e8_ext(void *node) { (void)node; return NULL; }
u8 av1_s7as_00355f48_ext(void *self, u32 flag) { (void)self; (void)flag; return 0U; }
void av1_s7as_00355f58_ext(void *self, u32 flag, s32 val) { (void)self; (void)flag; (void)val; }
void av1_s7as_00356130_ext(s32 *out0, s32 *out1, f32 v0, f32 v1) { (void)v0; (void)v1; if (out0) *out0 = 0; if (out1) *out1 = 0; }
void *av1_s7as_00356388_ext(s32 a0) { (void)a0; return NULL; }
void *av1_s7as_003505f8_ext(void *a0, void *a1) { (void)a0; (void)a1; return NULL; }
void av1_s7as_00358758_ext(u32 a0, u32 a1) { (void)a0; (void)a1; }
s32 av1_s7as_00358858_ext(u32 a0, u32 a1) { (void)a0; (void)a1; return 0; }
s32 av1_s7as_003588d0_ext(u32 a0, u32 a1) { (void)a0; (void)a1; return 0; }
void av1_s7as_00358950_ext(u32 a0, u32 a1, u32 a2) { (void)a0; (void)a1; (void)a2; }
s32 av1_s7as_003589d8_ext(u32 a0, u32 a1, s32 a2, s32 a3, s32 t0) { (void)a0; (void)a1; (void)a2; (void)a3; (void)t0; return 0; }
void av1_s7as_00358cf8_ext(s32 a0) { (void)a0; }
void av1_s7as_0035a248_ext(void *p, s32 mode) { (void)p; (void)mode; }
void av1_s7as_0035a440_ext(void *p) { (void)p; }
void av1_s7as_0035a5c0_ext(void *p, f32 val) { (void)p; (void)val; }
s32 av1_s7as_003656b8_ext(void *p) { (void)p; return 0; }
void *av1_s7as_0021d208_ext(s32 size) { (void)size; return NULL; }
void av1_s7as_0021d2b8_ext(void *p) { (void)p; }
void av1_s7as_0021d348_ext(void *p) { (void)p; }
char *av1_s7as_00380ef8_ext(char *dst, const char *src) { (void)src; return dst; }
void av1_s7as_00380e38_ext(void *dst, s32 c, s32 n) { (void)dst; (void)c; (void)n; }
void av1_s7as_0038131c_ext(char *dst, const char *src) { (void)dst; (void)src; }
s32 av1_s7as_00381438_ext(const char *s) { (void)s; return 0; }
s32 av1_s7as_00381740_ext(const void *s1, const void *s2, s32 n) { (void)s1; (void)s2; (void)n; return 0; }
void av1_s7as_00381908_ext(void *dst, const void *src, s32 n) { (void)dst; (void)src; (void)n; }
void av1_s7as_0038bca0_ext(void *lo, void *hi) { (void)lo; (void)hi; }
void av1_s7as_003660b8_ext(void *self, f32 x, f32 y, s32 *ox, s32 *oy) { (void)self; (void)x; (void)y; (void)ox; (void)oy; }
void *av1_s7as_00380c84_ext(void *dst, const void *src, s32 n) { (void)src; (void)n; return dst; }
u32 av1_s7as_0036d9d0_ext(s32 port, s32 slot) { (void)port; (void)slot; return 0U; }
s32 av1_s7as_0036da88_ext(s32 port, s32 slot, s32 mask) { (void)port; (void)slot; (void)mask; return 0; }
s32 av1_s7as_0038e098_ext(void *a0, s32 a1, s32 a2, void *a3, s32 t0, void *t1, s32 t2, s32 t3, s32 s0_arg) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)t0; (void)t1; (void)t2; (void)t3; (void)s0_arg; return 0;
}
void av1_s7as_0036eab0_ext(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0) { (void)a0; (void)a1; (void)a2; (void)a3; (void)t0; }
void av1_s7as_0036fb78_ext(void *p) { (void)p; }
void av1_s7as_0036fce8_ext(void *p) { (void)p; }
void av1_s7as_0036fe48_ext(void *p) { (void)p; }
void av1_s7as_00373ad8_ext(void *p, s32 mode) { (void)p; (void)mode; }
void av1_s7as_0037c260_ext(void *p) { (void)p; }
void *av1_s7as_0037c680_ext(void *a, u32 n) { (void)a; (void)n; return NULL; }
void av1_s7as_002143d0_ext(u64 a, u64 b) { (void)a; (void)b; }
void av1_s7as_00377c70_ext(void *a0, void *a1, s32 a2) { (void)a0; (void)a1; (void)a2; }
void av1_s7as_00377ae0_ext(void *a0) { (void)a0; }
void av1_s7as_00398690_ext(u32 mask, void *tbl, s32 zero) { (void)mask; (void)tbl; (void)zero; }
s32 av1_s7as_0038bf28_ext(s32 ch) { (void)ch; return 0; }
s32 av1_s7as_0038b190_ext(s32 ch, s32 handler) { (void)ch; (void)handler; return 0; }
s32 av1_s7as_0038d620_ext(s32 a0, s32 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2) { (void)a0; (void)a1; (void)a2; (void)a3; (void)t0; (void)t1; (void)t2; return 0; }
void av1_s7as_0038fab0_ext(void) {}
void av1_s7as_00390348_ext(u32 a0, u32 a1) { (void)a0; (void)a1; }
u8 *av1_s7as_003902f8_ext(const char *s) { (void)s; return av1_s7as_0045d9e8; }
s32 av1_s7as_0038b890_ext(s32 cmd, void *arg) { (void)cmd; (void)arg; return 0; }
void av1_s7as_00223640_ext(void *p) { (void)p; }
void av1_s7as_00396f98_ext(u32 i) { (void)i; }
void av1_s7as_00393cf0_ext(s32 a0) { (void)a0; }
void av1_s7as_0025cfc8_ext(void) {}
void av1_s7as_00398068_ext(u32 i, s32 a1, s32 a2) { (void)i; (void)a1; (void)a2; }
void av1_s7as_00396cb8_ext(void *p) { (void)p; }
void av1_s7as_00397cc0_ext(f32 f) { (void)f; }
s32 av1_s7as_00399cd0_ext(void *a0, void *a1) { (void)a0; (void)a1; return 0; }
s32 av1_s7as_00399d28_ext(void *a0, void *a1) { (void)a0; (void)a1; return 0; }
s32 av1_s7as_00399c80_ext(void *a0, void *a1) { (void)a0; (void)a1; return 0; }
void av1_s7as_00349470_ext(void *p, s32 a1) { (void)p; (void)a1; }
void av1_s7as_0034de18_ext(void *p) { (void)p; }
void av1_s7as_003555a8_ext(void) {}
f32 av1_s7as_0034c328_ext(u32 id) { (void)id; return 0.0f; }
f32 av1_s7as_0034c368_ext(u32 id) { (void)id; return 0.0f; }
void av1_s7as_00352998_ext(void *p) { (void)p; }
void av1_s7as_00352f70_ext(void *p, s32 v) { (void)p; (void)v; }
u32 av1_s7as_00331648_ext(u32 a, u32 b) { (void)a; (void)b; return 0U; }
void av1_s7as_003539f8_ext(void *p) { (void)p; }
void av1_s7as_00353a40_ext(void *p) { (void)p; }
f32 av1_s7as_00350750_ext(void *p) { (void)p; return 0.0f; }
f32 av1_s7as_00350758_ext(void *p) { (void)p; return 0.0f; }
void av1_s7as_0034f8a8_ext(void *p, f32 v) { (void)p; (void)v; }
void av1_s7as_00363700_ext(void *p) { (void)p; }
void av1_s7as_00363d78_ext(void *p) { (void)p; }
s32 av1_s7as_003811d0_ext(const void *a, const void *b) { (void)a; (void)b; return 0; }
void av1_s7as_0023e978_ext(void *a, void *b, s32 c) { (void)a; (void)b; (void)c; }
void *av1_s7as_0021a658_ext(void *p) { (void)p; return NULL; }
void av1_s7as_0021a7d8_ext(void *p) { (void)p; }
void av1_s7as_00368dc0_ext(void *a0, void *a1, u32 a2, u32 a3, u32 t0) { (void)a0; (void)a1; (void)a2; (void)a3; (void)t0; }
s32 av1_s7as_00368620_ext(void) { return 0; }
s32 av1_s7as_00368750_ext(void) { return 0; }
void *av1_s7as_0021ca78_ext(s32 sz, s32 al, s32 f) { (void)sz; (void)al; (void)f; return NULL; }
void av1_s7as_0021d098_ext(void *p) { (void)p; }
void av1_s7as_00396578_ext(void *a0, s32 n) { (void)a0; (void)n; }
void av1_s7as_003696e0_ext(void *p, s32 a1) { (void)p; (void)a1; }
void av1_s7as_002174f0_ext(const char *s, u32 v) { (void)s; (void)v; }
void av1_s7as_00360c20_ext(u32 a, u32 b) { (void)a; (void)b; }
void av1_s7as_00360cb0_ext(u32 a, u32 b, u32 c, u32 d, u32 e) { (void)a; (void)b; (void)c; (void)d; (void)e; }
void av1_s7as_0035da78_ext(u32 a) { (void)a; }
void av1_s7as_00377ce8_ext(void *a0, void *a1, s32 a2, s32 a3, s32 t0) { (void)a0; (void)a1; (void)a2; (void)a3; (void)t0; }
void av1_s7as_003782c8_ext(s32 a0, s32 a1) { (void)a0; (void)a1; }
void av1_s7as_0037a768_ext(s32 a0, s32 a1) { (void)a0; (void)a1; }
void av1_s7as_0037aee8_ext(s32 a0, s32 a1) { (void)a0; (void)a1; }
void av1_s7as_00257de8_ext(void *p) { (void)p; }
void av1_s7as_0039abb0_ext(void *p, void *q) { (void)p; (void)q; }
void av1_s7as_0037c510_ext(void *p, void *q, u32 f0, void *r, u32 f1) { (void)p; (void)q; (void)f0; (void)r; (void)f1; }
s32 av1_s7as_00389d08_ext(s32 fd, s32 f, void *buf, s32 n) { (void)fd; (void)f; (void)buf; (void)n; return 0; }
s32 av1_s7as_00389ca8_ext(s32 fd, s32 f, void *buf, s32 n) { (void)fd; (void)f; (void)buf; (void)n; return 0; }
void av1_s7as_00392868_ext(void *p, const u8 *a, const char *b, u32 c, u32 *d) { (void)p; (void)a; (void)b; (void)c; (void)d; }
void av1_s7as_00393b78_ext(void *p, u32 a) { (void)p; (void)a; }
void av1_s7as_00370208_ext(void *p, const char *s) { (void)p; (void)s; }
void av1_s7as_00375ea8_ext(void *p, s32 z) { (void)p; (void)z; }
s32 av1_s7as_00376710_ext(void) { return 0; }
void av1_s7as_0038b510_ext(void *p) { (void)p; }
void av1_s7as_0038b770_ext(void *p, s32 a, s32 b) { (void)p; (void)a; (void)b; }
void av1_s7as_003780c0_ext(void *p, s32 m) { (void)p; (void)m; }
void av1_s7as_00377b00_ext(void *p, s32 m) { (void)p; (void)m; }
void av1_s7as_0038e728_ext(void) {}
void av1_s7as_0038b4a0_ext(s32 s) { (void)s; }
void av1_s7as_0038b480_ext(s32 s) { (void)s; }
void av1_s7as_00390260_ext(void) {}

/* Batch 4 globals and extern stubs */
const u8 av1_s7as_ro_00419ef0[16] = {0};
u32 av1_s7as_00428668[4] = {0};
const char av1_s7as_str_0041d060[16] = "";
const char av1_s7as_str_00369a88[16] = "";
s32 av1_s7as_00456840[4] = {0};
u32 av1_s7as_gp_0042b988 = 0U;
u8 av1_s7as_gp_0042c1f4 = 0U;
const char av1_s7as_str_0036e390[16] = "";
u64 av1_s7as_003e9730[20] = {0ULL};
const char av1_s7as_str_0041d838[16] = "";
s16 av1_s7as_003e99c0[8] = {0};
u8 av1_s7as_00459860[16] = {0};
u8 av1_s7as_004598a0[16] = {0};
u8 av1_s7as_00459900[16] = {0};
u8 av1_s7as_0045c180[0x40] = {0};
u32 av1_s7as_0045d540[4] = {0};
u32 av1_s7as_0045d580[16] = {0};
u32 av1_s7as_003eb554[4] = {0};

f32 av1_s7as_00331598_ext(void) { return 0.0f; }
void av1_s7as_0034f6c8_ext(void *p) { (void)p; }
void av1_s7as_0034f6f8_ext(void *p) { (void)p; }
void av1_s7as_00358aa8_ext(u32 a0, u32 a1, u32 a2, u32 a3) { (void)a0; (void)a1; (void)a2; (void)a3; }
s32 av1_s7as_00353600_ext(void *p) { (void)p; return 0; }
s32 av1_s7as_00353aa0_ext(void *p) { (void)p; return 0; }
void *av1_s7as_00352458_ext(void *self, void *p) { (void)self; (void)p; return NULL; }
void av1_s7as_003522c0_ext(void *a0, void *p) { (void)a0; (void)p; }
void av1_s7as_00353ab0_ext(void *p) { (void)p; }
f32 av1_s7as_0034c3a8_ext(u32 a0) { (void)a0; return 0.0f; }
void av1_s7as_0034f628_ext(void *p, s32 m) { (void)p; (void)m; }
void av1_s7as_0034fb78_ext(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s7as_00353698_ext(void *p, u32 a1) { (void)p; (void)a1; }
void av1_s7as_00354110_ext(void *self, void *p) { (void)self; (void)p; }
void av1_s7as_00362bd0_ext(void *p) { (void)p; }
u32 av1_s7as_00362d50_ext(void *p) { (void)p; return 0U; }
u32 av1_s7as_00362d58_ext(void *p) { (void)p; return 0U; }
void av1_s7as_0036c018_ext(s32 a0) { (void)a0; }
void av1_s7as_00368ab8_ext(void *p) { (void)p; }
void av1_s7as_0024dd30_ext(void) {}
void av1_s7as_0024da40_ext(void) {}
void av1_s7as_003605b0_ext(void) {}
void av1_s7as_0035ff28_ext(void) {}
void av1_s7as_0038fb28_p_ext(void *p) { (void)p; }
s32 av1_s7as_00369838_ext(void *a0) { (void)a0; return 0; }
void av1_s7as_00368e50_ext(const char *s, void *a1, u32 a2, u32 a3, u32 t0) { (void)s; (void)a1; (void)a2; (void)a3; (void)t0; }
void av1_s7as_00369798_ext(u32 a0) { (void)a0; }
void av1_s7as_0038b8f0_ext(void) {}
void av1_s7as_0035c078_ext(s32 ch) { (void)ch; }
void av1_s7as_0035e2e0_ext(s32 ch) { (void)ch; }
void av1_s7as_00361ae0_ext(void *p) { (void)p; }
void av1_s7as_0038b6e0_ext(s32 a0, void *a1) { (void)a0; (void)a1; }
s32 av1_s7as_0038b820_ext(void *p, s32 a1) { (void)p; (void)a1; return 0; }
s32 av1_s7as_0038b800_ext(s32 id) { (void)id; return 0; }
void av1_s7as_0034b4c0_ext(u32 a0) { (void)a0; }
void *av1_s7as_0021d158_ext(s32 sz) { (void)sz; return NULL; }
void *av1_s7as_00368800_ext(void *p) { return p; }
f32 av1_s7as_00349948_ext(u32 a0) { (void)a0; return 0.0f; }
s32 av1_s7as_003688d0_ext(void *p, u32 a1, f32 f) { (void)p; (void)a1; (void)f; return 0; }
void av1_s7as_00368818_ext(void *p, s32 m) { (void)p; (void)m; }
void *av1_s7as_0036bcd8_ext(void) { return av1_s7as_pad_dummy; }
s64 av1_s7as_0038b980_ext(void) { return 0; }
u32 av1_s7as_0038b350_ext(void) { return 0U; }
void av1_s7as_0038b1e0_ext(u32 a0, const char *s, u32 a2) { (void)a0; (void)s; (void)a2; }
void av1_s7as_0038b380_ext(void) {}
void av1_s7as_00375200_ext(void *p, u32 a1, u32 a2, u32 a3) { (void)p; (void)a1; (void)a2; (void)a3; }
void av1_s7as_00375310_ext(void *p, u32 a1, u32 a2) { (void)p; (void)a1; (void)a2; }
void av1_s7as_00372778_ext(s32 a0) { (void)a0; }
s32 av1_s7as_00373e48_ext(void *p, s32 tag) { (void)p; (void)tag; return 0; }
s32 av1_s7as_00375e88_ext(void *p, s32 mode) { (void)p; (void)mode; return 0; }
u32 av1_s7as_00376818_ext(void) { return 0U; }
s32 av1_s7as_00376bc0_ext(s32 a0, s32 a1) { (void)a0; (void)a1; return 0; }
void av1_s7as_0037b488_ext(u8 *p) { (void)p; }
void av1_s7as_0037a808_ext(u8 *p) { (void)p; }
void av1_s7as_0037b258_ext(u8 *p) { (void)p; }
s32 av1_s7as_0037f5f0_ext(f32 x, f64 *out) { (void)x; if (out) { out[0] = 0.0; out[1] = 0.0; } return 0; }
f32 av1_s7as_00380458_ext(f32 a, f32 b, s32 c) { (void)a; (void)b; (void)c; return 0.0f; }
u8 *av1_s7as_0038dc40_ext(s32 a0) { (void)a0; return av1_s7as_pad_dummy; }
void av1_s7as_0038ec90_ext(s32 a0) { (void)a0; }
void av1_s7as_0038ed90_ext(void) {}
void av1_s7as_0038ecc0_ext(void) {}
s32 av1_s7as_0038dec8_ext(void *p, u32 a1, s32 a2) { (void)p; (void)a1; (void)a2; return 0; }

/* Batch 5 globals and extern stubs */
const u8 av1_s7as_ro_0041e1c0[16] = {0};
const u8 av1_s7as_ro_0041e1d8[16] = {0};
const char av1_s7as_str_0042b9e0[16] = ".vag";
const u8 av1_s7as_ro_00419e78[16] = {0};
const u8 av1_s7as_ro_0041c6b0[16] = {0};
const u8 av1_s7as_ro_0041c6d8[16] = {0};
const u8 av1_s7as_ro_00419ff0[16] = {0};
const u8 av1_s7as_ro_00419eb8[16] = {0};
const u8 av1_s7as_ro_0041a1e0[16] = {0};
u32 av1_s7as_003e972c[4] = {0};
u32 av1_s7as_003e9728[4] = {0};
u8 av1_s7as_00456e00[0x80] = {0};
u32 av1_s7as_00456e80[16] = {0};
u8 av1_s7as_004583c0[16] = {0};
const char av1_s7as_str_0041db80[16] = "";
const char av1_s7as_str_0041dba8[16] = "";
s8 av1_s7as_003e99c8[16] = {0};
const char av1_s7as_str_0041dc60[16] = "";
const char av1_s7as_str_0041dc70[16] = "";
const char av1_s7as_str_0041dc88[16] = "";
u32 av1_s7as_0045a3d0[16] = {0};
u8 av1_s7as_0045a400[32] = {0};
u8 av1_s7as_0045a540[32] = {0};
const u8 av1_s7as_0038c4c8[16] = {0};

void av1_s7as_0037c040_ext(u32 p) { (void)p; }
void av1_s7as_00377db8_ext(void *self, void *node) { (void)self; (void)node; }
void av1_s7as_00377e00_ext(void *self, s32 a1) { (void)self; (void)a1; }
void *av1_s7as_00378210_ext(void *self, u32 key) { (void)self; (void)key; return NULL; }
void av1_s7as_00378160_ext(void *self, void *sub) { (void)self; (void)sub; }
void *av1_s7as_0037c4b8_ext(void *self, void *item) { (void)self; (void)item; return NULL; }
void *av1_s7as_0037c640_ext(void *p, void *a1, u32 a2) { (void)a1; (void)a2; return p; }
void av1_s7as_0034e2e0_ext(void *p, s32 a1) { (void)p; (void)a1; }
s32 av1_s7as_00353ed0_ext(void *p) { (void)p; return 0; }
void *av1_s7as_0034b530_ext(void *self, s32 a1) { (void)self; (void)a1; return NULL; }
void *av1_s7as_0034fee0_ext(void *p, u32 a1, void *a2, void *a3) { (void)p; (void)a1; (void)a2; (void)a3; return NULL; }
void *av1_s7as_0034ffa0_ext(void *p, u32 a1, void *a2, void *a3) { (void)p; (void)a1; (void)a2; (void)a3; return NULL; }
void *av1_s7as_00350370_ext(void *p, u32 a1, void *a2, void *a3) { (void)p; (void)a1; (void)a2; (void)a3; return NULL; }
s32 av1_s7as_00385298_ext(const char *a, const char *b) { (void)a; (void)b; return 0; }
void *av1_s7as_0034c868_ext(void *self, void *a1) { (void)self; (void)a1; return NULL; }
void av1_s7as_0034fcf8_ext(void *p, s32 m) { (void)p; (void)m; }
void av1_s7as_0034ecc8_ext(void *p) { (void)p; }
void *av1_s7as_00287280_ext(const char *s, u32 m, s32 a2, s32 a3) { (void)s; (void)m; (void)a2; (void)a3; return NULL; }
s32 av1_s7as_002872b8_ext(void *f) { (void)f; return 0; }
s32 av1_s7as_002872d8_ext(void *dst, s32 n, void *f) { (void)dst; (void)n; (void)f; return 0; }
void av1_s7as_00287308_ext(void *f) { (void)f; }
void av1_s7as_0035e8e8_ext(void *buf, void *out, s32 z) { (void)buf; (void)out; (void)z; }
void *av1_s7as_0034eda8_ext(void *p) { return p; }
s32 av1_s7as_0034edc0_ext(void *p, void *a1) { (void)p; (void)a1; return 0; }
void av1_s7as_0034fa28_ext(void *p, s32 m) { (void)p; (void)m; }
void av1_s7as_0034fff0_ext(void *self, void *a1) { (void)self; (void)a1; }
s32 av1_s7as_003536e0_ext(void *p) { (void)p; return 0; }
const char *av1_s7as_003535d0_ext(void *p) { (void)p; return ""; }
f32 av1_s7as_00353838_ext(void *p) { (void)p; return 0.0f; }
u32 av1_s7as_00353770_ext(void *p) { (void)p; return 0U; }
s32 av1_s7as_00362d08_ext(void *p) { (void)p; return 0; }
void av1_s7as_00362738_ext(void *p, f32 f) { (void)p; (void)f; }
f32 av1_s7as_00362d48_ext(void *p) { (void)p; return 0.0f; }
void av1_s7as_00362918_ext(void *p, void *a1, f32 f) { (void)p; (void)a1; (void)f; }
s32 av1_s7as_0038b4b0_ext(s32 s) { (void)s; return 0; }
void av1_s7as_00376438_ext(void) {}
void av1_s7as_00376368_ext(s32 a0, s32 a1) { (void)a0; (void)a1; }
void av1_s7as_0036fa70_ext(void *p) { (void)p; }
void av1_s7as_00374570_ext(void *p) { (void)p; }
void av1_s7as_00374258_ext(void *p) { (void)p; }
void av1_s7as_003745b8_ext(void *p, s32 a1) { (void)p; (void)a1; }
void av1_s7as_00373980_ext(void *p) { (void)p; }
void av1_s7as_00373950_ext(void *p, u32 a1) { (void)p; (void)a1; }
s32 av1_s7as_0038f020_ext(const char *p, s32 f) { (void)p; (void)f; return -1; }
void av1_s7as_00381fe8_ext(const char *m, void *a1) { (void)m; (void)a1; }
s32 av1_s7as_0038f428_ext(s32 fd, void *buf, s32 n) { (void)fd; (void)buf; (void)n; return 0; }
void av1_s7as_0038f2a8_ext(s32 fd) { (void)fd; }
void av1_s7as_003778e8_ext(u8 *p) { (void)p; }
s32 av1_s7as_003905a0_ext(s32 a0, void *a1, const void *a2) { (void)a0; (void)a1; (void)a2; return -1; }
void *av1_s7as_0038c420_ext(u32 a0) { (void)a0; return NULL; }
s32 av1_s7as_00390218_ext(void) { return 0; }
void av1_s7as_003541c8_ext(void *p) { (void)p; }
void av1_s7as_00362ca0_ext(void *a0, void *a1) { (void)a0; (void)a1; }
u32 av1_s7as_00362b08_ext(void *p) { (void)p; return 0U; }
void av1_s7as_0038b6e0_1_ext(s32 a0) { (void)a0; }

/* Batch 6 globals and extern stubs */
s32 av1_s7as_003e7b90[4] = {0};
u32 av1_s7as_003e7ba0[4] = {0};
u32 av1_s7as_003e7ba4[4] = {0};
s32 av1_s7as_003e7ba8[4] = {-1};
s32 av1_s7as_003e7bac[4] = {-1};
u32 av1_s7as_003e7bb0[4] = {0};
u32 av1_s7as_003e7bbc[4] = {0};
u32 av1_s7as_003e7c00[4] = {0};
u32 av1_s7as_003e8d50[16] = {0};
u32 av1_s7as_003e8d80[4] = {0};
u32 av1_s7as_003e95c8[16] = {0};
const char av1_s7as_str_0041d1e8[16] = "";
const char av1_s7as_str_0041d1f8[16] = "";
const u8 av1_s7as_ro_0041cd68[16] = {0};
const u8 av1_s7as_ro_0041ce20[16] = {0};
const u8 av1_s7as_ro_0041ce50[16] = {0};
u8 av1_s7as_004573c0[0x400] = {0};

void av1_s7as_0036ac00_ext(void) {}
void av1_s7as_0036a8f8_ext(void) {}
void av1_s7as_0038d5c8_ext(u32 a0, void (*fn)(void), s32 a2) { (void)a0; (void)fn; (void)a2; }
void av1_s7as_0038b1e0_fn_ext(u32 a0, void (*fn)(void), u32 a2) { (void)a0; (void)fn; (void)a2; }
s32 av1_s7as_0038b460_ext(void *p) { (void)p; return 0; }
void av1_s7as_0038b470_ext(s32 sid) { (void)sid; }
void av1_s7as_0038d258_ext(const char *s) { (void)s; }
s32 av1_s7as_0038e288_ext(void *p) { (void)p; return 0; }
s32 av1_s7as_0036afa8_ext(s32 ch) { (void)ch; return 0; }
s32 av1_s7as_0036b2c0_ext(s32 ch) { (void)ch; return 0; }
void av1_s7as_0023e978_2_ext(void *p, s32 v) { (void)p; (void)v; }
void av1_s7as_00353780_ext(void *p) { (void)p; }
void av1_s7as_003534d0_ext(void *p) { (void)p; }
void *av1_s7as_00350020_ext(void *p) { return p; }
s32 av1_s7as_00353fc8_ext(void *a0, void *a1) { (void)a0; (void)a1; return 0; }
void av1_s7as_00363c70_ext(void *p, s32 m) { (void)p; (void)m; }
void av1_s7as_003539a8_ext(void *p) { (void)p; }
s32 av1_s7as_0034f9b8_ext(void *p) { (void)p; return 0; }
void av1_s7as_0034f550_ext(void *p, s32 v) { (void)p; (void)v; }
void av1_s7as_003556f0_ext(void *p) { (void)p; }
void av1_s7as_00354520_ext(void *a0, void *a1) { (void)a0; (void)a1; }
s32 av1_s7as_00353a88_ext(void *p) { (void)p; return 0; }
void av1_s7as_00353618_ext(void *a0, s32 a1) { (void)a0; (void)a1; }
void *av1_s7as_0038ddc8_ext(void *a0, void *a1) { (void)a0; (void)a1; return NULL; }
void av1_s7as_0038d798_ext(u32 a0, void *a1, u32 a2, u32 a3, u32 t0, u32 t1) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)t0; (void)t1;
}
void av1_s7as_0038c488_ext(void *p) { (void)p; }
u32 *av1_s7as_0045a3e8[4] = {NULL, NULL, NULL, NULL};
u64 av1_s7as_0036ea20_ext(u32 idx, u64 val) { (void)idx; (void)val; return 0ULL; }
const char av1_s7as_str_0041db00[16] = "";
u8 av1_s7as_0045d740[16] = {0};
u8 av1_s7as_0045d940[64] = {0};
u32 av1_s7as_003e98c0[16] = {0};
s64 av1_s7as_00373a28_ext(void *p) { (void)p; return 0; }
void av1_s7as_003760c8_ext(s32 x) { (void)x; }
void av1_s7as_00376060_ext(s32 x) { (void)x; }
u32 av1_s7as_003e9620[16] = {0};
s32 av1_s7as_003e9660[16] = {0};
void av1_s7as_0036c880_ext(void *p, s32 n) { (void)p; (void)n; }
void av1_s7as_0036c998_ext(void *p) { (void)p; }
const u32 av1_s7as_0041ced0[8] = {0};
void av1_s7as_0036a390_ext(void *a0, void *a1, s32 a2, u32 a3, u32 t0, u32 t1, u32 t2) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)t0; (void)t1; (void)t2;
}
f32 av1_s7as_0034f4c8_ext(f32 x) { return x; }
s32 av1_s7as_0034e260_ext(void *self, f32 v) { (void)self; (void)v; return 0; }
void *av1_s7as_0034c9d0_ext(void *self, const char *s) { (void)self; (void)s; return NULL; }
void av1_s7as_00369a00_ext(void) {}
u8 *av1_s7as_00351348_ext(u8 *mem, u32 a1, void *a2, void *a3) {
    (void)a1; (void)a2; (void)a3;
    return mem;
}
void av1_s7as_0034eef8_ext(void *p) { (void)p; }
void av1_s7as_0038d590_ext(void) {}
