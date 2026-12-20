#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7.2 GameCore/Cutscene (-G0 -mno-split-addresses -fno-common). */

#if !defined(__mips__)
#include <string.h>

typedef struct {
    uintptr_t key;
    u8 *val;
    u32 lo32;
    u8 used;
} Av1S72MnoPtrSlot;

enum { AV1_S72M_PTR_TAB_CAP = 512 };
static Av1S72MnoPtrSlot av1_s72gc_mno_ptr_tab[AV1_S72M_PTR_TAB_CAP];
static u32 av1_s72gc_mno_ptr_next = 0U;

static inline u8 *av1_s72gc_ptr32_read_mno(const void *base, s32 off) {
    uintptr_t key;
    u32 raw32 = 0U;
    u32 i;
    if (base == NULL) {
        return NULL;
    }
    memcpy(&raw32, (const u8 *)base + off, sizeof(raw32));
    if (raw32 == 0U) {
        return NULL;
    }
    key = (uintptr_t)((const u8 *)base + off);
    for (i = 0U; i < (u32)AV1_S72M_PTR_TAB_CAP; i++) {
        if (av1_s72gc_mno_ptr_tab[i].used != 0U &&
            av1_s72gc_mno_ptr_tab[i].key == key &&
            av1_s72gc_mno_ptr_tab[i].lo32 == raw32) {
            return av1_s72gc_mno_ptr_tab[i].val;
        }
    }
    return NULL;
}

static inline void av1_s72gc_ptr32_write_mno(void *base, s32 off, const void *p) {
    uintptr_t key;
    u32 lo32;
    u32 i;
    if (base == NULL) {
        return;
    }
    key = (uintptr_t)((const u8 *)base + off);
    lo32 = (u32)(uintptr_t)p;
    memcpy((u8 *)base + off, &lo32, sizeof(lo32));
    for (i = 0U; i < (u32)AV1_S72M_PTR_TAB_CAP; i++) {
        if (av1_s72gc_mno_ptr_tab[i].used != 0U && av1_s72gc_mno_ptr_tab[i].key == key) {
            av1_s72gc_mno_ptr_tab[i].val = (u8 *)(uintptr_t)p;
            av1_s72gc_mno_ptr_tab[i].lo32 = lo32;
            return;
        }
    }
    for (i = 0U; i < (u32)AV1_S72M_PTR_TAB_CAP; i++) {
        if (av1_s72gc_mno_ptr_tab[i].used == 0U) {
            av1_s72gc_mno_ptr_tab[i].key = key;
            av1_s72gc_mno_ptr_tab[i].val = (u8 *)(uintptr_t)p;
            av1_s72gc_mno_ptr_tab[i].lo32 = lo32;
            av1_s72gc_mno_ptr_tab[i].used = 1U;
            return;
        }
    }
    av1_s72gc_mno_ptr_tab[av1_s72gc_mno_ptr_next].key = key;
    av1_s72gc_mno_ptr_tab[av1_s72gc_mno_ptr_next].val = (u8 *)(uintptr_t)p;
    av1_s72gc_mno_ptr_tab[av1_s72gc_mno_ptr_next].lo32 = lo32;
    av1_s72gc_mno_ptr_tab[av1_s72gc_mno_ptr_next].used = 1U;
    av1_s72gc_mno_ptr_next = (av1_s72gc_mno_ptr_next + 1U) & (u32)(AV1_S72M_PTR_TAB_CAP - 1);
}

static inline s16 av1_s72gc_mno_rd_s16(const void *b, s32 o) { s16 v; if (b == NULL) return 0; memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }

typedef void (*Av1S72MnoV0Fn)(void *self);
typedef void (*Av1S72MnoV1FFn)(void *self, s32 a1, f32 f1);
static inline Av1S72MnoV0Fn av1_s72gc_mno_fn_v0(const void *vt, s32 o) { Av1S72MnoV0Fn fn; if (vt == NULL) return NULL; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
static inline Av1S72MnoV1FFn av1_s72gc_mno_fn_v1f(const void *vt, s32 o) { Av1S72MnoV1FFn fn; if (vt == NULL) return NULL; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }

#define AV1_S72M_RD_PTR(b, o)       av1_s72gc_ptr32_read_mno((b), (o))
#define AV1_S72M_WR_PTR(b, o, v)    av1_s72gc_ptr32_write_mno((b), (o), (v))
#define AV1_S72M_RD_S16(b, o)       av1_s72gc_mno_rd_s16((b), (o))
#define AV1_S72M_VCALL_V0(vt, o)    av1_s72gc_mno_fn_v0((vt), (o))
#define AV1_S72M_VCALL_V1F(vt, o)   av1_s72gc_mno_fn_v1f((vt), (o))
#else
typedef void (*Av1S72MnoV0Fn)(void *self);
typedef void (*Av1S72MnoV1FFn)(void *self, s32 a1, f32 f1);
#define AV1_S72M_RD_PTR(b, o)       (*(u8 **)((u8 *)(b) + (o)))
#define AV1_S72M_WR_PTR(b, o, v)    (*(const void **)((u8 *)(b) + (o)) = (const void *)(v))
#define AV1_S72M_RD_S16(b, o)       (*(s16 *)((const u8 *)(b) + (o)))
#define AV1_S72M_VCALL_V0(vt, o)    (*(Av1S72MnoV0Fn *)((const u8 *)(vt) + (o)))
#define AV1_S72M_VCALL_V1F(vt, o)   (*(Av1S72MnoV1FFn *)((const u8 *)(vt) + (o)))
#endif

extern u8 *av1_s72gc_g_00421f38;
extern s32 av1_s72gc_c_00141438_ip(void *);
extern void av1_s72gc_c_00143928_vps(void *, s32);
extern void *av1_s72gc_c_0028c110_ppu(void *, u32, u32);

void av1_s72gc_0011d510(u8 *a0) {
    u8 *vt;
    u8 *p;
    u8 *vt2;
#if !defined(__mips__)
    if (a0 == NULL || av1_s72gc_g_00421f38 == NULL) {
        return;
    }
#endif
    vt = AV1_S72M_RD_PTR(a0, 0x1a0);
#if !defined(__mips__)
    if (vt == NULL || AV1_S72M_VCALL_V1F(vt, 0x334) == NULL) {
        return;
    }
#endif
    AV1_S72M_VCALL_V1F(vt, 0x334)(a0 + AV1_S72M_RD_S16(vt, 0x330), 0, 0.2f);
    p = AV1_S72M_RD_PTR(av1_s72gc_g_00421f38, 0x38d8);
    vt2 = AV1_S72M_RD_PTR(p, 0x1a0);
#if !defined(__mips__)
    if (p == NULL || vt2 == NULL || AV1_S72M_VCALL_V0(vt2, 0x3a4) == NULL) {
        return;
    }
#endif
    AV1_S72M_VCALL_V0(vt2, 0x3a4)(p + AV1_S72M_RD_S16(vt2, 0x3a0));
}

s32 av1_s72gc_0012e880(u8 *a0, void *a1) {
    u8 *vt;
    void *r;
#if !defined(__mips__)
    if (a0 == NULL) {
        return 0;
    }
#endif
    vt = AV1_S72M_RD_PTR(a0, 0x1a0);
#if !defined(__mips__)
    if (vt == NULL || AV1_S72M_VCALL_V0(vt, 0x33c) == NULL) {
        return 0;
    }
#endif
    AV1_S72M_VCALL_V0(vt, 0x33c)(a0 + AV1_S72M_RD_S16(vt, 0x338));
    r = av1_s72gc_c_0028c110_ppu(a1, 0U, 0U);
    AV1_S72M_WR_PTR(a0, 0x15d4, r);
    return r != NULL;
}

s32 av1_s72gc_00143d18(void *a0) {
    s32 res = -1;
    s32 i;
    for (i = 0; i < 3; i++) {
        av1_s72gc_c_00143928_vps(a0, i);
        if (av1_s72gc_c_00141438_ip(a0) == 0) {
            res = (s8)i;
        }
    }
    return res;
}
