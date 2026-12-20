#include "ps2_types.h"
#include <stdint.h>
#include <string.h>

/* Host extern shims for Tak 1 Sprint 7.2 Audio & SDK Tail units. */

#define AV1_S72AS_PTR32_CAP 4096U
typedef struct Av1S72AsPtr32Slot {
    uintptr_t addr;
    const void *ptr;
    u8 used;
} Av1S72AsPtr32Slot;

static Av1S72AsPtr32Slot av1_s72as_ptr32_tab[AV1_S72AS_PTR32_CAP];

static u32 av1_s72as_ptr32_hash(uintptr_t addr) {
    u64 x = (u64)addr;
    x ^= x >> 33;
    x *= 0xff51afd7ed558ccdULL;
    x ^= x >> 33;
    return (u32)(x & (AV1_S72AS_PTR32_CAP - 1U));
}

void av1_s72as_ptr32_write(void *base, s32 off, const void *p) {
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
    idx = av1_s72as_ptr32_hash(addr);
    for (step = 0U; step < AV1_S72AS_PTR32_CAP; step++) {
        Av1S72AsPtr32Slot *s = &av1_s72as_ptr32_tab[(idx + step) & (AV1_S72AS_PTR32_CAP - 1U)];
        if (s->used == 0U || s->addr == addr) {
            s->addr = addr;
            s->ptr = p;
            s->used = 1U;
            return;
        }
    }
    av1_s72as_ptr32_tab[idx].addr = addr;
    av1_s72as_ptr32_tab[idx].ptr = p;
    av1_s72as_ptr32_tab[idx].used = 1U;
}

void *av1_s72as_ptr32_read(const void *base, s32 off) {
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
    idx = av1_s72as_ptr32_hash(addr);
    for (step = 0U; step < AV1_S72AS_PTR32_CAP; step++) {
        const Av1S72AsPtr32Slot *s = &av1_s72as_ptr32_tab[(idx + step) & (AV1_S72AS_PTR32_CAP - 1U)];
        if (s->used == 0U) {
            return NULL;
        }
        if (s->addr == addr) {
            return (void *)(uintptr_t)s->ptr;
        }
    }
    return NULL;
}

void *av1_s72as_ptr_read(const void *base, s32 off) {
    return av1_s72as_ptr32_read(base, off);
}

typedef struct Av1S72AsPadSlotExt {
    u8 *buf;
    u8 *pkt_buf;
    u32 words[2];
    s32 active;
    u32 tail[2];
} Av1S72AsPadSlotExt;

typedef struct Av1S72AsMcSlotExt {
    u64 data;
    u64 mask;
} Av1S72AsMcSlotExt;

volatile u32 av1_s72as_mmio_dummy = 0U;
volatile u8 av1_s72as_mmio_dummy8 = 0U;
volatile s64 av1_s72as_mmio_dummy64 = 0;
volatile u32 av1_s72as_scratch_dummy[16] = {0};

const u8 av1_s72as_ro_00419f80[16] = {0};
const u8 av1_s72as_ro_0041a428[16] = {0};
u32 av1_s72as_00428668 = 0U;

u8 *av1_s72as_gp_0042c2c4 = NULL;
u8 *av1_s72as_gp_0042c2c0 = NULL;
u8 *av1_s72as_gp_0042c2bc = NULL;
u32 av1_s72as_gp_0042c2c8 = 0U;
f32 av1_s72as_gp_004289e8 = 0.0f;
f32 av1_s72as_004289ec[3] = {0.0f};
f32 av1_s72as_004289f0[3] = {0.0f};
f32 av1_s72as_004289f4[3] = {0.0f};
u32 av1_s72as_gp_00428afc = 0U;
u32 av1_s72as_003e9a10[16] = {0};
OPENTAK_ALIGNED(8) u8 av1_s72as_0045a2c0[32] = {0};
s16 av1_s72as_003e99c0[8] = {0};
u8 av1_s72as_003e99c3[16] = {0};
u8 av1_s72as_003e99c6[16] = {0};
u8 av1_s72as_003e99c7[16] = {0};
s8 av1_s72as_003e99c8[16] = {0};
u8 av1_s72as_0045d9e8[16] = {0};
u8 av1_s72as_00459860[16] = {0};
u8 av1_s72as_004598a0[16] = {0};
u8 av1_s72as_00459900[16] = {0};
u32 av1_s72as_003e5700[32] = {0};
Av1S72AsPadSlotExt av1_s72as_00456b90[2][4] = {
    {{NULL, NULL, {0U, 0U}, 0, {0U, 0U}}, {NULL, NULL, {0U, 0U}, 0, {0U, 0U}},
     {NULL, NULL, {0U, 0U}, 0, {0U, 0U}}, {NULL, NULL, {0U, 0U}, 0, {0U, 0U}}},
    {{NULL, NULL, {0U, 0U}, 0, {0U, 0U}}, {NULL, NULL, {0U, 0U}, 0, {0U, 0U}},
     {NULL, NULL, {0U, 0U}, 0, {0U, 0U}}, {NULL, NULL, {0U, 0U}, 0, {0U, 0U}}}
};
u32 av1_s72as_003eb4b0[4] = {0};
Av1S72AsMcSlotExt av1_s72as_003e9730[10] = {{0ULL, 0ULL}};
s32 av1_s72as_003e9728[4] = {0};
s32 av1_s72as_003e972c[4] = {-1};
s32 av1_s72as_003eb548[4] = {-1};
s32 av1_s72as_003eb540[4] = {0};
s32 av1_s72as_003eb554[4] = {0};
OPENTAK_ALIGNED(8) u8 av1_s72as_0045d2c0[0x200] = {0};
OPENTAK_ALIGNED(8) u8 av1_s72as_0045d580[0x40] = {0};
OPENTAK_ALIGNED(8) u8 av1_s72as_004573c0[0x400] = {0};
typedef struct Av1S72AsIntcEntryExt {
    void *fn;
    void *arg;
    u8 pad[8];
} Av1S72AsIntcEntryExt;
typedef struct Av1S72AsSifClientExt {
    u32 f00[9];
    s32 active;
    u8 pad[24];
} Av1S72AsSifClientExt;
typedef struct Av1S72AsCdDevExt {
    volatile s32 fd;
    u32 f04;
    u32 f08;
    u32 f0c;
    void *f10;
    void *f14;
    void *f18;
    u32 pad;
} Av1S72AsCdDevExt;
Av1S72AsIntcEntryExt av1_s72as_0045d540 = {NULL, NULL, {0}};
OPENTAK_ALIGNED(8) u8 av1_s72as_0045c180[0x40] = {0};
OPENTAK_ALIGNED(8) u8 av1_s72as_00456b40[32] = {0};
u32 av1_s72as_00456d80[8] = {0};
Av1S72AsSifClientExt av1_s72as_00456e00 = {{0}, 0, {0}};
u32 av1_s72as_00456e80[16] = {0};
u8 av1_s72as_004583c0[16] = {0};
Av1S72AsCdDevExt av1_s72as_0045a3d0 = {-1, 0U, 0U, 0U, NULL, NULL, NULL, 0U};
const u8 av1_s72as_0036e390_ext[16] = {0};
OPENTAK_ALIGNED(8) u8 av1_s72as_0045a400[32] = {0};
OPENTAK_ALIGNED(8) u8 av1_s72as_0045a540[32] = {0};
const u8 av1_s72as_0038c4c8[16] = {0};
s32 av1_s72as_003eacf8[4] = {0};
const char av1_s72as_str_0041d838[32] = "";
const char av1_s72as_str_0041db00[48] = "";
const char av1_s72as_str_0041dc60[16] = "";
const char av1_s72as_str_0041dc70[32] = "";
const char av1_s72as_str_0041dc88[32] = "";

void av1_s72as_0034e260_ext(void *self, f32 v) { (void)self; (void)v; }
void av1_s72as_00350d18_ext(void *p, s32 flags) { (void)p; (void)flags; }
f32 av1_s72as_0034f4c8_ext(f32 x) { return x; }
void av1_s72as_0035a4e0_ext(void *p) { (void)p; }
s32 av1_s72as_0035a4e0_b_ext(void *p) { (void)p; return 0; }
void av1_s72as_003539f8_ext(void *p) { (void)p; }
void av1_s72as_00353a40_ext(void *p) { (void)p; }
void av1_s72as_0034f6c8_ext(void *p) { (void)p; }
void av1_s72as_0034f6f8_ext(void *p) { (void)p; }
void av1_s72as_00352f70_ext(void *p, s32 v) { (void)p; (void)v; }
void av1_s72as_00354110_ext(void *self, void *p) { (void)self; (void)p; }
s32 av1_s72as_00353600_ext(void *p) { (void)p; return 0; }
s32 av1_s72as_00353aa0_ext(void *p) { (void)p; return 0; }
void av1_s72as_0035a5c0_ext(void *p, f32 val) { (void)p; (void)val; }
void av1_s72as_00359270_ext(void *p, void *q) { (void)p; (void)q; }
void av1_s72as_0021d2b8_ext(void *p) { (void)p; }
void av1_s72as_00363700_ext(void *p) { (void)p; }
void av1_s72as_0023e978_ext(void *p, s32 v) { (void)p; (void)v; }
f32 av1_s72as_00331598_ext(void) { return 0.0f; }
void *av1_s72as_00352458_ext(void *self, void *p) { (void)self; return p; }
void av1_s72as_00285628_ext(void *a0, s32 a1, f32 f) { (void)a0; (void)a1; (void)f; }
void av1_s72as_00349470_ext(void *p, s32 a1) { (void)p; (void)a1; }
void av1_s72as_0034de18_ext(void *p) { (void)p; }
void av1_s72as_0034b978_ext(void *p) { (void)p; }
void av1_s72as_003555a8_ext(void) {}
void av1_s72as_00353ab0_ext(void *p) { (void)p; }
f32 av1_s72as_0034c3a8_ext(u32 a0) { (void)a0; return 0.0f; }
void *av1_s72as_003535c0_ext(void *p) { (void)p; return NULL; }
s32 av1_s72as_003811d0_ext(const char *a, const char *b) { (void)a; (void)b; return 0; }
void *av1_s72as_00353ee0_ext(void *a0, void *a1, void *a2) { (void)a0; (void)a1; (void)a2; return NULL; }
void *av1_s72as_003538e8_ext(void *p) { (void)p; return NULL; }
void av1_s72as_0035a440_ext(void *p) { (void)p; }
void av1_s72as_0035a248_ext(void *p, s32 mode) { (void)p; (void)mode; }
s32 av1_s72as_00358950_ext(u32 a0, u32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; return 0; }
void av1_s72as_0033f4a0_ext(void *p, s32 flags) { (void)p; (void)flags; }
void av1_s72as_00353780_ext(void *p) { (void)p; }
void av1_s72as_003534d0_ext(void *p) { (void)p; }
void *av1_s72as_00350020_ext(void *p) { return p; }
s32 av1_s72as_00353fc8_ext(void *a0, void *a1) { (void)a0; (void)a1; return 0; }
void av1_s72as_0038131c_ext(char *dst, const char *src) { (void)dst; (void)src; }
s32 av1_s72as_00381438_ext(const char *s) { (void)s; return 0; }
void av1_s72as_0034e768_ext(void *p, void *a1, char *dst) { (void)p; (void)a1; (void)dst; }
s32 av1_s72as_00384098_ext(void) { return 0; }

s32 av1_s72as_0038b490_ext(u32 a0) { (void)a0; return 0; }
void av1_s72as_00393cf0_ext(u32 a0) { (void)a0; }
void av1_s72as_003778e8_ext(u8 *p) { (void)p; }
void av1_s72as_0038b1e0_ext(u32 a0, const void *s, u32 a2) { (void)a0; (void)s; (void)a2; }
s32 av1_s72as_0038b350_ext(void) { return 0; }
void av1_s72as_0038b380_ext(void) {}
void av1_s72as_0036fe48_ext(void *p) { (void)p; }
void av1_s72as_0036fce8_ext(void *p) { (void)p; }
s32 av1_s72as_00376818_ext(void) { return 0; }
void av1_s72as_00376bc0_ext(void *p, s32 a1) { (void)p; (void)a1; }
void av1_s72as_0037b488_ext(u8 *p) { (void)p; }
void av1_s72as_0037a808_ext(u8 *p) { (void)p; }
void av1_s72as_0037b258_ext(u8 *p) { (void)p; }
void av1_s72as_00396cb8_ext(void *p) { (void)p; }
void av1_s72as_00397cc0_ext(f32 f) { (void)f; }
s32 av1_s72as_00376710_ext(void) { return 0; }
void av1_s72as_0038b510_ext(u32 *out) { (void)out; }
void av1_s72as_0038b770_ext(u8 *out, s32 a1, s32 a2) { (void)out; (void)a1; (void)a2; }
void *av1_s72as_0021ca78_ext(s32 sz, s32 align, s32 flags) { (void)sz; (void)align; (void)flags; return NULL; }
void *av1_s72as_00380c84_ext(void *dst, const void *src, s32 n) { (void)src; (void)n; return dst; }
void av1_s72as_00396578_ext(s32 a0, s32 a1) { (void)a0; (void)a1; }
void av1_s72as_0021d098_ext(void *p) { (void)p; }
s32 av1_s72as_00375ea8_ext(void *p, s32 z) { (void)p; (void)z; return 0; }
void av1_s72as_00372778_ext(s32 a0) { (void)a0; }
void av1_s72as_0038bca0_ext(void *lo, void *hi) { (void)lo; (void)hi; }
void av1_s72as_0038cc58_ext(const char *fmt, void *va) { (void)fmt; (void)va; }
void av1_s72as_0038d798_ext(u32 a0, void *a1, u32 a2, u32 a3, u32 t0, u32 t1) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)t0; (void)t1;
}
void av1_s72as_003780c0_ext(void *p, s32 mode) { (void)p; (void)mode; }
void av1_s72as_00377b00_ext(void *p, s32 mode) { (void)p; (void)mode; }
void av1_s72as_0038e728_ext(void) {}
s32 av1_s72as_0038b4a0_ext(s32 sid) { (void)sid; return 0; }
s32 av1_s72as_0038b480_ext(s32 sid) { (void)sid; return 0; }
s32 av1_s72as_0038b4b0_ext(s32 sid) { (void)sid; return 0; }
s32 av1_s72as_0038dec8_ext(void *p, u32 a1, s32 a2) { (void)p; (void)a1; (void)a2; return 0; }
void av1_s72as_0038ec90_ext(s32 a0) { (void)a0; }
void av1_s72as_0038ed90_ext(void) {}
void av1_s72as_00390260_ext(void) {}
void av1_s72as_0038ecc0_ext(void) {}
u8 *av1_s72as_0036bcd8_ext(void) { return NULL; }
s64 av1_s72as_0038b980_ext(void) { return 0; }
void av1_s72as_00399b80_ext(void *p) { (void)p; }
s32 av1_s72as_0038e098_ext(void *p, s32 a1, s32 a2, void *a3, s32 t0, void *t1, s32 t2, s32 t3, s32 s0) {
    (void)p; (void)a1; (void)a2; (void)a3; (void)t0; (void)t1; (void)t2; (void)t3; (void)s0;
    return 0;
}
void av1_s72as_00376438_ext(void) {}
void av1_s72as_00376368_ext(s32 a0, s32 a1) { (void)a0; (void)a1; }
s32 av1_s72as_0038f020_ext(const char *p, s32 flags) { (void)p; (void)flags; return -1; }
void av1_s72as_00381fe8_ext(const char *fmt, ...) { (void)fmt; }
s32 av1_s72as_0038f428_ext(s32 fd, void *buf, s32 n) { (void)fd; (void)buf; (void)n; return -1; }
void av1_s72as_0038f2a8_ext(s32 fd) { (void)fd; }
void av1_s72as_00370208_ext(void *p, const char *s) { (void)p; (void)s; }
void av1_s72as_00375200_ext(void *p, u32 a1, u32 a2, u32 a3) { (void)p; (void)a1; (void)a2; (void)a3; }
void av1_s72as_00375310_ext(void *p, u32 a1, u32 a2) { (void)p; (void)a1; (void)a2; }
s32 av1_s72as_0038b6e0_ext(s32 a0) { (void)a0; return 0; }
s32 av1_s72as_003905a0_ext(s32 a0, void *a1, const void *a2) { (void)a0; (void)a1; (void)a2; return -1; }
u32 av1_s72as_0036cce8_ext(s32 port, s32 slot) { (void)port; (void)slot; return 0U; }
s32 av1_s72as_00373e48_ext(void *p, s32 tag) { (void)p; (void)tag; return 0; }
void av1_s72as_00374570_ext(void *p) { (void)p; }
void av1_s72as_00374258_ext(void *p) { (void)p; }
void av1_s72as_003745b8_ext(void *p, s32 a1) { (void)p; (void)a1; }
void av1_s72as_0038b440_ext(void) {}
static s32 av1_s72as_reent_dummy = 0;
s32 *av1_s72as_00380be0_ext(void) { return &av1_s72as_reent_dummy; }
void av1_s72as_0038dc20_ext(u32 a0) { (void)a0; }
void *av1_s72as_0038ddc8_ext(void *a0, void *a1) { (void)a0; (void)a1; return NULL; }
void av1_s72as_0036fa70_ext(void *p) { (void)p; }
s32 av1_s72as_0038c978_ext(void) { return 0; }
void av1_s72as_0038b8f0_ext(void) {}
s32 av1_s72as_00390218_ext(void) { return 0; }
s32 av1_s72as_00376760_ext(void) { return 0; }
