#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Tak 1 (SLUS-20519) Sprint 7.3 Actor / Camera / AI (-G0 batch 3, ee-gcc-2.95.3-136). */

#if defined(__mips__)
typedef unsigned int Av1S73U128 __attribute__((mode(TI)));
typedef void (*Av1S73V0)(void *self);
typedef void (*Av1S73V1P)(void *self, void *a1);
typedef void (*Av1S73V1I)(void *self, s32 a1);
typedef void (*Av1S73V1F)(void *self, f32 f0);
typedef s32 (*Av1S73I0)(void *self);
typedef void *(*Av1S73P0)(void *self);
#define AV1_S73_WR_PTR32(base, off, val) (*(const void **)((u8 *)(base) + (off)) = (const void *)(val))
#define AV1_S73_WR_U8(base, off, val)    (*(u8 *)((u8 *)(base) + (off)) = (val))
#define AV1_S73_WR_S16(base, off, val)   (*(s16 *)((u8 *)(base) + (off)) = (val))
#define AV1_S73_WR_U16(base, off, val)   (*(u16 *)((u8 *)(base) + (off)) = (val))
#define AV1_S73_WR_S32(base, off, val)   (*(s32 *)((u8 *)(base) + (off)) = (val))
#define AV1_S73_WR_U32(base, off, val)   (*(u32 *)((u8 *)(base) + (off)) = (val))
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
#define AV1_S73_RD_F32(base, off)        (*(const f32 *)((const u8 *)(base) + (off)))
#define AV1_S73_RD_U128(base, off)       (*(const Av1S73U128 *)((const u8 *)(base) + (off)))
#define AV1_S73_VCALL_V0(vt, off, obj)        ((*(Av1S73V0 *)((vt) + (off)))((obj)))
#define AV1_S73_VCALL_V1P(vt, off, obj, a1)   ((*(Av1S73V1P *)((vt) + (off)))((obj), (a1)))
#define AV1_S73_VCALL_V1I(vt, off, obj, a1)   ((*(Av1S73V1I *)((vt) + (off)))((obj), (a1)))
#define AV1_S73_VCALL_I0(vt, off, obj)        ((*(Av1S73I0 *)((vt) + (off)))((obj)))
#define AV1_S73_VCALL_P0(vt, off, obj)        ((*(Av1S73P0 *)((vt) + (off)))((obj)))
#define AV1_S73_PTR2S32(x)                    ((s32)(x))
#define AV1_S73_PTR2U32(x)                    ((u32)(x))
#define AV1_S73_S32_TO_PTR(x)                 ((void *)(s32)(x))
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
typedef s32 (*Av1S73I0)(void *self);
typedef void *(*Av1S73P0)(void *self);

extern void av1_s73ac_ptr32_write(void *base, s32 off, const void *val);
extern void *av1_s73ac_ptr32_read(const void *base, s32 off);

static inline void av1_s73_b3_wr_ptr32(void *base, s32 off, const void *val) {
    av1_s73ac_ptr32_write(base, off, val);
}
static inline void av1_s73_b3_wr_u8(void *base, s32 off, u8 val) {
    if (base == NULL) return;
    memcpy((u8 *)base + off, &val, sizeof(val));
}
static inline void av1_s73_b3_wr_s32(void *base, s32 off, s32 val) {
    if (base == NULL) return;
    memcpy((u8 *)base + off, &val, sizeof(val));
}
static inline void av1_s73_b3_wr_u32(void *base, s32 off, u32 val) {
    if (base == NULL) return;
    memcpy((u8 *)base + off, &val, sizeof(val));
}
static inline void av1_s73_b3_wr_f32(void *base, s32 off, f32 val) {
    if (base == NULL) return;
    memcpy((u8 *)base + off, &val, sizeof(val));
}
static inline void av1_s73_b3_wr_u128(void *base, s32 off, Av1S73U128 val) {
    if (base == NULL) return;
    memcpy((u8 *)base + off, &val, sizeof(val));
}
static inline void *av1_s73_b3_rd_ptr(const void *base, s32 off) {
    return av1_s73ac_ptr32_read(base, off);
}
static inline u8 *av1_s73_b3_rd_u8p(const void *base, s32 off) {
    return (u8 *)av1_s73ac_ptr32_read(base, off);
}
static inline const u8 *av1_s73_b3_rd_cptr(const void *base, s32 off) {
    return (const u8 *)av1_s73ac_ptr32_read(base, off);
}
static inline u8 av1_s73_b3_rd_u8(const void *base, s32 off) {
    u8 v;
    if (base == NULL) return 0U;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
static inline s16 av1_s73_b3_rd_s16(const void *base, s32 off) {
    s16 v;
    if (base == NULL) return 0;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
static inline s32 av1_s73_b3_rd_s32(const void *base, s32 off) {
    s32 v;
    if (base == NULL) return 0;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
static inline u32 av1_s73_b3_rd_u32(const void *base, s32 off) {
    u32 v;
    if (base == NULL) return 0U;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
static inline f32 av1_s73_b3_rd_f32(const void *base, s32 off) {
    f32 v;
    if (base == NULL) return 0.0f;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
static inline Av1S73U128 av1_s73_b3_rd_u128(const void *base, s32 off) {
    Av1S73U128 v;
    v.lo = 0U;
    v.hi = 0U;
    if (base == NULL) return v;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
static inline void av1_s73_b3_vcall_v0(const u8 *vt, s32 off, void *obj) {
    Av1S73V0 fn;
    if (vt == NULL || obj == NULL) return;
    memcpy(&fn, vt + off, sizeof(fn));
    if (fn != NULL) fn(obj);
}
static inline void av1_s73_b3_vcall_v1p(const u8 *vt, s32 off, void *obj, void *a1) {
    Av1S73V1P fn;
    if (vt == NULL || obj == NULL) return;
    memcpy(&fn, vt + off, sizeof(fn));
    if (fn != NULL) fn(obj, a1);
}
static inline void av1_s73_b3_vcall_v1i(const u8 *vt, s32 off, void *obj, s32 a1) {
    Av1S73V1I fn;
    if (vt == NULL || obj == NULL) return;
    memcpy(&fn, vt + off, sizeof(fn));
    if (fn != NULL) fn(obj, a1);
}
static inline s32 av1_s73_b3_vcall_i0(const u8 *vt, s32 off, void *obj) {
    Av1S73I0 fn;
    if (vt == NULL || obj == NULL) return 0;
    memcpy(&fn, vt + off, sizeof(fn));
    return (fn != NULL) ? fn(obj) : 0;
}
static inline void *av1_s73_b3_vcall_p0(const u8 *vt, s32 off, void *obj) {
    Av1S73P0 fn;
    if (vt == NULL || obj == NULL) return NULL;
    memcpy(&fn, vt + off, sizeof(fn));
    return (fn != NULL) ? fn(obj) : NULL;
}
static inline u8 *av1_s73_b3_off(u8 *base, s32 off) {
    return (base != NULL) ? (base + off) : NULL;
}
#define AV1_S73_WR_PTR32(base, off, val) av1_s73_b3_wr_ptr32((base), (off), (val))
#define AV1_S73_WR_U8(base, off, val)    av1_s73_b3_wr_u8((base), (off), (val))
#define AV1_S73_WR_S32(base, off, val)   av1_s73_b3_wr_s32((base), (off), (val))
#define AV1_S73_WR_U32(base, off, val)   av1_s73_b3_wr_u32((base), (off), (val))
#define AV1_S73_WR_F32(base, off, val)   av1_s73_b3_wr_f32((base), (off), (val))
#define AV1_S73_WR_U128(base, off, val)  av1_s73_b3_wr_u128((base), (off), (val))
#define AV1_S73_RD_PTR(base, off)        av1_s73_b3_rd_ptr((base), (off))
#define AV1_S73_RD_U8P(base, off)        av1_s73_b3_rd_u8p((base), (off))
#define AV1_S73_RD_CPTR(base, off)       av1_s73_b3_rd_cptr((base), (off))
#define AV1_S73_RD_U8(base, off)         av1_s73_b3_rd_u8((base), (off))
#define AV1_S73_RD_S16(base, off)        av1_s73_b3_rd_s16((base), (off))
#define AV1_S73_RD_S32(base, off)        av1_s73_b3_rd_s32((base), (off))
#define AV1_S73_RD_U32(base, off)        av1_s73_b3_rd_u32((base), (off))
#define AV1_S73_RD_F32(base, off)        av1_s73_b3_rd_f32((base), (off))
#define AV1_S73_RD_U128(base, off)       av1_s73_b3_rd_u128((base), (off))
#define AV1_S73_VCALL_V0(vt, off, obj)        av1_s73_b3_vcall_v0((vt), (off), (obj))
#define AV1_S73_VCALL_V1P(vt, off, obj, a1)   av1_s73_b3_vcall_v1p((vt), (off), (obj), (a1))
#define AV1_S73_VCALL_V1I(vt, off, obj, a1)   av1_s73_b3_vcall_v1i((vt), (off), (obj), (a1))
#define AV1_S73_VCALL_I0(vt, off, obj)        av1_s73_b3_vcall_i0((vt), (off), (obj))
#define AV1_S73_VCALL_P0(vt, off, obj)        av1_s73_b3_vcall_p0((vt), (off), (obj))
#define AV1_S73_PTR2S32(x)                    ((s32)(uintptr_t)(x))
#define AV1_S73_PTR2U32(x)                    ((u32)(uintptr_t)(x))
#define AV1_S73_S32_TO_PTR(x)                 ((void *)(uintptr_t)(u32)(x))
#define AV1_S73_OFF(base, off)                av1_s73_b3_off((u8 *)(base), (off))
#endif

typedef struct {
    u32 f0;
    u32 f4;
    u32 f8;
} Av1S73Flag12;

typedef struct {
    u32 a;
    u32 b;
} Av1S73Blk8;

typedef struct {
    u32 w[9];
} Av1S73Cfg36;

typedef struct {
    u8 flag;
    u8 pad[15];
    u8 data[32];
} Av1S73Entry48;

typedef struct {
    s32 name; /* const void * */
    u32 f4;
    s32 id;
} Av1S73NameId12;

extern void av1_s73ac_00151640(void *a0, void *a1);
extern void av1_s73ac_001584a8(void *a0, void *a1, s32 a2, f32 f0);
extern void av1_s73ac_0018e4b8(void *a0);
extern void av1_s73ac_0018ee88(u8 *self, void *a1);
extern void *av1_s73ac_0019d7a0(void *a0);
extern void av1_s73ac_001be308(u8 *self, s32 a1);
extern void av1_s73ac_0019e330(void *a0, void *a1, void *a2);
extern void av1_s73ac_001a4280(void *a0, s32 a1);
extern void av1_s73ac_001aff00(void *a0);
extern s32 av1_s73ac_001b46e8(void *a0, f32 *f0, f32 *f1);
extern void av1_s73ac_001b93c0(u8 *self, s32 a1);
extern void *av1_s73ac_001b94d0(void *a0);
extern void av1_s73ac_001be1d8(void *a0, const void *a1, s32 a2, s32 a3);
extern void av1_s73ac_001be388(void *a0);
extern void av1_s73ac_001be4d0(void *a0);
extern s32 av1_s73ac_001bfbb0(void *a0, void *a1, s32 a2, s32 *a3, s32 a4, f32 f0, f32 f1);
extern s32 av1_s73ac_001c0c98(void *a0);
extern void av1_s73ac_001c19a0(void *a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern void av1_s73ac_001c2540(void *a0, void *a1, s32 a2, void *a3, s32 a4, s32 a5, s32 a6, s32 a7);
extern void av1_s73ac_001c2a80(void *a0, void *a1, void *a2);
extern void av1_s73ac_001c2b60(void *a0);
extern s32 av1_s73ac_001c4338(void *a0, s32 a1, s32 a2);
extern void av1_s73ac_001c43d8(void *a0, s32 a1);
extern void av1_s73ac_001c7368(void *a0);
extern void av1_s73ac_001d3588(void *a0);
extern void av1_s73ac_001dc030(void *a0);
extern void av1_s73ac_001dc090(void *a0, void *a1, s32 a2, void *a3);
extern void av1_s73ac_001e16b0(void *a0);
extern s32 av1_s73ac_001e1768(void *a0);
extern void av1_s73ac_001e17a0(u8 *self, s32 a1);
extern void av1_s73ac_001e5fb0(void *a0);
extern void av1_s73ac_001e71c8(void *a0);
extern void av1_s73ac_001e72b8(void *a0);
extern void av1_s73ac_001f2348(void *a0, void *a1, f32 f0, f32 f1, f32 f2);
extern s32 av1_s73ac_001f4338(void *a0, s32 a1);
extern void av1_s73ac_001f6f08(void *a0);
extern s32 av1_s73ac_001f7f20(void *a0);
extern s32 av1_s73ac_001f9898(u8 *self, s32 a1);
extern void *av1_s73ac_001fe190_p(void *a0, void *a1, void *a2);
extern s32 av1_s73ac_00205dc8(void *a0, void *a1, void *a2, void *a3, void *a4);
extern void av1_s73ac_00206bd0(void *a0);
extern void av1_s73ac_002084d0(void *a0);
extern void *av1_s73ac_0021d158(s32 sz);
extern void *av1_s73ac_0021d208(s32 sz);
extern void av1_s73ac_0021d2b8(void *a0);
extern void av1_s73ac_0021d348(void *a0);
extern void av1_s73ac_00224250(void *a0);
extern void av1_s73ac_00224a40(void *a0, s32 a1, f32 f0);
extern void av1_s73ac_00224a50(void *a0, void *a1);
extern void *av1_s73ac_00226b80(void *a0, s32 a1);
extern void av1_s73ac_0022a780(void *a0, const char *fmt, ...);
extern void av1_s73ac_0022bbe8(void *a0, void *a1, void *a2, void *a3, s32 a4, s32 a5, u32 a6, s32 a7);
extern void av1_s73ac_00287fe0(void *a0, void *a1, f32 f0, f32 f1);
extern void av1_s73ac_002880b0(void *a0, void *a1, void *a2, void *a3);
extern void av1_s73ac_00288208(void *a0, void *a1, void *a2, f32 f0, f32 f1);
extern s32 av1_s73ac_00288340(void *a0);
extern void av1_s73ac_002883d0(void *a0, f32 f0);
extern void av1_s73ac_00288480(void *a0);
extern void av1_s73ac_0028e390(void *a0);
extern void av1_s73ac_0028e3a0(void *a0);
extern void av1_s73ac_0028eed8(void *a0, s32 a1);
extern void *av1_s73ac_0029c5e0(void *a0, void *a1, void *a2, f32 f0);
extern void av1_s73ac_002a2f48(void *a0, void *a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, f32 f0, f32 f1, f32 f2, f32 f3);
extern void av1_s73ac_002a8ba0(void *a0);
extern void av1_s73ac_002aa0b8(void *a0);
extern void *av1_s73ac_002b8c28(void *a0);
extern void av1_s73ac_002bdf98(void *a0, void *a1, s32 a2);
extern void *av1_s73ac_002be098(void *a0, void *a1);
extern f32 av1_s73ac_002be0f8(void *a0);
extern f32 av1_s73ac_002be0f8_p(void *a0, void *a1);
extern void *av1_s73ac_002be150(void *a0, void *a1, void *a2);
extern s32 av1_s73ac_002be530(void *a0, void *a1, const void *a2);
extern void av1_s73ac_002bf9a0(void *a0, f32 f0);
extern void av1_s73ac_002c0900(void *a0, void *a1, const void *a2);
extern void av1_s73ac_002c3630(void *a0);
extern void av1_s73ac_002c3920(void *a0, void *a1, void *a2, void *a3, s32 a4);
extern void av1_s73ac_002c3a80(void *a0, void *a1, void *a2, void *a3, void *a4);
extern void av1_s73ac_002c6828(void *a0, void *a1);
extern void av1_s73ac_002eea88(void *a0, void *a1);
extern s32 av1_s73ac_002effe0(void *a0);
extern void av1_s73ac_002eff90(void *a0);
extern void av1_s73ac_0030b688(void *a0, s32 a1);
extern void av1_s73ac_0030bc98(void *a0, void *a1);
extern void av1_s73ac_0030d7f8(void *a0, void *a1);
extern void av1_s73ac_00324b80(void *a0, void *a1);
extern void av1_s73ac_00324cb8(void *a0, void *a1);
extern void av1_s73ac_0032b8f8(void *a0, void *a1);
extern void av1_s73ac_0032b900(void *a0);
extern void av1_s73ac_0032ee80(void *a0);
extern void av1_s73ac_0032f068(void *a0, s32 a1);
extern s32 av1_s73ac_00366510(void *a0, void *a1, void *a2);
extern void av1_s73ac_00380ef8(void *dst, const void *src);
extern s32 av1_s73ac_003811d0(const void *a, const void *b);
extern void av1_s73ac_00381908(void *dst, const void *src, s32 n);
extern void *av1_s73ac_00136bf0(void);
extern s32 av1_s73ac_00122c08(void *a0, void *a1, u8 a2);

extern void *av1_s73ac_arr_003ded38[];
extern void *av1_s73ac_arr_003e3868[];
extern void *av1_s73ac_arr_003e38b8[];
extern u8 av1_s73ac_str_003f9bc0[];
extern Av1S73Cfg36 av1_s73ac_g_003fbfc8;
extern Av1S73Cfg36 av1_s73ac_g_003fc028;
extern u8 av1_s73ac_vt_003fead8[];
extern u8 av1_s73ac_vt_003feb80[];
extern u8 av1_s73ac_vt_003feba0[];
extern u8 av1_s73ac_vt_003fedb0[];
extern u8 av1_s73ac_vt_003fedd0[];
extern u8 av1_s73ac_vt_003fee78[];
extern u8 av1_s73ac_vt_004006e0[];
extern u8 av1_s73ac_vt_004007a8[];
extern u8 av1_s73ac_vt_004007c8[];
extern u8 av1_s73ac_vt_00400870[];
extern u8 av1_s73ac_vt_00403798[];
extern u8 av1_s73ac_vt_00403860[];
extern u8 av1_s73ac_vt_00403880[];
extern u8 av1_s73ac_vt_00403928[];
extern u8 av1_s73ac_vt_00403bd0[];
extern u8 av1_s73ac_vt_00403cc0[];
extern u8 av1_s73ac_vt_00404360[];
extern u8 av1_s73ac_vt_004043a0[];
extern Av1S73NameId12 av1_s73ac_arr_0040a930[];
extern Av1S73Flag12 av1_s73ac_arr_0040d028[];
extern Av1S73Flag12 av1_s73ac_arr_0040d0b8[];
extern u8 av1_s73ac_str_00420af0[];
extern u8 av1_s73ac_str_00421cb0[];
extern u64 av1_s73ac_g_00422160;
extern u8 av1_s73ac_str_00423d68[];
extern u8 av1_s73ac_str_00423f10[];
extern u8 av1_s73ac_str_00424188[];
extern u8 av1_s73ac_str_00424198[];
extern u8 av1_s73ac_str_00424568[];
extern u8 av1_s73ac_str_00424570[];
extern u8 av1_s73ac_str_00424578[];
extern u8 av1_s73ac_str_00424588[];
extern u8 av1_s73ac_str_004257f0[];
extern Av1S73Blk8 av1_s73ac_g_00425800;
extern u8 av1_s73ac_str_004262f0[];
extern u8 av1_s73ac_str_00426520[];
extern Av1S73Blk8 av1_s73ac_g_00426c90;
extern u8 av1_s73ac_str_00426dc0[];
extern u8 av1_s73ac_str_00426dd8[];
extern u8 av1_s73ac_str_00426e38[];
extern u8 *av1_s73ac_g_00426fb8;
extern u64 av1_s73ac_g_00427098;
extern u8 *av1_s73ac_g_0042820c;
extern u8 *av1_s73ac_g_004283ac;
extern u8 *av1_s73ac_g_0042ad84;
extern f32 av1_s73ac_g_0042b848;
extern f32 av1_s73ac_g_0042b860;
extern u32 av1_s73ac_g_0042c6e8;
extern u32 av1_s73ac_g_0042c800;
extern u32 av1_s73ac_g_0042c804_lui[];
extern u32 av1_s73ac_g_0042c850;
extern u32 av1_s73ac_arr_0042c850_lui[];
extern u32 av1_s73ac_g_0042c854_lui[];
extern u32 av1_s73ac_g_0042c8f0;
extern u32 av1_s73ac_g_0042c940;
extern u32 av1_s73ac_g_0042c970;
extern u32 av1_s73ac_g_0042c980;
extern Av1S73Entry48 av1_s73ac_arr_00433e20[];
extern u8 av1_s73ac_g_0043f9a0_blk[];
extern u8 av1_s73ac_g_004442a8[];

/* 0x0018a230 (104 B) */
void av1_s73ac_0018a230(u8 *self) {
#if defined(__mips__)
    void *local;
#else
    void *local = NULL;
#endif
    av1_s73ac_002c0900(AV1_S73_RD_PTR(AV1_S73_RD_PTR(self, 0xa4), 0xc), &local, av1_s73ac_str_00420af0);
    if (AV1_S73_RD_PTR(self, 0x7dc) == NULL) {
        AV1_S73_WR_PTR32(self, 0x7dc, av1_s73ac_0029c5e0(av1_s73ac_str_003f9bc0, self, local, 0.0f));
        AV1_S73_WR_U8(self, 0x7d8, 1U);
    }
}

/* 0x00196b58 (104 B) */
s32 av1_s73ac_00196b58(u8 *self, s32 idx) {
    u8 *base = AV1_S73_OFF(self, 0x650);
    u8 *slot = AV1_S73_OFF(base, idx * 4);
    u8 *p = AV1_S73_RD_U8P(slot, 0);
    const u8 *vt = AV1_S73_RD_CPTR(p, 0x40);
    u8 *q;
    AV1_S73_VCALL_V0(vt, 0x14, AV1_S73_OFF(p, AV1_S73_RD_S16(vt, 0x10)));
    q = AV1_S73_RD_U8P(slot, 0);
    if (q != NULL) {
        const u8 *vt2 = AV1_S73_RD_CPTR(q, 0x40);
        AV1_S73_VCALL_V1I(vt2, 0xc, AV1_S73_OFF(q, AV1_S73_RD_S16(vt2, 8)), 3);
    }
    AV1_S73_WR_PTR32(slot, 0, NULL);
    return 0;
}

/* 0x001be468 (104 B) */
void av1_s73ac_001be468(u8 *self, s32 a1) {
    av1_s73ac_001be4d0(self);
    if (a1 != 0) {
        av1_s73ac_001c4338(AV1_S73_RD_PTR(self, 0x3e48), 2, 0);
    } else {
        u8 *sub = AV1_S73_RD_U8P(self, 0x3e48);
        if ((AV1_S73_RD_S32(sub, 0x318) ^ 2) == 0) {
            av1_s73ac_001c43d8(sub, 0);
        }
    }
}

/* 0x001dbe18 (104 B) */
void av1_s73ac_001dbe18(u8 *self, f32 f0, f32 f1) {
    u8 *p;
    f32 abs0;
    abs0 = (f0 < 0.0f) ? -f0 : f0;
    if (abs0 < 0.0001f) {
        f0 = 0.0f;
    }
    p = AV1_S73_RD_U8P(self, 0x9c);
    AV1_S73_WR_U8(p, 0x518, 0U);
    AV1_S73_WR_F32(p, 0x514, -f0 * AV1_S73_RD_F32(AV1_S73_RD_PTR(p, 0xc), 0));
    p = AV1_S73_RD_U8P(self, 0x9c);
    if (AV1_S73_RD_U8(p, 0x587) != 0U) {
        AV1_S73_WR_S32(p, 0x51c, 0);
    } else {
        AV1_S73_WR_F32(p, 0x51c, f1 * AV1_S73_RD_F32(AV1_S73_RD_PTR(p, 0xc), 8));
    }
}

/* 0x001ddd30 (104 B) */
void av1_s73ac_001ddd30(u8 *self) {
    u8 *p = AV1_S73_RD_U8P(self, 0x28);
    u8 *base;
    u8 *a0;
    if (p != NULL) {
        const u8 *vt = AV1_S73_RD_CPTR(p, 0x30);
        AV1_S73_VCALL_V0(vt, 0x18c, AV1_S73_OFF(p, AV1_S73_RD_S16(vt, 0x188)));
        AV1_S73_WR_PTR32(self, 0x28, NULL);
    }
    base = AV1_S73_RD_U8P(self, 0);
    a0 = AV1_S73_RD_U8P(AV1_S73_RD_PTR(base, 0xa4), 0);
    AV1_S73_WR_U32(a0, 0x104, AV1_S73_RD_U32(a0, 0x104) & ~0x200U);
    AV1_S73_WR_PTR32(AV1_S73_RD_PTR(self, 0), 0x28, NULL);
}

/* 0x0020f7d0 (104 B) */
void av1_s73ac_0020f7d0(u8 *self, void *a1) {
    AV1_S73_WR_PTR32(self, 0x1f0, av1_s73ac_vt_003fead8);
    AV1_S73_WR_PTR32(self, 0x218, av1_s73ac_vt_003feb80);
    AV1_S73_WR_PTR32(self, 0x30, av1_s73ac_vt_003feba0);
    av1_s73ac_001a4280(AV1_S73_OFF(self, 0x4b0), 2);
    av1_s73ac_00324cb8(self, a1);
}

/* 0x00160018 (108 B) */
void av1_s73ac_00160018(void *self, void *a1) {
    void *v1 = av1_s73ac_002be098(self, a1);
    u8 *p = (u8 *)av1_s73ac_002be098(self, a1);
    av1_s73ac_00151640(AV1_S73_OFF(p, 0x3e90), v1);
    AV1_S73_WR_S32(AV1_S73_OFF(p, 0x3e50), 0x23c, 1);
}

/* 0x001905f8 (108 B) */
s32 av1_s73ac_001905f8(void *a0, const void *name) {
    Av1S73NameId12 *p = av1_s73ac_arr_0040a930;
    Av1S73NameId12 *end = av1_s73ac_arr_0040a930 + 18;
    (void)a0;
    while (p < end) {
        if (av1_s73ac_003811d0(PS2_PTR(p->name), name) == 0) {
            return p->id;
        }
        p++;
    }
    return -1;
}

/* 0x001c42c8 (108 B) */
void av1_s73ac_001c42c8(u8 *self) {
    u8 ok;
    if (AV1_S73_RD_S32(self, 0x318) == 2) {
        ok = (AV1_S73_RD_U32(self, 0x30) + 1U < 2U) ? 1U : 0U;
    } else {
        ok = (AV1_S73_RD_U32(self, 0x30) < 2U) ? 1U : 0U;
    }
    if (ok == 0U) {
        AV1_S73_WR_S32(self, 0x32c, 2);
        av1_s73ac_001be468(AV1_S73_RD_U8P(self, 0x380), 1);
        av1_s73ac_001be308(AV1_S73_RD_U8P(self, 0x380), 0);
    }
}

/* 0x0017f1c0 (112 B) */
void av1_s73ac_0017f1c0(void *self, void *a1) {
    u8 *arr = (u8 *)av1_s73ac_002be098(self, a1);
    void *val = av1_s73ac_002be098(self, a1);
    s32 idx = AV1_S73_PTR2S32(av1_s73ac_002be098(self, a1));
    AV1_S73_WR_PTR32(AV1_S73_RD_U8P(arr, 0), idx * 4, val);
}

/* 0x001b3e18 (112 B) */
void av1_s73ac_001b3e18(u8 *self) {
    Av1S73Blk8 tmp;
    u8 *p;
    const u8 *vt;
    tmp = av1_s73ac_g_00425800;
    AV1_S73_WR_PTR32(AV1_S73_OFF(self, 0xc0), 8, self);
    AV1_S73_WR_S32(self, 0xcc, (s32)tmp.a);
    AV1_S73_WR_S32(self, 0xd0, (s32)tmp.b);
    AV1_S73_WR_PTR32(AV1_S73_RD_U8P(self, 0), 0x418, AV1_S73_OFF(self, 0xc0));
    p = AV1_S73_RD_U8P(AV1_S73_RD_U8P(self, 0), 0x418);
    vt = AV1_S73_RD_CPTR(p, 4);
    AV1_S73_VCALL_V0(vt, 0xc, AV1_S73_OFF(p, AV1_S73_RD_S16(vt, 8)));
}

/* 0x001d6418 (112 B) */
void av1_s73ac_001d6418(u8 *self) {
    u8 *p = AV1_S73_RD_U8P(AV1_S73_RD_U8P(self, 0x9c), 0x380);
    AV1_S73_WR_S32(p, 0x5e4, 0);
    {
        u8 *q = AV1_S73_RD_U8P(AV1_S73_RD_U8P(self, 0x9c), 0x380);
        AV1_S73_WR_U32(q, 0x10, AV1_S73_RD_U32(q, 0x10) & ~av1_s73ac_g_0042c6e8);
    }
    AV1_S73_WR_PTR32(AV1_S73_RD_U8P(self, 0x9c), 0x380, NULL);
    av1_s73ac_002eea88(AV1_S73_RD_PTR(self, 0), NULL);
    AV1_S73_WR_PTR32(AV1_S73_RD_U8P(self, 0), 0x28, NULL);
}

/* 0x001d72b0 (112 B) */
void av1_s73ac_001d72b0(u8 *self, f32 f0, f32 f1) {
    f32 lim = av1_s73ac_g_0042b848;
    f32 v = f1 * lim;
    u8 *p = AV1_S73_RD_U8P(self, 0x9c);
    AV1_S73_WR_U8(p, 0x2a4, 1U);
    if (v < -lim) {
        v = -lim;
    } else if (lim < v) {
        v = lim;
    }
    AV1_S73_WR_F32(p, 0x2a8, v);
    AV1_S73_WR_F32(p, 0x2ac, AV1_S73_RD_F32(self, 0xd4));
    {
        f32 a = -f0 * AV1_S73_RD_F32(self, 0xd8);
        f32 b = AV1_S73_RD_F32(self, 0xe8);
        u8 *q = AV1_S73_RD_U8P(self, 0x9c);
        AV1_S73_WR_F32(q, 0x2a0, b);
        AV1_S73_WR_F32(q, 0x29c, a);
        AV1_S73_WR_U8(q, 0x298, 0U);
    }
}

/* 0x0018c6c0 (116 B) */
s32 av1_s73ac_0018c6c0(void) {
    u8 *node = AV1_S73_RD_U8P(av1_s73ac_g_0042ad84, 0x2c);
    while (node != NULL) {
        u8 *obj = AV1_S73_RD_U8P(node, 0);
        node = (node == NULL) ? AV1_S73_RD_U8P(av1_s73ac_g_0042ad84, 0x2c) : AV1_S73_RD_U8P(node, 0x14);
        if ((AV1_S73_RD_U32(obj, 0) & av1_s73ac_arr_0042c850_lui[1]) == av1_s73ac_g_0042c850) {
            if (AV1_S73_RD_S32(obj, 0x268) == 12) {
                return 1;
            }
        }
    }
    return 0;
}

/* 0x0018e2c8 (116 B) */
u8 *av1_s73ac_0018e2c8(u8 *self, void *a1) {
    av1_s73ac_0030d7f8(self, a1);
    AV1_S73_WR_S32(self, 0x654, 0);
    AV1_S73_WR_PTR32(self, 0x1f0, av1_s73ac_vt_00403880);
    AV1_S73_WR_PTR32(self, 0x218, av1_s73ac_vt_00403860);
    AV1_S73_WR_PTR32(self, 0x51c, av1_s73ac_vt_00403798);
    AV1_S73_WR_PTR32(self, 0x30, av1_s73ac_vt_00403928);
    AV1_S73_WR_S32(self, 0x658, -1);
    av1_s73ac_0018e4b8(self);
    return self;
}

/* 0x001aa120 (116 B) */
void *av1_s73ac_001aa120(u8 *self, s32 *a1, s32 *a2) {
    s32 cur = *a1 - 1;
    if (cur < 0) {
        cur = 39;
    }
    *a2 = cur;
    if (*a1 != AV1_S73_RD_S32(self, 0x1c0)) {
        if (av1_s73ac_arr_00433e20[cur].flag != 0U) {
            return av1_s73ac_arr_00433e20[cur].data;
        }
    }
    *a2 = -1;
    return av1_s73ac_arr_00433e20[*a1].data;
}

/* 0x001ddd98 (116 B) */
void *av1_s73ac_001ddd98(u8 *self) {
    u8 *p;
    const u8 *vt;
#if defined(__mips__)
    u8 *local;
#else
    u8 *local = NULL;
#endif
    p = AV1_S73_RD_U8P(AV1_S73_RD_U8P(self, 0), 0x41c);
    vt = AV1_S73_RD_CPTR(p, 4);
    AV1_S73_VCALL_V1P(vt, 0x14, AV1_S73_OFF(p, AV1_S73_RD_S16(vt, 0x10)), &local);
    if (local != NULL) {
        const u8 *vt2 = AV1_S73_RD_CPTR(local, 0);
        AV1_S73_WR_PTR32(AV1_S73_RD_U8P(self, 0), 0x28, AV1_S73_VCALL_P0(vt2, 0x34, AV1_S73_OFF(local, AV1_S73_RD_S16(vt2, 0x30))));
    } else {
        AV1_S73_WR_PTR32(AV1_S73_RD_U8P(self, 0), 0x28, NULL);
    }
    return AV1_S73_RD_PTR(self, 0x154);
}

/* 0x001f2b50 (116 B) */
void av1_s73ac_001f2b50(u8 *self) {
    s32 t = AV1_S73_RD_S32(AV1_S73_RD_U8P(AV1_S73_RD_U8P(self, 0), 0x3e48), 0x320);
    if (t == 0x20) {
        av1_s73ac_001f2348(self, NULL, 0.0f, 0.0f, 4.5f);
    } else if (t == 0x21) {
        av1_s73ac_001f2348(self, NULL, 0.0f, 0.0f, 5.5f);
    } else {
        av1_s73ac_001f2348(self, NULL, 0.0f, 0.0f, 5.0f);
    }
}

/* 0x001f5850 (116 B) */
void av1_s73ac_001f5850(u8 *self) {
    u32 flags = AV1_S73_RD_U32(self, 0xdc);
    if ((flags & 4U) != 0U && (flags & 0x200U) == 0U) {
        if (AV1_S73_RD_PTR(self, 0xe4) == NULL || av1_s73ac_00288340(AV1_S73_RD_PTR(self, 0xe4)) == 0) {
            av1_s73ac_00288208(av1_s73ac_str_00426dd8, AV1_S73_RD_PTR(self, 0), AV1_S73_OFF(self, 0xe4), 1.0f, 1.0f);
        }
    }
}

/* 0x00205f90 (116 B) */
void av1_s73ac_00205f90(u8 *self, void *a1) {
#if defined(__mips__)
    Av1S73U128 v0;
    Av1S73U128 v1;
    f32 f0;
#else
    Av1S73U128 v0 = {0U, 0U};
    Av1S73U128 v1 = {0U, 0U};
    f32 f0 = 0.0f;
#endif
    u8 *p;
    if (av1_s73ac_00205dc8(self, a1, &v0, &v1, &f0) != 0) {
        p = AV1_S73_OFF(self, 0x3e50);
        AV1_S73_WR_U128(self, 0x40b0, v0);
        AV1_S73_WR_U8(p, 0x257, 1U);
    } else {
        p = AV1_S73_OFF(self, 0x3e50);
        AV1_S73_WR_U8(p, 0x257, 0U);
    }
    AV1_S73_WR_U128(p, 0x240, v1);
    AV1_S73_WR_F32(p, 0x250, f0);
    av1_s73ac_001c7368(p);
}

/* 0x00209f30 (116 B) */
void av1_s73ac_00209f30(u8 *self) {
    if (AV1_S73_RD_U8(self, 0x1c) != 0U) {
        const u8 *vt = AV1_S73_RD_CPTR(self, 0);
        AV1_S73_VCALL_V0(vt, 0x64, AV1_S73_OFF(self, AV1_S73_RD_S16(vt, 0x60)));
    } else {
        const u8 *vt = AV1_S73_RD_CPTR(self, 0);
        AV1_S73_WR_U8(self, 0x1c, 1U);
        AV1_S73_VCALL_V0(vt, 0x64, AV1_S73_OFF(self, AV1_S73_RD_S16(vt, 0x60)));
        vt = AV1_S73_RD_CPTR(self, 0);
        AV1_S73_VCALL_V0(vt, 0x6c, AV1_S73_OFF(self, AV1_S73_RD_S16(vt, 0x68)));
    }
}

/* 0x001668e0 (120 B) */
void av1_s73ac_001668e0(u8 *self, void *a1) {
    f32 f = av1_s73ac_002be0f8_p(self, a1);
    u8 *p = (u8 *)av1_s73ac_002be098(self, a1);
    av1_s73ac_001584a8(AV1_S73_RD_PTR(self, 0xc8), (p != NULL) ? AV1_S73_RD_PTR(p, 0x1b4) : NULL, 0, f);
}

/* 0x00166bd0 (120 B) */
void av1_s73ac_00166bd0(u8 *self, void *a1) {
    f32 f = av1_s73ac_002be0f8_p(self, a1);
    u8 *p = (u8 *)av1_s73ac_002be098(self, a1);
    av1_s73ac_001584a8(AV1_S73_RD_PTR(self, 0xc8), (p != NULL) ? AV1_S73_RD_PTR(p, 0x1b4) : NULL, 1, f);
}

/* 0x0019ed60 (120 B) */
void av1_s73ac_0019ed60(u8 *self, u8 *a1, void *a2) {
    if (AV1_S73_RD_U8(self, 0x5a0) != 0U) {
        if ((AV1_S73_RD_U32(a1, 0) & av1_s73ac_g_0042c804_lui[0]) == av1_s73ac_g_0042c800) {
#if defined(__mips__)
            Av1S73U128 v0;
            Av1S73U128 v1;
#else
            Av1S73U128 v0 = {0U, 0U};
            Av1S73U128 v1 = {0U, 0U};
#endif
            if (av1_s73ac_00366510(a2, &v0, &v1) != 0) {
                av1_s73ac_0019e330(self, a1, &v1);
            }
        }
    }
}

/* 0x001a1100 (120 B) */
u8 *av1_s73ac_001a1100(u8 *self, void *a1) {
    s32 i;
    u8 *p;
    av1_s73ac_00324b80(self, a1);
    AV1_S73_WR_PTR32(self, 0x1f0, av1_s73ac_vt_003fedd0);
    AV1_S73_WR_PTR32(self, 0x218, av1_s73ac_vt_003fedb0);
    AV1_S73_WR_PTR32(self, 0x30, av1_s73ac_vt_003fee78);
    p = AV1_S73_OFF(self, 0x4b8);
    for (i = 1; i >= 0; i--) {
        AV1_S73_WR_S32(p, 0, 0);
        p -= 24;
    }
    return self;
}

/* 0x001f4370 (120 B) */
void av1_s73ac_001f4370(u8 *self, void *a1, f32 *out0, f32 *out1) {
    u8 *p = (u8 *)av1_s73ac_001fe190_p(av1_s73ac_g_00426fb8, AV1_S73_RD_PTR(AV1_S73_RD_U8P(self, 0), 0x14), a1);
    if (p != NULL) {
        *out0 = AV1_S73_RD_F32(p, 0);
        *out1 = AV1_S73_RD_F32(p, 4);
    } else {
        *out0 = 1.0f;
        *out1 = 1.0f;
    }
}

/* 0x00206bd8 (120 B) */
void av1_s73ac_00206bd8(u8 *self, u8 *a1, s32 a2) {
    if (a2 != 0) {
        AV1_S73_WR_U8(a1, 0, (u8)((AV1_S73_RD_U8(a1, 0) & 0xfeU) | (AV1_S73_RD_U8(self, 0xdc) & 1U)));
    } else {
        const u8 *vt = AV1_S73_RD_CPTR(self, 4);
        AV1_S73_WR_U32(self, 0xdc, (AV1_S73_RD_U32(self, 0xdc) & ~1U) | (AV1_S73_RD_U8(a1, 0) & 1U));
        AV1_S73_VCALL_V0(vt, 0x34, AV1_S73_OFF(self, AV1_S73_RD_S16(vt, 0x30)));
    }
    av1_s73ac_00206bd0(self);
}

/* 0x0016bc50 (124 B) */
void av1_s73ac_0016bc50(void *self, void *a1) {
#if defined(__mips__)
    u8 flag;
#else
    u8 flag = 0U;
#endif
    void *p = av1_s73ac_002be150(self, a1, &flag);
    f32 f = av1_s73ac_002be0f8_p(self, a1);
    av1_s73ac_00287fe0(p, NULL, f, 0.0f);
    if (flag != 0U && p != NULL) {
        av1_s73ac_0021d348(p);
    }
}

/* 0x0017eb90 (124 B) */
void av1_s73ac_0017eb90(void *self, void *a1) {
    u8 *p = (u8 *)av1_s73ac_0021d158(20);
    AV1_S73_WR_PTR32(p, 0, av1_s73ac_0021d208(32));
    AV1_S73_WR_S32(p, 0xc, 8);
    AV1_S73_WR_S32(p, 8, 8);
    AV1_S73_WR_S32(p, 4, 0);
    AV1_S73_WR_U8(p, 0x10, 0U);
    AV1_S73_WR_U8(p, 0x11, 0U);
    av1_s73ac_002bdf98(self, a1, AV1_S73_PTR2S32(p));
}

/* 0x0019cca8 (124 B) */
u8 *av1_s73ac_0019cca8(u8 *self, void *a1) {
    av1_s73ac_0030bc98(self, a1);
    AV1_S73_WR_PTR32(self, 0x218, av1_s73ac_vt_004007a8);
    AV1_S73_WR_PTR32(self, 0x1f0, av1_s73ac_vt_004007c8);
    AV1_S73_WR_PTR32(self, 0x51c, av1_s73ac_vt_004006e0);
    AV1_S73_WR_PTR32(self, 0x30, av1_s73ac_vt_00400870);
    AV1_S73_WR_U8(self, 0x5a0, 1U);
    AV1_S73_WR_S32(self, 0x5b8, 0);
    AV1_S73_WR_S32(self, 0x568, 0);
    AV1_S73_WR_U8(self, 0x5b0, 0U);
    AV1_S73_WR_S32(self, 0x5ac, 0);
    AV1_S73_WR_S32(self, 0x5b4, 0);
    return self;
}

/* 0x001be308 (124 B) */
void av1_s73ac_001be308(u8 *self, s32 a1) {
    av1_s73ac_001be388(self);
    if (a1 != 0) {
        if (av1_s73ac_001c4338(AV1_S73_RD_PTR(self, 0x3e48), 1, 0) != 0) {
            u8 *p = AV1_S73_RD_U8P(self, 0xa4);
            AV1_S73_WR_U32(p, 0x104, AV1_S73_RD_U32(p, 0x104) | 0x400U);
        }
    } else {
        u8 *sub = AV1_S73_RD_U8P(self, 0x3e48);
        if ((AV1_S73_RD_S32(sub, 0x318) ^ 1) == 0) {
            av1_s73ac_001c43d8(sub, 1);
        }
    }
}

/* 0x001d4110 (124 B) */
void av1_s73ac_001d4110(u8 *self) {
    f32 v;
    if ((AV1_S73_RD_U8(self, 0x16c) & 1U) != 0U) {
        v = AV1_S73_RD_F32(self, 0x160);
    } else {
        v = AV1_S73_RD_F32(self, 0x15c) * AV1_S73_RD_F32(self, 0x158);
    }
    AV1_S73_WR_F32(AV1_S73_RD_U8P(self, 0x9c), 0xfe0, v);
    av1_s73ac_001e72b8(AV1_S73_RD_PTR(self, 0x9c));
    if (av1_s73ac_00122c08(av1_s73ac_001b94d0(AV1_S73_RD_PTR(self, 0)), (void *)8, 1U) != 0) {
        av1_s73ac_001d3588(self);
    }
}

/* 0x001d5858 (124 B) */
void av1_s73ac_001d5858(u8 *self) {
    u8 *p = AV1_S73_RD_U8P(self, 0xdc);
    f32 cur;
    f32 lo;
    f32 hi;
#if defined(__mips__)
    f32 local;
#else
    f32 local = 0.0f;
#endif
    const u8 *vt;
    u8 *obj;
    if (p != NULL) {
        av1_s73ac_002aa0b8(p);
    }
    cur = AV1_S73_RD_F32(self, 0xe8);
    lo = AV1_S73_RD_F32(self, 0xf4);
    hi = AV1_S73_RD_F32(self, 0xec);
    AV1_S73_WR_F32(self, 0xd0, cur);
    local = (cur - lo) / (hi - lo);
    obj = AV1_S73_RD_U8P(AV1_S73_RD_U8P(self, 0), 0x424);
    vt = AV1_S73_RD_CPTR(obj, 4);
    AV1_S73_VCALL_V1P(vt, 0xc, AV1_S73_OFF(obj, AV1_S73_RD_S16(vt, 8)), &local);
}

/* 0x0016a3f0 (128 B) */
void av1_s73ac_0016a3f0(void *self) {
    u8 *p = (u8 *)av1_s73ac_002be098(self, NULL);
    av1_s73ac_001b93c0(p, 0);
    av1_s73ac_001c19a0(p, 0x3d00, 1, 1, 0, 1);
    av1_s73ac_002c3920(av1_s73ac_g_004442a8, (void *)0x000a00d1, NULL, self, 0);
    AV1_S73_WR_S32(p, 0x294, 3);
}

/* 0x0018cdd8 (128 B) */
void av1_s73ac_0018cdd8(void **arr, s32 n, s32 flag) {
    if (arr != NULL && n > 0) {
        s32 i = n;
        do {
            u8 *p = (u8 *)*arr;
            if (p != NULL) {
                if (flag == 0) {
                    AV1_S73_WR_S32(p, 0x8c, 0);
                    av1_s73ac_0028e3a0(p);
                } else {
                    av1_s73ac_0028e390(p);
                }
            }
            arr++;
            i--;
        } while (i != 0);
    }
}

/* 0x001b25a0 (128 B) */
void av1_s73ac_001b25a0(void *a0) {
    OPENTAK_ALIGNED(8) char buf[256];
    u8 *g0 = (u8 *)av1_s73ac_00136bf0();
    s32 idx;
    (void)g0;
    idx = AV1_S73_RD_S32(AV1_S73_RD_U8P(av1_s73ac_00136bf0(), 0x21c), 4);
#if defined(__mips__)
    *(u64 *)buf = av1_s73ac_g_00422160;
#else
    memcpy(buf, &av1_s73ac_g_00422160, sizeof(u64));
#endif
    av1_s73ac_00380ef8(buf, av1_s73ac_arr_003ded38[idx * 7]);
    av1_s73ac_00380ef8(buf, av1_s73ac_str_004257f0);
    av1_s73ac_00224a50(a0, buf);
}

/* 0x001dbef0 (128 B) */
void av1_s73ac_001dbef0(u8 *self, void *a1) {
    if (AV1_S73_RD_U8(self, 0x154) == 0U) {
        av1_s73ac_001dc090(self, NULL, 0, a1);
    } else if (AV1_S73_RD_F32(self, 0x158) <= 0.0f) {
        av1_s73ac_001dc030(self);
    } else {
        av1_s73ac_001be1d8(AV1_S73_RD_PTR(self, 0), av1_s73ac_str_00426520, 2, 0);
        AV1_S73_WR_S32(self, 0x150, 2);
    }
}

/* 0x001e2f30 (128 B) */
void av1_s73ac_001e2f30(u8 *self) {
#if defined(__mips__)
    s32 local;
#else
    s32 local = 0;
#endif
    if (av1_s73ac_001bfbb0(AV1_S73_RD_PTR(self, 0), &av1_s73ac_g_0042c970, 0, &local, 1, 5.0f, av1_s73ac_g_0042b860 * 90.0f) != 0) {
        if (local != 0) {
            av1_s73ac_002c3a80(av1_s73ac_g_004442a8, (void *)0x000200d2, NULL, AV1_S73_RD_PTR(self, 0), NULL);
        }
    }
}

/* 0x001f6508 (128 B) */
void av1_s73ac_001f6508(u8 *self) {
    s32 cur = av1_s73ac_001f7f20(self);
    if (cur != AV1_S73_RD_S32(self, 0x90)) {
        if (av1_s73ac_00288340(AV1_S73_RD_PTR(self, 0xf0)) == 0) {
            u8 *p = AV1_S73_OFF(self, 0xf0);
            u8 *sub = AV1_S73_RD_U8P(self, 0);
            av1_s73ac_00288480(p);
            av1_s73ac_002880b0(av1_s73ac_str_00426e38, AV1_S73_OFF(sub, 0x40), AV1_S73_OFF(sub, 0x80), p);
        }
        AV1_S73_WR_S32(self, 0x90, cur);
    }
}

/* 0x00205090 (128 B) */
void av1_s73ac_00205090(u8 *self) {
    if (AV1_S73_RD_S32(AV1_S73_RD_U8P(self, 0), 0x294) >= 3) {
        av1_s73ac_001e5fb0(AV1_S73_RD_PTR(self, 0x9c));
    }
    if (AV1_S73_RD_U8(self, 0x1c4) != 0U) {
        u8 *p = AV1_S73_RD_U8P(self, 0x9c);
        AV1_S73_WR_F32(p, 0xfcc, AV1_S73_RD_F32(self, 0x120));
        AV1_S73_WR_F32(p, 0xfc8, 1.0f);
        AV1_S73_WR_S32(p, 0xfc4, 0);
        AV1_S73_WR_S32(p, 0xfd0, 0);
        {
            u8 *q = AV1_S73_RD_U8P(self, 0x9c);
            AV1_S73_WR_S32(q, 0xfd8, 0);
            AV1_S73_WR_S32(q, 0xfd4, 0);
        }
        av1_s73ac_001e71c8(AV1_S73_RD_PTR(self, 0x9c));
    }
}

/* 0x0016b960 (132 B) */
void av1_s73ac_0016b960(void *self, void *a1) {
    void *v0 = av1_s73ac_002be098(self, a1);
    u8 *p = (u8 *)av1_s73ac_002be098(self, a1);
    s32 flag = (v0 != NULL) ? 1 : 0;
    f32 f = av1_s73ac_002be0f8_p(self, a1);
    if (p != NULL) {
        av1_s73ac_0018ee88(p, AV1_S73_S32_TO_PTR(flag));
        if (flag == 0) {
            AV1_S73_WR_F32(p, 0x588, f);
        }
    }
}

/* 0x001763e0 (132 B) */
void av1_s73ac_001763e0(void *self, void *a1) {
    u8 *p = (u8 *)av1_s73ac_002be098(self, a1);
    if ((AV1_S73_RD_U32(p, 0) & av1_s73ac_g_0042c854_lui[0]) == av1_s73ac_g_0042c850 &&
        AV1_S73_RD_S32(p, 0x268) == 6) {
        av1_s73ac_002bdf98(self, a1, 1);
    } else {
        av1_s73ac_002bdf98(self, a1, 0);
    }
}

/* 0x0017ba48 (132 B) */
void av1_s73ac_0017ba48(void *self, void *a1) {
    u8 *p = (u8 *)av1_s73ac_002be098(self, a1);
    if ((AV1_S73_RD_U32(p, 0) & av1_s73ac_g_0042c854_lui[0]) == av1_s73ac_g_0042c850 &&
        AV1_S73_RD_S32(p, 0x268) == 0x83) {
        av1_s73ac_002bdf98(self, a1, 1);
    } else {
        av1_s73ac_002bdf98(self, a1, 0);
    }
}

/* 0x00180a20 (132 B) */
void av1_s73ac_00180a20(void *self, void *a1) {
    u8 *p = AV1_S73_RD_U8P(av1_s73ac_g_0042820c, 0x84);
    s32 r = 0;
    if (p != NULL) {
        const u8 *vt = AV1_S73_RD_CPTR(p, 0xc);
        r = AV1_S73_VCALL_I0(vt, 0x2c, AV1_S73_OFF(p, AV1_S73_RD_S16(vt, 0x28)));
    }
    av1_s73ac_002bdf98(self, a1, (r == 10) ? 1 : 0);
}

/* 0x001c2360 (132 B) */
void av1_s73ac_001c2360(u8 *self) {
    Av1S73Cfg36 cfg;
    cfg = av1_s73ac_g_003fc028;
    av1_s73ac_001c2540(self, &cfg, 9, AV1_S73_OFF(self, 0x442c), 0x28, 0xc, 0x604, 1);
}

/* 0x001f2098 (132 B) */
u8 *av1_s73ac_001f2098(u8 *self, void *a1, void *a2) {
    Av1S73Blk8 tmp;
    AV1_S73_WR_PTR32(self, 0, a1);
    AV1_S73_WR_PTR32(self, 4, av1_s73ac_vt_00403bd0);
    av1_s73ac_001c2b60(AV1_S73_OFF(self, 8));
    tmp = av1_s73ac_g_00426c90;
    AV1_S73_WR_PTR32(self, 0x9c, a2);
    AV1_S73_WR_PTR32(self, 0xa0, av1_s73ac_vt_00403cc0);
    AV1_S73_WR_PTR32(self, 0xa4, self);
    AV1_S73_WR_S32(self, 0xa8, (s32)tmp.a);
    AV1_S73_WR_S32(self, 0xac, (s32)tmp.b);
    return self;
}

/* 0x001f6e80 (136 B) */
s32 av1_s73ac_001f6e80(u8 *self, void *a1) {
    u8 *sub = AV1_S73_RD_U8P(AV1_S73_RD_U8P(self, 0), 0x3e48);
    u8 flag = 0U;
    if (AV1_S73_RD_S32(sub, 0x318) == 0x14 || AV1_S73_RD_S32(sub, 0x320) == 0x14 || AV1_S73_RD_S32(sub, 0x108) != 0) {
        flag = 1U;
    }
    if (flag != 0U) {
        return 0;
    }
    if (a1 == AV1_S73_RD_PTR(self, 0xb0)) {
        if (AV1_S73_RD_F32(self, 0xa4) != 0.0f) {
            return 0;
        }
    }
    av1_s73ac_001f6f08(self);
    return 0;
}

/* 0x001fc7e0 (136 B) */
void av1_s73ac_001fc7e0(u8 *self, f32 f0, f32 f1) {
#if defined(__mips__)
    f32 l0;
    f32 l1;
#else
    f32 l0 = 0.0f;
    f32 l1 = 0.0f;
#endif
    f32 v;
    AV1_S73_WR_F32(self, 0xe4, f0);
    AV1_S73_WR_F32(self, 0xe8, f1);
    av1_s73ac_001c2a80(AV1_S73_RD_PTR(AV1_S73_RD_U8P(self, 0), 0x330), &l0, &l1);
    v = AV1_S73_RD_F32(self, 0xec) - (l1 + l1);
    AV1_S73_WR_F32(self, 0xec, v);
    if (65.0f < v) {
        AV1_S73_WR_F32(self, 0xec, 65.0f);
    }
    if (AV1_S73_RD_F32(self, 0xec) < 20.0f) {
        AV1_S73_WR_F32(self, 0xec, 20.0f);
    }
}

/* 0x00207008 (136 B) */
void *av1_s73ac_00207008(u8 *self) {
    u8 *p;
    u8 *old;
    if (AV1_S73_RD_S32(AV1_S73_RD_U8P(AV1_S73_RD_U8P(self, 0), 0x3e48), 0x320) == 0x14) {
        p = AV1_S73_OFF(self, 0x10);
    } else {
        p = AV1_S73_OFF(self, 0x128);
    }
    AV1_S73_WR_PTR32(self, 0xc, p);
    old = AV1_S73_RD_U8P(self, 8);
    if (AV1_S73_RD_PTR(self, 0xc) != old) {
        const u8 *vt = AV1_S73_RD_CPTR(old, 4);
        const u8 *vt2;
        u8 *cur;
        AV1_S73_VCALL_V0(vt, 0x3c, AV1_S73_OFF(old, AV1_S73_RD_S16(vt, 0x38)));
        cur = AV1_S73_RD_U8P(self, 0xc);
        vt2 = AV1_S73_RD_CPTR(cur, 4);
        AV1_S73_VCALL_V0(vt2, 0x34, AV1_S73_OFF(cur, AV1_S73_RD_S16(vt2, 0x30)));
        AV1_S73_WR_PTR32(self, 8, AV1_S73_RD_PTR(self, 0xc));
    }
    return AV1_S73_RD_PTR(self, 8);
}

/* 0x00208448 (136 B) */
s32 av1_s73ac_00208448(u8 *self, void *a1) {
    u8 *sub = AV1_S73_RD_U8P(AV1_S73_RD_U8P(self, 0), 0x3e48);
    u8 flag = 0U;
    if (AV1_S73_RD_S32(sub, 0x318) == 0x14 || AV1_S73_RD_S32(sub, 0x320) == 0x14 || AV1_S73_RD_S32(sub, 0x108) != 0) {
        flag = 1U;
    }
    if (flag != 0U) {
        return 0;
    }
    if (a1 == AV1_S73_RD_PTR(self, 0x10)) {
        if (AV1_S73_RD_F32(self, 0x14) != 0.0f) {
            return 0;
        }
    }
    av1_s73ac_002084d0(self);
    return 0;
}

/* 0x0016c5f8 (140 B) */
void av1_s73ac_0016c5f8(void *self, void *a1) {
    s32 res = 0;
    u8 *mgr = av1_s73ac_g_0042820c;
    u8 *p = AV1_S73_RD_U8P(mgr, 0x84);
    s32 r = 0;
    if (p != NULL) {
        const u8 *vt = AV1_S73_RD_CPTR(p, 0xc);
        r = AV1_S73_VCALL_I0(vt, 0x2c, AV1_S73_OFF(p, AV1_S73_RD_S16(vt, 0x28)));
    }
    if (r == 12) {
        res = (s32)AV1_S73_RD_U8(AV1_S73_RD_U8P(mgr, 0x84), 0x25);
    }
    av1_s73ac_002bdf98(self, a1, res);
}

/* 0x001840b0 (140 B) */
s32 av1_s73ac_001840b0(const void *s) {
    if (s == NULL) {
        return 2;
    }
    if (av1_s73ac_003811d0(s, av1_s73ac_str_00424568) == 0) {
        return 0;
    }
    if (av1_s73ac_003811d0(s, av1_s73ac_str_00424570) == 0) {
        return 2;
    }
    if (av1_s73ac_003811d0(s, av1_s73ac_str_00424578) == 0) {
        return 3;
    }
    if (av1_s73ac_003811d0(s, av1_s73ac_str_00424588) == 0) {
        return 1;
    }
    return 2;
}

/* 0x001bee20 (140 B) */
void av1_s73ac_001bee20(u8 *self, void *a1) {
    u8 *p = AV1_S73_RD_U8P(av1_s73ac_g_0042820c, 0x84);
    const u8 *vt = AV1_S73_RD_CPTR(p, 0xc);
    s32 r = AV1_S73_VCALL_I0(vt, 0x2c, AV1_S73_OFF(p, AV1_S73_RD_S16(vt, 0x28)));
    if (r == 10) {
        av1_s73ac_001aff00(av1_s73ac_00226b80(AV1_S73_OFF(av1_s73ac_g_0042820c, 0x74), 10));
    }
    av1_s73ac_002bdf98(AV1_S73_RD_PTR(self, 0xa4), a1, 0);
}

/* 0x001edfc0 (140 B) */
void av1_s73ac_001edfc0(u8 *self) {
    s32 idx = av1_s73ac_001f4338(AV1_S73_OFF(self, 0xe8), AV1_S73_RD_S32(self, 0xff4));
    u8 *base = AV1_S73_RD_U8P(self, 0);
    void *p = av1_s73ac_arr_003e3868[idx];
    Av1S73U128 v = AV1_S73_RD_U128(base, 0x40);
    if (p != NULL) {
        s32 flag = 0;
        av1_s73ac_002a2f48(p, &v, 0, 0, 0, 0, 0, -1, 0.0f, 1.0f, 1.0f, AV1_S73_RD_F32(base, 0x120));
        (void)flag;
    }
}

/* 0x001ee050 (140 B) */
void av1_s73ac_001ee050(u8 *self) {
    s32 idx = av1_s73ac_001f4338(AV1_S73_OFF(self, 0xe8), AV1_S73_RD_S32(self, 0xff4));
    u8 *base = AV1_S73_RD_U8P(self, 0);
    void *p = av1_s73ac_arr_003e38b8[idx];
    Av1S73U128 v = AV1_S73_RD_U128(base, 0x40);
    if (p != NULL) {
        s32 flag = 0;
        av1_s73ac_002a2f48(p, &v, 0, 0, 0, 0, 0, -1, 0.0f, 1.0f, 1.0f, AV1_S73_RD_F32(base, 0x120));
        (void)flag;
    }
}

/* 0x00169468 (144 B) */
void av1_s73ac_00169468(void *self, void *a1) {
    void *v0 = av1_s73ac_002be098(self, a1);
    void *v1 = av1_s73ac_002be098(self, a1);
    void *v2 = av1_s73ac_002be098(self, a1);
    if (v2 != NULL) {
        av1_s73ac_0030b688(v2, 3);
    }
    if (v1 != NULL) {
        av1_s73ac_0030b688(v1, 3);
    }
    if (v0 != NULL) {
        av1_s73ac_0030b688(v0, 3);
    }
}

/* 0x0016f930 (144 B) */
void av1_s73ac_0016f930(void *self, void *a1) {
    void *p1 = av1_s73ac_002be098(self, a1);
    void *p0 = av1_s73ac_002be098(self, a1);
    av1_s73ac_00287fe0(av1_s73ac_str_00423f10, NULL, 1.0f, 0.0f);
    av1_s73ac_00288480(&p0);
    av1_s73ac_00288480(&p1);
    av1_s73ac_002bdf98(self, a1, AV1_S73_PTR2S32(p1));
    av1_s73ac_002bdf98(self, a1, AV1_S73_PTR2S32(p0));
}

/* 0x001732d8 (144 B) */
void av1_s73ac_001732d8(void *self, void *a1) {
    u8 *p0 = (u8 *)av1_s73ac_002be098(self, a1);
    void *p1 = av1_s73ac_002be098(self, a1);
    if (p1 != NULL) {
        u32 idx = AV1_S73_RD_U32(p0, 0x4708);
        if (idx < 10U) {
            av1_s73ac_002883d0(p1, (10.0f - (f32)(s32)idx) * 0.8f);
        }
    }
}

/* 0x001b1b20 (144 B) */
u8 *av1_s73ac_001b1b20(u8 *self) {
    av1_s73ac_00224250(self);
    av1_s73ac_002c3630(AV1_S73_OFF(self, 0x190));
    AV1_S73_WR_U8(self, 0x1ac, 0U);
    AV1_S73_WR_U8(self, 0x1ad, 0U);
    AV1_S73_WR_U8(self, 0x1ae, 0U);
    AV1_S73_WR_U8(self, 0x1b0, 0U);
    AV1_S73_WR_U8(self, 0x1b1, 0U);
    AV1_S73_WR_S32(self, 0x1b4, 0);
    AV1_S73_WR_S32(self, 0x1b8, 0);
    AV1_S73_WR_S32(self, 0x1d0, 0);
    AV1_S73_WR_S32(self, 0x1d8, 0);
    AV1_S73_WR_PTR32(self, 0x1a8, av1_s73ac_vt_004043a0);
    AV1_S73_WR_PTR32(self, 0xc, av1_s73ac_vt_00404360);
    AV1_S73_WR_U8(self, 0x1f0, 1U);
    AV1_S73_WR_F32(self, 0x1bc, 5.0f);
    av1_s73ac_00224a40(self, 1, 0.5f);
    return self;
}

/* 0x001c21d0 (144 B) */
void av1_s73ac_001c21d0(u8 *self) {
    if (AV1_S73_RD_U8(self, 0x42b2) == 0U) {
        Av1S73Cfg36 cfg;
        cfg = av1_s73ac_g_003fbfc8;
        av1_s73ac_001c2540(self, &cfg, 9, AV1_S73_OFF(self, 0x4354), 0x28, 9, 4, 0);
    }
}

/* 0x001c3850 (144 B) */
s32 av1_s73ac_001c3850(u8 *self, s32 step, u8 *wrapped) {
    s32 cur = AV1_S73_RD_S32(self, 0x330);
    u8 *base = AV1_S73_OFF(self, 0x21c);
    s32 i;
    for (i = 1; i < 6; i++) {
        cur += step;
        if (cur >= 6) {
            cur = 1;
            *wrapped = 1U;
        }
        if (cur <= 0) {
            cur = 5;
            *wrapped = 1U;
        }
        if ((av1_s73ac_arr_0040d028[cur].f0 & 0x2000U) != 0U) {
            if (AV1_S73_RD_S32(base, cur * 12) != 0) {
                return cur;
            }
        }
    }
    return 0;
}

/* 0x001c38e0 (144 B) */
s32 av1_s73ac_001c38e0(u8 *self, s32 step, u8 *wrapped) {
    s32 cur = AV1_S73_RD_S32(self, 0x334);
    u8 *base = AV1_S73_OFF(self, 0x264);
    s32 i;
    for (i = 1; i < 14; i++) {
        cur += step;
        if (cur >= 14) {
            cur = 1;
            *wrapped = 1U;
        }
        if (cur <= 0) {
            cur = 13;
            *wrapped = 1U;
        }
        if ((av1_s73ac_arr_0040d0b8[cur].f0 & 0x2000U) != 0U) {
            if (AV1_S73_RD_S32(base, cur * 12) != 0) {
                return cur;
            }
        }
    }
    return 0;
}

/* 0x0017ed40 (148 B) */
void av1_s73ac_0017ed40(void *self, void *a1) {
    u8 *list = (u8 *)av1_s73ac_002be098(self, a1);
    s32 i;
    av1_s73ac_0022a780(av1_s73ac_g_004283ac, (const char *)av1_s73ac_str_00424188, AV1_S73_RD_S32(list, 4));
    for (i = 0; i < AV1_S73_RD_S32(list, 4); i++) {
        av1_s73ac_0022a780(av1_s73ac_g_004283ac, (const char *)av1_s73ac_str_00424198, i, AV1_S73_RD_S32(AV1_S73_RD_U8P(list, 0), i * 4));
    }
}

/* 0x00193a80 (148 B) */
void av1_s73ac_00193a80(u8 *self, u32 free_self) {
    u8 *prev = AV1_S73_RD_U8P(self, 0);
    u8 *next;
    u8 *child;
    if (prev != NULL) {
        AV1_S73_WR_PTR32(prev, 4, AV1_S73_RD_PTR(self, 4));
    }
    next = AV1_S73_RD_U8P(self, 4);
    if (next != NULL) {
        AV1_S73_WR_PTR32(next, 0, AV1_S73_RD_PTR(self, 0));
    }
    child = AV1_S73_RD_U8P(self, 8);
    while (child != NULL) {
        u8 *cur = child;
        child = AV1_S73_RD_U8P(child, 8);
        av1_s73ac_0021d2b8(cur);
    }
    if ((free_self & 1U) != 0U) {
        av1_s73ac_0021d2b8(self);
    }
}

/* 0x001b3f08 (148 B) */
void av1_s73ac_001b3f08(u8 *self) {
#if defined(__mips__)
    f32 l0;
    f32 l1;
#else
    f32 l0 = 0.0f;
    f32 l1 = 0.0f;
#endif
    if (av1_s73ac_001b46e8(self, &l0, &l1) != 0) {
        u8 *p = AV1_S73_RD_U8P(self, 0x9c);
        AV1_S73_WR_S32(p, 0xfc4, 1);
        AV1_S73_WR_F32(p, 0xfcc, AV1_S73_RD_F32(self, 0x114));
        AV1_S73_WR_F32(p, 0xfc8, 1.0f);
        AV1_S73_WR_S32(p, 0xfd0, 0);
        {
            u8 *q = AV1_S73_RD_U8P(self, 0x9c);
            AV1_S73_WR_S32(q, 0xfd4, 1);
            AV1_S73_WR_F32(q, 0xfd8, l1);
            AV1_S73_WR_F32(q, 0xfdc, l0);
        }
    } else {
        u8 *p = AV1_S73_RD_U8P(self, 0x9c);
        AV1_S73_WR_S32(p, 0xfc4, 3);
        AV1_S73_WR_S32(p, 0xfd0, 0);
        {
            u8 *q = AV1_S73_RD_U8P(self, 0x9c);
            AV1_S73_WR_S32(q, 0xfd8, 0);
            AV1_S73_WR_S32(q, 0xfd4, 0);
        }
    }
    av1_s73ac_001e72b8(AV1_S73_RD_PTR(self, 0x9c));
}

/* 0x001d3eb8 (148 B) */
void av1_s73ac_001d3eb8(u8 *self) {
    if (AV1_S73_RD_U8(AV1_S73_RD_U8P(self, 0x9c), 0xfec) != 0U) {
        u8 *p;
        f32 f0;
        u8 *base;
        av1_s73ac_001c19a0(AV1_S73_RD_PTR(self, 0), 0x300, 0, 0, 0, 1);
        p = AV1_S73_OFF(AV1_S73_RD_U8P(self, 0x9c), 0xe8);
        f0 = AV1_S73_RD_F32(p, 0x20c);
        AV1_S73_WR_F32(self, 0x158, f0);
        AV1_S73_WR_F32(self, 0x150, f0);
        AV1_S73_WR_F32(self, 0x154, f0);
        AV1_S73_WR_F32(self, 0x164, AV1_S73_RD_F32(p, 0x220));
        base = AV1_S73_RD_U8P(self, 0);
        if (AV1_S73_RD_S32(AV1_S73_RD_U8P(base, 0x3e48), 0x320) == 0x14) {
            av1_s73ac_001be1d8(base, av1_s73ac_str_004262f0, 1, 0);
        }
    }
}

/* 0x001dc200 (148 B) */
void av1_s73ac_001dc200(u8 *self) {
    u8 *base = AV1_S73_RD_U8P(self, 0);
    if (AV1_S73_RD_S32(AV1_S73_RD_U8P(base, 0x3e48), 0x318) == 0) {
        if (av1_s73ac_001bfbb0(base, &av1_s73ac_g_0042c980, -1, (s32 *)(void *)AV1_S73_OFF(base, 0x4490), 0, 1.5f, 90.0f * av1_s73ac_g_0042b860) != 0) {
            u8 *sub = AV1_S73_RD_U8P(self, 0);
            if ((AV1_S73_RD_U32(AV1_S73_RD_U8P(AV1_S73_RD_U8P(sub, 0x4490), 0x65c), 8) & 1U) != 0U) {
                av1_s73ac_001f9898(AV1_S73_OFF(sub, 0x3bd0), 9);
            }
        }
    }
}

/* 0x001e16d0 (148 B) */
void av1_s73ac_001e16d0(u8 *self, u8 *state, s32 save) {
    if (save != 0) {
        u8 *p = AV1_S73_RD_U8P(self, 0x380);
        if (p != NULL) {
            AV1_S73_WR_S32(state, 0, AV1_S73_RD_S32(p, 0x160));
        }
        AV1_S73_WR_S32(state, 4, av1_s73ac_001e1768(self));
    } else {
        void *p = AV1_S73_RD_PTR(state, 0);
        const u8 *vt;
        if (p != NULL) {
            AV1_S73_WR_PTR32(self, 0x380, av1_s73ac_002b8c28(p));
        }
        av1_s73ac_001e17a0(self, AV1_S73_RD_S32(state, 4));
        vt = AV1_S73_RD_CPTR(self, 4);
        AV1_S73_VCALL_V0(vt, 0x44, AV1_S73_OFF(self, AV1_S73_RD_S16(vt, 0x40)));
    }
    av1_s73ac_001e16b0(self);
}

/* 0x001f4ed0 (148 B) */
void av1_s73ac_001f4ed0(u8 *self) {
    if (AV1_S73_RD_S32(AV1_S73_RD_U8P(self, 0), 0x32c) == 9) {
        u8 *p = AV1_S73_RD_U8P(self, 0x9c);
        if (2.0f < AV1_S73_RD_F32(p, 0xfd8)) {
            AV1_S73_WR_F32(p, 0xfd8, 2.0f);
        }
    }
    av1_s73ac_001e72b8(AV1_S73_RD_PTR(self, 0x9c));
    if ((AV1_S73_RD_U32(self, 0xdc) & 4U) != 0U) {
        if (av1_s73ac_002be530(AV1_S73_RD_PTR(AV1_S73_RD_U8P(AV1_S73_RD_U8P(self, 0), 0x4328), 0xa4), (void *)3, av1_s73ac_str_00426dc0) != 0) {
            AV1_S73_WR_S32(AV1_S73_RD_U8P(self, 0x9c), 0xfd4, 4);
        }
    }
}

/* 0x001f5710 (148 B) */
void av1_s73ac_001f5710(u8 *self) {
#if defined(__mips__)
    void *local;
#else
    void *local = NULL;
#endif
    av1_s73ac_002c0900(AV1_S73_RD_PTR(AV1_S73_RD_PTR(AV1_S73_RD_U8P(self, 0), 0xa4), 0xc), &local, av1_s73ac_str_00423d68);
    if ((AV1_S73_RD_S32(self, 0xdc) & 8) == 0) {
        av1_s73ac_002bf9a0(local, 0.2f);
        AV1_S73_WR_U32(self, 0xdc, AV1_S73_RD_U32(self, 0xdc) | 8U);
    } else {
        av1_s73ac_002bf9a0(local, 1.0f);
        AV1_S73_WR_U32(self, 0xdc, AV1_S73_RD_U32(self, 0xdc) & ~8U);
    }
}

/* 0x001febb8 (148 B) */
s32 av1_s73ac_001febb8(u8 *self) {
    OPENTAK_ALIGNED(8) char buf[128];
    s32 i = 0;
#if defined(__mips__)
    *(u64 *)buf = av1_s73ac_g_00427098;
#else
    memcpy(buf, &av1_s73ac_g_00427098, sizeof(u64));
#endif
    av1_s73ac_00380ef8(buf, NULL);
    while (buf[i] != '\0') {
        if (buf[i] == '.') {
            buf[i] = '\0';
            break;
        }
        i++;
    }
    av1_s73ac_00380ef8(buf, av1_s73ac_str_00421cb0);
    av1_s73ac_002c6828(AV1_S73_RD_PTR(self, 0), buf);
    return 1;
}

/* 0x001ffaf0 (148 B) */
void av1_s73ac_001ffaf0(u8 *self) {
    u8 *base = AV1_S73_RD_U8P(self, 0);
    if (AV1_S73_RD_S32(AV1_S73_RD_U8P(base, 0x3e48), 0x318) == 0) {
        if (av1_s73ac_001bfbb0(base, &av1_s73ac_g_0042c980, -1, (s32 *)(void *)AV1_S73_OFF(base, 0x4490), 0, 1.5f, 90.0f * av1_s73ac_g_0042b860) != 0) {
            u8 *sub = AV1_S73_RD_U8P(self, 0);
            if ((AV1_S73_RD_U32(AV1_S73_RD_U8P(AV1_S73_RD_U8P(sub, 0x4490), 0x65c), 8) & 1U) != 0U) {
                av1_s73ac_001f9898(AV1_S73_OFF(sub, 0x3bd0), 9);
            }
        }
    }
}

/* 0x00172998 (152 B) */
void av1_s73ac_00172998(void *self, void *a1) {
    u8 *p0 = (u8 *)av1_s73ac_002be098(self, a1);
    u8 *p1 = (u8 *)av1_s73ac_002be098(self, a1);
    f32 dt = AV1_S73_RD_F32(av1_s73ac_g_0043f9a0_blk, 0x1c);
    AV1_S73_WR_F32(p1, 0, AV1_S73_RD_F32(p1, 0) + AV1_S73_RD_F32(p0, 0) * dt);
    AV1_S73_WR_F32(p1, 4, AV1_S73_RD_F32(p1, 4) + AV1_S73_RD_F32(p0, 4) * dt);
    AV1_S73_WR_F32(p1, 8, AV1_S73_RD_F32(p1, 8) + AV1_S73_RD_F32(p0, 8) * dt);
}

/* 0x0018fff0 (152 B) */
void av1_s73ac_0018fff0(u8 *self, f32 f0) {
    u8 *p = AV1_S73_RD_U8P(self, 0x66c);
    if (p != NULL) {
        av1_s73ac_002a8ba0(p);
    }
    av1_s73ac_002eff90(self);
    av1_s73ac_0028eed8(AV1_S73_RD_PTR(self, 0xa4), 1);
    if (f0 == 0.0f) {
        const u8 *vt = AV1_S73_RD_CPTR(self, 0x30);
        AV1_S73_VCALL_V1I(vt, 0x64, AV1_S73_OFF(self, AV1_S73_RD_S16(vt, 0x60)), 1);
        av1_s73ac_0032f068(self, 1);
    } else {
        AV1_S73_WR_F32(AV1_S73_RD_U8P(self, 0xa4), 0x8c, f0);
    }
}

/* 0x001988d8 (152 B) */
void av1_s73ac_001988d8(u8 *self, void *a1) {
    av1_s73ac_0032b8f8(self, a1);
    if (a1 != NULL && a1 == AV1_S73_RD_PTR(self, 0x4a4)) {
        s32 i;
        AV1_S73_WR_PTR32(self, 0x4a8, a1);
        AV1_S73_WR_PTR32(self, 0x4a4, NULL);
        for (i = 0; i < 2; i++) {
            u8 *p = AV1_S73_OFF(AV1_S73_OFF(self, i * 160), 0x568);
            s32 j;
            for (j = 1; j >= 0; j--) {
                AV1_S73_WR_F32(p, -8, AV1_S73_RD_F32(p, -56));
                AV1_S73_WR_F32(p, 0, AV1_S73_RD_F32(p, -48));
                p += 4;
            }
        }
    }
}

/* 0x0019e8a0 (152 B) */
void av1_s73ac_0019e8a0(u8 *self, void *a1) {
    s32 cnt = AV1_S73_RD_S32(self, 0x5a8) - 1;
    AV1_S73_WR_S32(self, 0x5a8, cnt);
    if (cnt <= 0) {
        if ((AV1_S73_RD_U32(self, 0x5ac) & 4U) != 0U) {
            if (av1_s73ac_0019d7a0(self) != NULL) {
                av1_s73ac_002c3920(av1_s73ac_g_004442a8, av1_s73ac_0019d7a0(self), NULL, a1, AV1_S73_PTR2S32(AV1_S73_OFF(self, 0x200)));
            }
        }
        AV1_S73_WR_S32(self, 0x5a8, 0);
    }
    av1_s73ac_0032b8f8(self, a1);
}

/* 0x0019e938 (152 B) */
void av1_s73ac_0019e938(u8 *self) {
    if (AV1_S73_RD_F32(self, 0x594) <= 0.0f && AV1_S73_RD_F32(self, 0x564) <= 0.0f) {
        u32 f = AV1_S73_RD_U32(self, 0x5ac);
        if ((f & 0x40U) == 0U || AV1_S73_RD_U8(self, 0x5a3) == 0U) {
            if ((f & 0x10000U) == 0U) {
                av1_s73ac_0032b900(self);
                return;
            }
        }
    }
    if (AV1_S73_RD_U8(self, 0x285) == 0U) {
        AV1_S73_WR_U8(self, 0x286, 1U);
        av1_s73ac_0032ee80(self);
    }
}

/* 0x001c0ca8 (152 B) */
s32 av1_s73ac_001c0ca8(u8 *self) {
    s32 s1 = av1_s73ac_001c0c98(self);
    u8 *p = AV1_S73_RD_U8P(self, 0x3e48);
    const u8 *vt = AV1_S73_RD_CPTR(p, 0x384);
    s32 s3;
    s32 s2;
    u8 *sub;
    const u8 *vt2;
    AV1_S73_VCALL_V0(vt, 0xc, AV1_S73_OFF(p, AV1_S73_RD_S16(vt, 8)));
    s3 = av1_s73ac_002effe0(self);
    s2 = s3;
    sub = AV1_S73_RD_U8P(self, 0x42c + AV1_S73_RD_S32(self, 0x32c) * 4);
    vt2 = AV1_S73_RD_CPTR(sub, 4);
    return s1 + s3 + s2 + AV1_S73_VCALL_I0(vt2, 0x6c, AV1_S73_OFF(sub, AV1_S73_RD_S16(vt2, 0x68)));
}

/* 0x001c5dc8 (152 B) */
void av1_s73ac_001c5dc8(u8 *self, void *dst, void *a2, const void *src, s32 len, s32 flag) {
    av1_s73ac_00381908(dst, src, len);
    if (AV1_S73_RD_PTR(self, 0) != NULL) {
        av1_s73ac_0022bbe8(av1_s73ac_g_004283ac, AV1_S73_RD_PTR(self, 0), a2, dst, len, 0, (flag != 0) ? 0x00010010U : 0xffffffffU, 0);
    }
}
