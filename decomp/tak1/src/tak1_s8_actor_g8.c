#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#if defined(__mips__)
typedef u32 av1_s8ac_uptr;
typedef unsigned int Av1S8AcU128 __attribute__((mode(TI)));
typedef Av1S8AcU128 Av1S8AcB2U128;
typedef Av1S8AcU128 Av1S8AcB4U128;
typedef void (*Av1S8AcV0)(void *self);
typedef void (*Av1S8AcV1P)(void *self, void *a1);
typedef void (*Av1S8AcV1I)(void *self, s32 a1);
typedef void (*Av1S8AcV2IP)(void *self, s32 a1, void *a2);
typedef void *(*Av1S8AcP0)(void *self);
typedef s32 (*Av1S8AcI0)(void *self);
#define AV1_S8AC_U8P(p) ((u8 *)(p))
#define AV1_S8AC_VOIDP(p) ((void *)(p))
#define AV1_S8AC_LOAD32(base, off) (*(u32 *)((u8 *)(base) + (off)))
#define AV1_S8AC_LOADS32(base, off) (*(s32 *)((u8 *)(base) + (off)))
#define AV1_S8AC_LOADU16(base, off) (*(u16 *)((u8 *)(base) + (off)))
#define AV1_S8AC_LOADU8(base, off) (*(u8 *)((u8 *)(base) + (off)))
#define AV1_S8AC_LOADF32(base, off) (*(f32 *)((u8 *)(base) + (off)))
#define AV1_S8AC_LOADP(base, off) (*(void **)((u8 *)(base) + (off)))
#define AV1_S8AC_LOADU128(base, off) (*(Av1S8AcU128 *)((u8 *)(base) + (off)))
#define AV1_S8AC_STORE32(base, off, v) (*(u32 *)((u8 *)(base) + (off)) = (u32)(v))
#define AV1_S8AC_STORES32(base, off, v) (*(s32 *)((u8 *)(base) + (off)) = (s32)(v))
#define AV1_S8AC_STOREU16(base, off, v) (*(u16 *)((u8 *)(base) + (off)) = (u16)(v))
#define AV1_S8AC_STOREU8(base, off, v) (*(u8 *)((u8 *)(base) + (off)) = (u8)(v))
#define AV1_S8AC_STOREF32(base, off, v) (*(f32 *)((u8 *)(base) + (off)) = (f32)(v))
#define AV1_S8AC_STOREP(base, off, v) (*(void **)((u8 *)(base) + (off)) = (void *)(v))
#define AV1_S8AC_STOREU128(base, off, v) (*(Av1S8AcU128 *)((u8 *)(base) + (off)) = (v))
#define AV1_S8AC_WR_PTR32(base, off, val) (*(const void **)((u8 *)(base) + (off)) = (const void *)(val))
#define AV1_S8AC_WR_U8(base, off, val)    (*(u8 *)((u8 *)(base) + (off)) = (val))
#define AV1_S8AC_WR_S8(base, off, val)    (*(s8 *)((u8 *)(base) + (off)) = (val))
#define AV1_S8AC_WR_S16(base, off, val)   (*(s16 *)((u8 *)(base) + (off)) = (val))
#define AV1_S8AC_WR_U16(base, off, val)   (*(u16 *)((u8 *)(base) + (off)) = (val))
#define AV1_S8AC_WR_S32(base, off, val)   (*(s32 *)((u8 *)(base) + (off)) = (val))
#define AV1_S8AC_WR_U32(base, off, val)   (*(u32 *)((u8 *)(base) + (off)) = (val))
#define AV1_S8AC_WR_U64(base, off, val)   (*(u64 *)((u8 *)(base) + (off)) = (val))
#define AV1_S8AC_WR_F32(base, off, val)   (*(f32 *)((u8 *)(base) + (off)) = (val))
#define AV1_S8AC_WR_U128(base, off, val)  (*(Av1S8AcU128 *)((u8 *)(base) + (off)) = (val))
#define AV1_S8AC_RD_PTR(base, off)        (*(void **)((const u8 *)(base) + (off)))
#define AV1_S8AC_RD_U8P(base, off)        (*(u8 **)((const u8 *)(base) + (off)))
#define AV1_S8AC_RD_CPTR(base, off)       (*(const u8 **)((const u8 *)(base) + (off)))
#define AV1_S8AC_RD_S8(base, off)         (*(const s8 *)((const u8 *)(base) + (off)))
#define AV1_S8AC_RD_U8(base, off)         (*(const u8 *)((const u8 *)(base) + (off)))
#define AV1_S8AC_RD_S16(base, off)        (*(const s16 *)((const u8 *)(base) + (off)))
#define AV1_S8AC_RD_U16(base, off)        (*(const u16 *)((const u8 *)(base) + (off)))
#define AV1_S8AC_RD_S32(base, off)        (*(const s32 *)((const u8 *)(base) + (off)))
#define AV1_S8AC_RD_U32(base, off)        (*(const u32 *)((const u8 *)(base) + (off)))
#define AV1_S8AC_RD_U64(base, off)        (*(const u64 *)((const u8 *)(base) + (off)))
#define AV1_S8AC_RD_F32(base, off)        (*(const f32 *)((const u8 *)(base) + (off)))
#define AV1_S8AC_RD_U128(base, off)       (*(const Av1S8AcU128 *)((const u8 *)(base) + (off)))
#define AV1_S8AC_VCALL_V0(vt, off, obj)        ((*(Av1S8AcV0 *)((vt) + (off)))((obj)))
#define AV1_S8AC_VCALL_V1P(vt, off, obj, a1)   ((*(Av1S8AcV1P *)((vt) + (off)))((obj), (a1)))
#define AV1_S8AC_VCALL_V1I(vt, off, obj, a1)   ((*(Av1S8AcV1I *)((vt) + (off)))((obj), (a1)))
#define AV1_S8AC_VCALL_V2IP(vt, off, obj, a1, a2) ((*(Av1S8AcV2IP *)((vt) + (off)))((obj), (a1), (a2)))
#define AV1_S8AC_VCALL_P0(vt, off, obj)        ((*(Av1S8AcP0 *)((vt) + (off)))((obj)))
#define AV1_S8AC_VCALL_I0(vt, off, obj)        ((*(Av1S8AcI0 *)((vt) + (off)))((obj)))
#define AV1_S8AC_PTR2S32(x)                    ((s32)(x))
#define AV1_S8AC_S32_TO_PTR(x)                 ((void *)(s32)(x))
#define AV1_S8AC_OFF(base, off)                ((u8 *)(base) + (off))
#define AV1_S8AC_U128_ZERO                     ((Av1S8AcU128)0)
static __inline__ f32 av1_s8ac_absf(f32 a) { f32 r; __asm__("abs.s %0, %1" : "=f"(r) : "f"(a)); return r; }
#else
#include <math.h>
#include <stddef.h>
#include <stdint.h>
#include <string.h>
typedef uintptr_t av1_s8ac_uptr;
typedef struct OPENTAK_ALIGNED(16) {
    u64 lo;
    u64 hi;
} Av1S8AcU128;
typedef Av1S8AcU128 Av1S8AcB2U128;
typedef Av1S8AcU128 Av1S8AcB4U128;
typedef void (*Av1S8AcV0)(void *self);
typedef void (*Av1S8AcV1P)(void *self, void *a1);
typedef void (*Av1S8AcV1I)(void *self, s32 a1);
typedef void (*Av1S8AcV2IP)(void *self, s32 a1, void *a2);
typedef void *(*Av1S8AcP0)(void *self);
typedef s32 (*Av1S8AcI0)(void *self);
extern void av1_s8ac_ptr32_write(void *base, s32 off, const void *val);
extern void *av1_s8ac_ptr32_read(const void *base, s32 off);
static __attribute__((unused)) inline void av1_s8ac_wr_ptr32(void *base, s32 off, const void *val) { av1_s8ac_ptr32_write(base, off, val); }
static __attribute__((unused)) inline void av1_s8ac_wr_u8(void *base, s32 off, u8 val) { if (base != NULL) *((u8 *)base + off) = val; }
static __attribute__((unused)) inline void av1_s8ac_wr_s8(void *base, s32 off, s8 val) { if (base != NULL) *((s8 *)base + off) = val; }
static __attribute__((unused)) inline void av1_s8ac_wr_s16(void *base, s32 off, s16 val) { if (base != NULL) memcpy((u8 *)base + off, &val, sizeof(val)); }
static __attribute__((unused)) inline void av1_s8ac_wr_u16(void *base, s32 off, u16 val) { if (base != NULL) memcpy((u8 *)base + off, &val, sizeof(val)); }
static __attribute__((unused)) inline void av1_s8ac_wr_s32(void *base, s32 off, s32 val) { if (base != NULL) memcpy((u8 *)base + off, &val, sizeof(val)); }
static __attribute__((unused)) inline void av1_s8ac_wr_u32(void *base, s32 off, u32 val) { if (base != NULL) memcpy((u8 *)base + off, &val, sizeof(val)); }
static __attribute__((unused)) inline void av1_s8ac_wr_u64(void *base, s32 off, u64 val) { if (base != NULL) memcpy((u8 *)base + off, &val, sizeof(val)); }
static __attribute__((unused)) inline void av1_s8ac_wr_f32(void *base, s32 off, f32 val) { if (base != NULL) memcpy((u8 *)base + off, &val, sizeof(val)); }
static __attribute__((unused)) inline void av1_s8ac_wr_u128(void *base, s32 off, Av1S8AcU128 val) { if (base != NULL) memcpy((u8 *)base + off, &val, sizeof(val)); }
static __attribute__((unused)) inline void *av1_s8ac_rd_ptr(const void *base, s32 off) { return av1_s8ac_ptr32_read(base, off); }
static __attribute__((unused)) inline u8 *av1_s8ac_rd_u8p(const void *base, s32 off) { return (u8 *)av1_s8ac_ptr32_read(base, off); }
static __attribute__((unused)) inline const u8 *av1_s8ac_rd_cptr(const void *base, s32 off) { return (const u8 *)av1_s8ac_ptr32_read(base, off); }
static __attribute__((unused)) inline s8 av1_s8ac_rd_s8(const void *base, s32 off) { return (base != NULL) ? *((const s8 *)base + off) : 0; }
static __attribute__((unused)) inline u8 av1_s8ac_rd_u8(const void *base, s32 off) { return (base != NULL) ? *((const u8 *)base + off) : 0U; }
static __attribute__((unused)) inline s16 av1_s8ac_rd_s16(const void *base, s32 off) { s16 v = 0; if (base != NULL) memcpy(&v, (const u8 *)base + off, sizeof(v)); return v; }
static __attribute__((unused)) inline u16 av1_s8ac_rd_u16(const void *base, s32 off) { u16 v = 0U; if (base != NULL) memcpy(&v, (const u8 *)base + off, sizeof(v)); return v; }
static __attribute__((unused)) inline s32 av1_s8ac_rd_s32(const void *base, s32 off) { s32 v = 0; if (base != NULL) memcpy(&v, (const u8 *)base + off, sizeof(v)); return v; }
static __attribute__((unused)) inline u32 av1_s8ac_rd_u32(const void *base, s32 off) { u32 v = 0U; if (base != NULL) memcpy(&v, (const u8 *)base + off, sizeof(v)); return v; }
static __attribute__((unused)) inline u64 av1_s8ac_rd_u64(const void *base, s32 off) { u64 v = 0U; if (base != NULL) memcpy(&v, (const u8 *)base + off, sizeof(v)); return v; }
static __attribute__((unused)) inline f32 av1_s8ac_rd_f32(const void *base, s32 off) { f32 v = 0.0f; if (base != NULL) memcpy(&v, (const u8 *)base + off, sizeof(v)); return v; }
static __attribute__((unused)) inline Av1S8AcU128 av1_s8ac_rd_u128(const void *base, s32 off) { Av1S8AcU128 v; v.lo = 0U; v.hi = 0U; if (base != NULL) memcpy(&v, (const u8 *)base + off, sizeof(v)); return v; }
static __attribute__((unused)) inline void av1_s8ac_vcall_v0(const u8 *vt, s32 off, void *obj) { if (vt != NULL && obj != NULL) { Av1S8AcV0 fn; memcpy(&fn, vt + off, sizeof(fn)); if (fn != NULL) fn(obj); } }
static __attribute__((unused)) inline void av1_s8ac_vcall_v1p(const u8 *vt, s32 off, void *obj, void *a1) { if (vt != NULL && obj != NULL) { Av1S8AcV1P fn; memcpy(&fn, vt + off, sizeof(fn)); if (fn != NULL) fn(obj, a1); } }
static __attribute__((unused)) inline void av1_s8ac_vcall_v1i(const u8 *vt, s32 off, void *obj, s32 a1) { if (vt != NULL && obj != NULL) { Av1S8AcV1I fn; memcpy(&fn, vt + off, sizeof(fn)); if (fn != NULL) fn(obj, a1); } }
static __attribute__((unused)) inline void av1_s8ac_vcall_v2ip(const u8 *vt, s32 off, void *obj, s32 a1, void *a2) { if (vt != NULL && obj != NULL) { Av1S8AcV2IP fn; memcpy(&fn, vt + off, sizeof(fn)); if (fn != NULL) fn(obj, a1, a2); } }
static __attribute__((unused)) inline void *av1_s8ac_vcall_p0(const u8 *vt, s32 off, void *obj) { if (vt != NULL && obj != NULL) { Av1S8AcP0 fn; memcpy(&fn, vt + off, sizeof(fn)); if (fn != NULL) return fn(obj); } return NULL; }
static __attribute__((unused)) inline s32 av1_s8ac_vcall_i0(const u8 *vt, s32 off, void *obj) { if (vt != NULL && obj != NULL) { Av1S8AcI0 fn; memcpy(&fn, vt + off, sizeof(fn)); if (fn != NULL) return fn(obj); } return 0; }
static __attribute__((unused)) inline u8 *av1_s8ac_off(u8 *base, s32 off) { return (base != NULL) ? (base + off) : NULL; }
static __attribute__((unused)) inline f32 av1_s8ac_absf(f32 a) { return fabsf(a); }
static __attribute__((unused)) inline Av1S8AcU128 av1_s8ac_u128_zero(void) { Av1S8AcU128 z; z.lo = 0U; z.hi = 0U; return z; }
#define AV1_S8AC_U8P(p) ((u8 *)(p))
#define AV1_S8AC_VOIDP(p) ((void *)(p))
#define AV1_S8AC_LOAD32 av1_s8ac_rd_u32
#define AV1_S8AC_LOADS32 av1_s8ac_rd_s32
#define AV1_S8AC_LOADU16 av1_s8ac_rd_u16
#define AV1_S8AC_LOADU8 av1_s8ac_rd_u8
#define AV1_S8AC_LOADF32 av1_s8ac_rd_f32
#define AV1_S8AC_LOADP av1_s8ac_rd_ptr
#define AV1_S8AC_LOADU128 av1_s8ac_rd_u128
#define AV1_S8AC_STORE32 av1_s8ac_wr_u32
#define AV1_S8AC_STORES32 av1_s8ac_wr_s32
#define AV1_S8AC_STOREU16 av1_s8ac_wr_u16
#define AV1_S8AC_STOREU8 av1_s8ac_wr_u8
#define AV1_S8AC_STOREF32 av1_s8ac_wr_f32
#define AV1_S8AC_STOREP av1_s8ac_wr_ptr32
#define AV1_S8AC_STOREU128 av1_s8ac_wr_u128
#define AV1_S8AC_WR_PTR32 av1_s8ac_wr_ptr32
#define AV1_S8AC_WR_U8    av1_s8ac_wr_u8
#define AV1_S8AC_WR_S8    av1_s8ac_wr_s8
#define AV1_S8AC_WR_S16   av1_s8ac_wr_s16
#define AV1_S8AC_WR_U16   av1_s8ac_wr_u16
#define AV1_S8AC_WR_S32   av1_s8ac_wr_s32
#define AV1_S8AC_WR_U32   av1_s8ac_wr_u32
#define AV1_S8AC_WR_U64   av1_s8ac_wr_u64
#define AV1_S8AC_WR_F32   av1_s8ac_wr_f32
#define AV1_S8AC_WR_U128  av1_s8ac_wr_u128
#define AV1_S8AC_RD_PTR   av1_s8ac_rd_ptr
#define AV1_S8AC_RD_U8P   av1_s8ac_rd_u8p
#define AV1_S8AC_RD_CPTR  av1_s8ac_rd_cptr
#define AV1_S8AC_RD_S8    av1_s8ac_rd_s8
#define AV1_S8AC_RD_U8    av1_s8ac_rd_u8
#define AV1_S8AC_RD_S16   av1_s8ac_rd_s16
#define AV1_S8AC_RD_U16   av1_s8ac_rd_u16
#define AV1_S8AC_RD_S32   av1_s8ac_rd_s32
#define AV1_S8AC_RD_U32   av1_s8ac_rd_u32
#define AV1_S8AC_RD_U64   av1_s8ac_rd_u64
#define AV1_S8AC_RD_F32   av1_s8ac_rd_f32
#define AV1_S8AC_RD_U128  av1_s8ac_rd_u128
#define AV1_S8AC_VCALL_V0   av1_s8ac_vcall_v0
#define AV1_S8AC_VCALL_V1P  av1_s8ac_vcall_v1p
#define AV1_S8AC_VCALL_V1I  av1_s8ac_vcall_v1i
#define AV1_S8AC_VCALL_V2IP av1_s8ac_vcall_v2ip
#define AV1_S8AC_VCALL_P0   av1_s8ac_vcall_p0
#define AV1_S8AC_VCALL_I0   av1_s8ac_vcall_i0
#define AV1_S8AC_PTR2S32(x)    ((s32)(intptr_t)(x))
#define AV1_S8AC_S32_TO_PTR(x) ((void *)(uintptr_t)(u32)(x))
#define AV1_S8AC_OFF(base, off) av1_s8ac_off((u8 *)(base), (off))
#define AV1_S8AC_U128_ZERO     av1_s8ac_u128_zero()
#endif

typedef struct { s32 ptr; u8 pad[12]; } Av1S8AcLuiPtr;
typedef struct { u32 val; u8 pad[12]; } Av1S8AcLuiU32;
typedef struct { f32 val; u8 pad[12]; } Av1S8AcLuiF32;
typedef Av1S8AcLuiPtr Av1S8AcG8LuiPtr;
typedef Av1S8AcLuiU32 Av1S8AcG8LuiU32;
typedef Av1S8AcLuiF32 Av1S8AcG8LuiF32;
typedef Av1S8AcLuiPtr Av1S8AcB4LuiPtr;
typedef Av1S8AcLuiU32 Av1S8AcB2LuiU32;
typedef struct { s32 f0; s32 f4; } Av1S8AcB4Entry8;
typedef struct { s32 p[18]; } Av1S8AcPtr18;
typedef struct { u8 c[7]; } Av1S8AcStr7;

extern s32 av1_s8ac_00122298(void *a0, void *a1);
extern s32 av1_s8ac_001238f8(void *a0, const char *a1);
extern void av1_s8ac_00123920(void *a0, const char *a1, s32 a2);
extern void *av1_s8ac_00136bf0(void);
extern void av1_s8ac_00137c18(void *a0, s32 a1, f32 f0);
extern void av1_s8ac_00138808(void *a0, s32 a1, s32 a2);
extern void av1_s8ac_00141040(void *a0, s32 a1);
extern void av1_s8ac_0021d2b8(void *p);
extern void *av1_s8ac_002be150(void *a0, void *a1, u8 *a2);
extern u8 *av1_s8ac_g_00421628;
extern const char av1_s8ac_str_003f96d0[];
extern const char av1_s8ac_str_003f96e8[];

void av1_s8ac_0017ddb0(void *a0, void *a1);

void av1_s8ac_0017ddb0(void *a0, void *a1) {
    u8 flag;
    u8 *s2 = AV1_S8AC_U8P(av1_s8ac_00136bf0());
    void *s3 = av1_s8ac_002be150(a0, a1, &flag);
    s32 s0 = av1_s8ac_00122298(AV1_S8AC_LOADP(s2, 0x218), s3);
    if (s0 == 0xd) {
        if (av1_s8ac_001238f8(av1_s8ac_g_00421628 + 0x104, av1_s8ac_str_003f96d0) == 0) {
            s0 = 0x34;
            av1_s8ac_00123920(av1_s8ac_g_00421628 + 0x104, av1_s8ac_str_003f96d0, 1);
        }
    } else if (s0 == 0x11) {
        if (av1_s8ac_001238f8(av1_s8ac_g_00421628 + 0x104, av1_s8ac_str_003f96e8) == 0) {
            s0 = 0x35;
            av1_s8ac_00123920(av1_s8ac_g_00421628 + 0x104, av1_s8ac_str_003f96e8, 1);
        }
    }
    if (flag != 0) {
        av1_s8ac_0021d2b8(s3);
    }
    av1_s8ac_00141040(AV1_S8AC_LOADP(av1_s8ac_g_00421628, 0x51e0), s0);
    av1_s8ac_00137c18(s2, 1, 0.75f);
    av1_s8ac_00138808(s2, s0, 0);
}
