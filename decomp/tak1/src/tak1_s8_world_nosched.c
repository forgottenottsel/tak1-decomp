#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 8 World / Stage (-G0 -fno-schedule-insns -snas -fno-common). */

#if defined(__mips__)
typedef unsigned int av1_s8wh_u128 __attribute__((mode(TI)));
typedef u32 av1_s8wh_uptr;
static __inline__ av1_s8wh_u128 av1_s8wh_u128_zero(void) { return 0; }
#define AV1_RD_PTR(b, o)      (*(u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_CPTR(b, o)     (*(const u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_S16(b, o)      (*(const s16 *)((const u8 *)(b) + (o)))
#define AV1_WR_U8(b, o, v)    (*(u8 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_S32(b, o, v)   (*(s32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U128(b, o, v)  (*(av1_s8wh_u128 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_PTR32(b, o, v) (*(const void **)((u8 *)(b) + (o)) = (v))
#define AV1_OFF(b, o)         ((u8 *)(b) + (o))
#define AV1_VCALL(vt, o, T)   (*(const T *)((const u8 *)(vt) + (o)))
#else
#include <stdint.h>
#include <string.h>
typedef struct OPENTAK_ALIGNED(16) { u64 lo; u64 hi; } av1_s8wh_u128;
typedef uintptr_t av1_s8wh_uptr;
static __attribute__((unused)) inline av1_s8wh_u128 av1_s8wh_u128_zero(void) { av1_s8wh_u128 z = { 0ULL, 0ULL }; return z; }
extern void av1_s8wh_ptr32_write(void *base, s32 off, const void *val);
extern u8 *av1_s8wh_ptr32_read(const void *base, s32 off);
extern const u8 *av1_s8wh_cptr_read(const void *base, s32 off);
static __attribute__((unused)) inline u8 *av1_s8wh_off(void *b, s32 o) { return (b != NULL) ? ((u8 *)b + o) : NULL; }
static __attribute__((unused)) inline s16 av1_s8wh_rd_s16(const void *b, s32 o) { s16 v; if (b == NULL) { return 0; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static __attribute__((unused)) inline void av1_s8wh_wr_u8(void *b, s32 o, u8 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static __attribute__((unused)) inline void av1_s8wh_wr_s32(void *b, s32 o, s32 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static __attribute__((unused)) inline void av1_s8wh_wr_u128(void *b, s32 o, av1_s8wh_u128 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
#define AV1_RD_PTR(b, o)      av1_s8wh_ptr32_read((b), (o))
#define AV1_RD_CPTR(b, o)     av1_s8wh_cptr_read((b), (o))
#define AV1_RD_S16(b, o)      av1_s8wh_rd_s16((b), (o))
#define AV1_WR_U8(b, o, v)    av1_s8wh_wr_u8((b), (o), (v))
#define AV1_WR_S32(b, o, v)   av1_s8wh_wr_s32((b), (o), (v))
#define AV1_WR_U128(b, o, v)  av1_s8wh_wr_u128((b), (o), (v))
#define AV1_WR_PTR32(b, o, v) av1_s8wh_ptr32_write((b), (o), (v))
#define AV1_OFF(b, o)         av1_s8wh_off((b), (o))
#endif

typedef s32 (*Av1S8whVtI0)(void *self);
#if !defined(__mips__)
static s32 av1_s8wh_noop_i0(void *self) { (void)self; return 0; }
static __attribute__((unused)) inline Av1S8whVtI0 av1_s8wh_rdfn_i0(const void *vt, s32 o) { Av1S8whVtI0 fn; if (vt == NULL) { return av1_s8wh_noop_i0; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s8wh_noop_i0; }
#define AV1_VCALL_I0(vt, o)   (av1_s8wh_rdfn_i0((vt), (o)))
#else
#define AV1_VCALL_I0(vt, o)   AV1_VCALL((vt), (o), Av1S8whVtI0)
#endif
#define AV1_TI0(obj, vo, so)  AV1_VCALL_I0(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_OFF((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))))

extern void av1_s8wh_c_0021d348(void *p);
extern s32 av1_s8wh_c_002be098(const u8 *self, s32 idx);
extern void av1_s8wh_c_002c6620(void *p);

/* 0x002df690 (88 B) */
s32 av1_s8wh_002df690(u8 *self) {
    if (AV1_RD_PTR(self, 4) != NULL) {
        av1_s8wh_c_0021d348(AV1_RD_PTR(self, 4));
    }
    if (AV1_RD_PTR(self, 0xc) != NULL) {
        av1_s8wh_c_0021d348(AV1_RD_PTR(self, 0xc));
    }
    AV1_WR_S32(self, 8, 0);
    AV1_WR_S32(self, 4, 0);
    AV1_WR_S32(self, 0xc, 0);
    return 0;
}

/* 0x002f46f0 (96 B) */
void av1_s8wh_002f46f0(u8 *self) {
    av1_s8wh_c_002c6620(self);
    if (AV1_RD_PTR(self, 0x20) != NULL) {
        av1_s8wh_c_0021d348(AV1_RD_PTR(self, 0x20));
    }
    if (AV1_RD_PTR(self, 0x24) != NULL) {
        av1_s8wh_c_0021d348(AV1_RD_PTR(self, 0x24));
    }
    AV1_WR_S32(self, 0x24, 0);
    AV1_WR_S32(self, 0x14, 0);
    AV1_WR_S32(self, 0x18, 0);
    AV1_WR_S32(self, 0x1c, 0);
    AV1_WR_S32(self, 0x20, 0);
}

/* 0x003042a0 (100 B) */
void av1_s8wh_003042a0(const u8 *self, s32 idx) {
    s32 v = av1_s8wh_c_002be098(self, idx);
    u8 *c = AV1_RD_PTR(self, 0xc8);
    if (v != 0) {
        u8 *p = AV1_RD_PTR((const u8 *)(av1_s8wh_uptr)v, 0xb8);
        AV1_WR_PTR32(c, 0x3dc, p);
        if (p != NULL) {
            AV1_WR_S32(c, 0x28, AV1_TI0(p, 0, 0x30));
        } else {
            AV1_WR_S32(c, 0x28, 0);
        }
    } else {
        AV1_WR_S32(c, 0x28, 0);
        AV1_WR_S32(c, 0x3dc, 0);
    }
}

/* 0x00304640 (40 B) */
void av1_s8wh_00304640(const u8 *self, s32 idx) {
    u8 *obj = (u8 *)(av1_s8wh_uptr)av1_s8wh_c_002be098(self, idx);
    AV1_WR_U128(obj, 0x470, av1_s8wh_u128_zero());
    AV1_WR_U8(obj, 0x468, 0U);
}

/* 0x0032efb0 (32 B) */
void av1_s8wh_0032efb0(u8 *self) {
    av1_s8wh_u128 z = av1_s8wh_u128_zero();
    AV1_WR_U8(self, 0x278, 0U);
    AV1_WR_U128(self, 0x2e0, z);
    AV1_WR_U8(self, 0x275, 0U);
    AV1_WR_U8(self, 0x276, 0U);
    AV1_WR_U8(self, 0x277, 0U);
    AV1_WR_U128(self, 0x90, z);
}
