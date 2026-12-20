#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7.3 Actor / Camera / AI (-G0 -fno-common, ee-gcc-2.95.3-136). */

#if defined(__mips__)
typedef unsigned int Av1S73U128 __attribute__((mode(TI)));
typedef void (*Av1S73V0)(void *self);
typedef void (*Av1S73V1P)(void *self, void *a1);
typedef void (*Av1S73V1I)(void *self, s32 a1);
typedef void (*Av1S73V1F)(void *self, f32 f0);
typedef void (*Av1S73V2PI)(void *self, void *a1, s32 a2);
typedef void (*Av1S73V2PF)(void *self, void *a1, f32 f0);
typedef void (*Av1S73V2PP)(void *self, void *a1, void *a2);
typedef s32 (*Av1S73I0)(void *self);
typedef s32 (*Av1S73I1I)(void *self, s32 a1);
typedef s32 (*Av1S73I1P)(void *self, void *a1);
typedef void *(*Av1S73P0)(void *self);
typedef f32 (*Av1S73F0)(void *self);
#define AV1_S73_WR_PTR32(base, off, val) (*(const void **)((u8 *)(base) + (off)) = (const void *)(val))
#define AV1_S73_WR_U8(base, off, val)    (*(u8 *)((u8 *)(base) + (off)) = (val))
#define AV1_S73_WR_S16(base, off, val)   (*(s16 *)((u8 *)(base) + (off)) = (val))
#define AV1_S73_WR_U16(base, off, val)   (*(u16 *)((u8 *)(base) + (off)) = (val))
#define AV1_S73_WR_S32(base, off, val)   (*(s32 *)((u8 *)(base) + (off)) = (val))
#define AV1_S73_WR_U32(base, off, val)   (*(u32 *)((u8 *)(base) + (off)) = (val))
#define AV1_S73_WR_U64(base, off, val)   (*(u64 *)((u8 *)(base) + (off)) = (val))
#define AV1_S73_WR_F32(base, off, val)   (*(f32 *)((u8 *)(base) + (off)) = (val))
#define AV1_S73_WR_U128(base, off, val)  (*(Av1S73U128 *)((u8 *)(base) + (off)) = (val))
#define AV1_S73_RD_PTR(base, off)        (*(void **)((const u8 *)(base) + (off)))
#define AV1_S73_RD_U8P(base, off)        (*(u8 **)((const u8 *)(base) + (off)))
#define AV1_S73_RD_CPTR(base, off)       (*(const u8 **)((const u8 *)(base) + (off)))
#define AV1_S73_RD_U8(base, off)         (*(const u8 *)((const u8 *)(base) + (off)))
#define AV1_S73_RD_S16(base, off)        (*(const s16 *)((const u8 *)(base) + (off)))
#define AV1_S73_RD_U16(base, off)        (*(const u16 *)((const u8 *)(base) + (off)))
#define AV1_S73_RD_S32(base, off)        (*(const s32 *)((const u8 *)(base) + (off)))
#define AV1_S73_RD_U32(base, off)        (*(const u32 *)((const u8 *)(base) + (off)))
#define AV1_S73_RD_U64(base, off)        (*(const u64 *)((const u8 *)(base) + (off)))
#define AV1_S73_RD_F32(base, off)        (*(const f32 *)((const u8 *)(base) + (off)))
#define AV1_S73_RD_U128(base, off)       (*(const Av1S73U128 *)((const u8 *)(base) + (off)))
#define AV1_S73_VCALL_V0(vt, off, obj)        ((*(Av1S73V0 *)((vt) + (off)))((obj)))
#define AV1_S73_VCALL_V1P(vt, off, obj, a1)   ((*(Av1S73V1P *)((vt) + (off)))((obj), (a1)))
#define AV1_S73_VCALL_I0(vt, off, obj)        ((*(Av1S73I0 *)((vt) + (off)))((obj)))
#define AV1_S73_PTR2S32(x)                    ((s32)(x))
#define AV1_S73_OFF(base, off)                ((u8 *)(base) + (off))
static __inline__ f32 av1_s73_maxf(f32 a, f32 b) { f32 r; __asm__("max.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static __inline__ f32 av1_s73_minf(f32 a, f32 b) { f32 r; __asm__("min.s %0, %1, %2" : "=f"(r) : "f"(a), "f"(b)); return r; }
static __inline__ f32 av1_s73_absf(f32 a) { f32 r; __asm__("abs.s %0, %1" : "=f"(r) : "f"(a)); return r; }
static __inline__ f32 av1_s73_sqrtf(f32 a) { f32 r; __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(a)); return r; }
#else
#include <math.h>
#include <stdint.h>
#include <string.h>

typedef struct OPENTAK_ALIGNED(16) {
    u64 lo;
    u64 hi;
} Av1S73U128;

typedef void (*Av1S73V0)(void *self);
typedef void (*Av1S73V1P)(void *self, void *a1);
typedef void (*Av1S73V1I)(void *self, s32 a1);
typedef void (*Av1S73V1F)(void *self, f32 f0);
typedef void (*Av1S73V2PI)(void *self, void *a1, s32 a2);
typedef void (*Av1S73V2PF)(void *self, void *a1, f32 f0);
typedef void (*Av1S73V2PP)(void *self, void *a1, void *a2);
typedef s32 (*Av1S73I0)(void *self);
typedef s32 (*Av1S73I1I)(void *self, s32 a1);
typedef s32 (*Av1S73I1P)(void *self, void *a1);
typedef void *(*Av1S73P0)(void *self);
typedef f32 (*Av1S73F0)(void *self);

extern void av1_s73ac_ptr32_write(void *base, s32 off, const void *val);
extern void *av1_s73ac_ptr32_read(const void *base, s32 off);
extern void *av1_s73ac_ptr_read(const void *base, s32 off);

static inline void av1_s73_wr_ptr32(void *base, s32 off, const void *val) {
    av1_s73ac_ptr32_write(base, off, val);
}
static inline void av1_s73_wr_u8(void *base, s32 off, u8 val) {
    if (base == NULL) return;
    *((u8 *)base + off) = val;
}
static __attribute__((unused)) inline void av1_s73_wr_s16(void *base, s32 off, s16 val) {
    if (base == NULL) return;
    memcpy((u8 *)base + off, &val, sizeof(val));
}
static __attribute__((unused)) inline void av1_s73_wr_u16(void *base, s32 off, u16 val) {
    if (base == NULL) return;
    memcpy((u8 *)base + off, &val, sizeof(val));
}
static inline void av1_s73_wr_s32(void *base, s32 off, s32 val) {
    if (base == NULL) return;
    memcpy((u8 *)base + off, &val, sizeof(val));
}
static inline void av1_s73_wr_u32(void *base, s32 off, u32 val) {
    if (base == NULL) return;
    memcpy((u8 *)base + off, &val, sizeof(val));
}
static __attribute__((unused)) inline void av1_s73_wr_u64(void *base, s32 off, u64 val) {
    if (base == NULL) return;
    memcpy((u8 *)base + off, &val, sizeof(val));
}
static inline void av1_s73_wr_f32(void *base, s32 off, f32 val) {
    if (base == NULL) return;
    memcpy((u8 *)base + off, &val, sizeof(val));
}
static __attribute__((unused)) inline void av1_s73_wr_u128(void *base, s32 off, Av1S73U128 val) {
    if (base == NULL) return;
    memcpy((u8 *)base + off, &val, sizeof(val));
}
static inline void *av1_s73_rd_ptr(const void *base, s32 off) {
    return av1_s73ac_ptr_read(base, off);
}
static inline u8 *av1_s73_rd_u8p(const void *base, s32 off) {
    return (u8 *)av1_s73ac_ptr_read(base, off);
}
static inline const u8 *av1_s73_rd_cptr(const void *base, s32 off) {
    return (const u8 *)av1_s73ac_ptr_read(base, off);
}
static inline u8 av1_s73_rd_u8(const void *base, s32 off) {
    if (base == NULL) return 0U;
    return *((const u8 *)base + off);
}
static inline s16 av1_s73_rd_s16(const void *base, s32 off) {
    s16 v;
    if (base == NULL) return 0;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
static __attribute__((unused)) inline u16 av1_s73_rd_u16(const void *base, s32 off) {
    u16 v;
    if (base == NULL) return 0U;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
static inline s32 av1_s73_rd_s32(const void *base, s32 off) {
    s32 v;
    if (base == NULL) return 0;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
static inline u32 av1_s73_rd_u32(const void *base, s32 off) {
    u32 v;
    if (base == NULL) return 0U;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
static __attribute__((unused)) inline u64 av1_s73_rd_u64(const void *base, s32 off) {
    u64 v;
    if (base == NULL) return 0U;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
static inline f32 av1_s73_rd_f32(const void *base, s32 off) {
    f32 v;
    if (base == NULL) return 0.0f;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
static __attribute__((unused)) inline Av1S73U128 av1_s73_rd_u128(const void *base, s32 off) {
    Av1S73U128 v;
    v.lo = 0U;
    v.hi = 0U;
    if (base == NULL) return v;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
static inline void av1_s73_vcall_v0(const u8 *vt, s32 off, void *obj) {
    Av1S73V0 fn;
    if (vt == NULL || obj == NULL) return;
    memcpy(&fn, vt + off, sizeof(fn));
    if (fn != NULL) fn(obj);
}
static inline void av1_s73_vcall_v1p(const u8 *vt, s32 off, void *obj, void *a1) {
    Av1S73V1P fn;
    if (vt == NULL || obj == NULL) return;
    memcpy(&fn, vt + off, sizeof(fn));
    if (fn != NULL) fn(obj, a1);
}
static inline s32 av1_s73_vcall_i0(const u8 *vt, s32 off, void *obj) {
    Av1S73I0 fn;
    if (vt == NULL || obj == NULL) return 0;
    memcpy(&fn, vt + off, sizeof(fn));
    return (fn != NULL) ? fn(obj) : 0;
}
static inline u8 *av1_s73_off(u8 *base, s32 off) {
    return (base != NULL) ? (base + off) : NULL;
}
static inline f32 av1_s73_maxf(f32 a, f32 b) { return (a > b) ? a : b; }
static inline f32 av1_s73_minf(f32 a, f32 b) { return (a < b) ? a : b; }
static inline f32 av1_s73_absf(f32 a) { return fabsf(a); }
static inline f32 av1_s73_sqrtf(f32 a) { return sqrtf(a); }
#define AV1_S73_WR_PTR32(base, off, val) av1_s73_wr_ptr32((base), (off), (val))
#define AV1_S73_WR_U8(base, off, val)    av1_s73_wr_u8((base), (off), (val))
#define AV1_S73_WR_S16(base, off, val)   av1_s73_wr_s16((base), (off), (val))
#define AV1_S73_WR_U16(base, off, val)   av1_s73_wr_u16((base), (off), (val))
#define AV1_S73_WR_S32(base, off, val)   av1_s73_wr_s32((base), (off), (val))
#define AV1_S73_WR_U32(base, off, val)   av1_s73_wr_u32((base), (off), (val))
#define AV1_S73_WR_U64(base, off, val)   av1_s73_wr_u64((base), (off), (val))
#define AV1_S73_WR_F32(base, off, val)   av1_s73_wr_f32((base), (off), (val))
#define AV1_S73_WR_U128(base, off, val)  av1_s73_wr_u128((base), (off), (val))
#define AV1_S73_RD_PTR(base, off)        av1_s73_rd_ptr((base), (off))
#define AV1_S73_RD_U8P(base, off)        av1_s73_rd_u8p((base), (off))
#define AV1_S73_RD_CPTR(base, off)       av1_s73_rd_cptr((base), (off))
#define AV1_S73_RD_U8(base, off)         av1_s73_rd_u8((base), (off))
#define AV1_S73_RD_S16(base, off)        av1_s73_rd_s16((base), (off))
#define AV1_S73_RD_U16(base, off)        av1_s73_rd_u16((base), (off))
#define AV1_S73_RD_S32(base, off)        av1_s73_rd_s32((base), (off))
#define AV1_S73_RD_U32(base, off)        av1_s73_rd_u32((base), (off))
#define AV1_S73_RD_U64(base, off)        av1_s73_rd_u64((base), (off))
#define AV1_S73_RD_F32(base, off)        av1_s73_rd_f32((base), (off))
#define AV1_S73_RD_U128(base, off)       av1_s73_rd_u128((base), (off))
#define AV1_S73_VCALL_V0(vt, off, obj)        av1_s73_vcall_v0((vt), (off), (obj))
#define AV1_S73_VCALL_V1P(vt, off, obj, a1)   av1_s73_vcall_v1p((vt), (off), (obj), (a1))
#define AV1_S73_VCALL_I0(vt, off, obj)        av1_s73_vcall_i0((vt), (off), (obj))
#define AV1_S73_PTR2S32(x)                    ((s32)(uintptr_t)(x))
#define AV1_S73_OFF(base, off)                av1_s73_off((u8 *)(base), (off))
#endif

typedef struct {
    void *a;
    u8 b;
} Av1S73Tbl8;

typedef struct {
    u8 pad[0x10];
    s32 f10;
    u8 pad2[0xc];
} Av1S73Entry32;

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
} Av1S73Flag12;

extern void av1_s73ac_00122c08(void *a0, void *a1, u8 a2);
extern void av1_s73ac_00122d18(void *a0, void *a1, u8 a2);
extern void av1_s73ac_00122e28(void *a0, void *a1, u8 a2);
extern void av1_s73ac_0014fbf8(void *a0);
extern void *av1_s73ac_00151690(void *a0, s32 a1);
extern void av1_s73ac_00196fa8(void);
extern s32 av1_s73ac_00199388(void *a0);
extern void av1_s73ac_001a0b38(void *a0);
extern void av1_s73ac_001a42e0(void);
extern void av1_s73ac_001b9458(void *a0, void *a1);
extern void av1_s73ac_001be208(void *a0, const void *a1, s32 a2, f32 f0);
extern void *av1_s73ac_001c1950(Av1S73U128 a0);
extern void av1_s73ac_001c19a0(void *a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern void av1_s73ac_001c39d0(void *a0, s32 a1);
extern void av1_s73ac_001c3ad8(void *a0, s32 a1);
extern void av1_s73ac_001c48a8(void *a0, s32 a1);
extern void av1_s73ac_001c8f28(void *a0, void *a1, void *a2);
extern void av1_s73ac_001dc768(void *a0, void *a1, void *a2);
extern void av1_s73ac_001e0548(void *a0);
extern void av1_s73ac_001f22e8(void *a0);
extern s32 av1_s73ac_001f7f20(void *a0);
extern void av1_s73ac_001f9218(void *a0, void *a1, void *a2);
extern void av1_s73ac_00208d90(void *a0, void *a1, void *a2);
extern void av1_s73ac_00209d08(void *a0);
extern void av1_s73ac_0021d348(void *a0);
extern s32 av1_s73ac_0021ff30(void);
extern void av1_s73ac_00224310(void *a0);
extern void *av1_s73ac_00226b80(void *a0, s32 a1);
extern void av1_s73ac_00268f78(void *a0, s32 a1);
extern void av1_s73ac_002bdf98(void *a0, void *a1, s32 a2);
extern void *av1_s73ac_002be098(void *a0, void *a1);
extern f32 av1_s73ac_002be0f8(void *a0);
extern f32 av1_s73ac_002be0f8_p(void *a0, void *a1);
extern void *av1_s73ac_002be150(void *a0, void *a1, void *a2);
extern void av1_s73ac_002bfd60(void *a0);
extern void av1_s73ac_002c3768(void *a0, void *a1, u32 a2);
extern void av1_s73ac_002c4578(void *a0, void *a1);
extern void av1_s73ac_002c4b80(void *a0, void *a1, s32 a2);
extern s32 av1_s73ac_002c5ee0(void *a0, void *a1, void *a2);
extern void *av1_s73ac_002df5d8(void *a0);
extern void av1_s73ac_0030bc98(void *a0, void *a1);
extern void av1_s73ac_0030d218(void *a0);
extern void av1_s73ac_0030e3a8(void *a0);
extern void av1_s73ac_0031e248(void *a0, void *a1, void *a2, void *a3, void *a4, f32 f0);
extern void av1_s73ac_00324b80(void *a0, void *a1);
extern void av1_s73ac_0032d7e0(void *a0);
extern void av1_s73ac_0032ee80(void *a0);
extern void av1_s73ac_0034e128(void *a0);
void av1_s73ac_001afe90(u8 *self, f32 f0, f32 f1);

extern Av1S73Entry32 av1_s73ac_arr_003e2d58[];
extern Av1S73Tbl8 av1_s73ac_tbl_003fc0b0[];
extern u8 av1_s73ac_vt_003fe3f8[];
extern u8 av1_s73ac_vt_003fe4c0[];
extern u8 av1_s73ac_vt_003fe4e0[];
extern u8 av1_s73ac_vt_003fe588[];
extern u8 av1_s73ac_vt_003fead8[];
extern u8 av1_s73ac_vt_003feb80[];
extern u8 av1_s73ac_vt_003feba0[];
extern u8 av1_s73ac_vt_003fed68[];
extern u8 av1_s73ac_vt_00400450[];
extern u8 av1_s73ac_vt_00400470[];
extern u8 av1_s73ac_vt_00400518[];
extern u8 av1_s73ac_vt_00401620[];
extern u8 av1_s73ac_vt_004017d8[];
extern u8 av1_s73ac_vt_004019c0[];
extern u8 av1_s73ac_vt_00401a40[];
extern u8 av1_s73ac_vt_00401bb0[];
extern u8 av1_s73ac_vt_00403e70[];
extern Av1S73Flag12 av1_s73ac_arr_0040d028[];
extern Av1S73Flag12 av1_s73ac_arr_0040d0b8[];
extern u8 av1_s73ac_vt_00411728[];
extern f32 av1_s73ac_g_00423ea0;
extern u8 av1_s73ac_str_00426e48[];
extern u8 *av1_s73ac_g_0042820c;
extern u8 *av1_s73ac_g_0042b988;
extern u8 av1_s73ac_g_0042c8d0[];
extern u8 av1_s73ac_g_0042c8e0[];
extern u8 av1_s73ac_g_0042c900[];
extern u8 av1_s73ac_g_0042c930[];
extern s32 av1_s73ac_arr_0042cab8[];
extern u8 av1_s73ac_g_0042cdf0[];
extern u8 av1_s73ac_g_004442a8[];
extern u8 av1_s73ac_g_00444350[];

/* 0x001f9da8 (20 B) */
void av1_s73ac_001f9da8(void *a0, u8 *a1) {
    (void)a0;
    if (AV1_S73_RD_U8(a1, 0x109) != 0U) {
        AV1_S73_WR_U8(a1, 0x108, 0U);
    }
}

/* 0x001c2730 (32 B) */
void av1_s73ac_001c2730(u8 *self, u32 a1, s32 a2, s32 a3) {
    u8 flag = (a2 != 0 && a1 != 0U) ? 1U : 0U;
    AV1_S73_WR_U32(self, 4, a1);
    AV1_S73_WR_U8(self, 0xa, (u8)a3);
    AV1_S73_WR_U8(self, 9, flag);
    AV1_S73_WR_U8(self, 8, flag);
}

/* 0x001a49f0 (44 B) */
void av1_s73ac_001a49f0(u8 *self, f32 f0) {
    f32 d = AV1_S73_RD_F32(self, 0xd0);
    f32 v = AV1_S73_RD_F32(self, 0x74);
    f32 hi = 1.0f;
    f32 lo = 0.0f;
    v = v + (f0 / d);
    v = av1_s73_maxf(v, lo);
    v = av1_s73_minf(v, hi);
    AV1_S73_WR_F32(self, 0x74, v);
}

/* 0x001c2b28 (56 B) */
f32 av1_s73ac_001c2b28(f32 x, f32 y) {
    f32 d = av1_s73_sqrtf(x * x + y * y);
    if (1.0f < d) {
        d = 1.0f;
    }
    return d;
}

/* 0x001a4240 (60 B) */
void *av1_s73ac_001a4240(u8 *self) {
    av1_s73ac_002df5d8(self);
    AV1_S73_WR_U32(self, 0x94, 0U);
    AV1_S73_WR_PTR32(self, 0x40, av1_s73ac_vt_003fed68);
    av1_s73ac_001a42e0();
    return self;
}

/* 0x001c2ac8 (60 B) */
s32 av1_s73ac_001c2ac8(f32 x, f32 y) {
    s32 ret = 0;
    if (av1_s73_absf(x) < 0.0001f && av1_s73_absf(y) < 0.0001f) {
        ret = 1;
    }
    return ret;
}

/* 0x00203480 (60 B) */
s32 av1_s73ac_00203480(u8 *self) {
    u8 *p = AV1_S73_RD_U8P(self, 0x5c);
    if (p == AV1_S73_OFF(self, 0x70)) {
        return 0;
    }
    if (p == AV1_S73_OFF(self, 0x200)) {
        return 1;
    }
    if (p == AV1_S73_OFF(self, 0x3a0)) {
        return 2;
    }
    return 1;
}

/* 0x001fc760 (64 B) */
s32 av1_s73ac_001fc760(u8 *self) {
    u8 *p0 = AV1_S73_RD_U8P(self, 0);
    if (AV1_S73_RD_U32(p0, 0x3e3c) == 0U) {
        return 0;
    } else {
        u8 *p9c = AV1_S73_OFF(AV1_S73_RD_U8P(self, 0x9c), 0x18);
        AV1_S73_WR_PTR32(self, 8, AV1_S73_OFF(self, 0xb8));
        AV1_S73_WR_PTR32(self, 0xfc, NULL);
        AV1_S73_WR_PTR32(self, 0x30, p9c);
        AV1_S73_WR_PTR32(self, 0xc, NULL);
        AV1_S73_WR_PTR32(self, 0x10, p9c);
        AV1_S73_WR_PTR32(self, 0x14, NULL);
        return 1;
    }
}

/* 0x001ee3f8 (60 B) */
void av1_s73ac_001ee3f8(u8 *self) {
    f32 f = av1_s73ac_002be0f8(AV1_S73_RD_PTR(AV1_S73_RD_U8P(self, 0), 0xa4));
    u8 *p = AV1_S73_RD_U8P(self, 0x314);
    AV1_S73_WR_U8(p, 0xb0, 1U);
    AV1_S73_WR_F32(p, 0xb4, f);
}

/* 0x001e17a0 (68 B) */
void av1_s73ac_001e17a0(u8 *self, s32 a1) {
    u8 *p;
    switch (a1) {
        case 0:
            p = AV1_S73_OFF(self, 0x10);
            break;
        case 1:
            p = AV1_S73_OFF(self, 0x13c);
            break;
        case 2:
            p = AV1_S73_OFF(self, 0x290);
            break;
        default:
            return;
    }
    AV1_S73_WR_PTR32(self, 8, p);
    AV1_S73_WR_PTR32(self, 0xc, p);
}

/* 0x001f7ed8 (68 B) */
void av1_s73ac_001f7ed8(u8 *self) {
    s32 v = av1_s73ac_001f7f20(self);
    av1_s73ac_001be208(AV1_S73_RD_PTR(self, 0), av1_s73ac_str_00426e48, 0, (f32)v);
}

/* 0x001d3070 (72 B) */
void *av1_s73ac_001d3070(u8 *self) {
    u8 *sub = AV1_S73_OFF(self, 0x10);
    const u8 *vt;
    AV1_S73_WR_PTR32(self, 0x1380, NULL);
    AV1_S73_WR_PTR32(self, 0x1384, sub);
    AV1_S73_WR_PTR32(self, 0x1388, sub);
    vt = AV1_S73_RD_CPTR(sub, 4);
    AV1_S73_VCALL_V0(vt, 0x34, AV1_S73_OFF(sub, AV1_S73_RD_S16(vt, 0x30)));
    return AV1_S73_RD_PTR(self, 0x1384);
}

/* 0x0016c9f8 (76 B) */
void av1_s73ac_0016c9f8(void *self, void *a1) {
    av1_s73ac_001afe90(av1_s73ac_00226b80(AV1_S73_OFF(av1_s73ac_g_0042820c, 0x74), 10), av1_s73ac_002be0f8_p(self, a1), av1_s73ac_g_00423ea0);
}

/* 0x0016dd40 (80 B) */
void av1_s73ac_0016dd40(void *self, void *a1) {
    u8 *v = (u8 *)av1_s73ac_002be098(self, a1);
    u8 *p = AV1_S73_RD_U8P(v, 0x1fd4);
    av1_s73ac_002bdf98(self, a1, (p != AV1_S73_OFF(v, 0x1fe0)) ? (s32)AV1_S73_RD_U8(p, 0x1b0) : 0);
}

/* 0x00199128 (80 B) */
void av1_s73ac_00199128(u8 *self) {
    if ((AV1_S73_RD_U8(self, 0x834) & 1U) != 0U) {
        av1_s73ac_00196fa8();
        av1_s73ac_0032d7e0(self);
        av1_s73ac_002bfd60(AV1_S73_RD_PTR(AV1_S73_RD_U8P(self, 0xa4), 0xc));
    }
}

/* 0x001a15c0 (80 B) */
s32 av1_s73ac_001a15c0(u8 *self) {
    if (av1_s73ac_00199388(self) != 0) {
        AV1_S73_WR_U32(self, 0x788, AV1_S73_RD_U32(self, 0x2c0));
        av1_s73ac_002c3768(av1_s73ac_g_004442a8, AV1_S73_OFF(self, 0x200), 0x20000U);
        return 1;
    }
    return 0;
}

/* 0x001afe90 (80 B) */
void av1_s73ac_001afe90(u8 *self, f32 f0, f32 f1) {
    if (AV1_S73_RD_U8(self, 0x158) == 0U) {
        f32 hi = f0 + 0.7f;
        f32 lo = f0 + (-0.3f);
        f32 prev = AV1_S73_RD_F32(self, 0x140);
        AV1_S73_WR_F32(self, 0x14c, f1);
        AV1_S73_WR_F32(self, 0x150, prev);
        AV1_S73_WR_U8(self, 0x158, 1U);
        AV1_S73_WR_F32(self, 0x144, lo);
        AV1_S73_WR_F32(self, 0x13c, hi);
        AV1_S73_WR_F32(self, 0x140, f0);
    }
}

/* 0x001bd128 (80 B) */
void *av1_s73ac_001bd128(u8 *self, void *a1) {
    if (a1 != AV1_S73_RD_PTR(self, 0x28)) {
        u8 *p = AV1_S73_RD_U8P(self, 0x428);
        const u8 *vt = AV1_S73_RD_CPTR(p, 4);
        if (AV1_S73_VCALL_I0(vt, 0x7c, AV1_S73_OFF(p, AV1_S73_RD_S16(vt, 0x78))) == 0) {
            return AV1_S73_OFF(self, 0x1f0);
        }
    }
    return NULL;
}

/* 0x001c2d68 (80 B) */
void av1_s73ac_001c2d68(u8 *self) {
    u8 *p;
    av1_s73ac_002c4578(av1_s73ac_g_00444350, AV1_S73_OFF(self, 4));
    p = AV1_S73_RD_U8P(self, 0);
    AV1_S73_WR_U8(self, 8, 1U);
    AV1_S73_WR_PTR32(self, 0xc, AV1_S73_RD_PTR(p, 0xa4));
    AV1_S73_WR_PTR32(self, 0x10, AV1_S73_RD_PTR(p, 0xbc));
    AV1_S73_WR_PTR32(self, 0x84, NULL);
}

/* 0x001d5eb0 (80 B) */
void av1_s73ac_001d5eb0(u8 *self) {
    AV1_S73_WR_PTR32(self, 0x98, AV1_S73_OFF(self, 0xa0));
    AV1_S73_WR_PTR32(self, 0x10, AV1_S73_OFF(self, 0xb0));
    AV1_S73_WR_PTR32(self, 0x18, AV1_S73_OFF(self, 0xc0));
    AV1_S73_WR_PTR32(self, 8, AV1_S73_OFF(self, 0xd0));
    AV1_S73_WR_PTR32(self, 0x28, AV1_S73_OFF(self, 0xe0));
    AV1_S73_WR_PTR32(self, 0x14, AV1_S73_OFF(self, 0xf0));
    AV1_S73_WR_PTR32(self, 0x1c, AV1_S73_OFF(self, 0x100));
    AV1_S73_WR_PTR32(self, 0xc, AV1_S73_OFF(self, 0x110));
    AV1_S73_WR_PTR32(self, 0x2c, AV1_S73_OFF(self, 0x120));
    AV1_S73_WR_PTR32(self, 0x144, NULL);
}

/* 0x001f9898 (80 B) */
s32 av1_s73ac_001f9898(u8 *self, s32 a1) {
    if (a1 > 0) {
        if (a1 < 20) {
            AV1_S73_WR_S32(self, 0x104, a1);
            AV1_S73_WR_U8(self, 0x108, 1U);
            return 1;
        }
        if (a1 == 20) {
            AV1_S73_WR_S32(self, 0x104, 0);
            AV1_S73_WR_U8(self, 0x108, 0U);
            return 1;
        }
    }
    return 0;
}

/* 0x0018f388 (84 B) */
void av1_s73ac_0018f388(u8 *self) {
    if (AV1_S73_RD_U8(self, 0x689) != 0U || AV1_S73_RD_PTR(self, 0x698) != NULL) {
        if (AV1_S73_RD_U8(self, 0x285) == 0U) {
            AV1_S73_WR_U8(self, 0x286, 1U);
            av1_s73ac_0032ee80(self);
        }
    } else {
        av1_s73ac_0030e3a8(self);
    }
}

/* 0x0019a668 (84 B) */
void *av1_s73ac_0019a668(u8 *self) {
    av1_s73ac_00324b80(self, av1_s73ac_g_0042c8d0);
    AV1_S73_WR_PTR32(self, 0x1f0, av1_s73ac_vt_003fe4e0); /* placeholder check */
    AV1_S73_WR_PTR32(self, 0x218, av1_s73ac_vt_003fe4c0);
    AV1_S73_WR_PTR32(self, 0x30, av1_s73ac_vt_003fe588);
    return self;
}

/* 0x0019f1b0 (84 B) */
void *av1_s73ac_0019f1b0(u8 *self) {
    av1_s73ac_00324b80(self, av1_s73ac_g_0042c8e0);
    AV1_S73_WR_PTR32(self, 0x1f0, av1_s73ac_vt_00400470);
    AV1_S73_WR_PTR32(self, 0x218, av1_s73ac_vt_00400450);
    AV1_S73_WR_PTR32(self, 0x30, av1_s73ac_vt_00400518);
    return self;
}

/* 0x001c7128 (84 B) */
void av1_s73ac_001c7128(u8 *self) {
    u8 *p = (u8 *)av1_s73ac_00151690(AV1_S73_OFF(self, 0x40), 1);
    if (p != NULL) {
        u8 *sub = AV1_S73_RD_U8P(p, 0);
        const u8 *vt = AV1_S73_RD_CPTR(sub, 0x60);
        AV1_S73_VCALL_V0(vt, 0x14, AV1_S73_OFF(sub, AV1_S73_RD_S16(vt, 0x10)));
        av1_s73ac_0014fbf8(p);
    }
}

/* 0x001fe190 (84 B) */
void *av1_s73ac_001fe190(u8 *self) {
    u8 *sub = AV1_S73_RD_U8P(self, 0);
    const u8 *vt = AV1_S73_RD_CPTR(sub, 0x10);
    s32 idx = AV1_S73_VCALL_I0(vt, 0x2c, AV1_S73_OFF(sub, AV1_S73_RD_S16(vt, 0x28)));
    return (idx >= 0) ? AV1_S73_OFF(AV1_S73_RD_U8P(self, 0x2c), idx * 40) : NULL;
}

/* 0x00206dd0 (84 B) */
s32 av1_s73ac_00206dd0(u8 *self) {
#if defined(__mips__)
    f32 local[4];
#else
    f32 local[4] = {0.0f, 0.0f, 0.0f, 0.0f};
#endif
    u8 *p = AV1_S73_RD_U8P(AV1_S73_RD_U8P(self, 0), 0x420);
    const u8 *vt = AV1_S73_RD_CPTR(p, 4);
    AV1_S73_VCALL_V1P(vt, 0x14, AV1_S73_OFF(p, AV1_S73_RD_S16(vt, 0x10)), local);
    return (local[0] >= 0.0f);
}

/* 0x0016da50 (88 B) */
void av1_s73ac_0016da50(void *self, void *a1) {
    u8 flag = 0U;
    void *v = av1_s73ac_002be150(self, a1, &flag);
    av1_s73ac_002c4b80(av1_s73ac_g_00444350, v, 0);
    if (flag != 0U && v != NULL) {
        av1_s73ac_0021d348(v);
    }
}

/* 0x00199330 (88 B) */
void *av1_s73ac_00199330(u8 *self) {
    av1_s73ac_0030bc98(self, av1_s73ac_g_0042c900);
    AV1_S73_WR_PTR32(self, 0x1f0, av1_s73ac_vt_003fe4e0);
    AV1_S73_WR_PTR32(self, 0x218, av1_s73ac_vt_003fe4c0);
    AV1_S73_WR_PTR32(self, 0x51c, av1_s73ac_vt_003fe3f8);
    AV1_S73_WR_PTR32(self, 0x30, av1_s73ac_vt_003fe588);
    return self;
}

/* 0x001c6008 (88 B) */
s32 av1_s73ac_001c6008(u8 *self, s32 *a1, s32 *a2) {
    if (AV1_S73_RD_PTR(self, 0x14) == NULL && a1 != NULL && AV1_S73_RD_PTR(self, 0x18) == NULL && a2 != NULL) {
        s32 v1;
        s32 v2;
        AV1_S73_WR_PTR32(self, 0x14, a1);
        AV1_S73_WR_PTR32(self, 0x18, a2);
        v1 = *a1;
        AV1_S73_WR_S32(self, 0x1c, v1);
        v2 = *a2;
        AV1_S73_WR_S32(self, 0x20, v2);
        AV1_S73_WR_S32(self, 0, v1 * v2);
        return 1;
    }
    return 0;
}

/* 0x001820b8 (92 B) */
s32 av1_s73ac_001820b8(void) {
    s32 best = 0;
    s32 i;
    for (i = 0; i < 4; i++) {
        if (av1_s73ac_arr_0042cab8[i] < av1_s73ac_arr_0042cab8[best]) {
            best = i;
        }
    }
    av1_s73ac_arr_0042cab8[best]++;
    return best;
}

/* 0x0018e160 (96 B) */
s32 av1_s73ac_0018e160(u8 *self, void *a1, void *a2) {
    s32 r;
    do {
        r = av1_s73ac_002c5ee0(av1_s73ac_g_0042cdf0, a1, a2);
    } while (r == AV1_S73_RD_S32(self, 0));
    AV1_S73_WR_S32(self, 0, r);
    return r;
}

/* 0x0018ee88 (96 B) */
void av1_s73ac_0018ee88(u8 *self, void *a1) {
    av1_s73ac_0030d218(self);
    if (a1 != NULL) {
        AV1_S73_WR_U32(self, 0x588, 0U);
    } else {
        u8 *p;
        AV1_S73_WR_F32(self, 0x588, AV1_S73_RD_F32(self, 0x560));
        AV1_S73_WR_U8(self, 0x568, 0U);
        p = AV1_S73_RD_U8P(self, 0xa4);
        AV1_S73_WR_U32(p, 0x104, AV1_S73_RD_U32(p, 0x104) & ~0x01000000U);
    }
}

/* 0x001992d0 (96 B) */
void *av1_s73ac_001992d0(u8 *self) {
    av1_s73ac_0030bc98(self, av1_s73ac_g_0042c930);
    AV1_S73_WR_PTR32(self, 0x1f0, av1_s73ac_vt_003fe4e0);
    AV1_S73_WR_PTR32(self, 0x218, av1_s73ac_vt_003fe4c0);
    AV1_S73_WR_PTR32(self, 0x51c, av1_s73ac_vt_003fe3f8);
    AV1_S73_WR_PTR32(self, 0x30, av1_s73ac_vt_003fe588);
    return self;
}

/* 0x001c3970 (92 B) */
void av1_s73ac_001c3970(u8 *self, s32 a1) {
    if ((av1_s73ac_arr_0040d0b8[a1].f0 & 0x2000U) != 0U) {
        if (AV1_S73_RD_PTR(AV1_S73_OFF(self, a1 * 12), 0x264) != NULL) {
            AV1_S73_WR_S32(self, 0x334, a1);
            AV1_S73_WR_U32(self, 0x330, 0U);
            AV1_S73_WR_U8(self, 0x348, 0U);
            av1_s73ac_001c39d0(self, a1);
        }
    }
}

/* 0x001c3a78 (96 B) */
void av1_s73ac_001c3a78(u8 *self, s32 a1) {
    if ((av1_s73ac_arr_0040d028[a1].f0 & 0x2000U) != 0U) {
        if (AV1_S73_RD_PTR(AV1_S73_OFF(self, a1 * 12), 0x21c) != NULL) {
            AV1_S73_WR_U8(self, 0x348, 1U);
            AV1_S73_WR_S32(self, 0x330, a1);
            AV1_S73_WR_U32(self, 0x334, 0U);
            av1_s73ac_001c3ad8(self, a1);
        }
    }
}

/* 0x001dc488 (92 B) */
void av1_s73ac_001dc488(u8 *self) {
    if (AV1_S73_RD_U8(AV1_S73_RD_U8P(self, 0x9c), 0xfec) != 0U) {
        f32 f;
        av1_s73ac_001c19a0(AV1_S73_RD_PTR(self, 0), 0x300, 0, 0, 0, 1);
        f = AV1_S73_RD_F32(AV1_S73_RD_U8P(self, 0x9c), 0x2f4);
        AV1_S73_WR_F32(self, 0xe0, f);
        AV1_S73_WR_F32(self, 0xe4, f);
        AV1_S73_WR_F32(self, 0xe8, f);
    }
}

/* 0x001e2b40 (96 B) */
s32 av1_s73ac_001e2b40(u8 *self) {
    s32 st = AV1_S73_RD_S32(AV1_S73_RD_U8P(AV1_S73_RD_U8P(self, 0), 0x3e48), 0x318);
    if (st == 0 || st == 2 || st == 1) {
        s16 t = AV1_S73_RD_S16(AV1_S73_RD_U8P(AV1_S73_RD_U8P(AV1_S73_RD_U8P(self, 0), 0xa4), 0xf0), 0xa);
        switch (t) {
            case 0x3900:
            case 0x3a00:
            case 0x3b00:
                return 0;
        }
        return 1;
    }
    return 0;
}
