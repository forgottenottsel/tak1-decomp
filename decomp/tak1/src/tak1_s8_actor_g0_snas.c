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

extern void av1_s8ac_00158400(void *a0, s32 a1);
extern void av1_s8ac_00158420(void *a0, s32 a1);
extern void av1_s8ac_00158448(void *a0, s32 a1);
extern void *av1_s8ac_00182390(void *a0, Av1S8AcB4U128 a1, s32 a2, f32 f0);
extern void av1_s8ac_00183c70(void *a0);
extern void av1_s8ac_001847e8(void *a0, s32 a1);
extern s32 av1_s8ac_00188f80(void *a0);
extern void av1_s8ac_00189a38(void *a0);
extern void av1_s8ac_0018a0c8(void *a0);
extern void av1_s8ac_0018a2d0(void *a0);
extern void av1_s8ac_0018a918(void *a0);
extern void av1_s8ac_0018ee88(void *a0, s32 a1);
extern void *av1_s8ac_0019f1b0(void *a0);
extern void av1_s8ac_0019f570(void *a0, f32 f0, f32 f1, f32 f2, f32 f3);
extern void *av1_s8ac_001c1950(Av1S8AcB4U128 a0);
extern void *av1_s8ac_0021d158(s32 sz);
extern void av1_s8ac_0021d348(void *p);
extern s32 av1_s8ac_00287fe0(void *a0, s32 a1, f32 f0, f32 f1);
extern s32 av1_s8ac_00288208(void *a0, void *a1, f32 f0, void *a2, f32 f1);
extern void av1_s8ac_00288380(void *a0, f32 f0);
extern void av1_s8ac_002883d0(void *a0, f32 f0);
extern s32 av1_s8ac_00288480(void *a0);
extern void *av1_s8ac_0028ff30(void *a0, void *a1);
extern void *av1_s8ac_0029c5e0(const char *a0, void *a1, u32 a2, f32 f0);
extern void av1_s8ac_002a8b38(void *a0);
extern void av1_s8ac_002a8ba0(void *a0);
extern void av1_s8ac_002bdf98(void *a0, void *a1, s32 a2);
extern void av1_s8ac_002bdfe0(void *a0, void *a1, f32 f0);
extern void *av1_s8ac_002be098(void *a0, void *a1);
extern f32 av1_s8ac_002be0f8(void *a0, void *a1);
extern f32 av1_s8ac_002be0f8_2(void *a0, void *a1);
extern void *av1_s8ac_002be150(void *a0, void *a1, u8 *a2);
extern void av1_s8ac_002be390(void *a0, s32 a1, const char *a2, s32 a3);
extern void av1_s8ac_002be3e0(void *a0, s32 a1, const char *a2, f32 f0);
extern void av1_s8ac_002bfd60(void *a0);
extern s32 av1_s8ac_002c0900(void *a0, u32 *a1, const char *a2);
extern void av1_s8ac_002c3920(void *a0, s32 a1, void *a2, void *a3, void *a4);
extern s32 av1_s8ac_002c4b80(void *a0, void *a1, s32 a2);
extern void av1_s8ac_002dccf0(void *a0, s32 a1, s32 a2, s32 a3, s32 a4);
extern s32 av1_s8ac_002dcde0(void *a0, void *a1);
extern void av1_s8ac_002de9f0(void *a0, const char *a1);
extern void av1_s8ac_002deb50(void *a0, const void *a1);
extern void *av1_s8ac_0030b660(void *a0, const void *a1, void *a2);
extern void av1_s8ac_0030b6b0(void *a0, const char *a1, void *a2);
extern void av1_s8ac_0030b700(void *a0, f32 f0);
extern void *av1_s8ac_0030bc98(void *a0);
extern void av1_s8ac_0030c308(void *a0, s32 a1);
extern s32 av1_s8ac_00324dc0(void *a0, const char *a1);
extern void av1_s8ac_0032efd0(void *a0, f32 f0, f32 f1);
extern void av1_s8ac_00355698(void *a0, s32 a1);
extern f32 av1_s8ac_0037cdc8(f32 f0, f32 f1);
extern void av1_s8ac_00380e38(void *dst, s32 c, s32 n);
extern Av1S8AcB4Entry8 av1_s8ac_arr_003e2890[64];
extern Av1S8AcPtr18 av1_s8ac_arr_003fb7d8;
extern u8 av1_s8ac_g_0043f9a0[64];
extern f32 av1_s8ac_g_0043f9bc;
extern u8 av1_s8ac_g_00440c20[64];
extern u8 av1_s8ac_g_004442a8[64];
extern Av1S8AcB4LuiPtr av1_s8ac_g_004442a8_lui;
extern u8 av1_s8ac_g_00444350[64];
extern const char av1_s8ac_str_003f9ba8[];
extern const char av1_s8ac_str_003f9bc0[];
extern const char av1_s8ac_str_00420af0[];
extern const char av1_s8ac_str_00423d38[];
extern const char av1_s8ac_str_00423d48[];
extern const char av1_s8ac_str_00423e98[];
extern Av1S8AcStr7 av1_s8ac_str_00423eb8;
extern const char av1_s8ac_str_00423ec0[];
extern const char av1_s8ac_str_00424490[];
extern const char av1_s8ac_str_004244a0[];
extern const char av1_s8ac_str_004244b0[];
extern const char av1_s8ac_str_00424600[];
extern const char av1_s8ac_str_004246c8[];
extern const char av1_s8ac_str_004246d8[];
extern u8 av1_s8ac_vt_003fe3f8[64];
extern u8 av1_s8ac_vt_003fe4c0[64];
extern u8 av1_s8ac_vt_003fe4e0[64];
extern u8 av1_s8ac_vt_003fe588[64];

void av1_s8ac_001692e8(void *a0, void *a1);
void av1_s8ac_001693b0(u8 *self, void *a1);
void av1_s8ac_0016b5f0(void *a0, void *a1);
void av1_s8ac_0016bc50(void *a0, void *a1);
void av1_s8ac_0016da50(void *a0, void *a1);
void av1_s8ac_0016e0f8(void *a0, void *a1);
void av1_s8ac_0016f038(void *a0, void *a1);
void av1_s8ac_0016fa10(void *a0, void *a1);
void av1_s8ac_00172998(void *a0, void *a1);
void av1_s8ac_00176270(void *a0, void *a1);
void av1_s8ac_00176330(void *a0, void *a1);
void av1_s8ac_00183d28(void *a0, void *a1, f32 f);
void av1_s8ac_00184178(void *a0);
void av1_s8ac_00188b70(void *a0, s32 a1, void *a2);
void av1_s8ac_00189ad8(u8 *self, s32 a1);
void av1_s8ac_0018a000(void *a0);
void av1_s8ac_0018a230(void *a0);
void av1_s8ac_0018fa60(u8 *self, u8 *a1);
void *av1_s8ac_00199330(u8 *self);
void *av1_s8ac_001b1380(s32 idx);
void av1_s8ac_001bece0(u8 *self, void *a1);

void av1_s8ac_001692e8(void *a0, void *a1) {
    f32 f = av1_s8ac_002be0f8_2(a0, a1);
    void *s2;
    void *s1;
    void *s0;
    av1_s8ac_002be098(a0, a1);
    s2 = av1_s8ac_002be098(a0, a1);
    s1 = av1_s8ac_002be098(a0, a1);
    s0 = AV1_S8AC_LOADP(a0, 0xc8);
    av1_s8ac_0030b6b0(s2, av1_s8ac_str_00423d38, AV1_S8AC_LOADP(AV1_S8AC_LOADP(s0, 0xa4), 0xc));
    av1_s8ac_0030b6b0(s1, av1_s8ac_str_00423d48, AV1_S8AC_LOADP(AV1_S8AC_LOADP(s0, 0xa4), 0xc));
    av1_s8ac_0030b700(s2, f);
    av1_s8ac_0030b700(s1, f);
    av1_s8ac_002bfd60(AV1_S8AC_LOADP(AV1_S8AC_LOADP(s0, 0xa4), 0xc));
}

void av1_s8ac_001693b0(u8 *self, void *a1) {
    u8 *sub = AV1_S8AC_RD_U8P(self, 0xc8);
    void *r = av1_s8ac_0030b660(av1_s8ac_0021d158(0x50), av1_s8ac_str_00423d38, AV1_S8AC_RD_PTR(AV1_S8AC_RD_U8P(sub, 0xa4), 0xc));
    void *l = av1_s8ac_0030b660(av1_s8ac_0021d158(0x50), av1_s8ac_str_00423d48, AV1_S8AC_RD_PTR(AV1_S8AC_RD_U8P(sub, 0xa4), 0xc));
    av1_s8ac_002bdf98(self, a1, AV1_S8AC_PTR2S32(l));
    av1_s8ac_002bdf98(self, a1, AV1_S8AC_PTR2S32(r));
    av1_s8ac_002bdf98(self, a1, 0);
}

void av1_s8ac_0016b5f0(void *a0, void *a1) {
    f32 f3 = av1_s8ac_002be0f8(a0, a1);
    f32 f2 = av1_s8ac_002be0f8(a0, a1);
    f32 f1 = av1_s8ac_002be0f8(a0, a1);
    f32 f0 = av1_s8ac_002be0f8(a0, a1);
    void *sub = AV1_S8AC_LOADP(a0, 0xc8);
    void *obj = av1_s8ac_0019f1b0(av1_s8ac_0021d158(0x520));
    AV1_S8AC_STOREU128(obj, 0x40, AV1_S8AC_LOADU128(sub, 0x40));
    av1_s8ac_00324dc0(obj, av1_s8ac_str_00423e98);
    {
        u8 *vt = AV1_S8AC_U8P(AV1_S8AC_LOADP(obj, 0x30));
        s16 delta = *(s16 *)(vt + 0x168);
        void (*fn)(void *) = (void (*)(void *))(av1_s8ac_uptr)AV1_S8AC_LOADP(vt, 0x16c);
        fn(AV1_S8AC_U8P(obj) + delta);
    }
    av1_s8ac_0019f570(obj, f0, f1, f2, f3);
    av1_s8ac_002bdf98(a0, a1, (s32)(av1_s8ac_uptr)obj);
}

void av1_s8ac_0016bc50(void *a0, void *a1) {
    u8 flag;
    void *s2 = av1_s8ac_002be150(a0, a1, &flag);
    f32 f = av1_s8ac_002be0f8(a0, a1);
    av1_s8ac_00287fe0(s2, 0, f, 0.0f);
    if (flag != 0 && s2 != NULL) {
        av1_s8ac_0021d348(s2);
    }
}

void av1_s8ac_0016da50(void *a0, void *a1) {
    u8 flag;
    void *obj = av1_s8ac_002be150(a0, a1, &flag);
    av1_s8ac_002c4b80(av1_s8ac_g_00444350, obj, 0);
    if (flag != 0U && obj != NULL) {
        av1_s8ac_0021d348(obj);
    }
}

void av1_s8ac_0016e0f8(void *a0, void *a1) {
    u8 *p = (u8 *)av1_s8ac_002be098(a0, a1);
    s32 i = 1;
    u8 buf[16];
    *(Av1S8AcStr7 *)buf = av1_s8ac_str_00423eb8;
    av1_s8ac_00380e38(buf + 7, 0, 9);
    do {
        buf[5] = (u8)(i + '0');
        i++;
        {
            s32 r = av1_s8ac_002dcde0(p, buf);
            if (r != 0) {
                av1_s8ac_0029c5e0(av1_s8ac_str_00423ec0, p, r, 1.5f);
            }
        }
    } while (i < 7);
}

void av1_s8ac_0016f038(void *a0, void *a1) {
    u8 flag;
    void *s2 = av1_s8ac_002be150(a0, a1, &flag);
    s32 s0 = (AV1_S8AC_PTR2S32(av1_s8ac_002be098(a0, a1)) != 0) ? 1 : 0;
    u8 *p = (u8 *)av1_s8ac_0028ff30(av1_s8ac_g_00440c20, s2);
    if (p != NULL) {
        if (s0 != 0) {
            AV1_S8AC_WR_U32(p, 0x70, AV1_S8AC_RD_U32(p, 0x70) | 1U);
        } else {
            AV1_S8AC_WR_U32(p, 0x70, AV1_S8AC_RD_U32(p, 0x70) & ~1U);
        }
        if (flag != 0U && s2 != NULL) {
            av1_s8ac_0021d348(s2);
        }
    }
}

void av1_s8ac_0016fa10(void *a0, void *a1) {
    f32 v = av1_s8ac_002be0f8(a0, a1);
    void *p = av1_s8ac_002be098(a0, a1);
    void *q = av1_s8ac_002be098(a0, a1);
    f32 r = av1_s8ac_002be0f8(a0, a1);
    f32 dt = av1_s8ac_g_0043f9bc;
    if (v > 1.0f) {
        v -= dt;
        if (v < 1.0f) {
            v = 1.0f;
        }
    } else if (v < 1.0f) {
        v += dt;
        if (v > 1.0f) {
            v = 1.0f;
        }
    }
    av1_s8ac_00288380(p, v);
    if (r < 5.0f) {
        av1_s8ac_002883d0(q, (5.0f - r) * 1.5f + (-4.0f));
    }
    av1_s8ac_002bdfe0(a0, a1, v);
}

void av1_s8ac_00172998(void *a0, void *a1) {
    const f32 *s2 = (const f32 *)av1_s8ac_002be098(a0, a1);
    f32 *v = (f32 *)av1_s8ac_002be098(a0, a1);
    const f32 *g = (const f32 *)av1_s8ac_g_0043f9a0;
    v[0] += s2[0] * g[7];
    v[1] += s2[1] * g[7];
    v[2] += s2[2] * g[7];
}

void av1_s8ac_00176270(void *a0, void *a1) {
    f32 f20 = av1_s8ac_002be0f8(a0, a1);
    f32 f21 = av1_s8ac_002be0f8(a0, a1);
    f32 cur = av1_s8ac_002be0f8(a0, a1);
    f32 step = av1_s8ac_absf(f20 * av1_s8ac_g_0043f9bc);
    if (f21 < cur) {
        cur -= step;
        if (cur < f21) {
            cur = f21;
        }
    } else if (cur < f21) {
        cur += step;
        if (f21 < cur) {
            cur = f21;
        }
    }
    av1_s8ac_002bdfe0(a0, a1, cur);
}

void av1_s8ac_00176330(void *a0, void *a1) {
    f32 rate = av1_s8ac_002be0f8(a0, a1);
    f32 cur = av1_s8ac_002be0f8(a0, a1);
    f32 step = av1_s8ac_absf(rate * av1_s8ac_g_0043f9bc);
    if (cur > 0.0f) {
        cur -= step;
        if (cur < 0.0f) {
            cur = 0.0f;
        }
    } else if (cur < 0.0f) {
        cur += step;
        if (cur > 0.0f) {
            cur = 0.0f;
        }
    }
    av1_s8ac_002bdfe0(a0, a1, cur);
}

void av1_s8ac_00183d28(void *a0, void *a1, f32 f) {
    u8 *p = AV1_S8AC_U8P(a0) + 0x50;
    Av1S8AcB4U128 u = AV1_S8AC_LOADU128(a0, 0x40);
    f32 ang = av1_s8ac_0037cdc8(AV1_S8AC_LOADF32(p, 0x18), AV1_S8AC_LOADF32(p, 0x20));
    void *q = av1_s8ac_00182390(a1, u, -1, ang);
    if (q != NULL) {
        av1_s8ac_002c3920(&av1_s8ac_g_004442a8_lui, 0x800cc, q, a0, NULL);
    }
    {
        u8 *qa4 = AV1_S8AC_U8P(AV1_S8AC_LOADP(q, 0xa4));
        u8 *a0a4 = AV1_S8AC_U8P(AV1_S8AC_LOADP(a0, 0xa4));
        AV1_S8AC_STOREU16(qa4, 0x9a, AV1_S8AC_LOADU16(qa4, 0x9a) | AV1_S8AC_LOADU16(a0a4, 0x9a));
    }
    if (f > 0.0f) {
        AV1_S8AC_STOREF32(q, 0x800, f);
        AV1_S8AC_STOREP(q, 0x804, a0);
        av1_s8ac_00183c70(a0);
    } else {
        av1_s8ac_0018a0c8(a0);
    }
}

void av1_s8ac_00184178(void *a0) {
    if (AV1_S8AC_LOADS32(a0, 0x7c8) == 3) {
        av1_s8ac_00158400(a0, 0x29);
        av1_s8ac_00158420(a0, 0x29);
        av1_s8ac_00158400(a0, 0x37);
    } else {
        av1_s8ac_00158400(a0, 0xd);
        av1_s8ac_00158420(a0, 0xd);
    }
    if (AV1_S8AC_LOADU8(a0, 0x809) != 0) {
        if (AV1_S8AC_LOADS32(a0, 0x7c8) == 3) {
            av1_s8ac_00158400(a0, 0x39);
            av1_s8ac_00158400(a0, 0x19);
        } else {
            av1_s8ac_00158400(a0, 0x3a);
        }
    }
    if (AV1_S8AC_LOADF32(a0, 0x7bc) < 0.1f) {
        AV1_S8AC_STORES32(a0, 0x828, 0);
        AV1_S8AC_STORES32(a0, 0x824, 0);
        AV1_S8AC_STORES32(a0, 0x820, 0);
    }
    av1_s8ac_002be3e0(AV1_S8AC_LOADP(a0, 0xa4), 0, av1_s8ac_str_00424490, AV1_S8AC_LOADF32(a0, 0x828));
    av1_s8ac_002be3e0(AV1_S8AC_LOADP(a0, 0xa4), 0, av1_s8ac_str_004244a0, AV1_S8AC_LOADF32(a0, 0x820));
    av1_s8ac_002be3e0(AV1_S8AC_LOADP(a0, 0xa4), 0, av1_s8ac_str_004244b0, AV1_S8AC_LOADF32(a0, 0x824));
    if (AV1_S8AC_LOADS32(a0, 0x7c8) == 3) {
        av1_s8ac_0032efd0(a0, 1.0f, 1.0f);
    } else {
        av1_s8ac_0032efd0(a0, 0.25f, 0.25f);
    }
}

void av1_s8ac_00188b70(void *a0, s32 a1, void *a2) {
    (void)a1;
    if (a2 == av1_s8ac_001c1950(AV1_S8AC_LOADU128(a0, 0x40))) {
        av1_s8ac_002be390(AV1_S8AC_LOADP(a0, 0xa4), 0, av1_s8ac_str_00424600, 0);
        av1_s8ac_00158448(a0, 0);
        if (av1_s8ac_arr_003e2890[AV1_S8AC_LOADS32(a0, 0x7c8)].f4 != 0) {
            av1_s8ac_002dccf0(a0, 0, 1, 0, 1);
        }
        av1_s8ac_001847e8(a0, 0xf);
        av1_s8ac_0030c308(a0, 0);
        AV1_S8AC_STORES32(a0, 0x554, 0);
    }
}

void av1_s8ac_00189ad8(u8 *self, s32 a1) {
    if (a1 != 0) {
        void *p;
        AV1_S8AC_WR_U8(self, 0x8f1, 1U);
        av1_s8ac_002de9f0(AV1_S8AC_OFF(self, 0xc4), av1_s8ac_str_004246c8);
        av1_s8ac_00158420(self, 0x29);
        av1_s8ac_00158448(self, 1);
        p = AV1_S8AC_RD_PTR(self, 0x8e4);
        if (p != NULL) {
            av1_s8ac_002a8b38(p);
        }
    } else {
        void *p;
        AV1_S8AC_WR_U8(self, 0x8f1, 0U);
        av1_s8ac_002deb50(AV1_S8AC_OFF(self, 0xc4), av1_s8ac_str_004246c8);
        av1_s8ac_00158448(self, 0);
        p = AV1_S8AC_RD_PTR(self, 0x8e4);
        if (p != NULL) {
            av1_s8ac_002a8ba0(p);
        }
    }
}

void av1_s8ac_0018a000(void *a0) {
    if (AV1_S8AC_LOADS32(a0, 0x7c8) == 2) {
        av1_s8ac_002de9f0(AV1_S8AC_U8P(a0) + 0xc4, av1_s8ac_str_003f9ba8);
    } else if (AV1_S8AC_LOADS32(a0, 0x7c8) != 3) {
        av1_s8ac_002de9f0(AV1_S8AC_U8P(a0) + 0xc4, av1_s8ac_str_004246d8);
    }
    if (AV1_S8AC_LOADS32(a0, 0x7c8) == 3 && AV1_S8AC_LOADU8(a0, 0x811) != 0) {
        if (av1_s8ac_00188f80(a0) == 0) {
            av1_s8ac_00189a38(a0);
        }
    }
    if (AV1_S8AC_LOADF32(a0, 0x7d4) <= 0.0f) {
        av1_s8ac_0018a2d0(a0);
    } else {
        av1_s8ac_0018a918(a0);
    }
    AV1_S8AC_STOREU8(a0, 0x815, 0);
}

void av1_s8ac_0018a230(void *a0) {
    u32 bone;
    av1_s8ac_002c0900(AV1_S8AC_LOADP(AV1_S8AC_LOADP(a0, 0xa4), 0xc), &bone, av1_s8ac_str_00420af0);
    if (AV1_S8AC_LOADP(a0, 0x7dc) == NULL) {
        AV1_S8AC_STOREP(a0, 0x7dc, av1_s8ac_0029c5e0(av1_s8ac_str_003f9bc0, a0, bone, 0.0f));
        AV1_S8AC_STOREU8(a0, 0x7d8, 1);
    }
}

void av1_s8ac_0018fa60(u8 *self, u8 *a1) {
    u8 *sub;
    if (AV1_S8AC_RD_U8(self, 0x660) != 0U) {
        const u8 *vt;
        s16 off;
        AV1_S8AC_WR_S32(self, 0x664, 0);
        AV1_S8AC_WR_U8(self, 0x660, 0U);
        AV1_S8AC_WR_U8(self, 0x680, 0U);
        vt = AV1_S8AC_RD_CPTR(self, 0x30);
        off = AV1_S8AC_RD_S16(vt, 0x60);
        AV1_S8AC_VCALL_V1I(vt, 0x64, AV1_S8AC_OFF(self, off), 0);
        av1_s8ac_0018ee88(self, 0);
        av1_s8ac_002c3920(av1_s8ac_g_004442a8, 0x2004c, self, self, AV1_S8AC_OFF(self, 0x200));
    }
    AV1_S8AC_WR_PTR32(self, 0x698, a1);
    sub = AV1_S8AC_RD_U8P(a1, 0xb8);
    AV1_S8AC_WR_PTR32(self, 0x3dc, sub);
    if (sub != NULL) {
        const u8 *vt = AV1_S8AC_RD_CPTR(sub, 0);
        s16 off = AV1_S8AC_RD_S16(vt, 0x30);
        AV1_S8AC_WR_PTR32(self, 0x28, AV1_S8AC_VCALL_P0(vt, 0x34, AV1_S8AC_OFF(sub, off)));
    } else {
        AV1_S8AC_WR_PTR32(self, 0x28, NULL);
    }
}

void *av1_s8ac_00199330(u8 *self) {
    av1_s8ac_0030bc98(self);
    AV1_S8AC_WR_PTR32(self, 0x1f0, av1_s8ac_vt_003fe4e0);
    AV1_S8AC_WR_PTR32(self, 0x218, av1_s8ac_vt_003fe4c0);
    AV1_S8AC_WR_PTR32(self, 0x51c, av1_s8ac_vt_003fe3f8);
    AV1_S8AC_WR_PTR32(self, 0x30, av1_s8ac_vt_003fe588);
    return self;
}

void *av1_s8ac_001b1380(s32 idx) {
    Av1S8AcPtr18 tbl = av1_s8ac_arr_003fb7d8;
    return PS2_PTR(tbl.p[idx]);
}

void av1_s8ac_001bece0(u8 *self, void *a1) {
    u8 flag = 1U;
    u8 *slot = AV1_S8AC_OFF(self, 0x432c);
    void *sub = av1_s8ac_002be150(AV1_S8AC_RD_PTR(self, 0xa4), a1, &flag);
    f32 val = av1_s8ac_002be0f8(AV1_S8AC_RD_PTR(self, 0xa4), a1);
    void *p = av1_s8ac_002be098(AV1_S8AC_RD_PTR(self, 0xa4), a1);
    av1_s8ac_00288480(slot);
    if (av1_s8ac_00288208(sub, self, val, slot, 0.0f) != 0 && p == NULL) {
        void *cur = AV1_S8AC_RD_PTR(self, 0x432c);
        if (cur != NULL) {
            av1_s8ac_00355698(cur, 3);
        }
        AV1_S8AC_WR_PTR32(self, 0x432c, NULL);
    }
    flag = 0U;
}
