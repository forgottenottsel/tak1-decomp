#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Tak 1 (SLUS-20519) Sprint 7.2 Actor / Camera (-G0 -mno-split-addresses -fno-common, ee-gcc-2.95.3-136). */

#if defined(__mips__)
typedef void (*Av1S72V0)(void *self);
typedef void (*Av1S72V1P)(void *self, void *a1);
typedef void (*Av1S72V1I)(void *self, s32 a1);
typedef void (*Av1S72V1F)(void *self, f32 f0);
typedef void (*Av1S72V2PI)(void *self, void *a1, s32 a2);
typedef void (*Av1S72V2PF)(void *self, void *a1, f32 f0);
typedef s32 (*Av1S72I0)(void *self);
typedef s32 (*Av1S72I1I)(void *self, s32 a1);
typedef s32 (*Av1S72I1P)(void *self, void *a1);
typedef f32 (*Av1S72F0)(void *self);
typedef unsigned int Av1S72U128 __attribute__((mode(TI)));
#define AV1_S72_WR_PTR32(base, off, val) (*(const void **)((u8 *)(base) + (off)) = (const void *)(val))
#define AV1_S72_WR_U8(base, off, val)    (*(u8 *)((u8 *)(base) + (off)) = (val))
#define AV1_S72_WR_U32(base, off, val)   (*(u32 *)((u8 *)(base) + (off)) = (val))
#define AV1_S72_WR_F32(base, off, val)   (*(f32 *)((u8 *)(base) + (off)) = (val))
#define AV1_S72_RD_PTR(base, off)        (*(void **)((const u8 *)(base) + (off)))
#define AV1_S72_RD_U8P(base, off)        (*(u8 **)((const u8 *)(base) + (off)))
#define AV1_S72_RD_CPTR(base, off)       (*(const u8 **)((const u8 *)(base) + (off)))
#define AV1_S72_RD_U8(base, off)         (*(const u8 *)((const u8 *)(base) + (off)))
#define AV1_S72_RD_S16(base, off)        (*(const s16 *)((const u8 *)(base) + (off)))
#define AV1_S72_RD_S32(base, off)        (*(const s32 *)((const u8 *)(base) + (off)))
#define AV1_S72_RD_U32(base, off)        (*(const u32 *)((const u8 *)(base) + (off)))
#define AV1_S72_RD_F32(base, off)        (*(const f32 *)((const u8 *)(base) + (off)))
#define AV1_S72_VCALL_I0(vt, off, obj)   ((*(Av1S72I0 *)((vt) + (off)))((obj)))
#define AV1_S72_VCALL_V2PF(vt, off, obj, a1, f0) ((*(Av1S72V2PF *)((vt) + (off)))((obj), (a1), (f0)))
#define AV1_S72_PTR2S32(x)               ((s32)(x))
#define AV1_S72_OFF(base, off)           ((u8 *)(base) + (off))
#else
#include <stdint.h>
#include <string.h>
typedef struct OPENTAK_ALIGNED(16) {
    u64 lo;
    u64 hi;
} Av1S72U128;

typedef void (*Av1S72V0)(void *self);
typedef void (*Av1S72V1P)(void *self, void *a1);
typedef void (*Av1S72V1I)(void *self, s32 a1);
typedef void (*Av1S72V1F)(void *self, f32 f0);
typedef void (*Av1S72V2PI)(void *self, void *a1, s32 a2);
typedef void (*Av1S72V2PF)(void *self, void *a1, f32 f0);
typedef s32 (*Av1S72I0)(void *self);
typedef s32 (*Av1S72I1I)(void *self, s32 a1);
typedef s32 (*Av1S72I1P)(void *self, void *a1);
typedef f32 (*Av1S72F0)(void *self);

extern void av1_s72ac_ptr32_write(void *base, s32 off, const void *val);
extern void *av1_s72ac_ptr32_read(const void *base, s32 off);
extern void *av1_s72ac_ptr_read(const void *base, s32 off);

static inline void av1_s72_wr_ptr32(void *base, s32 off, const void *val) {
    av1_s72ac_ptr32_write(base, off, val);
}
static inline void av1_s72_wr_u32(void *base, s32 off, u32 val) {
    if (base == NULL) return;
    memcpy((u8 *)base + off, &val, sizeof(val));
}
static inline void av1_s72_wr_f32(void *base, s32 off, f32 val) {
    if (base == NULL) return;
    memcpy((u8 *)base + off, &val, sizeof(val));
}
static inline void *av1_s72_rd_ptr(const void *base, s32 off) {
    return av1_s72ac_ptr_read(base, off);
}

static inline u8 *av1_s72_rd_u8p(const void *base, s32 off) {
    return (u8 *)av1_s72ac_ptr_read(base, off);
}
static inline const u8 *av1_s72_rd_cptr(const void *base, s32 off) {
    return (const u8 *)av1_s72ac_ptr_read(base, off);
}
static inline u8 av1_s72_rd_u8(const void *base, s32 off) {
    if (base == NULL) return 0U;
    return *((const u8 *)base + off);
}
static inline s16 av1_s72_rd_s16(const void *base, s32 off) {
    s16 v;
    if (base == NULL) return 0;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
static inline s32 av1_s72_rd_s32(const void *base, s32 off) {
    s32 v;
    if (base == NULL) return 0;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
static inline u32 av1_s72_rd_u32(const void *base, s32 off) {
    u32 v;
    if (base == NULL) return 0U;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
static inline f32 av1_s72_rd_f32(const void *base, s32 off) {
    f32 v;
    if (base == NULL) return 0.0f;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
static inline s32 av1_s72_vcall_i0(const u8 *vt, s32 off, void *obj) {
    Av1S72I0 fn;
    if (vt == NULL || obj == NULL) return 0;
    memcpy(&fn, vt + off, sizeof(fn));
    return (fn != NULL) ? fn(obj) : 0;
}
static inline void av1_s72_vcall_v2pf(const u8 *vt, s32 off, void *obj, void *a1, f32 f0) {
    Av1S72V2PF fn;
    if (vt == NULL || obj == NULL) return;
    memcpy(&fn, vt + off, sizeof(fn));
    if (fn != NULL) fn(obj, a1, f0);
}
static inline u8 *av1_s72_off(u8 *base, s32 off) {
    return (base != NULL) ? (base + off) : NULL;
}
#define AV1_S72_WR_PTR32(base, off, val) av1_s72_wr_ptr32((base), (off), (val))
#define AV1_S72_WR_U8(base, off, val)    av1_s72_wr_u8((base), (off), (val))
#define AV1_S72_WR_U32(base, off, val)   av1_s72_wr_u32((base), (off), (val))
#define AV1_S72_WR_F32(base, off, val)   av1_s72_wr_f32((base), (off), (val))
#define AV1_S72_RD_PTR(base, off)        av1_s72_rd_ptr((base), (off))
#define AV1_S72_RD_U8P(base, off)        av1_s72_rd_u8p((base), (off))
#define AV1_S72_RD_CPTR(base, off)       av1_s72_rd_cptr((base), (off))
#define AV1_S72_RD_U8(base, off)         av1_s72_rd_u8((base), (off))
#define AV1_S72_RD_S16(base, off)        av1_s72_rd_s16((base), (off))
#define AV1_S72_RD_S32(base, off)        av1_s72_rd_s32((base), (off))
#define AV1_S72_RD_U32(base, off)        av1_s72_rd_u32((base), (off))
#define AV1_S72_RD_F32(base, off)        av1_s72_rd_f32((base), (off))
#define AV1_S72_VCALL_I0(vt, off, obj)   av1_s72_vcall_i0((vt), (off), (obj))
#define AV1_S72_VCALL_V2PF(vt, off, obj, a1, f0) av1_s72_vcall_v2pf((vt), (off), (obj), (a1), (f0))
#define AV1_S72_PTR2S32(x)               ((s32)(uintptr_t)(x))
#define AV1_S72_OFF(base, off)           av1_s72_off((u8 *)(base), (off))
#endif

typedef struct {
    s32 fn;
    u8 pad[0x14];
    s32 id;
    u8 pad2[0x34];
} Av1S72Slot80;

extern void av1_s72ac_001afee8(void *a0, f32 f0);
extern void av1_s72ac_001afef8(void *a0, f32 f0);
extern void av1_s72ac_001b0088(void *a0, s32 a1);
extern void *av1_s72ac_001fe190(void *a0, s32 a1, s32 a2);
extern void av1_s72ac_0021d348(void *a0);
extern void *av1_s72ac_00226b80(void *a0, s32 a1);
extern void av1_s72ac_00227460(void *a0, f32 f0, f32 f1);
extern void av1_s72ac_0027b3f8(void *a0, void *a1, f32 f0, f32 f1);
extern void *av1_s72ac_0027b4e0(void *a0, void *a1);
extern void av1_s72ac_002bdf98(void *a0, void *a1, s32 a2);
extern void *av1_s72ac_002be098(void *a0, void *a1);
extern f32 av1_s72ac_002be0f8(void *a0, void *a1);
extern void *av1_s72ac_002be150(void *a0, void *a1, void *a2);
extern f32 av1_s72ac_002c5f90(void *a0, f32 f0, f32 f1);
extern void *av1_s72ac_002f5160(void *a0, void *a1, void *a2, s32 a3);
extern u8 *av1_s72ac_g_00426fb8;
extern u8 *av1_s72ac_g_0042820c;
extern u8 *av1_s72ac_g_0042ae8c;
extern u8 *av1_s72ac_g_0042b988;
extern u8 *av1_s72ac_g_0042cca4;
extern u32 av1_s72ac_g_0042c6a8;
extern u32 av1_s72ac_g_0042c820;
extern u32 av1_s72ac_g_0042c824;
extern u8 av1_s72ac_g_0042cdf0[];

/* 0x001eb720 (52 B) */
void *av1_s72ac_001eb720(u8 *self, u8 *a1) {
    if (AV1_S72_RD_U8(self, 0xfec) == 0U && (AV1_S72_RD_U32(a1, 0x10) & av1_s72ac_g_0042c6a8) != 0U) {
        return AV1_S72_OFF(self, 0x10dc);
    }
    return AV1_S72_OFF(AV1_S72_RD_U8P(self, 0), 0x1f0);
}

/* 0x001f41b8 (60 B) */
f32 av1_s72ac_001f41b8(u8 *self, s32 a1) {
    u8 *p = (u8 *)av1_s72ac_001fe190(av1_s72ac_g_00426fb8, AV1_S72_RD_S32(AV1_S72_RD_U8P(self, 0), 0x14), a1);
    return (p != NULL) ? AV1_S72_RD_F32(p, 8) : 6.0f;
}

/* 0x001f41f8 (64 B) */
f32 av1_s72ac_001f41f8(u8 *self, s32 a1) {
    u8 *p = (u8 *)av1_s72ac_001fe190(av1_s72ac_g_00426fb8, AV1_S72_RD_S32(AV1_S72_RD_U8P(self, 0), 0x14), a1);
    return (p != NULL) ? AV1_S72_RD_F32(p, 0xc) : 0.05f;
}

/* 0x001f4238 (60 B) */
f32 av1_s72ac_001f4238(u8 *self, s32 a1) {
    u8 *p = (u8 *)av1_s72ac_001fe190(av1_s72ac_g_00426fb8, AV1_S72_RD_S32(AV1_S72_RD_U8P(self, 0), 0x14), a1);
    return (p != NULL) ? AV1_S72_RD_F32(p, 0x10) : 1.0f;
}

/* 0x001f4278 (60 B) */
f32 av1_s72ac_001f4278(u8 *self, s32 a1) {
    u8 *p = (u8 *)av1_s72ac_001fe190(av1_s72ac_g_00426fb8, AV1_S72_RD_S32(AV1_S72_RD_U8P(self, 0), 0x14), a1);
    return (p != NULL) ? AV1_S72_RD_F32(p, 0x14) : 5.0f;
}

/* 0x001f42b8 (60 B) */
f32 av1_s72ac_001f42b8(u8 *self, s32 a1) {
    u8 *p = (u8 *)av1_s72ac_001fe190(av1_s72ac_g_00426fb8, AV1_S72_RD_S32(AV1_S72_RD_U8P(self, 0), 0x14), a1);
    return (p != NULL) ? AV1_S72_RD_F32(p, 0x18) : 1.0f;
}

/* 0x001f42f8 (60 B) */
f32 av1_s72ac_001f42f8(u8 *self, s32 a1) {
    u8 *p = (u8 *)av1_s72ac_001fe190(av1_s72ac_g_00426fb8, AV1_S72_RD_S32(AV1_S72_RD_U8P(self, 0), 0x14), a1);
    return (p != NULL) ? AV1_S72_RD_F32(p, 0x1c) : 1.0f;
}

/* 0x0016c090 (52 B) */
void av1_s72ac_0016c090(void *self, void *a1) {
    u8 *g = av1_s72ac_g_0042b988;
    s32 sum = AV1_S72_RD_S32(g, 0x174) + (AV1_S72_RD_U32(g, 0x148) != 0U ? 1 : 0);
    av1_s72ac_002bdf98(self, a1, (sum > 0) ? 1 : 0);
}

/* 0x0016c250 (92 B) */
void av1_s72ac_0016c250(void *self, void *a1) {
    f32 f1 = av1_s72ac_002be0f8(self, a1);
    f32 f0 = av1_s72ac_002be0f8(self, a1);
    av1_s72ac_00227460(av1_s72ac_g_0042820c, f0, f1);
}

/* 0x0016caa0 (92 B) */
void av1_s72ac_0016caa0(void *self, void *a1) {
    f32 f = av1_s72ac_002be0f8(self, a1);
    void *p = av1_s72ac_00226b80(AV1_S72_OFF(av1_s72ac_g_0042820c, 0x74), 10);
    av1_s72ac_001afee8(p, f);
    av1_s72ac_001b0088(p, 1);
}

/* 0x0016cb58 (68 B) */
void av1_s72ac_0016cb58(void *self, void *a1) {
    f32 f = av1_s72ac_002be0f8(self, a1);
    void *p = av1_s72ac_00226b80(AV1_S72_OFF(av1_s72ac_g_0042820c, 0x74), 10);
    av1_s72ac_001afef8(p, f);
}

/* 0x0016ea70 (120 B) */
void av1_s72ac_0016ea70(void *self, void *a1) {
    f32 f1 = av1_s72ac_002be0f8(self, a1);
    f32 f0 = av1_s72ac_002be0f8(self, a1);
    void *v = av1_s72ac_002be098(self, a1);
    av1_s72ac_0027b3f8(av1_s72ac_g_0042cca4, v, f0, f1);
}

/* 0x0017cf98 (96 B) */
void av1_s72ac_0017cf98(void *self, void *a1) {
    u8 *p = AV1_S72_RD_U8P(av1_s72ac_g_0042820c, 0x84);
    const u8 *vt = AV1_S72_RD_CPTR(p, 0xc);
    s32 t = AV1_S72_VCALL_I0(vt, 0x2c, AV1_S72_OFF(p, AV1_S72_RD_S16(vt, 0x28)));
    av1_s72ac_002bdf98(self, a1, (t == 0xd) ? 1 : 0);
}

/* 0x0016eae8 (124 B) */
void av1_s72ac_0016eae8(void *self, void *a1) {
    u8 flag;
    void *v = av1_s72ac_002be150(self, a1, &flag);
    void *r = av1_s72ac_0027b4e0(av1_s72ac_g_0042cca4, v);
    av1_s72ac_002bdf98(self, a1, AV1_S72_PTR2S32(r));
    if (flag != 0U && v != NULL) {
        av1_s72ac_0021d348(v);
    }
}

/* 0x00190578 (120 B) */
void av1_s72ac_00190578(u8 *self, f32 f0) {
    f32 cur = AV1_S72_RD_F32(self, 0x6c4);
    if (cur == 0.0f || f0 <= cur) {
        f32 r;
        AV1_S72_WR_F32(self, 0x6c4, f0);
        r = av1_s72ac_002c5f90(av1_s72ac_g_0042cdf0, 0.75f, 0.85f);
        AV1_S72_WR_F32(self, 0x6c8, AV1_S72_RD_F32(self, 0x6c4) * r);
    }
}

/* 0x001c5ec0 (80 B) */
void av1_s72ac_001c5ec0(u8 *self) {
    if (AV1_S72_RD_U8(self, 4) != 0U) {
        AV1_S72_WR_PTR32(self, 0x44, self + 0x1c);
    } else {
        AV1_S72_WR_PTR32(self, 0x44, self + 0x30);
    }
    AV1_S72_WR_PTR32(self, 0x70, av1_s72ac_002f5160(av1_s72ac_g_0042ae8c, self + 0x5c, AV1_S72_RD_PTR(self, 0x70), 0x14));
}

/* 0x001dd820 (120 B) */
void av1_s72ac_001dd820(u8 *self) {
    u8 *p = AV1_S72_RD_U8P(self, 0x18);
    AV1_S72_WR_U32(self, 0xc, (AV1_S72_RD_U32(self, 0xc) | 1U) & ~2U);
    if (p != NULL && (AV1_S72_RD_U32(p, 0) & av1_s72ac_g_0042c824) == av1_s72ac_g_0042c820) {
        const u8 *vt = AV1_S72_RD_CPTR(p, 0x30);
        AV1_S72_VCALL_V2PF(vt, 0x184, AV1_S72_OFF(p, AV1_S72_RD_S16(vt, 0x180)), AV1_S72_RD_PTR(self, 0), 1.0f);
    }
}
