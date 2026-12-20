#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 8 GameCore (-O2 -G0 -fno-common). */

typedef void (*Av1S8G0V0Fn)(void *self);

typedef struct {
    s16 d;
    s16 pad;
    Av1S8G0V0Fn fn;
} Av1S8G0VSlot0;

typedef struct {
    const char *f0;
    const char *f4;
    const char *f8;
    u32 fc;
    s32 f10;
    u32 f14;
    u32 f18;
} Av1S8GcG03DED38;

typedef struct {
    const void *f0;
    s32 f4;
    u32 f8;
    u32 fc;
    u32 f10;
} Av1S8GcG04095A0;

#if defined(__mips__)
typedef unsigned int Av1S8GcG0Ti __attribute__((mode(TI)));
#else
typedef struct {
    u64 lo;
    u64 hi;
} OPENTAK_ALIGNED(16) Av1S8GcG0Ti;
#endif

#if !defined(__mips__)
#include <string.h>

extern u8 *av1_s8gc_ptr32_read(const void *base, s32 off);
extern void av1_s8gc_ptr32_write(void *base, s32 off, const void *p);

static __attribute__((unused)) inline u32 av1_s8gc_g0_rd_u32(const void *b, s32 o) { u32 v = 0U; if (b != NULL) memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline f32 av1_s8gc_g0_rd_f32(const void *b, s32 o) { f32 v = 0.0f; if (b != NULL) memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline void av1_s8gc_g0_wr_u32(void *b, s32 o, u32 v) { if (b != NULL) memcpy((u8 *)b + o, &v, sizeof(v)); }
static __attribute__((unused)) inline void av1_s8gc_g0_wr_f32(void *b, s32 o, f32 v) { if (b != NULL) memcpy((u8 *)b + o, &v, sizeof(v)); }

#define AV1_S8G0_RD_PTR(b, o)       av1_s8gc_ptr32_read((b), (o))
#define AV1_S8G0_WR_PTR(b, o, v)    av1_s8gc_ptr32_write((b), (o), (v))
#define AV1_S8G0_RD_VP(b, o)        ((void *)av1_s8gc_ptr32_read((b), (o)))
#define AV1_S8G0_WR_VP(b, o, v)     av1_s8gc_ptr32_write((b), (o), (v))
#define AV1_S8G0_RD_U32(b, o)       av1_s8gc_g0_rd_u32((b), (o))
#define AV1_S8G0_RD_F32(b, o)       av1_s8gc_g0_rd_f32((b), (o))
#define AV1_S8G0_WR_U32(b, o, v)    av1_s8gc_g0_wr_u32((b), (o), (v))
#define AV1_S8G0_WR_F32(b, o, v)    av1_s8gc_g0_wr_f32((b), (o), (v))
#else
#define AV1_S8G0_RD_PTR(b, o)       (*(u8 **)((u8 *)(b) + (o)))
#define AV1_S8G0_WR_PTR(b, o, v)    (*(const void **)((u8 *)(b) + (o)) = (const void *)(v))
#define AV1_S8G0_RD_VP(b, o)        (*(void **)((u8 *)(b) + (o)))
#define AV1_S8G0_WR_VP(b, o, v)     (*(void **)((u8 *)(b) + (o)) = (void *)(v))
#define AV1_S8G0_RD_U32(b, o)       (*(u32 *)((const u8 *)(b) + (o)))
#define AV1_S8G0_RD_F32(b, o)       (*(f32 *)((const u8 *)(b) + (o)))
#define AV1_S8G0_WR_U32(b, o, v)    (*(u32 *)((u8 *)(b) + (o)) = (v))
#define AV1_S8G0_WR_F32(b, o, v)    (*(f32 *)((u8 *)(b) + (o)) = (v))
#endif

extern Av1S8GcG03DED38 av1_s8gc_ro_003ded38[];
extern u8 av1_s8gc_ro_00403b58[];
extern u8 av1_s8gc_ro_00404198[];
extern Av1S8GcG04095A0 av1_s8gc_ro_004095a0[];

extern void *av1_s8gc_c_001236e0_pppiu(void *, void *, void *, void *, u32);
extern void *av1_s8gc_c_00123970_ppppppi(void *, void *, void *, void *, void *, s32);
extern void av1_s8gc_c_00123ad0_vpp(void *, void *);
extern u32 av1_s8gc_c_0015a0d0_up(void *);
extern void av1_s8gc_c_0015a0d8_vp(void *);
extern void av1_s8gc_c_0021d098_vp(void *);
extern void av1_s8gc_c_0021d2b8_vp(void *);
extern void av1_s8gc_c_00285580_vp(void *);
extern void av1_s8gc_c_00288230_vppi(void *, Av1S8GcG0Ti, s32);
extern void av1_s8gc_c_00288988_vp(void *);
extern void av1_s8gc_c_002a2f48_vppiiiiffffsis(void *, void *, s32, s32, s32, s32, f32, f32, f32, f32, s32, s32, s32);
extern void av1_s8gc_c_002ae948_vpi(void *, s32);
extern void av1_s8gc_c_002db418_vpi(void *, s32);
extern void av1_s8gc_c_0030d438_vppi(void *, void *, s32);
extern s32 av1_s8gc_c_00385298_ipp(const void *, const void *);

void av1_s8gc_0010ff10(u8 *a0) {
    if (AV1_S8G0_RD_PTR(a0, 0x1b4) == NULL) {
        const u8 *vt = AV1_S8G0_RD_PTR(a0, 0x1a0);
        const Av1S8G0VSlot0 *s = (const Av1S8G0VSlot0 *)(vt + 0x378);
        s->fn(a0 + (s32)s->d);
        if (AV1_S8G0_RD_PTR(a0, 0x1b4) == NULL) {
            return;
        }
    }
    while (AV1_S8G0_RD_PTR(AV1_S8G0_RD_PTR(a0, 0x1b4), 8) != NULL) {
        AV1_S8G0_WR_PTR(a0, 0x1b4, AV1_S8G0_RD_PTR(AV1_S8G0_RD_PTR(a0, 0x1b4), 8));
    }
}

void av1_s8gc_001237a0(void *a0, void *a1, void *a2, void *a3, u32 a4) {
    u8 *p = (u8 *)av1_s8gc_c_00123970_ppppppi(a0, a1, a2, a3, NULL, 7);
    if (p == NULL) {
        p = (u8 *)av1_s8gc_c_001236e0_pppiu(a0, a1, a2, a3, a4);
        if (p != NULL) {
            av1_s8gc_c_00123ad0_vpp(a0, p);
        }
    } else if (AV1_S8G0_RD_U32(p, 0x3c) != a4) {
        AV1_S8G0_WR_U32(p, 0x3c, a4);
        av1_s8gc_c_00123ad0_vpp(a0, p);
    }
}

s32 av1_s8gc_00140670(void *a0, s32 a1) {
    s32 n = 0;
    s32 i;
    (void)a0;
    if (a1 == 0x63) {
        return 0x18;
    }
    if (a1 == 0x62) {
        return 0x17;
    }
    for (i = 0; (u32)i < 0x36U; i++) {
        if ((av1_s8gc_ro_003ded38[i].f10 >> 1) & 1) {
            if (a1 == i) {
                return n;
            }
            n++;
        }
    }
    return -1;
}

typedef struct {
    u8 b[0x20];
} Av1S8GcG0S32;

void av1_s8gc_00140790(u8 *a0, Av1S8GcG0S32 a1) {
    u8 *dst = AV1_S8G0_RD_PTR(a0, 0x2c) + 0x80;
    s32 i = 0x18;
    do {
#if defined(__mips__)
        *(Av1S8GcG0S32 *)dst = a1;
#else
        memcpy(dst, &a1, sizeof(a1));
#endif
        dst += 0xb0;
        i--;
    } while (i >= 0);
}

void av1_s8gc_0014fb60(u8 *a0, u32 a1) {
    u8 *p;
    AV1_S8G0_WR_PTR(a0, 0x54, av1_s8gc_ro_00404198);
    p = AV1_S8G0_RD_PTR(a0, 0x2c);
    if (p != NULL) {
        u8 *vt = AV1_S8G0_RD_PTR(a0, 0);
        if (AV1_S8G0_RD_U32(vt, 4) != 0U) {
            av1_s8gc_c_002ae948_vpi(p, 0);
            av1_s8gc_c_00285580_vp(AV1_S8G0_RD_PTR(a0, 0x2c));
        }
        av1_s8gc_c_00288988_vp(AV1_S8G0_RD_PTR(a0, 0x2c));
        av1_s8gc_c_0021d098_vp(AV1_S8G0_RD_PTR(a0, 0x2c));
        AV1_S8G0_WR_VP(a0, 0x2c, NULL);
        if (AV1_S8G0_RD_PTR(a0, 0x30) != NULL) {
            av1_s8gc_c_002db418_vpi(AV1_S8G0_RD_PTR(a0, 0x30), 3);
        }
    }
    if (a1 & 1U) {
        av1_s8gc_c_0021d2b8_vp(a0);
    }
}

void av1_s8gc_00144a40(u8 *a0, u32 a1) {
    Av1S8GcG0S32 *arr = (Av1S8GcG0S32 *)(a0 + 0x70);
    AV1_S8G0_WR_PTR(a0, 0x54, av1_s8gc_ro_00403b58);
    if (arr != NULL) {
        Av1S8GcG0S32 *p = arr + 2;
        while (arr != p) {
            p--;
        }
    }
    av1_s8gc_0014fb60(a0, a1);
}

void av1_s8gc_00146f58(u8 **a0, void *a1) {
    u8 *p = AV1_S8G0_RD_PTR(*a0, 0x70);
    void *f24 = AV1_S8G0_RD_VP(p, 0x24);
    void *f20 = AV1_S8G0_RD_VP(p, 0x20);
    if (f24 != NULL) {
#if defined(__mips__)
        av1_s8gc_c_00288230_vppi(f24, *(Av1S8GcG0Ti *)a1, 0);
#else
        Av1S8GcG0Ti tmp;
        memcpy(&tmp, a1, sizeof(tmp));
        av1_s8gc_c_00288230_vppi(f24, tmp, 0);
#endif
    }
    if (f20 != NULL) {
        av1_s8gc_c_002a2f48_vppiiiiffffsis(f20, a1, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0);
    }
}

typedef struct {
    f32 f[9];
} Av1S8G0F9;

#if defined(__mips__)
static __inline__ void av1_s8gc_vcall_30(u8 *a0, s32 slot_off) {
    const u8 *vt = AV1_S8G0_RD_PTR(a0, 0x30);
    const Av1S8G0VSlot0 *s = (const Av1S8G0VSlot0 *)(vt + slot_off);
    s->fn(a0 + (s32)s->d);
}

void av1_s8gc_0014f3b0(u8 *a0, const Av1S8G0F9 *a1, Av1S8GcG0Ti a2, Av1S8GcG0Ti a3, Av1S8GcG0Ti t0) {
    f32 *dst = (f32 *)(a0 + 0x50);
    const f32 *src = a1->f;
    dst[0] = src[0];
    dst[1] = src[1];
    dst[2] = src[2];
    dst[3] = src[3];
    dst[4] = src[4];
    dst[5] = src[5];
    dst[6] = src[6];
    dst[7] = src[7];
    dst[8] = src[8];
    *(Av1S8GcG0Ti *)(a0 + 0x40) = a2;
    *(Av1S8GcG0Ti *)(a0 + 0x80) = a3;
    *(Av1S8GcG0Ti *)(a0 + 0x90) = t0;
    av1_s8gc_vcall_30(a0, 0x90);
    av1_s8gc_vcall_30(a0, 0xa8);
}
#else
void av1_s8gc_0014f3b0(u8 *a0, const Av1S8G0F9 *a1, Av1S8GcG0Ti a2, Av1S8GcG0Ti a3, Av1S8GcG0Ti t0) {
    (void)a0; (void)a1; (void)a2; (void)a3; (void)t0;
}
#endif

s32 av1_s8gc_001524d8(const void *a0) {
    s32 i;
    for (i = 0; i < 249; i++) {
        if (av1_s8gc_c_00385298_ipp(av1_s8gc_ro_004095a0[i].f0, a0) == 0) {
            return av1_s8gc_ro_004095a0[i].f4;
        }
    }
    return -1;
}

void av1_s8gc_0015a118(u8 *a0, u8 *a1, s32 a2) {
    u32 r;
    if (a2 != 0) {
        AV1_S8G0_WR_U32(a1, 0, AV1_S8G0_RD_U32(a0, 0x5f0));
        AV1_S8G0_WR_F32(a1, 4, AV1_S8G0_RD_F32(a0, 0x5f8));
        AV1_S8G0_WR_F32(a1, 8, AV1_S8G0_RD_F32(a0, 0x600));
        AV1_S8G0_WR_F32(a1, 0xc, AV1_S8G0_RD_F32(a0, 0x604));
        AV1_S8G0_WR_F32(a1, 0x10, AV1_S8G0_RD_F32(a0, 0x60c));
        AV1_S8G0_WR_F32(a1, 0x14, AV1_S8G0_RD_F32(a0, 0x610));
    } else {
        AV1_S8G0_WR_U32(a0, 0x5f0, AV1_S8G0_RD_U32(a1, 0));
        AV1_S8G0_WR_F32(a0, 0x5f8, AV1_S8G0_RD_F32(a1, 4));
        AV1_S8G0_WR_F32(a0, 0x600, AV1_S8G0_RD_F32(a1, 8));
        AV1_S8G0_WR_F32(a0, 0x604, AV1_S8G0_RD_F32(a1, 0xc));
        AV1_S8G0_WR_F32(a0, 0x60c, AV1_S8G0_RD_F32(a1, 0x10));
        AV1_S8G0_WR_F32(a0, 0x610, AV1_S8G0_RD_F32(a1, 0x14));
    }
    r = av1_s8gc_c_0015a0d0_up(a0);
    av1_s8gc_c_0030d438_vppi(a0, a1 + r, a2);
    av1_s8gc_c_0015a0d8_vp(a0);
}
