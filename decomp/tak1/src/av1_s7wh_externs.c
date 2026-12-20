#include "ps2_types.h"

#if defined(__mips__)
typedef unsigned int av1_s7wh_u128 __attribute__((mode(TI)));
#else
#include <stdint.h>
#include <string.h>
typedef struct { u64 lo, hi; } av1_s7wh_u128;

typedef struct {
    uintptr_t slot;
    const void *ptr;
    u32 tag32;
    u8 used;
} Av1S7whPtr32Entry;

#define AV1_S7WH_PTR32_CAP 4096U
static Av1S7whPtr32Entry av1_s7wh_ptr32_tab[AV1_S7WH_PTR32_CAP];

void av1_s7wh_ptr32_write(void *base, s32 off, const void *val) {
    uintptr_t slot = (uintptr_t)((const u8 *)base + off);
    u32 p32 = (u32)(uintptr_t)val;
    u32 idx;
    u32 first_free = AV1_S7WH_PTR32_CAP;
    u32 step;
    if (val != NULL && p32 == 0U) {
        p32 = 1U;
    }
    memcpy((u8 *)base + off, &p32, sizeof(p32));
    idx = (u32)((slot ^ (slot >> 12)) & (AV1_S7WH_PTR32_CAP - 1U));
    for (step = 0; step < AV1_S7WH_PTR32_CAP; step++) {
        u32 i = (idx + step) & (AV1_S7WH_PTR32_CAP - 1U);
        if (!av1_s7wh_ptr32_tab[i].used) {
            if (first_free == AV1_S7WH_PTR32_CAP) {
                first_free = i;
            }
            break;
        }
        if (av1_s7wh_ptr32_tab[i].slot == slot) {
            if (val == NULL) {
                av1_s7wh_ptr32_tab[i].ptr = NULL;
                av1_s7wh_ptr32_tab[i].tag32 = 0U;
            } else {
                av1_s7wh_ptr32_tab[i].ptr = val;
                av1_s7wh_ptr32_tab[i].tag32 = p32;
            }
            return;
        }
    }
    if (val != NULL) {
        u32 target = (first_free < AV1_S7WH_PTR32_CAP) ? first_free : idx;
        av1_s7wh_ptr32_tab[target].slot = slot;
        av1_s7wh_ptr32_tab[target].ptr = val;
        av1_s7wh_ptr32_tab[target].tag32 = p32;
        av1_s7wh_ptr32_tab[target].used = 1U;
    }
}

static const Av1S7whPtr32Entry *av1_s7wh_ptr32_find(uintptr_t slot, u32 p32) {
    u32 idx = (u32)((slot ^ (slot >> 12)) & (AV1_S7WH_PTR32_CAP - 1U));
    u32 step;
    for (step = 0; step < AV1_S7WH_PTR32_CAP; step++) {
        u32 i = (idx + step) & (AV1_S7WH_PTR32_CAP - 1U);
        if (!av1_s7wh_ptr32_tab[i].used) {
            break;
        }
        if (av1_s7wh_ptr32_tab[i].slot == slot && av1_s7wh_ptr32_tab[i].tag32 == p32) {
            return &av1_s7wh_ptr32_tab[i];
        }
    }
    return NULL;
}

u8 *av1_s7wh_ptr32_read(const void *base, s32 off) {
    uintptr_t slot = (uintptr_t)((const u8 *)base + off);
    u32 p32 = 0U;
    const Av1S7whPtr32Entry *e;
    memcpy(&p32, (const u8 *)base + off, sizeof(p32));
    if (p32 == 0U) {
        return NULL;
    }
    e = av1_s7wh_ptr32_find(slot, p32);
    if (e != NULL) {
        return (u8 *)(uintptr_t)e->ptr;
    }
    return (u8 *)(uintptr_t)p32;
}

const u8 *av1_s7wh_cptr_read(const void *base, s32 off) {
    uintptr_t slot = (uintptr_t)((const u8 *)base + off);
    u32 p32 = 0U;
    const Av1S7whPtr32Entry *e;
    const u8 *v;
    memcpy(&p32, (const u8 *)base + off, sizeof(p32));
    if (p32 == 0U) {
        return NULL;
    }
    e = av1_s7wh_ptr32_find(slot, p32);
    if (e != NULL) {
        return (const u8 *)e->ptr;
    }
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
#endif

void *av1_s7wh_c_0021ca78(s32 sz, s32 align, s32 flags) { (void)sz; (void)align; (void)flags; return NULL; }
void av1_s7wh_c_0021d098(void *p) { (void)p; }
void *av1_s7wh_c_0021d158(s32 sz) { (void)sz; return NULL; }
void *av1_s7wh_c_0021d208(s32 sz) { (void)sz; return NULL; }
void av1_s7wh_c_0021d2b8(void *p) { (void)p; }
void av1_s7wh_c_0021d348(void *p) { (void)p; }
void av1_s7wh_c_0022a578(void *p, s32 a1) { (void)p; (void)a1; }
void av1_s7wh_c_00288bb0(void *p, s32 a1) { (void)p; (void)a1; }
void av1_s7wh_c_00288be0(void *p) { (void)p; }
void av1_s7wh_c_00288c00(void *p) { (void)p; }
void av1_s7wh_c_00288c20(void *p) { (void)p; }
void av1_s7wh_c_0028e390(void *p) { (void)p; }
void av1_s7wh_c_0028e3a0(void *p) { (void)p; }
s32 av1_s7wh_c_002a1498(void *g, char *s) { (void)g; (void)s; return 0; }
void av1_s7wh_c_002b8610(void *p, s32 i) { (void)p; (void)i; }
void av1_s7wh_c_002bdf98(void *p, s32 a1, s32 a2) { (void)p; (void)a1; (void)a2; }
void av1_s7wh_c_002bdf98_3(void *p, s32 a1, s32 a2) { (void)p; (void)a1; (void)a2; }
void av1_s7wh_c_002bdf98_p(void *p, s32 a1, void *a2) { (void)p; (void)a1; (void)a2; }
s32 av1_s7wh_c_002be098_i(void *self, s32 a1) { (void)self; (void)a1; return 0; }
void *av1_s7wh_c_002be098_p(void *self, s32 a1) { (void)self; (void)a1; return NULL; }
u8 *av1_s7wh_c_002be098_p1(void *p) { (void)p; return NULL; }
u32 av1_s7wh_c_002be098_u32(void *self, s32 idx) { (void)self; (void)idx; return 0; }
char *av1_s7wh_c_002be150(void *self, s32 a1, u8 *flag) { (void)self; (void)a1; (void)flag; return NULL; }
void av1_s7wh_c_002be390(void *p, s32 a1, char *s, s32 a3) { (void)p; (void)a1; (void)s; (void)a3; }
void av1_s7wh_c_002be430(void *p, s32 a1, char *s1, char *s2) { (void)p; (void)a1; (void)s1; (void)s2; }
s32 av1_s7wh_c_002be530(void *p, s32 a1, char *s) { (void)p; (void)a1; (void)s; return 0; }
void av1_s7wh_c_002c0900(void *p, u32 *out, char *s) { (void)p; (void)out; (void)s; }
void av1_s7wh_c_002c0cb0(void *obj, u8 idx, av1_s7wh_u128 *out) { (void)obj; (void)idx; (void)out; }
void av1_s7wh_c_002c3848(void *dst, void *src) { (void)dst; (void)src; }
void *av1_s7wh_c_002c4db0(void *g, char *s, s32 a2) { (void)g; (void)s; (void)a2; return NULL; }
s32 av1_s7wh_c_002d6a90_p(f32 a, f32 b, f32 c, void *self, void *buf, s32 cnt, s32 mode) { (void)a; (void)b; (void)c; (void)self; (void)buf; (void)cnt; (void)mode; return 0; }
void *av1_s7wh_c_002d7fd8(void *self) { (void)self; return NULL; }
u32 av1_s7wh_c_002dae10(void) {  return 0; }
void av1_s7wh_c_002dae58(void *p, s32 a1) { (void)p; (void)a1; }
void av1_s7wh_c_002dccf0(void *p, u16 a1, s32 a2, s32 a3, s32 a4) { (void)p; (void)a1; (void)a2; (void)a3; (void)a4; }
void av1_s7wh_c_002de9f0(void *p, char *s) { (void)p; (void)s; }
void av1_s7wh_c_002deac0(void *p, char *s0, char *s1) { (void)p; (void)s0; (void)s1; }
void av1_s7wh_c_002deb50(void *p, char *s) { (void)p; (void)s; }
s32 av1_s7wh_c_002debb0(void *p, char *s, s32 a2) { (void)p; (void)s; (void)a2; return 0; }
void av1_s7wh_c_002debd0(void *p, char *s) { (void)p; (void)s; }
u32 av1_s7wh_c_002df358(void *p) { (void)p; return 0; }
void av1_s7wh_c_002e5130(void *node) { (void)node; }
void av1_s7wh_c_002e5b18(void *self, void *obj) { (void)self; (void)obj; }
void av1_s7wh_c_002e77c8(void *p, s32 flags) { (void)p; (void)flags; }
void av1_s7wh_c_002fe728(void *self, const char *s, char ***arr_ptr, s32 *cnt_ptr) { (void)self; (void)s; (void)arr_ptr; (void)cnt_ptr; }
s32 av1_s7wh_c_002fec78(void *p, char *s, s32 a2) { (void)p; (void)s; (void)a2; return 0; }
void av1_s7wh_c_002fec78_v(void *p, char *s, s32 a2) { (void)p; (void)s; (void)a2; }
void av1_s7wh_c_002fece0(void *p) { (void)p; }
s32 av1_s7wh_c_002fed30(char *s) { (void)s; return 0; }
void av1_s7wh_c_0030b688(void *p, s32 flags) { (void)p; (void)flags; }
void av1_s7wh_c_0030bd08(void *p, s32 flags) { (void)p; (void)flags; }
void av1_s7wh_c_003217d8(void *p, s32 a1) { (void)p; (void)a1; }
void av1_s7wh_c_00324cb8(void *p, s32 a1) { (void)p; (void)a1; }
void av1_s7wh_c_0032f0d0(void *p) { (void)p; }
s32 av1_s7wh_c_00331230(const u8 *s, u32 len) { (void)s; (void)len; return 0; }
void av1_s7wh_c_003355d8(void *p) { (void)p; }
void av1_s7wh_c_00336958(void *p) { (void)p; }
void av1_s7wh_c_00339598(void *p) { (void)p; }
void av1_s7wh_c_003395c0(void *p, s32 flags) { (void)p; (void)flags; }
u8 *av1_s7wh_c_003398b0(void *p) { (void)p; return NULL; }
void av1_s7wh_c_0033a858(void *p) { (void)p; }
void av1_s7wh_c_0033a8e8(void *p, s32 flags) { (void)p; (void)flags; }
u8 *av1_s7wh_c_0033b540(void *p, s32 a1) { (void)p; (void)a1; return NULL; }
void av1_s7wh_c_0033b5c0(void *p, s32 a1) { (void)p; (void)a1; }
u8 *av1_s7wh_c_0033e228(void *p) { (void)p; return NULL; }
void av1_s7wh_c_0033e658(void *p, void *q) { (void)p; (void)q; }
void av1_s7wh_c_0033e960(void *p, s8 a1) { (void)p; (void)a1; }
void av1_s7wh_c_0033f238(void *p) { (void)p; }
void *av1_s7wh_c_0033f410(void *p) { (void)p; return NULL; }
void av1_s7wh_c_0033f4a0(void *p, s32 flags) { (void)p; (void)flags; }
void av1_s7wh_c_0033f518(void *p, void *c) { (void)p; (void)c; }
void av1_s7wh_c_0033f5a8(void *p, void *c) { (void)p; (void)c; }
void av1_s7wh_c_0033f680(void *p) { (void)p; }
void av1_s7wh_c_0033f838(void *p, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) { (void)p; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; }
void av1_s7wh_c_0033f8b8(void *self) { (void)self; }
void av1_s7wh_c_0033f990(void *p) { (void)p; }
void av1_s7wh_c_0033fe88(void *p) { (void)p; }
void av1_s7wh_c_00340fb0(void *p, s32 a1, u8 a2, s8 a3, s8 a4) { (void)p; (void)a1; (void)a2; (void)a3; (void)a4; }
void av1_s7wh_c_00340fc8(void *p, s32 a1) { (void)p; (void)a1; }
void av1_s7wh_c_00342d28(void *p, s32 flags) { (void)p; (void)flags; }
s32 av1_s7wh_c_003430c8(const char *s) { (void)s; return 0; }
void av1_s7wh_c_003433b8(void *p, s32 flags) { (void)p; (void)flags; }
void av1_s7wh_c_00343a58(void *p) { (void)p; }
void av1_s7wh_c_00343ab0(void *p, s32 flags) { (void)p; (void)flags; }
void av1_s7wh_c_00343d20(void *p, s32 a1) { (void)p; (void)a1; }
void av1_s7wh_c_00345ef0(void *p) { (void)p; }
void av1_s7wh_c_00348dc8(void *p, s32 a1) { (void)p; (void)a1; }
void *av1_s7wh_c_00364310(void *p, void *q, s32 n) { (void)p; (void)q; (void)n; return NULL; }
void av1_s7wh_c_003643c0(void *p, s32 flags) { (void)p; (void)flags; }
s32 av1_s7wh_c_0036d248(s32 a0, s32 a1) { (void)a0; (void)a1; return 0; }
void av1_s7wh_c_00380c84(void *dst, const void *src, s32 n) { (void)dst; (void)src; (void)n; }
void av1_s7wh_c_0038131c(char *dst, const char *src) { (void)dst; (void)src; }
s32 av1_s7wh_c_00381438(const char *s) { (void)s; return 0; }
const u8 av1_s7wh_ctype_0041e8a9[256] = { 0 };
u8 av1_s7wh_g_0042a9b8 = 0;
u8 *av1_s7wh_g_0042ce30 = 0;
u8 av1_s7wh_g_00444290[1024] = { 0 };
u8 av1_s7wh_g_004442a8[1024] = { 0 };
u8 av1_s7wh_g_00444350[1024] = { 0 };
const u8 av1_s7wh_ro_0042b908[1024] = { 0 };
const u8 av1_s7wh_vt_004127d8[1024] = { 0 };
const u8 av1_s7wh_vt_00412828[1024] = { 0 };
const u8 av1_s7wh_vt_00412870[1024] = { 0 };
const u8 av1_s7wh_vt_00413158[1024] = { 0 };
const u8 av1_s7wh_vt_00413188[1024] = { 0 };
const u8 av1_s7wh_vt_004133d0[1024] = { 0 };
const u8 av1_s7wh_vt_00413478[1024] = { 0 };
const u8 av1_s7wh_vt_004134a8[1024] = { 0 };
const u8 av1_s7wh_vt_004151c0[1024] = { 0 };
const u8 av1_s7wh_vt_004151e0[1024] = { 0 };
const u8 av1_s7wh_vt_00415288[1024] = { 0 };
const u8 av1_s7wh_vt_00415498[1024] = { 0 };
const u8 av1_s7wh_vt_00415560[1024] = { 0 };
const u8 av1_s7wh_vt_00415580[1024] = { 0 };
const u8 av1_s7wh_vt_00415628[1024] = { 0 };
const u8 av1_s7wh_vt_00415838[1024] = { 0 };
const u8 av1_s7wh_vt_00415900[1024] = { 0 };
const u8 av1_s7wh_vt_00415920[1024] = { 0 };
const u8 av1_s7wh_vt_004159c8[1024] = { 0 };
const u8 av1_s7wh_vt_00415ba8[1024] = { 0 };
const u8 av1_s7wh_vt_00416128[1024] = { 0 };
const u8 av1_s7wh_vt_004168e0[1024] = { 0 };
const u8 av1_s7wh_vt_00416c78[1024] = { 0 };
const u8 av1_s7wh_vt_00417180[1024] = { 0 };
const u8 av1_s7wh_vt_00417230[1024] = { 0 };
const u8 av1_s7wh_vt_00417598[1024] = { 0 };
const u8 av1_s7wh_vt_00417ed8[1024] = { 0 };
const u8 av1_s7wh_vt_00418508[1024] = { 0 };
const u8 av1_s7wh_vt_00418868[1024] = { 0 };
const u8 av1_s7wh_vt_00419358[1024] = { 0 };
