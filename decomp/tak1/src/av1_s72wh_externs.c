#include "ps2_types.h"

/* Host extern shims for Tak 1 Sprint 7.2 World / Stage / HUD / UI units (av1_s72wh_*). */

#if !defined(__mips__)
#include <stdint.h>
#include <string.h>

typedef struct {
    uintptr_t slot;
    const void *ptr;
    u32 tag32;
    u8 used;
} Av1S72whPtr32Entry;

#define AV1_S72WH_PTR32_CAP 4096U
static Av1S72whPtr32Entry av1_s72wh_ptr32_tab[AV1_S72WH_PTR32_CAP];

void av1_s72wh_ptr32_write(void *base, s32 off, const void *val) {
    uintptr_t slot;
    u32 p32;
    u32 idx;
    u32 first_free = AV1_S72WH_PTR32_CAP;
    u32 step;
    if (base == NULL) {
        return;
    }
    slot = (uintptr_t)((const u8 *)base + off);
    p32 = (u32)(uintptr_t)val;
    if (val != NULL && p32 == 0U) {
        p32 = 1U;
    }
    memcpy((u8 *)base + off, &p32, sizeof(p32));
    idx = (u32)((slot ^ (slot >> 12)) & (AV1_S72WH_PTR32_CAP - 1U));
    for (step = 0; step < AV1_S72WH_PTR32_CAP; step++) {
        u32 i = (idx + step) & (AV1_S72WH_PTR32_CAP - 1U);
        if (!av1_s72wh_ptr32_tab[i].used) {
            if (first_free == AV1_S72WH_PTR32_CAP) {
                first_free = i;
            }
            break;
        }
        if (av1_s72wh_ptr32_tab[i].slot == slot) {
            if (val == NULL) {
                av1_s72wh_ptr32_tab[i].ptr = NULL;
                av1_s72wh_ptr32_tab[i].tag32 = 0U;
            } else {
                av1_s72wh_ptr32_tab[i].ptr = val;
                av1_s72wh_ptr32_tab[i].tag32 = p32;
            }
            return;
        }
    }
    if (val != NULL) {
        u32 target = (first_free < AV1_S72WH_PTR32_CAP) ? first_free : idx;
        av1_s72wh_ptr32_tab[target].slot = slot;
        av1_s72wh_ptr32_tab[target].ptr = val;
        av1_s72wh_ptr32_tab[target].tag32 = p32;
        av1_s72wh_ptr32_tab[target].used = 1U;
    }
}

static const Av1S72whPtr32Entry *av1_s72wh_ptr32_find(uintptr_t slot, u32 p32) {
    u32 idx = (u32)((slot ^ (slot >> 12)) & (AV1_S72WH_PTR32_CAP - 1U));
    u32 step;
    for (step = 0; step < AV1_S72WH_PTR32_CAP; step++) {
        u32 i = (idx + step) & (AV1_S72WH_PTR32_CAP - 1U);
        if (!av1_s72wh_ptr32_tab[i].used) {
            break;
        }
        if (av1_s72wh_ptr32_tab[i].slot == slot && av1_s72wh_ptr32_tab[i].tag32 == p32) {
            return &av1_s72wh_ptr32_tab[i];
        }
    }
    return NULL;
}

u8 *av1_s72wh_ptr32_read(const void *base, s32 off) {
    uintptr_t slot;
    u32 p32 = 0U;
    const Av1S72whPtr32Entry *e;
    if (base == NULL) {
        return NULL;
    }
    slot = (uintptr_t)((const u8 *)base + off);
    memcpy(&p32, (const u8 *)base + off, sizeof(p32));
    if (p32 == 0U) {
        return NULL;
    }
    e = av1_s72wh_ptr32_find(slot, p32);
    if (e != NULL) {
        return (u8 *)(uintptr_t)e->ptr;
    }
    return NULL;
}

const u8 *av1_s72wh_cptr_read(const void *base, s32 off) {
    uintptr_t slot;
    u32 p32 = 0U;
    const Av1S72whPtr32Entry *e;
    if (base == NULL) {
        return NULL;
    }
    slot = (uintptr_t)((const u8 *)base + off);
    memcpy(&p32, (const u8 *)base + off, sizeof(p32));
    if (p32 == 0U) {
        return NULL;
    }
    e = av1_s72wh_ptr32_find(slot, p32);
    if (e != NULL) {
        return (const u8 *)e->ptr;
    }
    return NULL;
}
#endif

const u8 av1_s72wh_vt_00428150[4] = { 0U };
void av1_s72wh_c_0021d2b8(void *p) { (void)p; }
void av1_s72wh_c_00334980(void *p) { (void)p; }
void av1_s72wh_c_00334750(void *p, f32 a, f32 b) { (void)p; (void)a; (void)b; }
void av1_s72wh_c_00334b58(void *p, s32 v) { (void)p; (void)v; }
void av1_s72wh_c_00334bb8(void *p, s32 v) { (void)p; (void)v; }
void av1_s72wh_c_003355d8(void *p) { (void)p; }
void av1_s72wh_c_0033f410(void *p) { (void)p; }
void av1_s72wh_c_0033f5a8(void *p, void *c) { (void)p; (void)c; }
f32 av1_s72wh_c_0033f728(void) { return 1.0f; }
f32 av1_s72wh_c_0033f760(void) { return 1.0f; }
s32 av1_s72wh_c_003436f0(void *p) { (void)p; return 0; }
f32 av1_s72wh_c_00345190(void *p) { (void)p; return 0.0f; }
void av1_s72wh_c_00345770(void *p, f32 a) { (void)p; (void)a; }
void av1_s72wh_c_003457c8(void *p, f32 a) { (void)p; (void)a; }
void av1_s72wh_c_00345810(void *p, f32 a) { (void)p; (void)a; }
void av1_s72wh_c_003404c8(void *p, f32 a, f32 b, f32 c, f32 d) { (void)p; (void)a; (void)b; (void)c; (void)d; }

u32 av1_s72wh_g_0043ad48 = 0U;
u32 av1_s72wh_g_0043ad4c = 0U;
void av1_s72wh_c_0021d348(void *p) { (void)p; }
void *av1_s72wh_c_00252ed8(void *p) { return p; }
void *av1_s72wh_c_00254738(void *p) { return p; }
void *av1_s72wh_c_0028e648(void) { return NULL; }
s32 av1_s72wh_c_0029c5e0(const char *s, void *p, s32 id, f32 f) { (void)s; (void)p; (void)id; (void)f; return 0; }
s32 av1_s72wh_c_0029c7e8(void *p, s32 id, f32 f0, f32 f1) { (void)p; (void)id; (void)f0; (void)f1; return 0; }
s32 av1_s72wh_c_0029d110(void *p) { (void)p; return 0; }
s32 av1_s72wh_c_002a8610(const char *s, void *p1, void *p2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8) { (void)s; (void)p1; (void)p2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7; (void)a8; return 0; }
void av1_s72wh_c_002a8b38(void *p) { (void)p; }
void av1_s72wh_c_002a8ba0(void *p) { (void)p; }
void av1_s72wh_c_002aa140(void *q, f32 f, void *p) { (void)q; (void)f; (void)p; }
void av1_s72wh_c_002aa248(void *p, const f32 *vec, s32 flag) { (void)p; (void)vec; (void)flag; }
void av1_s72wh_c_002aeb28(void *p, s32 a1) { (void)p; (void)a1; }
void av1_s72wh_c_002b63a8(void *p) { (void)p; }
void av1_s72wh_c_002b63b8(void *p) { (void)p; }
void av1_s72wh_c_002bdf98(void *self, void *ctx, s32 val) { (void)self; (void)ctx; (void)val; }
s32 av1_s72wh_c_002be098_i(void *self, void *ctx) { (void)self; (void)ctx; return 0; }
void *av1_s72wh_c_002be098_p(void *self, void *ctx) { (void)self; (void)ctx; return NULL; }
f32 av1_s72wh_c_002be0f8(void *self, void *ctx) { (void)self; (void)ctx; return 0.0f; }
char *av1_s72wh_c_002be150(void *self, void *ctx, u8 *flag) { (void)self; (void)ctx; if (flag != NULL) { *flag = 0U; } return NULL; }
void av1_s72wh_c_002bf9a0(s32 id, f32 f) { (void)id; (void)f; }
void av1_s72wh_c_002c0900(void *p, s32 *out, const char *s) { (void)p; if (out != NULL) { *out = 0; } (void)s; }
void av1_s72wh_c_002c2860(void *a, void *b, s32 sz) { (void)a; (void)b; (void)sz; }
void av1_s72wh_c_002dc8b8(f32 f) { (void)f; }
void av1_s72wh_c_002dcd88(void *p, const char *s, u8 *out) { (void)p; (void)s; if (out != NULL) { *out = 0U; } }
void av1_s72wh_c_002dd0b8(void *p, u8 b, s32 flag) { (void)p; (void)b; (void)flag; }
void av1_s72wh_c_002de550(void *p, void *sub, s32 a, const char *s) { (void)p; (void)sub; (void)a; (void)s; }
void av1_s72wh_c_002e7c98(void *p) { (void)p; }
void av1_s72wh_c_002ef418(void *p, const char *s) { (void)p; (void)s; }
void av1_s72wh_c_002eff58(void *p) { (void)p; }
void av1_s72wh_c_002eff90(void *p) { (void)p; }
void av1_s72wh_c_002889f0(void *p, void *a1, void *a2, s32 a3, s32 a4, s32 a5, s32 a6) { (void)p; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; }
void av1_s72wh_c_0028b240(void *p) { (void)p; }
void av1_s72wh_c_00297538(void *p, s32 flags) { (void)p; (void)flags; }
void av1_s72wh_c_00297738(void *p, s32 a1) { (void)p; (void)a1; }
void av1_s72wh_c_002977b0(void *p, s32 a1) { (void)p; (void)a1; }
void *av1_s72wh_c_00298c70(void *p) { (void)p; return NULL; }
void av1_s72wh_c_002ae3e8(void *p, s32 a1, s32 a2) { (void)p; (void)a1; (void)a2; }
void av1_s72wh_c_002ae788(void *p, s32 a1, s32 a2) { (void)p; (void)a1; (void)a2; }
void av1_s72wh_c_002ae948(void *p, s32 a1) { (void)p; (void)a1; }
void av1_s72wh_c_002b0450(void *a, void *b) { (void)a; (void)b; }
s32 av1_s72wh_c_002b8758(void *p, s32 a1, u16 a2, s32 a3) { (void)p; (void)a1; (void)a2; (void)a3; return 0; }
void av1_s72wh_c_002b88a8(void *p, s32 a1, s32 a2) { (void)p; (void)a1; (void)a2; }
s32 av1_s72wh_c_002b8ad0(void *p, s32 a1) { (void)p; (void)a1; return 0; }
void av1_s72wh_c_002c0a78(void *p, s32 a1, void *out) { (void)p; (void)a1; memset(out, 0, 48); }
void av1_s72wh_c_002c0b30(void *p, s32 a1, void *out) { (void)p; (void)a1; memset(out, 0, 48); }
void av1_s72wh_c_002c0bf8(void *p, s32 a1, void *out) { (void)p; (void)a1; memset(out, 0, 48); }
void av1_s72wh_c_002c0d98(void *p, s32 a1, void *out) { (void)p; (void)a1; memset(out, 0, 16); }
void av1_s72wh_c_002c15b8(void *p) { (void)p; }
u8 *av1_s72wh_c_002dcdb8(void *p, u8 idx) { (void)p; (void)idx; return NULL; }
s32 av1_s72wh_c_002ddef0(void *p) { (void)p; return 0; }
void av1_s72wh_c_002de628(void *p, void *sub) { (void)p; (void)sub; }
char *av1_s72wh_c_0031d3e0(void *p) { (void)p; return NULL; }
void av1_s72wh_c_003284a0(void *p, f32 f) { (void)p; (void)f; }
void av1_s72wh_c_00328578(void *p, f32 f) { (void)p; (void)f; }
void av1_s72wh_c_00328650(void *p, f32 f) { (void)p; (void)f; }
void av1_s72wh_c_00328af8(void *p, f32 x, f32 y, f32 z) { (void)p; (void)x; (void)y; (void)z; }
void av1_s72wh_c_00328db0(void *p, f32 x, f32 y, f32 z, f32 w) { (void)p; (void)x; (void)y; (void)z; (void)w; }
void av1_s72wh_c_003290d8(void *p, f32 x, f32 y, f32 z) { (void)p; (void)x; (void)y; (void)z; }
void av1_s72wh_c_003293c0(void *p, f32 x, f32 y, f32 z, f32 w) { (void)p; (void)x; (void)y; (void)z; (void)w; }
void av1_s72wh_c_003296f8(void *p, f32 x, f32 y, f32 z) { (void)p; (void)x; (void)y; (void)z; }
void av1_s72wh_c_003299c0(void *p, f32 x, f32 y, f32 z, f32 w) { (void)p; (void)x; (void)y; (void)z; (void)w; }
void av1_s72wh_c_00329d08(void *p, f32 x, f32 y, f32 z) { (void)p; (void)x; (void)y; (void)z; }
void av1_s72wh_c_0032cd78(void *p, f32 f, s32 a1, s32 a2) { (void)p; (void)f; (void)a1; (void)a2; }
void av1_s72wh_c_0032efd0(void *p, f32 a, f32 b) { (void)p; (void)a; (void)b; }
void av1_s72wh_c_0032f068(void *p, s32 flag) { (void)p; (void)flag; }
s32 av1_s72wh_c_003811d0(const char *a, const char *b) { (void)a; (void)b; return 0; }
void *av1_s72wh_c_00331358(void) { return NULL; }
s32 av1_s72wh_c_00331578(void) { return 0; }
void *av1_s72wh_c_00383178(void *p) { (void)p; return NULL; }
f32 av1_s72wh_c_00214640(void *p) { (void)p; return 0.0f; }
s32 av1_s72wh_c_003436a0(void *p) { (void)p; return 0; }
s32 av1_s72wh_c_002e5020(void *p, s32 a1) { (void)p; (void)a1; return 0; }
s32 av1_s72wh_c_002c6370(void *p, s32 a1, s32 a2) { (void)p; (void)a1; (void)a2; return 0; }
u32 av1_s72wh_g_0042ac64 = 0U;
u32 av1_s72wh_g_0042ac68 = 0U;
void *av1_s72wh_g_0042ae8c = NULL;
void *av1_s72wh_g_0042b988 = NULL;
void av1_s72wh_c_002f5558(void *p, s32 a1) { (void)p; (void)a1; }
void *av1_s72wh_c_0034b0c8(void *p, void *q) { (void)p; (void)q; return NULL; }
void av1_s72wh_c_0034b260(void *p, void *q, s32 flag) { (void)p; (void)q; (void)flag; }
void av1_s72wh_c_00350030(void *p, void *a, void *b) { (void)p; (void)a; (void)b; }
void av1_s72wh_c_00350050(void *p, void *a) { (void)p; (void)a; }
void av1_s72wh_c_00350990(void *p, void *a) { (void)p; (void)a; }
