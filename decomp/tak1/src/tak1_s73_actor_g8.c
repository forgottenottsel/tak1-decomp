#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7.3 Actor / Camera / AI (-G8 -fno-common, ee-gcc-2.95.3-136). */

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
#define AV1_S73_VCALL_V1I(vt, off, obj, a1)   ((*(Av1S73V1I *)((vt) + (off)))((obj), (a1)))
#define AV1_S73_VCALL_V1F(vt, off, obj, f0)   ((*(Av1S73V1F *)((vt) + (off)))((obj), (f0)))
#define AV1_S73_VCALL_I0(vt, off, obj)        ((*(Av1S73I0 *)((vt) + (off)))((obj)))
#define AV1_S73_PTR2S32(x)                    ((s32)(x))
#define AV1_S73_PTR2U32(x)                    ((u32)(x))
#define AV1_S73_OFF(base, off)                ((u8 *)(base) + (off))
#else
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
static inline void av1_s73_wr_f32(void *base, s32 off, f32 val) {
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
static inline f32 av1_s73_rd_f32(const void *base, s32 off) {
    f32 v;
    if (base == NULL) return 0.0f;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
static inline Av1S73U128 av1_s73_rd_u128(const void *base, s32 off) {
    Av1S73U128 v;
    v.lo = 0U;
    v.hi = 0U;
    if (base == NULL) return v;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
static __attribute__((unused)) inline void av1_s73_vcall_v0(const u8 *vt, s32 off, void *obj) {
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
static inline void av1_s73_vcall_v1i(const u8 *vt, s32 off, void *obj, s32 a1) {
    Av1S73V1I fn;
    if (vt == NULL || obj == NULL) return;
    memcpy(&fn, vt + off, sizeof(fn));
    if (fn != NULL) fn(obj, a1);
}
static __attribute__((unused)) inline void av1_s73_vcall_v1f(const u8 *vt, s32 off, void *obj, f32 f0) {
    Av1S73V1F fn;
    if (vt == NULL || obj == NULL) return;
    memcpy(&fn, vt + off, sizeof(fn));
    if (fn != NULL) fn(obj, f0);
}
static __attribute__((unused)) inline s32 av1_s73_vcall_i0(const u8 *vt, s32 off, void *obj) {
    Av1S73I0 fn;
    if (vt == NULL || obj == NULL) return 0;
    memcpy(&fn, vt + off, sizeof(fn));
    return (fn != NULL) ? fn(obj) : 0;
}
static inline u8 *av1_s73_off(u8 *base, s32 off) {
    return (base != NULL) ? (base + off) : NULL;
}
#define AV1_S73_WR_PTR32(base, off, val) av1_s73_wr_ptr32((base), (off), (val))
#define AV1_S73_WR_U8(base, off, val)    av1_s73_wr_u8((base), (off), (val))
#define AV1_S73_WR_S16(base, off, val)   av1_s73_wr_s16((base), (off), (val))
#define AV1_S73_WR_U16(base, off, val)   av1_s73_wr_u16((base), (off), (val))
#define AV1_S73_WR_S32(base, off, val)   av1_s73_wr_s32((base), (off), (val))
#define AV1_S73_WR_U32(base, off, val)   av1_s73_wr_u32((base), (off), (val))
#define AV1_S73_WR_F32(base, off, val)   av1_s73_wr_f32((base), (off), (val))
#define AV1_S73_RD_PTR(base, off)        av1_s73_rd_ptr((base), (off))
#define AV1_S73_RD_U8P(base, off)        av1_s73_rd_u8p((base), (off))
#define AV1_S73_RD_CPTR(base, off)       av1_s73_rd_cptr((base), (off))
#define AV1_S73_RD_U8(base, off)         av1_s73_rd_u8((base), (off))
#define AV1_S73_RD_S16(base, off)        av1_s73_rd_s16((base), (off))
#define AV1_S73_RD_U16(base, off)        av1_s73_rd_u16((base), (off))
#define AV1_S73_RD_S32(base, off)        av1_s73_rd_s32((base), (off))
#define AV1_S73_RD_U32(base, off)        av1_s73_rd_u32((base), (off))
#define AV1_S73_RD_F32(base, off)        av1_s73_rd_f32((base), (off))
#define AV1_S73_RD_U128(base, off)       av1_s73_rd_u128((base), (off))
#define AV1_S73_VCALL_V0(vt, off, obj)        av1_s73_vcall_v0((vt), (off), (obj))
#define AV1_S73_VCALL_V1P(vt, off, obj, a1)   av1_s73_vcall_v1p((vt), (off), (obj), (a1))
#define AV1_S73_VCALL_V1I(vt, off, obj, a1)   av1_s73_vcall_v1i((vt), (off), (obj), (a1))
#define AV1_S73_VCALL_V1F(vt, off, obj, f0)   av1_s73_vcall_v1f((vt), (off), (obj), (f0))
#define AV1_S73_VCALL_I0(vt, off, obj)        av1_s73_vcall_i0((vt), (off), (obj))
#define AV1_S73_PTR2S32(x)                    ((s32)(uintptr_t)(x))
#define AV1_S73_PTR2U32(x)                    ((u32)(uintptr_t)(x))
#define AV1_S73_OFF(base, off)                av1_s73_off((u8 *)(base), (off))
#endif

typedef struct {
    u8 *ptr;
    u8 pad[12];
} Av1S73LuiPtr;

extern s32 av1_s73ac_0010d060(void *a0, void *a1, s32 a2, void *a3, s32 a4);
extern s32 av1_s73ac_0011ecc8(void);
extern void av1_s73ac_0011f118(void);
extern s32 av1_s73ac_00122298(void *a0, void *a1);
extern void av1_s73ac_001232b0(void *a0, s32 a1, void *a2, s32 a3);
extern void av1_s73ac_001233c8(void *a0, s32 a1, void *a2);
extern void *av1_s73ac_00123770(void *a0, void *a1, void *a2, void *a3);
extern void av1_s73ac_001237a0(void *a0, void *a1, void *a2, void *a3, void *a4);
extern s32 av1_s73ac_00123948(void *a0, void *a1, s32 a2);
extern void av1_s73ac_00124220(void *a0, const void *a1, s32 a2, f32 f0);
extern void av1_s73ac_00124280(void *a0);
extern void av1_s73ac_0012da80(void *a0);
extern void *av1_s73ac_00136bf0(void);
extern void av1_s73ac_00136e80(void *a0, s32 a1);
extern void av1_s73ac_0013dc50(void *a0, s32 a1);
extern void av1_s73ac_00190578(void *a0, f32 f0);
extern void av1_s73ac_001943b8(void *a0);
extern void av1_s73ac_00195de8(void);
extern s32 av1_s73ac_0019d738(void *a0);
extern void av1_s73ac_001b3588(void *a0, s32 a1);
extern void av1_s73ac_001b3750(void *a0);
extern u8 av1_s73ac_001b9440(void *a0);
extern void *av1_s73ac_001c1950(Av1S73U128 a0);
extern void av1_s73ac_001c28c8(void *a0);
extern void av1_s73ac_001c3a78(u8 *self, s32 a1);
extern void av1_s73ac_001c3ad8(void *a0, s32 a1);
extern void av1_s73ac_001d21d0(void *a0);
extern s32 av1_s73ac_001e1768(void *a0);
extern void av1_s73ac_001e72b8(void *a0);
extern void av1_s73ac_00206b30(void *a0);
extern void av1_s73ac_002174f0(const char *fmt, ...);
extern void av1_s73ac_0021d098(void *a0);
extern void av1_s73ac_0021d2b8(void *a0);
extern void av1_s73ac_0021d348(void *a0);
extern void *av1_s73ac_00226b80(void *a0, s32 a1);
extern void av1_s73ac_0022a950(void *a0, void *a1);
extern void av1_s73ac_0022af58(void *a0, void *a1);
extern f32 av1_s73ac_0027b490(void *a0);
extern void av1_s73ac_002b2da0(void *a0);
extern void av1_s73ac_002bdf98(void *a0, void *a1, s32 a2);
extern void av1_s73ac_002bdfe0(void *a0, void *a1, f32 f0);
extern void *av1_s73ac_002be098(void *a0, void *a1);
extern f32 av1_s73ac_002be0f8(void *a0);
extern void *av1_s73ac_002be150(void *a0, void *a1, void *a2);
extern s32 av1_s73ac_002be530(void *a0, void *a1, const void *a2);
extern void av1_s73ac_002c3920(void *a0, void *a1, void *a2, void *a3, s32 a4);
extern void av1_s73ac_002c3a80(void *a0, void *a1, void *a2, void *a3, void *a4);
extern void av1_s73ac_002c6488(void);
extern void *av1_s73ac_002c6488_p(void *a0, void *a1, void *a2, s32 a3);
extern void *av1_s73ac_002eeab8(void *a0);
extern f32 av1_s73ac_002d27d0(void *a0);
extern void av1_s73ac_002dc8b8(void *a0, f32 f0);
extern void av1_s73ac_002eff58(void *a0);
extern void av1_s73ac_0030ed78(void);
extern u32 av1_s73ac_00310d88(void *a0);
extern void av1_s73ac_00324cb8(void *a0, void *a1);
extern void av1_s73ac_00343ab0(void *a0, s32 a1);
extern void av1_s73ac_0034b9a8(void *a0, const void *a1, s32 a2, f32 f0, f32 f1);
extern void av1_s73ac_0034df28(void *a0, f32 f0);
extern void av1_s73ac_0034e1d8(void *a0);
extern void av1_s73ac_003821d0(void *dst, const char *fmt, ...);
extern s32 av1_s73ac_00385298(const void *a0, const void *a1);
extern s32 av1_s73ac_00385390(const void *a0, const void *a1, s32 a2);

extern void *av1_s73ac_arr_003e27c0[];
extern void *av1_s73ac_arr_003e3450[];
extern u8 av1_s73ac_str_003f8fc0[];
extern u8 av1_s73ac_str_003f8ff0[];
extern u8 av1_s73ac_str_003f9388[];
extern u8 av1_s73ac_str_003f93c0[];
extern u8 av1_s73ac_vt_003ff2d0[];
extern u8 av1_s73ac_vt_003ff2f0[];
extern u8 av1_s73ac_vt_003ff398[];
extern u8 av1_s73ac_vt_00408eb0[];
extern u8 av1_s73ac_vt_0040df30[];
extern u8 av1_s73ac_g_00421628_lui[];
extern u8 *av1_s73ac_g_00421628;
extern u8 *av1_s73ac_g_00421f38;
extern u8 av1_s73ac_str_00423418[];
extern u32 av1_s73ac_g_00423ec8;
extern u8 av1_s73ac_str_00423ed0[];
extern u8 av1_s73ac_str_00423ee0[];
extern u8 av1_s73ac_str_00424020[];
extern u8 av1_s73ac_str_00424060[];
extern u8 av1_s73ac_str_00424070[];
extern u8 *av1_s73ac_g_00424098;
extern u32 av1_s73ac_arr_004240c8[];
extern u8 av1_s73ac_str_00424178[];
extern u8 *av1_s73ac_g_0042429c;
extern u8 *av1_s73ac_g_00424b48;
extern u32 av1_s73ac_g_00424b4c;
extern u32 av1_s73ac_g_00424c98;
extern void *av1_s73ac_g_00424c9c;
extern u8 *av1_s73ac_g_00425f2c;
extern u8 *av1_s73ac_g_00426074;
extern Av1S73LuiPtr av1_s73ac_g_0042820c_lui;
extern u32 av1_s73ac_g_00428210;
extern u8 *av1_s73ac_g_004283ac;
extern Av1S73LuiPtr av1_s73ac_g_004283ac_lui;
extern u32 av1_s73ac_g_0042ad48_lui[];
extern u32 av1_s73ac_g_0042ad4c;
extern u8 *av1_s73ac_g_0042ad84;
extern Av1S73LuiPtr av1_s73ac_g_0042ad84_lui;
extern Av1S73LuiPtr av1_s73ac_g_0042ae8c_lui;
extern u8 *av1_s73ac_g_0042b988;
extern Av1S73LuiPtr av1_s73ac_g_0042b988_lui;
extern u32 av1_s73ac_g_0042c6a0_lui[];
extern u32 av1_s73ac_g_0042c800;
extern u32 av1_s73ac_g_0042c804_lui[];
extern u32 av1_s73ac_g_0042c820;
extern u32 av1_s73ac_g_0042c820_lui[];
extern u32 av1_s73ac_arr_0042c820_lui[];
extern u32 av1_s73ac_g_0042c824_lui[];
extern u32 av1_s73ac_arr_0042c890_lui[];
extern u32 av1_s73ac_g_0042c8b0;
extern u32 av1_s73ac_arr_0042c8b0_lui[];
extern u32 av1_s73ac_g_0042c8d0;
extern u32 av1_s73ac_g_0042c8d4_lui[];
extern u32 av1_s73ac_g_0042c980;
extern u32 av1_s73ac_arr_0042c980_lui[];
extern u32 av1_s73ac_g_0042c980_lui[];
extern u32 av1_s73ac_g_0042c984_lui[];
extern u32 av1_s73ac_arr_0042c990_lui[];
extern u32 av1_s73ac_g_0042c994_lui[];
extern f32 av1_s73ac_g_0042c9b0;
extern f32 av1_s73ac_g_0042c9b4_lui[];
extern f32 av1_s73ac_g_0042c9b8_lui[];
extern s32 av1_s73ac_arr_0042cab8[];
extern u8 *av1_s73ac_g_0042cca4;
extern u8 av1_s73ac_g_0042cdf0[];
extern void *av1_s73ac_arr_004350c8[];
extern u32 av1_s73ac_g_0043f9a0_lui[];
extern f32 av1_s73ac_g_0043f9bc_lui[];
extern u8 av1_s73ac_g_004442a8[];

/* 0x001761d0 (52 B) */
void av1_s73ac_001761d0(void) {
    av1_s73ac_0034df28(av1_s73ac_g_0042b988_lui.ptr, 1.0f);
    av1_s73ac_0034e1d8(av1_s73ac_g_0042b988);
}

/* 0x00185ea0 (52 B) */
void av1_s73ac_00185ea0(void) {
    s32 f = AV1_S73_RD_S16(AV1_S73_RD_U8P(av1_s73ac_g_00421628, 0x51dc), 0x2e);
    if ((f & 1) == 0) {
        av1_s73ac_0030ed78();
    }
}

/* 0x001bd180 (52 B) */
u32 av1_s73ac_001bd180(u8 *a0, u8 *a1) {
    if ((AV1_S73_RD_U32(a1, 0) & av1_s73ac_g_0042c984_lui[0]) == av1_s73ac_g_0042c980_lui[0]) {
        return av1_s73ac_g_0042ad4c;
    }
    return AV1_S73_RD_U32(a0, 0x180);
}

/* 0x00166198 (60 B) */
void av1_s73ac_00166198(void *self, void *a1) {
    s32 t = AV1_S73_RD_S32(AV1_S73_RD_U8P(AV1_S73_RD_U8P(av1_s73ac_g_00421f38, 0x21c), 4), 0);
    s32 res = 0;
    if (t < 2) {
        res = (t < 0) ? 0 : 1;
    }
    av1_s73ac_002bdf98(self, a1, res);
}

/* 0x0017d060 (72 B) */
void av1_s73ac_0017d060(void) {
    u8 *p = (u8 *)av1_s73ac_00226b80(AV1_S73_OFF(av1_s73ac_g_0042820c_lui.ptr, 0x74), 13);
    u8 *g = av1_s73ac_g_00421f38;
    void *v = (AV1_S73_RD_S32(g, 0x254) != 0) ? AV1_S73_RD_PTR(g, 0x24c) : NULL;
    AV1_S73_WR_PTR32(p, 0x10, v);
    av1_s73ac_001b3750(p);
}

/* 0x00174490 (84 B) */
void av1_s73ac_00174490(void *self, void *a1) {
    f32 f = av1_s73ac_002be0f8(self);
    (void)a1;
    if (3.75f < f) {
        f = 3.75f;
    }
    av1_s73ac_0034df28(av1_s73ac_g_0042b988_lui.ptr, f);
    av1_s73ac_0013dc50(av1_s73ac_g_00421f38, 0);
}

/* 0x00193c90 (84 B) */
void av1_s73ac_00193c90(void) {
    u32 cur = av1_s73ac_g_0043f9a0_lui[0];
    if (cur != av1_s73ac_g_00424b4c) {
        u8 *p = av1_s73ac_g_00424b48;
        av1_s73ac_g_00424b4c = cur;
        if (p != NULL) {
            do {
                av1_s73ac_001943b8(p);
                p = AV1_S73_RD_U8P(p, 4);
            } while (p != NULL);
        }
    }
}

/* 0x00174408 (88 B) */
void av1_s73ac_00174408(void) {
    av1_s73ac_0034df28(av1_s73ac_g_0042b988_lui.ptr, 1.0f);
    av1_s73ac_0034e1d8(av1_s73ac_g_0042b988);
    av1_s73ac_0034b9a8(av1_s73ac_g_0042b988_lui.ptr, av1_s73ac_str_00424020, 1, 1.25f, 0.0f);
}

/* 0x0019ed08 (88 B) */
s32 av1_s73ac_0019ed08(u8 *self, u8 *a1) {
    if (AV1_S73_RD_U8(self, 0x5a0) != 0U) {
        if ((AV1_S73_RD_U32(a1, 0) & av1_s73ac_g_0042c804_lui[0]) == av1_s73ac_g_0042c800) {
            if (av1_s73ac_0019d738(self) != 1) {
                return 1;
            }
        }
    }
    return 0;
}

/* 0x0016e838 (96 B) */
void av1_s73ac_0016e838(void *self, void *a1) {
    u8 *p = (u8 *)av1_s73ac_002be098(self, a1);
    if (p != NULL) {
        void *q = AV1_S73_RD_PTR(p, 4);
        if (q != NULL) {
            av1_s73ac_0021d348(q);
        }
        av1_s73ac_g_00423ec8 = (av1_s73ac_g_00423ec8 - 1U) - AV1_S73_RD_U32(p, 0);
        av1_s73ac_0021d2b8(p);
    }
}

/* 0x001c5cc0 (96 B) */
void av1_s73ac_001c5cc0(u8 *self) {
    if (AV1_S73_RD_PTR(self, 0) != NULL) {
        av1_s73ac_0022af58(av1_s73ac_g_004283ac, AV1_S73_RD_PTR(self, 0));
        av1_s73ac_0022a950(av1_s73ac_g_004283ac_lui.ptr, AV1_S73_RD_PTR(self, 0));
    }
    if (AV1_S73_RD_U8(self, 4) != 0U) {
        AV1_S73_WR_PTR32(self, 0x44, AV1_S73_OFF(self, 0x1c));
    } else {
        AV1_S73_WR_PTR32(self, 0x44, AV1_S73_OFF(self, 0x30));
    }
    AV1_S73_WR_PTR32(self, 0x74, AV1_S73_OFF(self, 0x70));
}

/* 0x002069f8 (100 B) */
void av1_s73ac_002069f8(u8 *self) {
    u8 *p = AV1_S73_RD_U8P(AV1_S73_RD_U8P(self, 0x9c), 0xff0);
    if (p != NULL && (AV1_S73_RD_U32(p, 0) & av1_s73ac_g_0042c8d4_lui[0]) == av1_s73ac_g_0042c8d0) {
        AV1_S73_WR_PTR32(self, 0xd8, p);
    } else {
        AV1_S73_WR_PTR32(self, 0xd8, NULL);
    }
    av1_s73ac_00206b30(self);
    av1_s73ac_001e72b8(AV1_S73_RD_PTR(self, 0x9c));
}

/* 0x00201fd8 (112 B) */
void av1_s73ac_00201fd8(u8 *self) {
    s32 cur = AV1_S73_RD_S32(self, 0x58c);
    if (cur != -1) {
#if defined(__mips__)
        s32 local;
#else
        s32 local = 0;
#endif
        u8 *p = AV1_S73_RD_U8P(AV1_S73_RD_U8P(self, 0), 0x408);
        const u8 *vt = AV1_S73_RD_CPTR(p, 4);
        AV1_S73_VCALL_V1P(vt, 0x14, AV1_S73_OFF(p, AV1_S73_RD_S16(vt, 0x10)), &local);
        if (local == AV1_S73_RD_S32(self, 0x58c)) {
            AV1_S73_WR_F32(self, 0x588, av1_s73ac_0027b490(av1_s73ac_g_0042cca4) - AV1_S73_RD_F32(self, 0x590));
        }
    }
}

/* 0x0020d9e8 (112 B) */
void av1_s73ac_0020d9e8(u8 *self, u32 a1) {
    AV1_S73_WR_PTR32(self, 0xc, av1_s73ac_vt_0040df30);
    av1_s73ac_g_00428210 = 0U;
    av1_s73ac_00343ab0(AV1_S73_OFF(self, 0x240), 2);
    av1_s73ac_00343ab0(AV1_S73_OFF(self, 0x40), 2);
    AV1_S73_WR_PTR32(self, 0xc, av1_s73ac_vt_00408eb0);
    if ((a1 & 1U) != 0U) {
        av1_s73ac_0021d2b8(self);
    }
}

/* 0x00169618 (116 B) */
void av1_s73ac_00169618(void *self, void *a1) {
    if ((AV1_S73_PTR2S32(av1_s73ac_002be098(self, a1)) ^ 1) == 0) {
        const u8 *msg;
        if (AV1_S73_RD_PTR(AV1_S73_RD_U8P(av1_s73ac_g_00421f38, 0x21c), 4) != NULL) {
            msg = av1_s73ac_str_003f93c0;
        } else {
            msg = av1_s73ac_str_003f9388;
        }
        av1_s73ac_00124220(AV1_S73_OFF(av1_s73ac_g_00421628, 0x5114), msg, 0, 0.0f);
    } else {
        av1_s73ac_00124280(AV1_S73_OFF(av1_s73ac_g_00421628, 0x5114));
    }
}

/* 0x001780c8 (124 B) */
void av1_s73ac_001780c8(void *self, void *a1) {
    s32 res = 0;
    u8 *p = (u8 *)av1_s73ac_002be098(self, a1);
    if (p != NULL && (AV1_S73_RD_U32(p, 0) & av1_s73ac_g_0042c824_lui[0]) == av1_s73ac_g_0042c820) {
        res = (AV1_S73_RD_U32(p, 0x268) == 0x17U);
    }
    av1_s73ac_002bdf98(self, a1, res);
}

/* 0x0017a9f8 (124 B) */
void av1_s73ac_0017a9f8(void *self, void *a1) {
    s32 res = 0;
    u8 *p = (u8 *)av1_s73ac_002be098(self, a1);
    if (p != NULL && (AV1_S73_RD_U32(p, 0) & av1_s73ac_g_0042c824_lui[0]) == av1_s73ac_g_0042c820) {
        res = (AV1_S73_RD_U32(p, 0x268) == 0xb5U);
    }
    av1_s73ac_002bdf98(self, a1, res);
}

/* 0x001b93c0 (124 B) */
void av1_s73ac_001b93c0(u8 *self, s32 a1) {
    u8 *p;
    if (AV1_S73_RD_U8(av1_s73ac_g_00421f38, 0x3911) == 0U && (p = AV1_S73_RD_U8P(self, 0x330)) != NULL) {
        u8 flag = 0U;
        if (AV1_S73_RD_U8(p, 8) != 0U && a1 == 0) {
            av1_s73ac_001c28c8(p);
            p = AV1_S73_RD_U8P(self, 0x330);
        }
        if (a1 != 0) {
            flag = (AV1_S73_RD_PTR(p, 4) != NULL) ? 1U : 0U;
        }
        AV1_S73_WR_U8(p, 9, flag);
        AV1_S73_WR_U8(p, 8, flag);
    }
}

/* 0x00167880 (140 B) */
void av1_s73ac_00167880(u8 *self, void *a1) {
    u8 *p = (u8 *)av1_s73ac_002eeab8(AV1_S73_RD_PTR(self, 200));
    if (p != NULL && (AV1_S73_RD_U32(p, 0) & av1_s73ac_g_0042c824_lui[0]) == av1_s73ac_g_0042c820 && AV1_S73_RD_S32(p, 0x268) == 1) {
        av1_s73ac_002bdf98(self, a1, 1);
        return;
    }
    av1_s73ac_002bdf98(self, a1, 0);
}

/* 0x00180910 (140 B) */
void av1_s73ac_00180910(void *self, void *a1) {
#if defined(__mips__)
    u8 flag;
#else
    u8 flag = 0U;
#endif
    void *v0 = av1_s73ac_002be150(self, a1, &flag);
    void *v1 = av1_s73ac_002be098(self, a1);
    s32 r = av1_s73ac_00123948(AV1_S73_OFF(av1_s73ac_g_00421628, 0x104), v0, AV1_S73_PTR2S32(v1));
    av1_s73ac_002bdf98(self, a1, r);
    if (flag != 0U && v0 != NULL) {
        av1_s73ac_0021d348(v0);
    }
}

/* 0x001c3d30 (140 B) */
void av1_s73ac_001c3d30(u8 *self, s32 idx) {
    u8 *base = AV1_S73_OFF(self, 0x21c);
    u8 *slot = AV1_S73_OFF(base, idx * 12);
    AV1_S73_WR_S32(slot, 0, AV1_S73_RD_S32(slot, 0) + 1);
    av1_s73ac_00123948(AV1_S73_OFF(av1_s73ac_g_00421628, 0x104), av1_s73ac_arr_003e3450[idx], 1);
    av1_s73ac_001c3a78(self, idx);
    av1_s73ac_001c3ad8(self, idx);
    AV1_S73_WR_U8(self, 0x348, 1U);
}

/* 0x00161708 (160 B) */
void av1_s73ac_00161708(u8 *self, void *a1) {
    void *v0 = av1_s73ac_002be098(self, a1);
    void *v1 = av1_s73ac_002be098(self, a1);
    if (AV1_S73_RD_U8(av1_s73ac_g_00421f38, 0x3901) != 0U) {
        av1_s73ac_002174f0((const char *)av1_s73ac_str_003f8fc0, AV1_S73_OFF(self, 0xd0), self, v1, (s32)(AV1_S73_PTR2U32(v1) & 0xffffU));
        av1_s73ac_002174f0((const char *)av1_s73ac_str_003f8ff0, v0);
    }
    av1_s73ac_002c3920(av1_s73ac_g_004442a8, v1, v0, AV1_S73_RD_PTR(self, 0xc8), 0);
}

/* 0x001617a8 (184 B) */
void av1_s73ac_001617a8(u8 *self, void *a1) {
    void *v2 = av1_s73ac_002be098(self, a1);
    void *v1 = av1_s73ac_002be098(self, a1);
    void *v0 = av1_s73ac_002be098(self, a1);
    if (AV1_S73_RD_U8(av1_s73ac_g_00421f38, 0x3901) != 0U) {
        av1_s73ac_002174f0((const char *)av1_s73ac_str_003f8fc0, AV1_S73_OFF(self, 0xd0), self, v0, (s32)(AV1_S73_PTR2U32(v0) & 0xffffU));
        av1_s73ac_002174f0((const char *)av1_s73ac_str_003f8ff0, v1);
    }
    av1_s73ac_002c3a80(av1_s73ac_g_004442a8, v0, v1, AV1_S73_RD_PTR(self, 0xc8), v2);
}

/* 0x0016d848 (184 B) */
void av1_s73ac_0016d848(void *self, void *a1) {
#if defined(__mips__)
    u8 flag;
#else
    u8 flag = 0U;
#endif
    u32 v3 = (av1_s73ac_002be098(self, a1) != NULL) ? 1U : 0U;
    void *v2 = av1_s73ac_002be098(self, a1);
    u32 v1 = (av1_s73ac_002be098(self, a1) != NULL) ? 1U : 0U;
    void *v0 = av1_s73ac_002be150(self, a1, &flag);
    av1_s73ac_0010d060(AV1_S73_RD_PTR(av1_s73ac_g_00421628, 0x51dc), v0, (s32)v1, v2, (s32)v3);
    if (flag != 0U && v0 != NULL) {
        av1_s73ac_0021d348(v0);
    }
}

/* 0x0017def0 (180 B) */
void av1_s73ac_0017def0(void *self, void *a1) {
#if defined(__mips__)
    u8 f0;
    u8 f1;
#else
    u8 f0 = 0U;
    u8 f1 = 0U;
#endif
    void *v0 = av1_s73ac_002be150(self, a1, &f0);
    void *v1 = av1_s73ac_002be150(self, a1, &f1);
    s32 id = av1_s73ac_00122298(AV1_S73_RD_PTR(av1_s73ac_g_00421f38, 0x218), v0);
    av1_s73ac_001232b0(AV1_S73_OFF(av1_s73ac_g_00421628, 0x104), id, v1, 2);
    if (f0 != 0U && v0 != NULL) {
        av1_s73ac_0021d348(v0);
    }
    if (f1 != 0U && v1 != NULL) {
        av1_s73ac_0021d348(v1);
    }
}

/* 0x0017dfa8 (180 B) */
void av1_s73ac_0017dfa8(void *self, void *a1) {
#if defined(__mips__)
    u8 f0;
#else
    u8 f0 = 0U;
#endif
    void *v0 = av1_s73ac_002be150(self, a1, &f0);
    void *v1 = av1_s73ac_002be098(self, a1);
    s32 id = av1_s73ac_00122298(AV1_S73_RD_PTR(av1_s73ac_g_00421f38, 0x218), v0);
    {
        char buf[48];
        av1_s73ac_003821d0(buf, (const char *)av1_s73ac_str_00424178, v1);
        av1_s73ac_001233c8(AV1_S73_OFF(av1_s73ac_g_00421628, 0x104), id, buf);
    }
    if (f0 != 0U && v0 != NULL) {
        av1_s73ac_0021d348(v0);
    }
}

/* 0x001804a0 (196 B) */
void av1_s73ac_001804a0(void *self, void *a1) {
#if defined(__mips__)
    u8 f0;
    u8 f1;
#else
    u8 f0 = 0U;
    u8 f1 = 0U;
#endif
    void *v0 = av1_s73ac_002be150(self, a1, &f0);
    void *v1 = av1_s73ac_002be150(self, a1, &f1);
    void *v2 = av1_s73ac_002be098(self, a1);
    av1_s73ac_001237a0(AV1_S73_OFF(av1_s73ac_g_00421628, 0x104), v0, v1, AV1_S73_RD_PTR(AV1_S73_RD_U8P(av1_s73ac_g_00421f38, 0x21c), 4), v2);
    if (f0 != 0U && v0 != NULL) {
        av1_s73ac_0021d348(v0);
    }
    if (f1 != 0U && v1 != NULL) {
        av1_s73ac_0021d348(v1);
    }
}

/* 0x00180568 (196 B) */
void av1_s73ac_00180568(void *self, void *a1) {
#if defined(__mips__)
    u8 f0;
    u8 f1;
#else
    u8 f0 = 0U;
    u8 f1 = 0U;
#endif
    void *v0 = av1_s73ac_002be150(self, a1, &f0);
    void *v1 = av1_s73ac_002be150(self, a1, &f1);
    void *r = av1_s73ac_00123770(AV1_S73_OFF(av1_s73ac_g_00421628, 0x104), v0, v1, AV1_S73_RD_PTR(AV1_S73_RD_U8P(av1_s73ac_g_00421f38, 0x21c), 4));
    av1_s73ac_002bdf98(self, a1, AV1_S73_PTR2S32(r));
    if (f0 != 0U && v0 != NULL) {
        av1_s73ac_0021d348(v0);
    }
    if (f1 != 0U && v1 != NULL) {
        av1_s73ac_0021d348(v1);
    }
}

/* 0x00195d18 (196 B) */
void av1_s73ac_00195d18(u8 *self, void *a1) {
    u8 *arr;
    s32 i;
    AV1_S73_WR_PTR32(self, 0x1f0, av1_s73ac_vt_003ff2f0);
    AV1_S73_WR_PTR32(self, 0x218, av1_s73ac_vt_003ff2d0);
    AV1_S73_WR_PTR32(self, 0x30, av1_s73ac_vt_003ff398);
    av1_s73ac_00195de8();
    arr = AV1_S73_OFF(self, 0x650);
    for (i = 1; i >= 0; i--) {
        u8 *p = AV1_S73_RD_U8P(arr, 0);
        if (p != NULL) {
            const u8 *vt = AV1_S73_RD_CPTR(p, 0x40);
            AV1_S73_VCALL_V1I(vt, 0xc, AV1_S73_OFF(p, AV1_S73_RD_S16(vt, 8)), 3);
            AV1_S73_WR_PTR32(arr, 0, NULL);
        }
        arr += 4;
    }
    if (--av1_s73ac_g_00424c98 == 0U) {
        av1_s73ac_0021d098(av1_s73ac_g_00424c9c);
        av1_s73ac_g_00424c9c = NULL;
    }
    av1_s73ac_00324cb8(self, a1);
}


/* 0x00179ab8 (104 B) */
void av1_s73ac_00179ab8(void) {
    u8 *p = av1_s73ac_g_00424098;
    if (p != NULL) {
        u8 *arr = AV1_S73_OFF(p, 0x34);
        s32 i = 1;
        do {
            i--;
            av1_s73ac_002b2da0(AV1_S73_RD_PTR(arr, 0));
            arr += 4;
        } while (i >= 0);
        av1_s73ac_0021d2b8(p);
        av1_s73ac_g_00424098 = NULL;
    }
}

/* 0x0017cff8 (104 B) */
void av1_s73ac_0017cff8(u8 *a0) {
    void *s1 = AV1_S73_RD_PTR(a0, 0xc8);
    u8 *p = (u8 *)av1_s73ac_00226b80(AV1_S73_OFF(av1_s73ac_g_0042820c_lui.ptr, 0x74), 13);
    u8 *g = av1_s73ac_g_00421f38;
    void *v = (AV1_S73_RD_S32(g, 0x254) != 0) ? AV1_S73_RD_PTR(g, 0x24c) : NULL;
    AV1_S73_WR_PTR32(p, 0x10, v);
    av1_s73ac_001b3588(p, 8);
    AV1_S73_WR_PTR32(p, 0xe4, s1);
}

/* 0x00181c20 (128 B) */
void av1_s73ac_00181c20(void) {
    u8 *p = av1_s73ac_g_0042429c;
    if (p != NULL) {
        u8 *s1 = AV1_S73_OFF(p, 0x2c);
        u8 *s0 = AV1_S73_OFF(p, 0x28);
        s32 i = 0;
        do {
            i--;
            av1_s73ac_002b2da0(AV1_S73_RD_PTR(s0, 0));
            av1_s73ac_002b2da0(AV1_S73_RD_PTR(s1, 0));
            AV1_S73_WR_PTR32(s0, 0, NULL);
            AV1_S73_WR_PTR32(s1, 0, NULL);
            s0 += 44;
            s1 += 44;
        } while (i >= 0);
        av1_s73ac_0021d2b8(p);
        av1_s73ac_g_0042429c = NULL;
    }
}

/* 0x0017ade0 (144 B) */
void av1_s73ac_0017ade0(void) {
    u8 *node = AV1_S73_RD_U8P(av1_s73ac_g_0042ad84_lui.ptr, 0x14);
    while (node != NULL) {
        u8 *obj = AV1_S73_RD_U8P(node, 0);
        if (obj != NULL && (AV1_S73_RD_U32(obj, 0) & av1_s73ac_arr_0042c890_lui[1]) == av1_s73ac_arr_0042c890_lui[0]) {
            av1_s73ac_002dc8b8(obj, 0.0f);
        }
        node = (node == NULL) ? AV1_S73_RD_U8P(av1_s73ac_g_0042ad84, 0x14) : AV1_S73_RD_U8P(node, 0x14);
    }
}

/* 0x00187cc8 (156 B) */
u32 av1_s73ac_00187cc8(u8 *self) {
    u8 *v1 = AV1_S73_RD_U8P((u8 *)av1_s73ac_001c1950(AV1_S73_RD_U128(self, 0x40)), 0x3e48);
    u8 flag = 0U;
    if (AV1_S73_RD_S32(v1, 0x318) == 0x1a || AV1_S73_RD_S32(v1, 0x320) == 0x1a || AV1_S73_RD_S32(v1, 0x150) != 0) {
        flag = 1U;
    }
    if (flag != 0U) {
        return 1U;
    }
    if (av1_s73ac_001b9440(av1_s73ac_001c1950(AV1_S73_RD_U128(self, 0x40))) == 0U) {
        return 1U;
    }
    return (AV1_S73_RD_U32(AV1_S73_RD_PTR(av1_s73ac_g_00421628, 0x51dc), 0x2c) >> 11) & 1U;
}

/* 0x001d30b8 (156 B) */
void av1_s73ac_001d30b8(u8 *self) {
    s32 i;
    void **arr;
    av1_s73ac_001d21d0(AV1_S73_OFF(self, 0x10));
    arr = av1_s73ac_arr_004350c8;
    for (i = 6; i >= 0; i--) {
        u8 *p = (u8 *)arr[0];
        if (p != NULL) {
            const u8 *vt = AV1_S73_RD_CPTR(p, 0x1a0);
            AV1_S73_VCALL_V1I(vt, 0xc, AV1_S73_OFF(p, AV1_S73_RD_S16(vt, 8)), 3);
        }
        arr[0] = NULL;
        arr++;
    }
    if (av1_s73ac_g_00426074 != NULL) {
        av1_s73ac_002b2da0(av1_s73ac_g_00426074);
    }
    av1_s73ac_g_00426074 = NULL;
    av1_s73ac_0011ecc8();
    av1_s73ac_0011f118();
    av1_s73ac_0012da80(AV1_S73_RD_PTR(av1_s73ac_g_00421f38, 0x38d8));
}

/* 0x0016d5d0 (160 B) */
void av1_s73ac_0016d5d0(void *self, void *a1) {
    char buf[112];
    s32 idx = AV1_S73_PTR2S32(av1_s73ac_002be098(self, a1));
    if ((AV1_S73_PTR2S32(av1_s73ac_002be098(self, a1)) ^ 1) == 0) {
        av1_s73ac_003821d0(buf, (const char *)av1_s73ac_str_00423418, av1_s73ac_arr_003e27c0[idx]);
        av1_s73ac_00124220(AV1_S73_OFF(av1_s73ac_g_00421628, 0x5114), buf, 0, 0.0f);
    } else {
        av1_s73ac_00124280(AV1_S73_OFF(av1_s73ac_g_00421628, 0x5114));
    }
}

/* 0x00187f08 (160 B) */
u32 av1_s73ac_00187f08(u8 *a0, u8 *a1) {
    if ((AV1_S73_RD_U32(a1, 0x10) & av1_s73ac_g_0042c6a0_lui[0]) != 0U) {
        if (AV1_S73_RD_S32(a0, 0x7c8) == 3) {
            return AV1_S73_RD_U32(a0, 0x180) | av1_s73ac_g_0042ad4c;
        }
        return (AV1_S73_RD_U32(a0, 0x180) & ~av1_s73ac_g_0042ad4c) | av1_s73ac_g_0042ad48_lui[0];
    }
    if ((AV1_S73_RD_U32(a1, 0) & av1_s73ac_g_0042c994_lui[0]) == av1_s73ac_arr_0042c990_lui[0]) {
        return AV1_S73_RD_U32(a0, 0x180) | av1_s73ac_g_0042ad48_lui[0];
    }
    return av1_s73ac_00310d88(a0);
}

/* 0x001609b8 (164 B) */
void av1_s73ac_001609b8(void *self, void *a1) {
    void *target = av1_s73ac_002be098(self, a1);
    u8 found = 0U;
    u8 *node = AV1_S73_RD_U8P(av1_s73ac_g_0042ad84_lui.ptr, 0x14);
    while (node != NULL) {
        if (AV1_S73_RD_PTR(node, 0) == target) {
            found = 1U;
            break;
        }
        node = AV1_S73_RD_U8P(node, 0x14);
    }
    if (found != 0U) {
        if ((AV1_S73_RD_U32(target, 0) & av1_s73ac_g_0042c984_lui[0]) == av1_s73ac_g_0042c980) {
            if (AV1_S73_RD_U8(target, 0x660) != 0U) {
                found = 0U;
            }
        }
    }
    av1_s73ac_002bdf98(self, a1, (s32)found);
}

/* 0x001ca088 (172 B) */
void av1_s73ac_001ca088(void *a0) {
    u8 *p = AV1_S73_RD_U8P(a0, 0);
    f32 f = AV1_S73_RD_F32(p, 0x4334);
    if (0.0f < f) {
        if (0.0f < f) {
            f -= av1_s73ac_g_0043f9bc_lui[0];
            if (f < 0.0f) {
                f = 0.0f;
            }
            AV1_S73_WR_F32(p, 0x4334, f);
        } else if (f < 0.0f) {
            f += av1_s73ac_g_0043f9bc_lui[0];
            if (0.0f < f) {
                f = 0.0f;
            }
            AV1_S73_WR_F32(p, 0x4334, f);
        }
        {
            u8 *p2 = AV1_S73_RD_U8P(a0, 0);
            if (AV1_S73_RD_F32(p2, 0x4334) == 0.0f) {
                const u8 *vt = AV1_S73_RD_CPTR(p2, 0x30);
                AV1_S73_VCALL_V1I(vt, 0x64, AV1_S73_OFF(p2, AV1_S73_RD_S16(vt, 0x60)), 0);
                av1_s73ac_00136e80(av1_s73ac_g_00421f38, 1);
            }
        }
    }
}

/* 0x00170278 (176 B) */
void av1_s73ac_00170278(void) {
    u8 *node = AV1_S73_RD_U8P(av1_s73ac_g_0042ad84_lui.ptr, 0x20);
    while (node != NULL) {
        u8 *obj = AV1_S73_RD_U8P(node, 0);
        node = (node == NULL) ? AV1_S73_RD_U8P(av1_s73ac_g_0042ad84, 0x20) : AV1_S73_RD_U8P(node, 0x14);
        if ((AV1_S73_RD_U32(obj, 0) & av1_s73ac_arr_0042c820_lui[1]) == av1_s73ac_arr_0042c820_lui[0]) {
            if (av1_s73ac_00385390(AV1_S73_OFF(AV1_S73_RD_U8P(AV1_S73_RD_U8P(obj, 0xa4), 0x94), 0x20), av1_s73ac_str_00423ed0, 8) == 0) {
                av1_s73ac_002eff58(obj);
            }
        }
    }
}

/* 0x00170328 (176 B) */
void av1_s73ac_00170328(void) {
    u8 *node = AV1_S73_RD_U8P(av1_s73ac_g_0042ad84_lui.ptr, 0x20);
    while (node != NULL) {
        u8 *obj = AV1_S73_RD_U8P(node, 0);
        node = (node == NULL) ? AV1_S73_RD_U8P(av1_s73ac_g_0042ad84, 0x20) : AV1_S73_RD_U8P(node, 0x14);
        if ((AV1_S73_RD_U32(obj, 0) & av1_s73ac_arr_0042c820_lui[1]) == av1_s73ac_arr_0042c820_lui[0]) {
            if (av1_s73ac_00385390(AV1_S73_OFF(AV1_S73_RD_U8P(AV1_S73_RD_U8P(obj, 0xa4), 0x94), 0x20), av1_s73ac_str_00423ee0, 6) == 0) {
                av1_s73ac_002eff58(obj);
            }
        }
    }
}

/* 0x0016e268 (180 B) */
void av1_s73ac_0016e268(void *self, void *a1) {
#if defined(__mips__)
    u8 flag;
#else
    u8 flag = 0U;
#endif
    u8 *ctx = (u8 *)av1_s73ac_00136bf0();
    void *v0 = av1_s73ac_002be150(self, a1, &flag);
    s32 id = av1_s73ac_00122298(AV1_S73_RD_PTR(ctx, 0x218), v0);
    if (AV1_S73_RD_S32(AV1_S73_RD_U8P(AV1_S73_RD_U8P(av1_s73ac_g_00421f38, 0x21c), 4), 0) == id) {
        av1_s73ac_002bdf98(self, a1, 1);
    } else {
        av1_s73ac_002bdf98(self, a1, 0);
    }
    if (flag != 0U && v0 != NULL) {
        av1_s73ac_0021d348(v0);
    }
}

/* 0x001701c0 (180 B) */
void av1_s73ac_001701c0(void *a0) {
    f32 f = av1_s73ac_002be0f8(a0);
    u8 *node = AV1_S73_RD_U8P(av1_s73ac_g_0042ad84_lui.ptr, 0x20);
    while (node != NULL) {
        u8 *obj = AV1_S73_RD_U8P(node, 0);
        node = (node == NULL) ? AV1_S73_RD_U8P(av1_s73ac_g_0042ad84, 0x20) : AV1_S73_RD_U8P(node, 0x14);
        if ((AV1_S73_RD_U32(obj, 0) & av1_s73ac_arr_0042c820_lui[1]) == av1_s73ac_arr_0042c820_lui[0] &&
            (AV1_S73_RD_U32(obj, 0) & av1_s73ac_arr_0042c8b0_lui[1]) == av1_s73ac_g_0042c8b0) {
            AV1_S73_WR_U8(obj, 0x4cc, (f == 0.001f) ? 1U : 0U);
            AV1_S73_WR_F32(obj, 0x4d0, f);
        }
    }
}

/* 0x0017b338 (180 B) */
void av1_s73ac_0017b338(void *self, void *a1) {
    s32 idx = AV1_S73_PTR2S32(av1_s73ac_002be098(self, a1));
    u32 want = av1_s73ac_arr_004240c8[idx];
    u8 *node = AV1_S73_RD_U8P(av1_s73ac_g_0042ad84_lui.ptr, 0x14);
    s32 count = 0;
    while (node != NULL) {
        u8 *obj = AV1_S73_RD_U8P(node, 0);
        if (obj != NULL && (AV1_S73_RD_U32(obj, 0) & av1_s73ac_arr_0042c820_lui[1]) == av1_s73ac_g_0042c820_lui[0]) {
            if (AV1_S73_RD_U32(obj, 0x268) == want) {
                count++;
            }
        }
        node = (node == NULL) ? AV1_S73_RD_U8P(av1_s73ac_g_0042ad84_lui.ptr, 0x14) : AV1_S73_RD_U8P(node, 0x14);
    }
    av1_s73ac_002bdf98(self, a1, count);
}

/* 0x001c2658 (180 B) */
void av1_s73ac_001c2658(void *a0, void *a1) {
    u8 *node = AV1_S73_RD_U8P(av1_s73ac_g_0042ad84_lui.ptr, 0x14);
    (void)a0;
    while (node != NULL) {
        u8 *obj = AV1_S73_RD_U8P(node, 0);
        if (obj != NULL && (AV1_S73_RD_U32(obj, 0) & av1_s73ac_arr_0042c980_lui[1]) == av1_s73ac_arr_0042c980_lui[0]) {
            if (obj != a1 && AV1_S73_RD_U8(obj, 0x6cc) != 0U) {
                av1_s73ac_00190578(obj, 5.0f);
            }
        }
        node = (node == NULL) ? AV1_S73_RD_U8P(av1_s73ac_g_0042ad84, 0x14) : AV1_S73_RD_U8P(node, 0x14);
    }
}

/* 0x001f4100 (180 B) */
void av1_s73ac_001f4100(u8 *self) {
    AV1_S73_WR_PTR32(self, 0x1f8, av1_s73ac_002c6488_p(av1_s73ac_g_0042ae8c_lui.ptr, AV1_S73_OFF(self, 0x1e4), AV1_S73_RD_PTR(self, 0x1f8), 0x14));
    AV1_S73_WR_PTR32(self, 0x1c, av1_s73ac_002c6488_p(av1_s73ac_g_00425f2c, AV1_S73_OFF(self, 8), AV1_S73_RD_PTR(self, 0x1c), 0x14));
    AV1_S73_WR_PTR32(self, 0x64, av1_s73ac_002c6488_p(av1_s73ac_g_00425f2c, AV1_S73_OFF(self, 0x50), AV1_S73_RD_PTR(self, 0x64), 0x14));
    AV1_S73_WR_PTR32(self, 0xac, av1_s73ac_002c6488_p(av1_s73ac_g_00425f2c, AV1_S73_OFF(self, 0x98), AV1_S73_RD_PTR(self, 0xac), 0x14));
    AV1_S73_WR_PTR32(self, 0xf4, av1_s73ac_002c6488_p(av1_s73ac_g_00425f2c, AV1_S73_OFF(self, 0xe0), AV1_S73_RD_PTR(self, 0xf4), 0x14));
    AV1_S73_WR_PTR32(self, 0x13c, av1_s73ac_002c6488_p(av1_s73ac_g_00425f2c, AV1_S73_OFF(self, 0x128), AV1_S73_RD_PTR(self, 0x13c), 0x14));
}

/* 0x0017ae70 (188 B) */
void av1_s73ac_0017ae70(void) {
    u8 *node = AV1_S73_RD_U8P(av1_s73ac_g_0042ad84_lui.ptr, 0x14);
    while (node != NULL) {
        u8 *obj = AV1_S73_RD_U8P(node, 0);
        if (obj != NULL && (AV1_S73_RD_U32(obj, 0) & av1_s73ac_arr_0042c820_lui[1]) == av1_s73ac_g_0042c820) {
            s32 k = AV1_S73_RD_S32(obj, 0x268);
            if (k == 0x1d) {
                AV1_S73_WR_S32(obj, 0x488, 3);
                AV1_S73_WR_U32(obj, 0x160, (AV1_S73_RD_U32(obj, 0x160) & 0x00ffffffU) | 0x10000000U);
            } else if (k == 0x52) {
                AV1_S73_WR_S32(obj, 0x488, 3);
                AV1_S73_WR_U32(obj, 0x160, (AV1_S73_RD_U32(obj, 0x160) & 0x00ffffffU) | 0x40000000U);
            } else {
                AV1_S73_WR_S32(obj, 0x488, 5);
                AV1_S73_WR_U32(obj, 0x160, (AV1_S73_RD_U32(obj, 0x160) & 0x00ffffffU) | 0x40000000U);
            }
        }
        node = (node == NULL) ? AV1_S73_RD_U8P(av1_s73ac_g_0042ad84, 0x14) : AV1_S73_RD_U8P(node, 0x14);
    }
}

/* 0x0017bd50 (188 B) */
void av1_s73ac_0017bd50(void *self, void *a1) {
    u8 *g = av1_s73ac_g_00421f38;
    u8 *ctx = (AV1_S73_RD_S32(g, 0x254) != 0) ? AV1_S73_RD_U8P(g, 0x24c) : NULL;
    f32 out = 0.0f;
    if (AV1_S73_RD_S32(ctx, 0x32c) == 3) {
        u8 *arr = AV1_S73_OFF(ctx, 0x42c);
        if (av1_s73ac_001e1768(AV1_S73_RD_PTR(ctx, 0x438)) == 4) {
#if defined(__mips__)
            u8 *sub = (u8 *)(((u32 *)arr)[AV1_S73_RD_S32(ctx, 0x32c)]);
#else
            u8 *sub = AV1_S73_RD_U8P(arr, AV1_S73_RD_S32(ctx, 0x32c) * 4);
#endif
            u8 *blk = AV1_S73_OFF(AV1_S73_RD_U8P(sub, 0x380), 0x4a0);
            out = AV1_S73_RD_F32(blk, 0x10) / av1_s73ac_002d27d0(AV1_S73_RD_PTR(blk, 4));
        }
    }
    av1_s73ac_002bdfe0(self, a1, out);
}

/* 0x00177d90 (192 B) */
void av1_s73ac_00177d90(void *self, void *a1) {
    u8 *p = (u8 *)av1_s73ac_002be098(self, a1);
    s32 k = av1_s73ac_002be530(self, a1, av1_s73ac_str_00424060);
    s32 filled = av1_s73ac_002be530(self, a1, av1_s73ac_str_00424070);
    if (k == 4 && filled == 0) {
        AV1_S73_WR_F32(p, 0xc, av1_s73ac_g_0042c9b0);
        AV1_S73_WR_F32(p, 0x10, av1_s73ac_g_0042c9b4_lui[0]);
        AV1_S73_WR_F32(p, 0x14, av1_s73ac_g_0042c9b8_lui[0]);
    } else {
        AV1_S73_WR_F32(p, 0x14, 1e10f);
        AV1_S73_WR_F32(p, 0xc, 1e10f);
        AV1_S73_WR_F32(p, 0x10, 1e10f);
    }
}

/* 0x00178648 (192 B) */
u8 *av1_s73ac_00178648(void *a0) {
    u8 *node = AV1_S73_RD_U8P(av1_s73ac_g_0042ad84_lui.ptr, 0x2c);
    while (node != NULL) {
        u8 *obj = AV1_S73_RD_U8P(node, 0);
        if ((AV1_S73_RD_U32(obj, 0) & av1_s73ac_arr_0042c820_lui[1]) == av1_s73ac_arr_0042c820_lui[0]) {
            if (AV1_S73_RD_S32(obj, 0x268) == 0x15) {
                if (av1_s73ac_00385298(a0, AV1_S73_OFF(AV1_S73_RD_U8P(AV1_S73_RD_U8P(obj, 0xa4), 0x94), 0x20)) == 0) {
                    return obj;
                }
            }
        }
        node = (node == NULL) ? AV1_S73_RD_U8P(av1_s73ac_g_0042ad84, 0x2c) : AV1_S73_RD_U8P(node, 0x14);
    }
    return NULL;
}
