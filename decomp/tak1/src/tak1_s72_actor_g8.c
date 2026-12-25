#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Tak 1 (SLUS-20519) Sprint 7.2 Actor / Camera (-G8 -fno-common, ee-gcc-2.95.3-136). */

#if defined(__mips__)
typedef void (*Av1S72V0)(void *self);
typedef void (*Av1S72V1P)(void *self, void *a1);
typedef void (*Av1S72V1I)(void *self, s32 a1);
typedef void (*Av1S72V1F)(void *self, f32 f0);
typedef void (*Av1S72V2PI)(void *self, void *a1, s32 a2);
typedef s32 (*Av1S72I0)(void *self);
typedef s32 (*Av1S72I1I)(void *self, s32 a1);
typedef s32 (*Av1S72I1P)(void *self, void *a1);
typedef f32 (*Av1S72F0)(void *self);
typedef unsigned int Av1S72U128 __attribute__((mode(TI)));
#define AV1_S72_WR_PTR32(base, off, val) (*(const void **)((u8 *)(base) + (off)) = (const void *)(val))
#define AV1_S72_WR_U8(base, off, val)    (*(u8 *)((u8 *)(base) + (off)) = (val))
#define AV1_S72_WR_S32(base, off, val)   (*(s32 *)((u8 *)(base) + (off)) = (val))
#define AV1_S72_WR_U32(base, off, val)   (*(u32 *)((u8 *)(base) + (off)) = (val))
#define AV1_S72_RD_PTR(base, off)        (*(void **)((const u8 *)(base) + (off)))
#define AV1_S72_RD_U8P(base, off)        (*(u8 **)((const u8 *)(base) + (off)))
#define AV1_S72_RD_U8(base, off)         (*(const u8 *)((const u8 *)(base) + (off)))
#define AV1_S72_RD_S16(base, off)        (*(const s16 *)((const u8 *)(base) + (off)))
#define AV1_S72_RD_S32(base, off)        (*(const s32 *)((const u8 *)(base) + (off)))
#define AV1_S72_RD_U32(base, off)        (*(const u32 *)((const u8 *)(base) + (off)))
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
static inline void *av1_s72_rd_ptr(const void *base, s32 off) {
    return av1_s72ac_ptr_read(base, off);
}
static inline u8 *av1_s72_rd_u8p(const void *base, s32 off) {
    return (u8 *)av1_s72ac_ptr_read(base, off);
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
static inline u8 *av1_s72_off(u8 *base, s32 off) {
    return (base != NULL) ? (base + off) : NULL;
}
#define AV1_S72_WR_PTR32(base, off, val) av1_s72_wr_ptr32((base), (off), (val))
#define AV1_S72_WR_U8(base, off, val)    av1_s72_wr_u8((base), (off), (val))
#define AV1_S72_WR_S32(base, off, val)   av1_s72_wr_s32((base), (off), (val))
#define AV1_S72_WR_U32(base, off, val)   av1_s72_wr_u32((base), (off), (val))
#define AV1_S72_RD_PTR(base, off)        av1_s72_rd_ptr((base), (off))
#define AV1_S72_RD_U8P(base, off)        av1_s72_rd_u8p((base), (off))
#define AV1_S72_RD_U8(base, off)         av1_s72_rd_u8((base), (off))
#define AV1_S72_RD_S16(base, off)        av1_s72_rd_s16((base), (off))
#define AV1_S72_RD_S32(base, off)        av1_s72_rd_s32((base), (off))
#define AV1_S72_RD_U32(base, off)        av1_s72_rd_u32((base), (off))
#define AV1_S72_PTR2S32(x)               ((s32)(uintptr_t)(x))
#define AV1_S72_OFF(base, off)           av1_s72_off((u8 *)(base), (off))
#endif

typedef struct {
    s32 fn;
    u8 pad[0x14];
    s32 id;
    u8 pad2[0x34];
} Av1S72Slot80;

extern s32 av1_s72ac_0010d060(void *a0, void *a1, s32 a2, s32 a3, s32 a4);
extern void av1_s72ac_0010dbb8(void *a0);
extern s32 av1_s72ac_001238f8(void *a0, void *a1);
extern void av1_s72ac_00123920(void *a0, void *a1, void *a2);
extern void *av1_s72ac_00123dd0(void *a0, void *a1);
extern void av1_s72ac_00124080(void *a0, s32 a1, s32 a2, f32 f0);
extern void av1_s72ac_00124220(void *a0, void *a1, s32 a2, f32 f0);
extern void av1_s72ac_00124280(void *a0);
extern s32 av1_s72ac_0013dd08(void *a0, void *a1, void *a2);
extern s32 av1_s72ac_00193a80(void *a0, s32 a1);
extern s32 av1_s72ac_001947b0(void *a0, void *a1);
extern void av1_s72ac_00194848(void *a0, void *a1);
extern void av1_s72ac_001be1d8(void *a0, void *a1, void *a2, s32 a3);
extern s32 av1_s72ac_001c29c0(u8 *self, s32 idx);
extern s32 av1_s72ac_001c43d8(void *a0, s32 a1);
extern s32 av1_s72ac_001e1768(u8 *self);
extern void av1_s72ac_0021d348(void *a0);
extern void av1_s72ac_002bdf98(void *a0, void *a1, s32 a2);
extern void av1_s72ac_002bdfe0(void *a0, void *a1, f32 f0);
extern void *av1_s72ac_002be098(void *a0, void *a1);
extern void *av1_s72ac_002be150(void *a0, void *a1, void *a2);
extern u8 *av1_s72ac_g_00421628;
extern u8 *av1_s72ac_g_00421f38;
extern u8 *av1_s72ac_g_00424b48;
extern void *av1_s72ac_arr_003e2770[];
extern u32 av1_s72ac_g_0043f9dc_lui[4];
extern u8 av1_s72ac_str_003f3bf0[];

/* 0x0016d9a8 (76 B) */
void av1_s72ac_0016d9a8(void *self, void *a1) {
    void *v = av1_s72ac_002be098(self, a1);
    u8 *p = AV1_S72_RD_U8P(av1_s72ac_g_00421628, 0x51dc);
    if (v != NULL) {
        AV1_S72_WR_U32(p, 0x2c, AV1_S72_RD_U32(p, 0x2c) | 0x10U);
    } else {
        AV1_S72_WR_U32(p, 0x2c, AV1_S72_RD_U32(p, 0x2c) & ~0x10U);
    }
}

/* 0x0016da18 (56 B) */
void av1_s72ac_0016da18(void) {
    u8 *g = av1_s72ac_g_00421628;
    u8 *p = AV1_S72_RD_U8P(g, 0x51dc);
    AV1_S72_WR_U32(p, 0x2c, AV1_S72_RD_U32(p, 0x2c) & ~0x10U);
    av1_s72ac_0010dbb8(AV1_S72_RD_PTR(g, 0x51dc));
}

/* 0x0016bfd0 (124 B) */
void av1_s72ac_0016bfd0(void *self, void *a1) {
    u8 flag;
    void *v0 = av1_s72ac_002be098(self, a1);
    void *v1 = av1_s72ac_002be150(self, a1, &flag);
    av1_s72ac_0013dd08(av1_s72ac_g_00421f38, v1, v0);
    if (flag != 0U && v1 != NULL) {
        av1_s72ac_0021d348(v1);
    }
}

/* 0x0016d580 (80 B) */
void av1_s72ac_0016d580(void *self, void *a1) {
    if ((AV1_S72_PTR2S32(av1_s72ac_002be098(self, a1)) ^ 1) == 0) {
        av1_s72ac_00124220(AV1_S72_OFF(av1_s72ac_g_00421628, 0x5114), av1_s72ac_str_003f3bf0, 0, 0.0f);
    } else {
        av1_s72ac_00124280(AV1_S72_OFF(av1_s72ac_g_00421628, 0x5114));
    }
}

/* 0x0016d7e8 (96 B) */
void av1_s72ac_0016d7e8(void *self, void *a1) {
    u8 flag;
    void *v = av1_s72ac_002be150(self, a1, &flag);
    av1_s72ac_0010d060(AV1_S72_RD_PTR(av1_s72ac_g_00421628, 0x51dc), v, 0, 0, 1);
    if (flag != 0U && v != NULL) {
        av1_s72ac_0021d348(v);
    }
}

/* 0x0017be10 (104 B) */
void av1_s72ac_0017be10(void *self, void *a1) {
    u8 *g = av1_s72ac_g_00421f38;
    u8 *p = (AV1_S72_RD_S32(g, 0x254) != 0) ? AV1_S72_RD_U8P(g, 0x24c) : NULL;
    if (AV1_S72_RD_S32(p, 0x32c) == 3) {
        av1_s72ac_001e1768(AV1_S72_RD_U8P(p, 0x438));
    }
    av1_s72ac_002bdfe0(self, a1, 0.0f);
}

/* 0x0017d0e0 (72 B) */
void av1_s72ac_0017d0e0(void *self, void *a1) {
    s32 t = AV1_S72_RD_S32(AV1_S72_RD_U8P(av1_s72ac_g_00421f38, 0x21c), 4);
    av1_s72ac_002bdf98(self, a1, (t == 0xd || t == 0x11) ? 1 : 0);
}

/* 0x0017e218 (104 B) */
void av1_s72ac_0017e218(void *self, void *a1) {
    u8 *g = av1_s72ac_g_00421f38;
    u8 *p = (AV1_S72_RD_S32(g, 0x254) != 0) ? AV1_S72_RD_U8P(g, 0x24c) : NULL;
    s32 r = av1_s72ac_001c29c0(AV1_S72_RD_U8P(p, 0x330), 1);
    av1_s72ac_002bdf98(self, a1, (av1_s72ac_g_0043f9dc_lui[0] != 0U) ? r : 0);
}

/* 0x0017e2e0 (136 B) */
void av1_s72ac_0017e2e0(void *self, void *a1) {
    s32 v0 = AV1_S72_PTR2S32(av1_s72ac_002be098(self, a1));
    s32 v1 = AV1_S72_PTR2S32(av1_s72ac_002be098(self, a1));
    if ((v1 ^ 1) == 0) {
        av1_s72ac_00124220(AV1_S72_OFF(av1_s72ac_g_00421628, 0x5114), av1_s72ac_arr_003e2770[v0], 0, 0.0f);
    } else {
        av1_s72ac_00124280(AV1_S72_OFF(av1_s72ac_g_00421628, 0x5114));
    }
}

/* 0x001803a0 (112 B) */
void av1_s72ac_001803a0(void *self, void *a1) {
    u8 flag;
    void *v0 = av1_s72ac_002be150(self, a1, &flag);
    void *v1 = av1_s72ac_002be098(self, a1);
    u8 *g = av1_s72ac_g_00421f38;
    u8 *p = (AV1_S72_RD_S32(g, 0x254) != 0) ? AV1_S72_RD_U8P(g, 0x24c) : NULL;
    av1_s72ac_001be1d8(p, v0, v1, 0);
}

/* 0x00180810 (124 B) */
void av1_s72ac_00180810(void *self, void *a1) {
    u8 flag;
    void *v0 = av1_s72ac_002be150(self, a1, &flag);
    void *v1 = av1_s72ac_002be098(self, a1);
    av1_s72ac_00123920(AV1_S72_OFF(av1_s72ac_g_00421628, 0x104), v0, v1);
    if (flag != 0U && v0 != NULL) {
        av1_s72ac_0021d348(v0);
    }
}

/* 0x00180890 (124 B) */
void av1_s72ac_00180890(void *self, void *a1) {
    u8 flag;
    void *v0 = av1_s72ac_002be150(self, a1, &flag);
    s32 r = av1_s72ac_001238f8(AV1_S72_OFF(av1_s72ac_g_00421628, 0x104), v0);
    av1_s72ac_002bdf98(self, a1, r);
    if (flag != 0U && v0 != NULL) {
        av1_s72ac_0021d348(v0);
    }
}

/* 0x001809a0 (124 B) */
void av1_s72ac_001809a0(void *self, void *a1) {
    u8 flag;
    void *v0 = av1_s72ac_002be150(self, a1, &flag);
    void *r = av1_s72ac_00123dd0(AV1_S72_OFF(av1_s72ac_g_00421628, 0x104), v0);
    av1_s72ac_002bdf98(self, a1, AV1_S72_PTR2S32(r));
    if (flag != 0U && v0 != NULL) {
        av1_s72ac_0021d348(v0);
    }
}

/* 0x00193c00 (140 B) */
void av1_s72ac_00193c00(void *a0) {
    u8 *p = av1_s72ac_g_00424b48;
    while (p != NULL) {
        if (av1_s72ac_001947b0(p, a0) != 0) {
            av1_s72ac_00194848(p, a0);
            if (AV1_S72_RD_S32(p, 0x18) <= 0) {
                if (p == av1_s72ac_g_00424b48) {
                    av1_s72ac_g_00424b48 = AV1_S72_RD_U8P(p, 4);
                }
                if (p != NULL) {
                    av1_s72ac_00193a80(p, 3);
                }
            }
            return;
        }
        p = AV1_S72_RD_U8P(p, 4);
    }
}

/* 0x001e6080 (80 B) */
void av1_s72ac_001e6080(u8 *self) {
    av1_s72ac_00124080(AV1_S72_OFF(av1_s72ac_g_00421628, 0x5114), 0, 0, 0.0f);
    av1_s72ac_001c43d8(AV1_S72_RD_PTR(AV1_S72_RD_U8P(self, 0), 0x3e48), 0);
    AV1_S72_WR_PTR32(self, 0x318, AV1_S72_OFF(self, 0x870));
}
