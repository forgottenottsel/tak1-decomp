#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7.3 Engine & Physics (-O2 -G8 -fno-common). */

#if defined(__mips__)
#define AV1_OFF(b, o)           ((u8 *)(b) + (o))
#define AV1_COFF(b, o)          ((const u8 *)(b) + (o))
#define AV1_RD_PTR32(b, o)      (*(u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_CPTR(b, o)       (*(const u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_S16(b, o)        (*(const s16 *)((const u8 *)(b) + (o)))
#define AV1_RD_U16(b, o)        (*(const u16 *)((const u8 *)(b) + (o)))
#define AV1_RD_S32(b, o)        (*(const s32 *)((const u8 *)(b) + (o)))
#define AV1_RD_U32(b, o)        (*(const u32 *)((const u8 *)(b) + (o)))
#define AV1_RD_U64(b, o)        (*(const u64 *)((const u8 *)(b) + (o)))
#define AV1_RD_F32(b, o)        (*(const f32 *)((const u8 *)(b) + (o)))
#define AV1_RD_U8(b, o)         (*(const u8 *)((const u8 *)(b) + (o)))
#define AV1_WR_S16(b, o, v)     (*(s16 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U16(b, o, v)     (*(u16 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_S32(b, o, v)     (*(s32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U32(b, o, v)     (*(u32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U64(b, o, v)     (*(u64 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_F32(b, o, v)     (*(f32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U8(b, o, v)      (*(u8 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_PTR32(b, o, v)   (*(const void **)((u8 *)(b) + (o)) = (v))
#define AV1_LOOP_GUARD(steps)
#else
#include <stdint.h>
#include <string.h>
#if defined(__GNUC__) || defined(__clang__)
#define AV1_S73PH_G8_UNUSED __attribute__((unused))
#else
#define AV1_S73PH_G8_UNUSED
#endif
extern void av1_s73ph_ptr32_write(void *base, s32 off, const void *val);
extern void *av1_s73ph_ptr32_read(const void *base, s32 off);
static inline AV1_S73PH_G8_UNUSED u8 *av1_s73ph_g8_off(void *b, s32 o) {
    return (b != NULL) ? ((u8 *)b + (s64)o) : NULL;
}
static inline AV1_S73PH_G8_UNUSED s16 av1_s73ph_g8_rd_s16(const void *b, s32 o) {
    s16 v = 0;
    if (b == NULL) { return 0; }
    memcpy(&v, (const u8 *)b + (s64)o, sizeof(v));
    return v;
}
static inline AV1_S73PH_G8_UNUSED u16 av1_s73ph_g8_rd_u16(const void *b, s32 o) {
    u16 v = 0U;
    if (b == NULL) { return 0U; }
    memcpy(&v, (const u8 *)b + (s64)o, sizeof(v));
    return v;
}
static inline AV1_S73PH_G8_UNUSED s32 av1_s73ph_g8_rd_s32(const void *b, s32 o) {
    s32 v = 0;
    if (b == NULL) { return 0; }
    memcpy(&v, (const u8 *)b + (s64)o, sizeof(v));
    return v;
}
static inline AV1_S73PH_G8_UNUSED u32 av1_s73ph_g8_rd_u32(const void *b, s32 o) {
    u32 v = 0U;
    if (b == NULL) { return 0U; }
    memcpy(&v, (const u8 *)b + (s64)o, sizeof(v));
    return v;
}
static inline AV1_S73PH_G8_UNUSED u64 av1_s73ph_g8_rd_u64(const void *b, s32 o) {
    u64 v = 0ULL;
    if (b == NULL) { return 0ULL; }
    memcpy(&v, (const u8 *)b + (s64)o, sizeof(v));
    return v;
}
static inline AV1_S73PH_G8_UNUSED f32 av1_s73ph_g8_rd_f32(const void *b, s32 o) {
    f32 v = 0.0f;
    if (b == NULL) { return 0.0f; }
    memcpy(&v, (const u8 *)b + (s64)o, sizeof(v));
    return v;
}
static inline AV1_S73PH_G8_UNUSED u8 av1_s73ph_g8_rd_u8(const void *b, s32 o) {
    u8 v = 0U;
    if (b == NULL) { return 0U; }
    memcpy(&v, (const u8 *)b + (s64)o, sizeof(v));
    return v;
}
static inline AV1_S73PH_G8_UNUSED void av1_s73ph_g8_wr_u8(void *b, s32 o, u8 v) {
    if (b == NULL) { return; }
    memcpy((u8 *)b + (s64)o, &v, sizeof(v));
}
static inline AV1_S73PH_G8_UNUSED void av1_s73ph_g8_wr_u16(void *b, s32 o, u16 v) {
    if (b == NULL) { return; }
    memcpy((u8 *)b + (s64)o, &v, sizeof(v));
}
static inline AV1_S73PH_G8_UNUSED void av1_s73ph_g8_wr_s32(void *b, s32 o, s32 v) {
    if (b == NULL) { return; }
    memcpy((u8 *)b + (s64)o, &v, sizeof(v));
}
static inline AV1_S73PH_G8_UNUSED void av1_s73ph_g8_wr_u32(void *b, s32 o, u32 v) {
    if (b == NULL) { return; }
    memcpy((u8 *)b + (s64)o, &v, sizeof(v));
}
static inline AV1_S73PH_G8_UNUSED void av1_s73ph_g8_wr_u64(void *b, s32 o, u64 v) {
    if (b == NULL) { return; }
    memcpy((u8 *)b + (s64)o, &v, sizeof(v));
}
static inline AV1_S73PH_G8_UNUSED void av1_s73ph_g8_wr_f32(void *b, s32 o, f32 v) {
    if (b == NULL) { return; }
    memcpy((u8 *)b + (s64)o, &v, sizeof(v));
}
#define AV1_OFF(b, o)           av1_s73ph_g8_off((b), (o))
#define AV1_RD_PTR32(b, o)      ((u8 *)av1_s73ph_ptr32_read((b), (o)))
#define AV1_RD_U8(b, o)         av1_s73ph_g8_rd_u8((b), (o))
#define AV1_RD_S16(b, o)        av1_s73ph_g8_rd_s16((b), (o))
#define AV1_RD_U16(b, o)        av1_s73ph_g8_rd_u16((b), (o))
#define AV1_RD_S32(b, o)        av1_s73ph_g8_rd_s32((b), (o))
#define AV1_RD_U32(b, o)        av1_s73ph_g8_rd_u32((b), (o))
#define AV1_RD_U64(b, o)        av1_s73ph_g8_rd_u64((b), (o))
#define AV1_RD_F32(b, o)        av1_s73ph_g8_rd_f32((b), (o))
#define AV1_WR_U8(b, o, v)      av1_s73ph_g8_wr_u8((b), (o), (v))
#define AV1_WR_U16(b, o, v)     av1_s73ph_g8_wr_u16((b), (o), (v))
#define AV1_WR_S32(b, o, v)     av1_s73ph_g8_wr_s32((b), (o), (v))
#define AV1_WR_U32(b, o, v)     av1_s73ph_g8_wr_u32((b), (o), (v))
#define AV1_WR_U64(b, o, v)     av1_s73ph_g8_wr_u64((b), (o), (v))
#define AV1_WR_F32(b, o, v)     av1_s73ph_g8_wr_f32((b), (o), (v))
#define AV1_WR_PTR32(b, o, v)   av1_s73ph_ptr32_write((b), (o), (v))
#define AV1_LOOP_GUARD(steps)   && ((steps) < 4096U)
#endif

#if defined(__mips__)
typedef struct {
    u64 f0;
    u64 f8;
    u64 f10;
    u64 f18;
    u64 f20;
    u64 f28;
    u64 f30;
    u64 f38;
    u64 f40;
    u64 f48;
    u64 f50;
    u64 f58;
    u64 f60;
    u64 f68;
    u16 f70;
    u16 f72;
    u16 f74;
    u8 pad76[0xa];
} Av1S73PhG8Slot80;
extern Av1S73PhG8Slot80 *av1_s73ph_gp_00428b10;
typedef unsigned int Av1S73PhG8U128 __attribute__((mode(TI)));
typedef struct { u8 b[4]; } Av1S73PhG8Pack4;
typedef struct { f32 m[16]; } Av1S73PhG8Slot40;
#else
extern void *av1_s73ph_gp_00428b10;
#endif

extern f32   av1_s73ph_gp_0042818c;
extern f32   av1_s73ph_gp_00428190;
extern f32   av1_s73ph_gp_00428218;
extern f32   av1_s73ph_gp_0042821c;
extern f32   av1_s73ph_gp_00428220;
extern f32   av1_s73ph_gp_00428224;
extern f32   av1_s73ph_gp_00428228;
extern f32   av1_s73ph_gp_0042822c;
extern u32   av1_s73ph_gp_00428668;
extern s32   av1_s73ph_gp_004289e0;
extern u32   av1_s73ph_gp_00428a78;
extern f32   av1_s73ph_gp_00428aa8;
extern f32   av1_s73ph_g_00428aac[3];
extern s32   av1_s73ph_gp_00428abc;
extern s32   av1_s73ph_gp_00428ad0;
extern void *av1_s73ph_gp_00428ad4;
extern s32   av1_s73ph_gp_00428ae0;
extern s32   av1_s73ph_gp_00428ae8[];
extern u8    av1_s73ph_gp_00428af8[];
extern u8    av1_s73ph_gp_00428afb;
extern s32   av1_s73ph_gp_00428afc;
extern s32   av1_s73ph_gp_00428b14;
extern void *av1_s73ph_gp_00428b18;
extern s32   av1_s73ph_gp_00428b1c;
extern u64   av1_s73ph_gp_0042cc30;
extern u32   av1_s73ph_gp_0042cc40;
extern u32   av1_s73ph_gp_0042cc48[32];
extern s32   av1_s73ph_gp_0042cc54;
extern u32   av1_s73ph_gp_0042cca8;
extern void *av1_s73ph_g_0042ccb0;
extern s32   av1_s73ph_g_0042ccb4;
extern s32   av1_s73ph_g_0042ccb8;
extern u32   av1_s73ph_g_0042ccc8;
extern f32   av1_s73ph_g_0042d2a0[4];
extern f32   av1_s73ph_gp_0042d2a8;
extern f32   av1_s73ph_g_0042d2ac;
extern f32   av1_s73ph_g_0042d2b0[4];
extern f32   av1_s73ph_gp_0042d2b8;
extern void *av1_s73ph_g_0042cbe8[4];
extern u8    av1_s73ph_g_003e58e0[16];
extern u8    av1_s73ph_g_00436930[1536];
extern u8    av1_s73ph_g_00436ef0[4096];
extern u8    av1_s73ph_g_00436f30[4096];
extern u8    av1_s73ph_g_0044f870[64];
extern const u8 av1_s73ph_ro_00408e68[];
extern const u8 av1_s73ph_ro_0040f010[];
extern const u8 av1_s73ph_ro_0040f028[];
extern const u8 av1_s73ph_ro_0040f040[];

extern void *av1_s73ph_c_0021ca78_piii(u32, u32, u32);
extern void *av1_s73ph_c_0021cd30_piii(void *, u32, u32);
extern void  av1_s73ph_c_0021d098_vp(void *);
extern void  av1_s73ph_c_0021d2b8_vp(void *);
extern u32   av1_s73ph_c_0025a8c0_u0(void);
extern void  av1_s73ph_c_00257688_viii(s32, s32, s32, s32);
extern u64   av1_s73ph_c_0025c3f8_u5(s32, s32, s32, s32, s32);
extern void  av1_s73ph_c_0024f668_v4(s32, s32, s32, s32);
extern s32   av1_s73ph_c_0025c840_iu(u16);
extern s32   av1_s73ph_c_0025c9a0_iu(u16);
extern void  av1_s73ph_c_00272998_vp(void *);
extern void *av1_s73ph_c_00377398_pp(void *);
extern void *av1_s73ph_c_00377418_pp(void *);
extern void  av1_s73ph_c_00380c84_vppi(void *, const void *, s32);
extern void  av1_s73ph_c_00380e38_vpii(void *, s32, s32);
extern void  av1_s73ph_c_003949b0_v0(void);
extern void  av1_s73ph_c_00396fe8_v5(s32, s32, s32, s32, s32);
extern void  av1_s73ph_c_00398068_viii(s32, s32, s32);

/* 0x002249f8 (68B) */
f32 av1_s73ph_002249f8(void *self, f32 x) {
    if (AV1_RD_U8(self, 0xa1) != 0U) {
        return AV1_RD_F32(self, 0x14);
    }
    if (x > av1_s73ph_gp_00428190) {
        x = av1_s73ph_gp_00428190;
    }
    if (x < av1_s73ph_gp_0042818c) {
        x = av1_s73ph_gp_0042818c;
    }
    AV1_WR_F32(self, 0x14, x);
    return AV1_RD_F32(self, 0x14);
}

/* 0x00229f38 (52B) */
void av1_s73ph_00229f38(void *self) {
    f32 f1 = av1_s73ph_gp_00428220;
    f32 f2 = av1_s73ph_gp_0042821c;
    f32 f3 = av1_s73ph_gp_00428224;
    f32 f4 = av1_s73ph_gp_00428218;
    f32 f5 = av1_s73ph_gp_0042822c;
    f32 f0 = av1_s73ph_gp_00428228;
    AV1_WR_F32(self, 0x44, f1);
    AV1_WR_F32(self, 0x58, f0);
    AV1_WR_F32(self, 0x48, f2);
    AV1_WR_F32(self, 0x4c, f3);
    AV1_WR_F32(self, 0x50, f4);
    AV1_WR_F32(self, 0x54, f5);
}

/* 0x00251538 (88B) */
void av1_s73ph_00251538(const void *q0, const void *q1, const void *w2) {
    u32 n = (u32)av1_s73ph_gp_00428abc;
    if (n < 32U) {
#if defined(__mips__)
        u8 *dst = av1_s73ph_g_00436930 + (s32)n * 48;
        Av1S73PhG8U128 v0 = *(const Av1S73PhG8U128 *)q0;
        av1_s73ph_gp_00428abc = (s32)(n + 1U);
        *(Av1S73PhG8U128 *)dst = v0;
        *(Av1S73PhG8U128 *)(dst + 16) = *(const Av1S73PhG8U128 *)q1;
        *(Av1S73PhG8Pack4 *)(dst + 32) = *(const Av1S73PhG8Pack4 *)w2;
#else
        u8 *dst = av1_s73ph_g_00436930 + (s32)n * 48;
        av1_s73ph_gp_00428abc = (s32)(n + 1U);
        if (q0 != NULL) { memcpy(dst, q0, 16); }
        if (q1 != NULL) { memcpy(dst + 16, q1, 16); }
        if (w2 != NULL) { memcpy(dst + 32, w2, 4); }
#endif
    }
}

/* 0x00255bb0 (140B) */
void av1_s73ph_00255bb0(u32 a0, u32 a1, u32 a2, u32 a3) {
    u64 v = ((u64)(a0 & 0xffU)) |
            ((u64)(a1 & 0xffU) << 8) |
            ((u64)(a2 & 0xffU) << 16) |
            ((u64)(a3 & 0xffU) << 24) |
            (0x8000ULL << 17);
    s32 n;
    u8 *slot;
    av1_s73ph_gp_0042cc30 = v;
    if (av1_s73ph_gp_00428ad0 == 32) {
        av1_s73ph_c_003949b0_v0();
    }
    n = av1_s73ph_gp_00428ad0;
    slot = AV1_OFF(av1_s73ph_gp_00428ad4, n << 4);
    AV1_WR_U64(slot, 0, v);
    AV1_WR_U64(slot, 8, 1ULL);
    av1_s73ph_gp_00428ad0 = n + 1;
}

/* 0x00257e78 (144B) */
void av1_s73ph_00257e78(void *obj) {
    s32 count = av1_s73ph_gp_004289e0;
    s32 i = 0;
    s32 n = 0;
    if (count > 0) {
        void **src = av1_s73ph_g_0042cbe8;
        s32 rem = count;
        void **dst = src;
        do {
            void *cur = *src;
            if (cur != obj) {
                if (i != n) {
                    *dst = cur;
                }
                dst++;
                n++;
                count = rem;
            }
            i++;
            src++;
        } while (i < count);
    }
    if (n != count) {
        av1_s73ph_gp_00428afc = 1;
        av1_s73ph_gp_004289e0 = n;
        av1_s73ph_c_00398068_viii(n, 0, (s32)(AV1_RD_U32(obj, 0) & 6U));
    }
}

/* 0x0025a9c8 (128B) */
void av1_s73ph_0025a9c8(s32 count) {
    s32 n = av1_s73ph_gp_00428b14 + count;
#if defined(__mips__)
    if (av1_s73ph_gp_00428b10 == NULL) {
        av1_s73ph_gp_00428b10 = (Av1S73PhG8Slot80 *)av1_s73ph_c_0021ca78_piii((u32)(n * 0x80), 0x10U, 0U);
    } else {
        av1_s73ph_gp_00428b10 = (Av1S73PhG8Slot80 *)av1_s73ph_c_0021cd30_piii(av1_s73ph_gp_00428b10, (u32)(n * 0x80), 0x10U);
    }
    av1_s73ph_c_00380e38_vpii(&av1_s73ph_gp_00428b10[av1_s73ph_gp_00428b14], 0, count << 7);
#else
    if (av1_s73ph_gp_00428b10 == NULL) {
        av1_s73ph_gp_00428b10 = av1_s73ph_c_0021ca78_piii((u32)(n * 0x80), 0x10U, 0U);
    } else {
        av1_s73ph_gp_00428b10 = av1_s73ph_c_0021cd30_piii(av1_s73ph_gp_00428b10, (u32)(n * 0x80), 0x10U);
    }
    av1_s73ph_c_00380e38_vpii(AV1_OFF(av1_s73ph_gp_00428b10, av1_s73ph_gp_00428b14 * 0x80), 0, count << 7);
#endif
    av1_s73ph_gp_00428b14 = n;
}

/* 0x0025abc8 (64B) */
void av1_s73ph_0025abc8(u16 id, s32 force) {
#if defined(__mips__)
    if (force != 0 || (av1_s73ph_gp_00428b10[id].f74 & 0x20U) == 0U) {
        av1_s73ph_gp_00428b10[id].f74 &= 0xfffeU;
    }
#else
    u8 *arr = (u8 *)av1_s73ph_gp_00428b10;
    if (arr != NULL) {
        u8 *slot = arr + (s32)id * 0x80;
        if (force != 0 || (AV1_RD_U16(slot, 0x74) & 0x20U) == 0U) {
            AV1_WR_U16(slot, 0x74, (u16)(AV1_RD_U16(slot, 0x74) & 0xfffeU));
        }
    }
#endif
}

/* 0x0025a838 (136B) */
void av1_s73ph_0025a838(s32 free_aux) {
    s32 i;
    if (av1_s73ph_gp_00428b14 != 0) {
        for (i = 0; i < av1_s73ph_gp_00428b14; i++) {
            av1_s73ph_0025abc8((u16)i, free_aux);
        }
        av1_s73ph_c_0021d098_vp(av1_s73ph_gp_00428b10);
        av1_s73ph_gp_00428b10 = NULL;
        av1_s73ph_gp_00428b14 = 0;
    }
    if (free_aux != 0 && av1_s73ph_gp_00428b1c != 0) {
        av1_s73ph_c_0021d098_vp(av1_s73ph_gp_00428b18);
        av1_s73ph_gp_00428b18 = NULL;
        av1_s73ph_gp_00428b1c = 0;
    }
}

/* 0x0025ab70 (84B) */
u16 av1_s73ph_0025ab70(void) {
    u16 id = (u16)av1_s73ph_c_0025a8c0_u0();
    if (id == 0U) {
        av1_s73ph_0025a9c8(100);
        id = (u16)av1_s73ph_c_0025a8c0_u0();
    }
#if defined(__mips__)
    av1_s73ph_gp_00428b10[id].f74 |= 1U;
#else
    if (av1_s73ph_gp_00428b10 != NULL) {
        u8 *slot = (u8 *)av1_s73ph_gp_00428b10 + (s32)id * 0x80;
        AV1_WR_U16(slot, 0x74, (u16)(AV1_RD_U16(slot, 0x74) | 1U));
    }
#endif
    return id;
}

/* 0x0025c6c8 (148B) */
void av1_s73ph_0025c6c8(u16 id, s32 a1, s32 a2, s32 a3, s32 t0) {
    u64 v;
    if (t0 != 0) {
        av1_s73ph_c_00396fe8_v5(a1, a2, a3, t0, 0);
    }
#if defined(__mips__)
    av1_s73ph_gp_00428b10[id].f20 &= 0x1fffffffffULL;
    v = av1_s73ph_c_0025c3f8_u5(a1, 0, 0, 0, 1);
    av1_s73ph_gp_00428b10[id].f20 |= v;
#else
    v = av1_s73ph_c_0025c3f8_u5(a1, 0, 0, 0, 1);
    if (av1_s73ph_gp_00428b10 != NULL) {
        u8 *slot = (u8 *)av1_s73ph_gp_00428b10 + (s32)id * 0x80;
        AV1_WR_U64(slot, 0x20, (AV1_RD_U64(slot, 0x20) & 0x1fffffffffULL) | v);
    }
#endif
}

/* 0x0025c760 (132B) */
void av1_s73ph_0025c760(u16 id, void *p1, void *p2, void *p3, void *p4, void *p5) {
#if defined(__mips__)
    if (p1 != NULL) { *(u64 *)p1 = av1_s73ph_gp_00428b10[id].f20; }
    if (p2 != NULL) { *(u64 *)p2 = av1_s73ph_gp_00428b10[id].f30; }
    if (p3 != NULL) { *(u64 *)p3 = av1_s73ph_gp_00428b10[id].f10; }
    if (p4 != NULL) { *(u64 *)p4 = av1_s73ph_gp_00428b10[id].f40; }
    if (p5 != NULL) { *(u64 *)p5 = av1_s73ph_gp_00428b10[id].f50; }
#else
    const u8 *arr = (const u8 *)av1_s73ph_gp_00428b10;
    if (arr != NULL) {
        const u8 *slot = arr + (s32)id * 0x80;
        if (p1 != NULL) { AV1_WR_U64(p1, 0, AV1_RD_U64(slot, 0x20)); }
        if (p2 != NULL) { AV1_WR_U64(p2, 0, AV1_RD_U64(slot, 0x30)); }
        if (p3 != NULL) { AV1_WR_U64(p3, 0, AV1_RD_U64(slot, 0x10)); }
        if (p4 != NULL) { AV1_WR_U64(p4, 0, AV1_RD_U64(slot, 0x40)); }
        if (p5 != NULL) { AV1_WR_U64(p5, 0, AV1_RD_U64(slot, 0x50)); }
    }
#endif
}

/* 0x0025c7e8 (88B) */
void av1_s73ph_0025c7e8(u16 id, void *p1, void *p2) {
#if defined(__mips__)
    if (p1 != NULL) { *(s32 *)p1 = (s32)(av1_s73ph_gp_00428b10[id].f20 & 0x3fffULL); }
    if (p2 != NULL) { *(s32 *)p2 = (s32)((av1_s73ph_gp_00428b10[id].f20 >> 37) & 0x3fffULL); }
#else
    const u8 *arr = (const u8 *)av1_s73ph_gp_00428b10;
    if (arr != NULL) {
        const u8 *slot = arr + (s32)id * 0x80;
        u64 v = AV1_RD_U64(slot, 0x20);
        if (p1 != NULL) { AV1_WR_S32(p1, 0, (s32)(v & 0x3fffULL)); }
        if (p2 != NULL) { AV1_WR_S32(p2, 0, (s32)((v >> 37) & 0x3fffULL)); }
    }
#endif
}

/* 0x0025cb48 (44B) */
s32 av1_s73ph_0025cb48(u16 id) {
#if defined(__mips__)
    return (s32)((av1_s73ph_gp_00428b10[id].f20 >> 20) & 0x3fULL);
#else
    const u8 *arr = (const u8 *)av1_s73ph_gp_00428b10;
    if (arr == NULL) { return 0; }
    return (s32)((AV1_RD_U64(arr + (s32)id * 0x80, 0x20) >> 20) & 0x3fULL);
#endif
}

/* 0x0025cc80 (200B) */
void av1_s73ph_0025cc80(u16 id, s32 mode) {
    if (id != 0U) {
#if defined(__mips__)
        Av1S73PhG8Slot80 *slot = &av1_s73ph_gp_00428b10[id];
        u64 v = slot->f30 & ~0x1e0ULL;
        slot->f30 = v;
        switch (mode) {
            case 1: slot->f30 = v | 0x20ULL | 0x40ULL; break;
            case 2: slot->f30 = v | 0x80ULL; break;
            case 3: slot->f30 = v | 0xc0ULL; break;
            case 4: slot->f30 = v | 0x20ULL | 0x100ULL; break;
            case 5: slot->f30 = v | 0x20ULL | 0x140ULL; break;
            default: break;
        }
#else
        if (av1_s73ph_gp_00428b10 != NULL) {
            u8 *slot = (u8 *)av1_s73ph_gp_00428b10 + (s32)id * 0x80;
            u64 v = AV1_RD_U64(slot, 0x30) & ~0x1e0ULL;
            AV1_WR_U64(slot, 0x30, v);
            switch (mode) {
                case 1: AV1_WR_U64(slot, 0x30, v | 0x60ULL); break;
                case 2: AV1_WR_U64(slot, 0x30, v | 0x80ULL); break;
                case 3: AV1_WR_U64(slot, 0x30, v | 0xc0ULL); break;
                case 4: AV1_WR_U64(slot, 0x30, v | 0x120ULL); break;
                case 5: AV1_WR_U64(slot, 0x30, v | 0x160ULL); break;
                default: break;
            }
        }
#endif
    }
}

/* 0x0025cf78 (76B) */
void av1_s73ph_0025cf78(void) {
    u64 v;
    if (av1_s73ph_gp_00428ad0 == 32) {
        av1_s73ph_c_003949b0_v0();
    }
    v = 0x4aULL;
    AV1_WR_U64(AV1_OFF(av1_s73ph_gp_00428ad4, av1_s73ph_gp_00428ad0 << 4), 8, v);
    AV1_WR_U64(AV1_OFF(av1_s73ph_gp_00428ad4, av1_s73ph_gp_00428ad0 << 4), 0, 0ULL);
    av1_s73ph_gp_00428ad0++;
}

/* 0x00257b70 (188B) */
void av1_s73ph_00257b70(s32 x, s32 y, s32 w, s32 h) {
    u64 v;
    s32 n;
    u8 *slot;
    av1_s73ph_c_00257688_viii(x, y, w, h);
    v = ((u64)(u32)x) |
        ((u64)(u32)(x + w - 1) << 16) |
        ((u64)(u32)y << 32) |
        ((u64)(u32)(y + h - 1) << 48);
    AV1_WR_U64(av1_s73ph_g_003e58e0, 0, v);
    if (av1_s73ph_gp_00428ad0 == 32) {
        av1_s73ph_c_003949b0_v0();
    }
    n = av1_s73ph_gp_00428ad0;
    slot = AV1_OFF(av1_s73ph_gp_00428ad4, n << 4);
    AV1_WR_U64(slot, 0, v);
    AV1_WR_U64(slot, 8, 64ULL);
    av1_s73ph_gp_00428ad0 = n + 1;
}

/* 0x00257c30 (200B) */
void av1_s73ph_00257c30(void) {
    s32 sp = av1_s73ph_gp_00428ae0;
    s32 d = av1_s73ph_gp_00428ae8[sp] + 1;
    av1_s73ph_gp_00428ae8[sp] = d;
#if defined(__mips__)
    {
        Av1S73PhG8Slot40 *dst = (Av1S73PhG8Slot40 *)(av1_s73ph_g_00436f30 + sp * 192 + (d << 6));
        Av1S73PhG8Slot40 *src = (Av1S73PhG8Slot40 *)(av1_s73ph_g_00436ef0 + sp * 192 + (d << 6));
        *dst = *src;
    }
#else
    memcpy(av1_s73ph_g_00436f30 + sp * 192 + (d << 6), av1_s73ph_g_00436ef0 + sp * 192 + (d << 6), 64);
#endif
}

/* 0x00257d70 (48B) */
void *av1_s73ph_00257d70(s32 idx) {
    return &((u8 (*)[3][64])av1_s73ph_g_00436f30)[idx][av1_s73ph_gp_00428ae8[idx]];
}

/* 0x00257cf8 (120B) */
void av1_s73ph_00257cf8(void) {
    s32 sp = av1_s73ph_gp_00428ae0;
    av1_s73ph_gp_00428af8[sp] = 0U;
    av1_s73ph_gp_00428ae8[sp] = av1_s73ph_gp_00428ae8[sp] - 1;
    if (sp == 0) {
        av1_s73ph_c_00377398_pp(av1_s73ph_00257d70(0));
        av1_s73ph_gp_00428afb = 1U;
    } else if (sp == 2) {
        av1_s73ph_c_00377418_pp(av1_s73ph_00257d70(2));
        av1_s73ph_gp_00428afb = 1U;
    }
}

/* 0x00257e10 (104B) */
void av1_s73ph_00257e10(void *obj) {
    s32 n = av1_s73ph_gp_004289e0;
    if (n < 4 && (AV1_RD_U32(obj, 0) & 1U) != 0U) {
        av1_s73ph_g_0042cbe8[n] = obj;
        av1_s73ph_gp_00428afc = 1;
        av1_s73ph_c_00398068_viii(n, 1, (s32)(AV1_RD_U32(obj, 0) & 6U));
        av1_s73ph_gp_004289e0++;
    }
}

/* 0x00275c50 (176B) */
void av1_s73ph_00275c50(u32 val) {
    s32 z;
    av1_s73ph_g_0042ccc8 = val;
    for (z = 0; z < av1_s73ph_g_0042ccb4 + 1; z++) {
        s32 x;
        for (x = 0; x < av1_s73ph_g_0042ccb8 + 1; x++) {
            u8 *p = AV1_RD_PTR32(av1_s73ph_g_0042ccb0, 0);
            s32 idx = z * av1_s73ph_g_0042ccb8 + z + x;
            u8 *base = AV1_RD_PTR32(p, 0x28);
            s32 off = idx * AV1_RD_S32(p, 0x2c) + AV1_RD_S32(p, 0x54);
            AV1_WR_U32(AV1_OFF(base, off), 0, val);
        }
    }
}

/* 0x0025aa48 (212B) */
void av1_s73ph_0025aa48(void) {
    s32 n = av1_s73ph_gp_00428b14;
    av1_s73ph_gp_00428b1c = n;
    if (n > 0) {
#if defined(__mips__)
        Av1S73PhG8Slot80 *arr = av1_s73ph_gp_00428b10;
        if ((arr[n - 1].f74 & 0x20U) == 0U) {
            do {
                n--;
            } while (n > 0 && (arr[n - 1].f74 & 0x20U) == 0U);
            av1_s73ph_gp_00428b1c = n;
        }
#else
        u8 *arr = (u8 *)av1_s73ph_gp_00428b10;
        while (n > 0 && (AV1_RD_U16(arr, (n << 7) - 12) & 0x20U) == 0U) {
            n--;
        }
        av1_s73ph_gp_00428b1c = n;
#endif
    }
    if (av1_s73ph_gp_00428b1c != 0) {
        s32 cnt;
        void *dst = av1_s73ph_c_0021ca78_piii((u32)(av1_s73ph_gp_00428b1c << 7), 16U, 0U);
        av1_s73ph_gp_00428b18 = dst;
        av1_s73ph_c_00380c84_vppi(dst, av1_s73ph_gp_00428b10, av1_s73ph_gp_00428b1c << 7);
        cnt = av1_s73ph_gp_00428b1c;
        if (cnt > 0) {
#if defined(__mips__)
            Av1S73PhG8Slot80 *cur = (Av1S73PhG8Slot80 *)av1_s73ph_gp_00428b18;
            do {
                u16 f = cur->f74;
                if ((f & 0x21U) == 1U) {
                    cur->f74 = (u16)(f & 0xfffeU);
                }
                cur++;
                cnt--;
            } while (cnt != 0);
#else
            u8 *cur = (u8 *)av1_s73ph_gp_00428b18;
            do {
                u16 f = AV1_RD_U16(cur, 0x74);
                if ((f & 0x21U) == 1U) {
                    AV1_WR_U16(cur, 0x74, (u16)(f & 0xfffeU));
                }
                cur = AV1_OFF(cur, 0x80);
                cnt--;
            } while (cnt != 0);
#endif
        }
    }
}

/* 0x0025ce98 (220B) */
void av1_s73ph_0025ce98(u16 id, s32 skip) {
    s32 tmp = 0;
    s32 w = av1_s73ph_c_0025c840_iu(id);
    s32 h = av1_s73ph_c_0025c9a0_iu(id);
    s32 f;
    av1_s73ph_0025c7e8(id, &tmp, NULL);
    f = av1_s73ph_0025cb48(id);
    av1_s73ph_c_0024f668_v4(tmp, w, h, f);
    av1_s73ph_00257b70(0, 0, w, h);
    if (skip == 0) {
        s32 n;
        u8 *slot;
        if (av1_s73ph_gp_00428ad0 == 32) {
            av1_s73ph_c_003949b0_v0();
        }
        n = av1_s73ph_gp_00428ad0;
        slot = AV1_OFF(av1_s73ph_gp_00428ad4, n << 4);
        AV1_WR_U64(slot, 0, 1ULL);
        AV1_WR_U64(slot, 8, 74ULL);
        av1_s73ph_gp_00428ad0 = n + 1;
    }
}
