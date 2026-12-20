#include "ps2_types.h"

#if !defined(__mips__)
#include <stdint.h>
#include <string.h>

typedef struct {
    uintptr_t key;
    const void *val;
    u32 lo;
    u8 valid;
} av1_s8as_ptr32_slot;

#define AV1_S8AS_PTR32_SLOTS 16384U

static av1_s8as_ptr32_slot av1_s8as_ptr32_tab[AV1_S8AS_PTR32_SLOTS];

static u32 av1_s8as_ptr32_hash(uintptr_t key)
{
    uintptr_t x;
    x = key ^ (key >> 16);
    x = x ^ (x >> 7);
    return (u32)(x & (AV1_S8AS_PTR32_SLOTS - 1U));
}

void av1_s8as_ptr32_write(void *base, s32 off, const void *val);
void *av1_s8as_ptr32_read(const void *base, s32 off);

void av1_s8as_ptr32_write(void *base, s32 off, const void *val)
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
    idx = av1_s8as_ptr32_hash(key);
    if (val == NULL) {
        lo = 0U;
        memcpy(dst, &lo, sizeof(lo));
        if (av1_s8as_ptr32_tab[idx].valid != 0U &&
            av1_s8as_ptr32_tab[idx].key == key) {
            av1_s8as_ptr32_tab[idx].valid = 0U;
            av1_s8as_ptr32_tab[idx].val = NULL;
            av1_s8as_ptr32_tab[idx].lo = 0U;
        }
        return;
    }
    lo = (u32)(uintptr_t)val;
    if (lo == 0U) {
        lo = 1U;
    }
    memcpy(dst, &lo, sizeof(lo));
    av1_s8as_ptr32_tab[idx].key = key;
    av1_s8as_ptr32_tab[idx].val = val;
    av1_s8as_ptr32_tab[idx].lo = lo;
    av1_s8as_ptr32_tab[idx].valid = 1U;
}

void *av1_s8as_ptr32_read(const void *base, s32 off)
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
    idx = av1_s8as_ptr32_hash(key);
    if (av1_s8as_ptr32_tab[idx].valid != 0U &&
        av1_s8as_ptr32_tab[idx].key == key &&
        av1_s8as_ptr32_tab[idx].lo == lo) {
        return (void *)(uintptr_t)av1_s8as_ptr32_tab[idx].val;
    }
    return NULL;
}

/* Host-side stubs for Sprint 8 Audio / SDK externs */
u8 av1_s8as_00459860[64];
u8 av1_s8as_004598a0[96];
u8 av1_s8as_00459900[64];
u8 av1_s8as_0041e178[64];

void *av1_s8as_0021d158(s32 sz) { (void)sz; return NULL; }
void av1_s8as_0021d2b8(void *p) { (void)p; }
void av1_s8as_00257de8(void *p) { (void)p; }
void av1_s8as_0037b488(void *p) { (void)p; }
void av1_s8as_0037a808(void *p) { (void)p; }
void av1_s8as_0037b258(void *p) { (void)p; }
void av1_s8as_0037c260(void *p, void *a1) { (void)p; (void)a1; }
void av1_s8as_0038cc58(const char *fmt, void *ap) { (void)fmt; (void)ap; }
void av1_s8as_00396cb8(void *p) { (void)p; }
f32 av1_s8as_00397cc0(f32 x) { return x; }
s32 av1_s8as_00331578(void) { return 0; }
s32 av1_s8as_003436f0(void *p) { (void)p; return 0; }
f32 av1_s8as_003451c8(void *p) { (void)p; return 0.0f; }
void av1_s8as_0028cfa0(void *p, s32 a1) { (void)p; (void)a1; }

/* Sprint 8 -O0 audio externs & $gp globals */
u8 av1_s8as_003e78a8[48];
s8 av1_s8as_003e78d8[48];
u32 av1_s8as_003e79c8[64];
u32 av1_s8as_0042bd60;
s32 av1_s8as_0042bd68;
s32 av1_s8as_0042bd98;
s32 av1_s8as_0042bd9c;
s32 av1_s8as_0042bda0;
s32 av1_s8as_0042bdac;
u32 av1_s8as_0042bdec;
u32 av1_s8as_0042bdf0;
u32 av1_s8as_0042bdf4;
u32 av1_s8as_0042bdf8;
u32 av1_s8as_0042be18;
u32 av1_s8as_0042be1c;
u32 av1_s8as_0042be20;
u32 av1_s8as_0042be24;
u8 av1_s8as_0042be38;
u8 av1_s8as_0042be39;
u8 av1_s8as_0042be3a;
u32 av1_s8as_0042be68;
u8 av1_s8as_0042be6c;
s32 av1_s8as_0042be7c;
u8 av1_s8as_0042be80;
u8 av1_s8as_0042be81;
void *av1_s8as_0042beac;
u8 av1_s8as_0044ca80[2048];
u32 av1_s8as_0044dd40[16];
u8 av1_s8as_0044ddc0[64];
u32 av1_s8as_0044dfc0[256];

void av1_s8as_0035ac40(s32 cmd) { (void)cmd; }
void av1_s8as_0035acc8(void) {}
void av1_s8as_0035aef8(s32 v) { (void)v; }
void av1_s8as_0035af98(s32 v) { (void)v; }
void av1_s8as_0035b070(s32 v) { (void)v; }
void av1_s8as_0035c6e0(void) {}
void av1_s8as_00383290(void *p) { (void)p; }
void av1_s8as_0038b390(u32 v) { (void)v; }
void av1_s8as_0038e098(void *a0, u32 a1, u32 a2, u32 a3, u32 a4, void *a5, u32 a6, void (*a7)(u32), u32 a8) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7; (void)a8;
}

/* Additional -O0 G8b externs */
s16 av1_s8as_003e7908[48];
s16 av1_s8as_003e7968[48];
s16 av1_s8as_0042bd88;
s32 av1_s8as_0042bd94;
s32 av1_s8as_0042be04;
u8 av1_s8as_0042be08;
s32 av1_s8as_0042be28;
s16 av1_s8as_0042be40[4];
s16 av1_s8as_0042be48[4];
s32 av1_s8as_0042be60;
s8 av1_s8as_0042be64;
s32 (*av1_s8as_0042be70)(u32 a0, u32 a1);
s32 av1_s8as_0042be78;
s32 av1_s8as_0042cf70[4];
s32 av1_s8as_0042cf8c[4];
u32 av1_s8as_0044dde8[12];
u8 av1_s8as_0044de18[24];
u8 av1_s8as_0044de30[144];
u8 av1_s8as_0044dec0[64];

void av1_s8as_0035c078(s32 a0) { (void)a0; }
void av1_s8as_0035c1b0(s32 a0) { (void)a0; }
void av1_s8as_00360160(void) {}
s32 av1_s8as_003831e0(u32 a0, u32 a1) { (void)a0; (void)a1; return 0; }
s32 av1_s8as_0038b350(void) { return 0; }
void av1_s8as_0038b380(void) {}
void av1_s8as_0038e2c8(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s8as_0038e360(void *a0, u32 a1, void (*a2)(void), void *a3, u32 a4, u32 a5, void *a6) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6;
}
void av1_s8as_0038e6e8(void *a0) { (void)a0; }
void av1_s8as_00390218(void) {}
void av1_s8as_00390260(void) {}

/* Additional -O0 G0/G8 audio externs (0x00356970..0x0035a244) */
u32 av1_s8as_003e72f0[64];
s32 av1_s8as_0042a900[4];
u64 av1_s8as_0042bb68;
u64 av1_s8as_0042bb70;
u64 av1_s8as_0042bb78;
u64 av1_s8as_0042bb80;

s32 av1_s8as_0021ca78(s32 a0, s32 a1, s32 a2) { (void)a0; (void)a1; (void)a2; return 0; }
void av1_s8as_0021d098(void *p) { (void)p; }
s32 av1_s8as_0034cdc0(void *a0, s32 a1) { (void)a0; (void)a1; return 0; }
void av1_s8as_0034eef8(void *p) { (void)p; }
void av1_s8as_0034f3c0(void *p) { (void)p; }
void av1_s8as_0034f4f8(s32 a0) { (void)a0; }
void av1_s8as_00357a40(void *a0, u32 a1) { (void)a0; (void)a1; }
s32 av1_s8as_00357d80(s32 a0) { (void)a0; return 1; }
void av1_s8as_003590d8(void *a0, void *a1) { (void)a0; (void)a1; }
void av1_s8as_00359e58(void *a0, s32 a1) { (void)a0; (void)a1; }
void av1_s8as_0035bd00(s32 a0) { (void)a0; }
void av1_s8as_00361ae0(s32 a0) { (void)a0; }

/* Additional -O2 audio/sdk externs */
s32 av1_s8as_003436a0(void *p) { (void)p; return 0; }
void av1_s8as_003778e8(u8 *obj) { (void)obj; }
void av1_s8as_0037c040(void *p) { (void)p; }
#endif
