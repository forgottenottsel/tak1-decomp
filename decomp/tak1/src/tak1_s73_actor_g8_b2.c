#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Tak 1 (SLUS-20519) Sprint 7.3 Actor / Camera / AI (-G8 batch 2). */

#if defined(__mips__)
typedef unsigned int Av1S73U128 __attribute__((mode(TI)));
typedef void (*Av1S73V0)(void *self);
typedef void (*Av1S73V1P)(void *self, void *a1);
typedef void (*Av1S73V1I)(void *self, s32 a1);
typedef s32 (*Av1S73I0)(void *self);
typedef u8 *(*Av1S73U8P0)(void *self);
#define AV1_S73_WR_PTR32(base, off, val) (*(const void **)((u8 *)(base) + (off)) = (const void *)(val))
#define AV1_S73_WR_U8(base, off, val)    (*(u8 *)((u8 *)(base) + (off)) = (val))
#define AV1_S73_WR_S32(base, off, val)   (*(s32 *)((u8 *)(base) + (off)) = (val))
#define AV1_S73_WR_U32(base, off, val)   (*(u32 *)((u8 *)(base) + (off)) = (val))
#define AV1_S73_WR_F32(base, off, val)   (*(f32 *)((u8 *)(base) + (off)) = (val))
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
#define AV1_S73_VCALL_U8P0(vt, off, obj)      ((*(Av1S73U8P0 *)((vt) + (off)))((obj)))
#define AV1_S73_PTR2S32(x)                    ((s32)(x))
#define AV1_S73_I2P(x)                        ((void *)(x))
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
typedef s32 (*Av1S73I0)(void *self);
typedef u8 *(*Av1S73U8P0)(void *self);

extern void av1_s73ac_ptr32_write(void *base, s32 off, const void *val);
extern void *av1_s73ac_ptr_read(const void *base, s32 off);

static inline void av1_s73_wr_ptr32(void *base, s32 off, const void *val) { av1_s73ac_ptr32_write(base, off, val); }
static inline void av1_s73_wr_u8(void *base, s32 off, u8 val) { if (base != NULL) *((u8 *)base + off) = val; }
static inline void av1_s73_wr_s32(void *base, s32 off, s32 val) { if (base != NULL) memcpy((u8 *)base + off, &val, sizeof(val)); }
static __attribute__((unused)) inline void av1_s73_wr_u32(void *base, s32 off, u32 val) { if (base != NULL) memcpy((u8 *)base + off, &val, sizeof(val)); }
static inline void av1_s73_wr_f32(void *base, s32 off, f32 val) { if (base != NULL) memcpy((u8 *)base + off, &val, sizeof(val)); }
static inline void *av1_s73_rd_ptr(const void *base, s32 off) { return av1_s73ac_ptr_read(base, off); }
static inline u8 *av1_s73_rd_u8p(const void *base, s32 off) { return (u8 *)av1_s73ac_ptr_read(base, off); }
static inline const u8 *av1_s73_rd_cptr(const void *base, s32 off) { return (const u8 *)av1_s73ac_ptr_read(base, off); }
static inline u8 av1_s73_rd_u8(const void *base, s32 off) { return (base != NULL) ? *((const u8 *)base + off) : 0U; }
static inline s16 av1_s73_rd_s16(const void *base, s32 off) { s16 v = 0; if (base != NULL) memcpy(&v, (const u8 *)base + off, sizeof(v)); return v; }
static __attribute__((unused)) inline u16 av1_s73_rd_u16(const void *base, s32 off) { u16 v = 0U; if (base != NULL) memcpy(&v, (const u8 *)base + off, sizeof(v)); return v; }
static inline s32 av1_s73_rd_s32(const void *base, s32 off) { s32 v = 0; if (base != NULL) memcpy(&v, (const u8 *)base + off, sizeof(v)); return v; }
static inline u32 av1_s73_rd_u32(const void *base, s32 off) { u32 v = 0U; if (base != NULL) memcpy(&v, (const u8 *)base + off, sizeof(v)); return v; }
static inline f32 av1_s73_rd_f32(const void *base, s32 off) { f32 v = 0.0f; if (base != NULL) memcpy(&v, (const u8 *)base + off, sizeof(v)); return v; }
static inline Av1S73U128 av1_s73_rd_u128(const void *base, s32 off) {
    Av1S73U128 v; v.lo = 0U; v.hi = 0U;
    if (base != NULL) memcpy(&v, (const u8 *)base + off, sizeof(v));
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
static inline s32 av1_s73_vcall_i0(const u8 *vt, s32 off, void *obj) {
    Av1S73I0 fn;
    if (vt == NULL || obj == NULL) return 0;
    memcpy(&fn, vt + off, sizeof(fn));
    return (fn != NULL) ? fn(obj) : 0;
}
static __attribute__((unused)) inline u8 *av1_s73_vcall_u8p0(const u8 *vt, s32 off, void *obj) {
    Av1S73U8P0 fn;
    if (vt == NULL || obj == NULL) return NULL;
    memcpy(&fn, vt + off, sizeof(fn));
    return (fn != NULL) ? fn(obj) : NULL;
}
static inline u8 *av1_s73_off(u8 *base, s32 off) { return (base != NULL) ? (base + off) : NULL; }

#define AV1_S73_WR_PTR32(base, off, val) av1_s73_wr_ptr32((base), (off), (val))
#define AV1_S73_WR_U8(base, off, val)    av1_s73_wr_u8((base), (off), (val))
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
#define AV1_S73_VCALL_I0(vt, off, obj)        av1_s73_vcall_i0((vt), (off), (obj))
#define AV1_S73_VCALL_U8P0(vt, off, obj)      av1_s73_vcall_u8p0((vt), (off), (obj))
#define AV1_S73_PTR2S32(x)               ((s32)(uintptr_t)(x))
#define AV1_S73_I2P(x)                   ((void *)(uintptr_t)(x))
#define AV1_S73_OFF(base, off)           av1_s73_off((u8 *)(base), (off))
#endif

typedef struct {
    s32 ptr; /* u8 * */
} Av1S73LuiPtr;

typedef struct {
    u32 f0;
    s32 f4;
    u32 pad[5];
} Av1S73Entry28;

extern s32 av1_s73ac_00122298(void *a0, void *a1);
extern void *av1_s73ac_00123770(void *a0, void *a1, void *a2, void *a3);
extern s32 av1_s73ac_00123850(void *a0, void *a1, void *a2, void *a3, void *a4);
extern s32 av1_s73ac_001238f8(void *a0, const void *a1);
extern void av1_s73ac_00123920(void *a0, const void *a1, s32 a2);
extern void av1_s73ac_00124080(void *a0, s32 a1, f32 f0, s32 a2);
extern void av1_s73ac_00124220(void *a0, const void *a1, s32 a2, f32 f0);
extern void av1_s73ac_00124280(void *a0);
extern void *av1_s73ac_00136bf0(void);
extern void *av1_s73ac_00136bf8(void *a0, Av1S73U128 a1, void *a2);
extern void av1_s73ac_00136e80(void *a0, s32 a1);
extern void av1_s73ac_00137c18(void *a0, s32 a1, f32 f0);
extern void av1_s73ac_00138808(void *a0, s32 a1, s32 a2);
extern void av1_s73ac_0013dc50(void *a0, s32 a1);
extern void av1_s73ac_0013dd08(void *a0, const void *a1, s32 a2);
extern void av1_s73ac_00141040(void *a0, s32 a1);
extern u8 av1_s73ac_0014e660(void *a0, Av1S73U128 a1);
extern void av1_s73ac_001781a0(void);
extern void av1_s73ac_00182e08(void *a0);
extern void av1_s73ac_00183c70(void *a0);
extern void av1_s73ac_00185ed8(void *a0);
extern s32 av1_s73ac_0018e1c0(void *a0, s32 a1, s32 a2, s32 a3);
extern void av1_s73ac_0018fa18(void *a0);
extern void *av1_s73ac_001939e8(void *a0);
extern void av1_s73ac_00193ce8(void *a0, void *a1);
extern void av1_s73ac_00193e08(void *a0, void *a1, void *a2);
extern s32 av1_s73ac_001947b0(void *a0, void *a1);
extern void av1_s73ac_001947e8(void *a0, void *a1);
extern void av1_s73ac_00195de0(void);
extern void av1_s73ac_001afe90(u8 *self, f32 f0, f32 f1);
extern void av1_s73ac_001afee8(void *a0, f32 f0);
extern void av1_s73ac_001b0088(void *a0, s32 a1);
extern void av1_s73ac_001b1bd8(void *a0, f32 f0);
extern void av1_s73ac_001b1d10(void *a0, s32 a1);
extern void av1_s73ac_001b9458(void *a0, void *a1);
extern s32 av1_s73ac_001b9470(void *a0, s32 a1);
extern void av1_s73ac_001c19a0(void *a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern void av1_s73ac_001c21d0(u8 *self);
extern void av1_s73ac_001c2518(void *a0, void *a1, s32 a2);
extern void av1_s73ac_001c44f0(void *a0, s32 a1, s32 a2, s32 a3);
extern void av1_s73ac_001c4ad8(void *a0, void *a1, void *a2, s32 a3);
extern void *av1_s73ac_001c5f80(void *a0);
extern s32 av1_s73ac_001c6008(u8 *self, s32 *a1, s32 *a2);
extern void av1_s73ac_001d7678(void *a0);
extern void av1_s73ac_001dbb08(void *a0);
extern void av1_s73ac_001f4060(void *a0, void *a1);
extern void av1_s73ac_001f40b0(void *a0, void *a1);
extern void av1_s73ac_001f6588(void *a0);
extern void av1_s73ac_001f66d0(void *a0);
extern void av1_s73ac_001f67a8(void *a0);
extern void av1_s73ac_001f76e0(void *a0);
extern void av1_s73ac_001f9048(void *a0);
extern void av1_s73ac_001fea10(void *a0);
extern void *av1_s73ac_001fe0b0(u8 *self);
extern void av1_s73ac_001feeb8(void *a0);
extern void av1_s73ac_00203660(void *a0, void *a1);
extern void av1_s73ac_002083b8(void *a0);
extern void *av1_s73ac_0021d158(s32 sz);
extern void *av1_s73ac_0021d208(s32 sz);
extern void av1_s73ac_0021d2b8(void *a0);
extern void av1_s73ac_0021d348(void *a0);
extern void *av1_s73ac_0021ca78(s32 sz, s32 align, s32 flags);
extern f32 av1_s73ac_002249d0(f32 f0);
extern f32 av1_s73ac_002249e0(void *a0, f32 f0);
extern void av1_s73ac_00224a40(void *a0, s32 a1, f32 f0);
extern void *av1_s73ac_00226b80(void *a0, s32 a1);
extern void av1_s73ac_0022a780(void *a0, const char *fmt, ...);
extern void av1_s73ac_00287fe0(void *a0, void *a1, f32 f0, f32 f1);
extern void av1_s73ac_002881e0(const void *a0, void *a1, void *a2);
extern void av1_s73ac_00288230(const void *a0, Av1S73U128 a1, void *a2);
extern void av1_s73ac_00288420(void *a0, f32 f0, f32 f1);
extern void av1_s73ac_00288480(void *a0);
extern void av1_s73ac_0029d018(void *a0, s32 a1);
extern void av1_s73ac_002a2f48_13(const void *a0, void *a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, f32 f0, f32 f1, f32 f2, f32 f3, s32 a8);
extern void av1_s73ac_002aa0b8(void *a0);
extern void av1_s73ac_002b2da0(void *a0);
extern void av1_s73ac_002bdf98(void *a0, void *a1, s32 a2);
extern void av1_s73ac_002bdfe0(void *a0, void *a1, f32 f0);
extern void *av1_s73ac_002be098(void *a0, void *a1);
extern f32 av1_s73ac_002be0f8_p(void *a0, void *a1);
extern void *av1_s73ac_002be150(void *a0, void *a1, void *a2);
extern s32 av1_s73ac_002be530(void *a0, void *a1, const void *a2);
extern void *av1_s73ac_002be650(void *a0, s32 a1, const void *a2);
extern void av1_s73ac_002c0568(void *a0, const void *a1);
extern void av1_s73ac_002c26f0(s32 a0, void (*fn)(void), void *a2, s32 a3, s32 a4, s32 a5, void *a6);
extern void av1_s73ac_002c3848(void *a0, void *a1);
extern void av1_s73ac_002c3920(void *a0, void *a1, void *a2, void *a3, s32 a4);
extern void av1_s73ac_002c3a80(void *a0, void *a1, void *a2, void *a3, void *a4);
extern s32 av1_s73ac_002c5ea0(void *a0, s32 a1);
extern void av1_s73ac_002c6028(void *a0);
extern void av1_s73ac_002c6048(void *a0, s32 a1, void *a2);
extern void av1_s73ac_002c6130(void *a0, const void *a1);
extern void av1_s73ac_002c67e8(void *a0, const void *a1);
extern void av1_s73ac_002c6af8(void *a0, void *a1);
extern void av1_s73ac_002db940(void *a0);
extern void av1_s73ac_002dc8b8(void *a0, f32 f0);
extern void *av1_s73ac_002dcd88(void *a0, const void *a1, void *a2);
extern void *av1_s73ac_002dcdb8(void *a0, u8 a1);
extern void av1_s73ac_002eea88(void *a0, void *a1);
extern void *av1_s73ac_002eeab8(void *a0);
extern void av1_s73ac_002eff90(void *a0);
extern void av1_s73ac_00324b80(void *a0, void *a1);
extern void av1_s73ac_0032ee80(void *a0);
extern void av1_s73ac_00355698(void *a0, s32 a1);
extern void av1_s73ac_00380e38(void *dst, s32 c, s32 n);
extern s32 av1_s73ac_003811d0(const void *a, const void *b);
extern s32 av1_s73ac_00381438(const void *s);
extern void av1_s73ac_003821d0(void *dst, const char *fmt, ...);
extern s32 av1_s73ac_00385390(const void *a0, const void *a1, s32 a2);

extern Av1S73Entry28 av1_s73ac_arr_003ded38_t[64];
extern u8 av1_s73ac_str_003f3bd0[64];
extern u8 av1_s73ac_str_003f94e8[64];
extern u8 av1_s73ac_str_003f96b8[64];
extern u8 av1_s73ac_str_003f96d0[64];
extern u8 av1_s73ac_str_003f96e8[64];
extern u8 av1_s73ac_str_003fc358[64];
extern u8 av1_s73ac_str_003fc448[64];
extern u8 av1_s73ac_str_003fc460[64];
extern u8 av1_s73ac_vt_004019b0[64];
extern u8 av1_s73ac_vt_004040f0[64];
extern u8 av1_s73ac_str_00420af0[64];
extern u8 av1_s73ac_g_00421618;
extern u8 av1_s73ac_g_00421619;
extern u8 av1_s73ac_g_0042161a;
extern void *av1_s73ac_g_0042161c;
extern void *av1_s73ac_g_00421620;
extern u8 *av1_s73ac_g_00421628;
extern u8 av1_s73ac_g_00421628_lui[64];
extern u8 av1_s73ac_str_00421d60[64];
extern u8 *av1_s73ac_g_00421f38;
extern u8 *av1_s73ac_g_00423460;
extern u8 av1_s73ac_str_00423c50[64];
extern u8 av1_s73ac_str_00423cf0[64];
extern u8 av1_s73ac_str_00423cf8[64];
extern u8 av1_s73ac_str_00423ed0[64];
extern u8 av1_s73ac_str_00423ee8[64];
extern u8 av1_s73ac_str_00423ef8[64];
extern u8 av1_s73ac_str_00423f08[64];
extern u8 av1_s73ac_str_00423fd8[64];
extern u8 av1_s73ac_str_00423fe8[64];
extern u8 *av1_s73ac_g_0042409c;
extern u8 av1_s73ac_str_004240a8[64];
extern u8 *av1_s73ac_g_00424b48;
extern s32 av1_s73ac_g_00425f28;
extern u8 *av1_s73ac_g_00425f2c;
extern u8 av1_s73ac_str_00426128[64];
extern u8 av1_s73ac_str_00426138[64];
extern u8 *av1_s73ac_g_00426fb8;
extern u8 *av1_s73ac_g_00427268;
extern f32 av1_s73ac_g_00428184;
extern u8 *av1_s73ac_g_0042820c;
extern void *av1_s73ac_arr_0042820c_lui[4];
extern void *av1_s73ac_arr_004283ac_lui[4];
extern u8 *av1_s73ac_g_0042ad84;
extern void *av1_s73ac_arr_0042ad84_lui[4];
extern void *av1_s73ac_arr_0042ae8c_lui[4];
extern u32 av1_s73ac_g_0042c820;
extern u32 av1_s73ac_g_0042c820_lui[4];
extern u32 av1_s73ac_g_0042c824_lui[4];
extern u32 av1_s73ac_g_0042c8d0;
extern u32 av1_s73ac_g_0042c8d4_lui[4];
extern u8 av1_s73ac_g_0042cdf0[64];
extern void *av1_s73ac_g_0042d284;
extern void *av1_s73ac_arr_0042d284_lui[4];
extern void *av1_s73ac_g_0042d288;
extern void *av1_s73ac_arr_0042d288_lui[4];
extern u8 av1_s73ac_str_0042e480[64];
extern u8 av1_s73ac_str_0042e4c0[64];
extern u8 av1_s73ac_g_004442a8[4096];

/* 0x002068d0 (196 B) */
void av1_s73ac_002068d0(u8 *self) {
    u8 *p9c;
    u8 *p;
    av1_s73ac_001b9458(AV1_S73_RD_PTR(self, 0), AV1_S73_OFF(self, 8));
    if (av1_s73ac_001b9470(AV1_S73_RD_PTR(self, 0), 2) != 0) {
        AV1_S73_WR_S32(self, 0xdc, AV1_S73_RD_S32(self, 0xdc) | 1);
    } else {
        AV1_S73_WR_S32(self, 0xdc, AV1_S73_RD_S32(self, 0xdc) & ~1);
    }
    av1_s73ac_001c19a0(AV1_S73_RD_PTR(self, 0), 0x100, 1, 1, 0, 1);
    p9c = AV1_S73_RD_U8P(self, 0x9c);
    av1_s73ac_001f4060(AV1_S73_OFF(p9c, 0xe8), AV1_S73_OFF(p9c, 0xf0));
    p9c = AV1_S73_RD_U8P(self, 0x9c);
    av1_s73ac_001f40b0(AV1_S73_OFF(p9c, 0xe8), AV1_S73_OFF(p9c, 0x2a0));
    p = AV1_S73_RD_U8P(AV1_S73_RD_U8P(self, 0x9c), 0xff0);
    if (p != NULL && (AV1_S73_RD_U32(p, 0) & av1_s73ac_g_0042c8d4_lui[0]) == av1_s73ac_g_0042c8d0) {
        AV1_S73_WR_PTR32(self, 0xd8, p);
    } else {
        AV1_S73_WR_PTR32(self, 0xd8, NULL);
    }
}

/* 0x0016f7c8 (204 B) */
void av1_s73ac_0016f7c8(void *self, void *a1) {
#if defined(__mips__)
    void *l1;
    void *l0;
#else
    void *l1 = NULL;
    void *l0 = NULL;
#endif
    void *g;
    l1 = av1_s73ac_002be098(self, a1);
    l0 = av1_s73ac_002be098(self, a1);
    g = av1_s73ac_g_00421f38;
    av1_s73ac_002881e0(av1_s73ac_str_00423ee8, (AV1_S73_RD_S32(g, 0x254) != 0) ? AV1_S73_RD_PTR(g, 0x24c) : NULL, &l0);
    av1_s73ac_00287fe0(av1_s73ac_str_00423ef8, NULL, 1.0f, 0.0f);
    av1_s73ac_00287fe0(av1_s73ac_str_00423f08, &l1, 1.0f, -4.0f);
    av1_s73ac_002bdf98(self, a1, AV1_S73_PTR2S32(l1));
    av1_s73ac_002bdf98(self, a1, AV1_S73_PTR2S32(l0));
}

/* 0x001703d8 (208 B) */
void av1_s73ac_001703d8(void) {
    u8 *cur = AV1_S73_RD_U8P(av1_s73ac_arr_0042ad84_lui[0], 0x2c);
    while (cur != NULL) {
        u8 *obj = AV1_S73_RD_U8P(cur, 0);
        cur = (cur != NULL) ? AV1_S73_RD_U8P(cur, 0x14) : AV1_S73_RD_U8P(av1_s73ac_g_0042ad84, 0x2c);
        if ((AV1_S73_RD_U32(obj, 0) & av1_s73ac_g_0042c824_lui[0]) == av1_s73ac_g_0042c820_lui[0]) {
            if (av1_s73ac_00385390(AV1_S73_OFF(AV1_S73_RD_U8P(AV1_S73_RD_U8P(obj, 0xa4), 0x94), 0x20), av1_s73ac_str_00423ed0, 8) == 0) {
                const u8 *vt;
                AV1_S73_WR_S32(AV1_S73_RD_U8P(obj, 0xa4), 0x8c, 0);
                av1_s73ac_002eff90(obj);
                vt = AV1_S73_RD_CPTR(obj, 0x30);
                AV1_S73_VCALL_V1I(vt, 0x64, AV1_S73_OFF(obj, AV1_S73_RD_S16(vt, 0x60)), 1);
            }
        }
    }
}

/* 0x00209e58 (208 B) */
void av1_s73ac_00209e58(u8 *self, char *str) {
    char *p = str;
    void *old;
    s32 len;
    void *buf;
    while (*p != '\0') {
        if (*p == '.') {
            *p = '\0';
            break;
        }
        p++;
    }
    old = AV1_S73_RD_PTR(self, 0x18);
    if (old != NULL) {
        av1_s73ac_0021d2b8(old);
    }
    len = av1_s73ac_00381438(str);
    len += av1_s73ac_00381438(av1_s73ac_g_00427268);
    buf = av1_s73ac_0021d208(len + 5);
    AV1_S73_WR_PTR32(self, 0x18, buf);
    av1_s73ac_003821d0(buf, (const char *)(void *)av1_s73ac_vt_004019b0, av1_s73ac_g_00427268, str);
}

/* 0x00180630 (212 B) */
void av1_s73ac_00180630(void *self, void *a1) {
#if defined(__mips__)
    u8 f0;
    u8 f1;
#else
    u8 f0 = 0U;
    u8 f1 = 0U;
#endif
    void *p0 = av1_s73ac_002be150(self, a1, &f0);
    void *p1 = av1_s73ac_002be150(self, a1, &f1);
    void *v = av1_s73ac_002be098(self, a1);
    s32 r = av1_s73ac_00123850(AV1_S73_OFF(av1_s73ac_g_00421628, 0x104), p0, p1, AV1_S73_RD_PTR(AV1_S73_RD_U8P(av1_s73ac_g_00421f38, 0x21c), 4), v);
    av1_s73ac_002bdf98(self, a1, r);
    if (f0 != 0U && p0 != NULL) {
        av1_s73ac_0021d348(p0);
    }
    if (f1 != 0U && p1 != NULL) {
        av1_s73ac_0021d348(p1);
    }
}

/* 0x001c57b0 (212 B) */
void av1_s73ac_001c57b0(u8 *self, s32 flags) {
    void *p = AV1_S73_RD_PTR(self, 0);
    if (p != NULL) {
        av1_s73ac_0021d348(p);
        AV1_S73_WR_PTR32(self, 0, NULL);
    }
    if (av1_s73ac_g_00425f28 == 1) {
        u8 *a;
        u8 *b;
        if (av1_s73ac_g_00425f2c != NULL) {
            av1_s73ac_002c6048(av1_s73ac_g_00425f2c, 3, av1_s73ac_g_0042d284);
        }
        a = (u8 *)av1_s73ac_arr_0042d284_lui[0];
        if (a != NULL) {
            const u8 *vt = AV1_S73_RD_CPTR(a, 0x10);
            AV1_S73_VCALL_V1I(vt, 0xc, AV1_S73_OFF(a, AV1_S73_RD_S16(vt, 8)), 3);
        }
        b = (u8 *)av1_s73ac_arr_0042d288_lui[0];
        if (b != NULL) {
            const u8 *vt = AV1_S73_RD_CPTR(b, 8);
            AV1_S73_VCALL_V1I(vt, 0xc, AV1_S73_OFF(b, AV1_S73_RD_S16(vt, 8)), 3);
        }
    }
    av1_s73ac_g_00425f28--;
    if (av1_s73ac_g_00425f28 < 0) {
        av1_s73ac_g_00425f28 = 0;
    }
    if ((flags & 1) != 0) {
        av1_s73ac_0021d2b8(self);
    }
}

/* 0x001f6160 (216 B) */
void av1_s73ac_001f6160(u8 *self) {
    u8 *p;
    u8 *m;
    s32 r = 0;
    s32 zero = 0;
    u8 *obj;
    const u8 *vt;
    av1_s73ac_001f67a8(self);
    av1_s73ac_00288480(AV1_S73_OFF(self, 0xf0));
    av1_s73ac_001f9048(AV1_S73_OFF(self, 0x120));
    av1_s73ac_00124080(AV1_S73_OFF(av1_s73ac_g_00421628, 0x5114), 0, 0.0f, 0);
    p = AV1_S73_RD_U8P(AV1_S73_RD_U8P(self, 0), 0x3e3c);
    m = AV1_S73_RD_U8P(p, 0x84);
    if (m != NULL) {
        const u8 *vt2 = AV1_S73_RD_CPTR(m, 0xc);
        r = AV1_S73_VCALL_I0(vt2, 0x2c, AV1_S73_OFF(m, AV1_S73_RD_S16(vt2, 0x28)));
    }
    if (r == 10) {
        av1_s73ac_001afe90((u8 *)av1_s73ac_00226b80(AV1_S73_OFF(p, 0x74), 10), AV1_S73_RD_F32(self, 0xbc), 1.0f);
    }
    obj = AV1_S73_RD_U8P(AV1_S73_RD_U8P(self, 0), 0x41c);
    vt = AV1_S73_RD_CPTR(obj, 4);
    AV1_S73_VCALL_V1P(vt, 0xc, AV1_S73_OFF(obj, AV1_S73_RD_S16(vt, 8)), &zero);
    AV1_S73_WR_S32(AV1_S73_RD_PTR(self, 0), 0x28, 0);
}

/* 0x00169538 (220 B) */
void av1_s73ac_00169538(void *self, void *a1) {
#if defined(__mips__)
    u8 flag;
#else
    u8 flag = 0U;
#endif
    void *p = av1_s73ac_002be150(self, a1, &flag);
    if ((AV1_S73_PTR2S32(av1_s73ac_002be098(self, a1)) ^ 1) == 0) {
        s32 idx;
        char buf[112];
        u8 *sub = (u8 *)av1_s73ac_00136bf0();
        idx = av1_s73ac_00122298(AV1_S73_RD_PTR(sub, 0x218), p);
        av1_s73ac_003821d0(buf, (const char *)(void *)av1_s73ac_str_003f3bd0, PS2_PTR(av1_s73ac_arr_003ded38_t[idx].f4));
        av1_s73ac_00124220(AV1_S73_OFF(av1_s73ac_g_00421628, 0x5114), buf, 0, 0.0f);
    } else {
        av1_s73ac_00124280(AV1_S73_OFF(av1_s73ac_g_00421628, 0x5114));
    }
    if (flag != 0U && p != NULL) {
        av1_s73ac_0021d348(p);
    }
}

/* 0x001c2540 (224 B) */
void av1_s73ac_001c2540(void *a0, void *a1, s32 a2, void *a3, s32 a4, s32 a5, s32 a6, s32 a7) {
    if (av1_s73ac_002c5ea0(av1_s73ac_g_0042cdf0, 100) < a4) {
        s32 n = a2 - 1;
        s32 idx = av1_s73ac_0018e1c0(a3, (n < a5) ? n : a5, 0, n);
        if (a7 == 0) {
            av1_s73ac_0013dd08(av1_s73ac_g_00421f38, AV1_S73_RD_PTR(a1, idx * 4), a6);
        } else {
            av1_s73ac_001c2518(a0, AV1_S73_RD_PTR(a1, idx * 4), a6);
        }
    }
}

/* 0x00193b18 (228 B) */
void *av1_s73ac_00193b18(void *a0, void *a1, void *a2) {
    u8 *cur = av1_s73ac_g_00424b48;
#if defined(__mips__)
    u8 OPENTAK_ALIGNED(8) buf[16];
#else
    u8 OPENTAK_ALIGNED(8) buf[16] = {0};
#endif
    while (cur != NULL) {
        if (av1_s73ac_001947b0(cur, a0) != 0) {
            return cur;
        }
        cur = AV1_S73_RD_U8P(cur, 4);
    }
    av1_s73ac_00193ce8(a1, buf);
    cur = av1_s73ac_g_00424b48;
    while (cur != NULL) {
        if (av1_s73ac_003811d0(AV1_S73_OFF(cur, 0xc), buf) == 0) {
            av1_s73ac_001947e8(cur, a0);
            return cur;
        }
        cur = AV1_S73_RD_U8P(cur, 4);
    }
    cur = (u8 *)av1_s73ac_001939e8(av1_s73ac_0021d158(220));
    {
        u8 *prev = av1_s73ac_g_00424b48;
        AV1_S73_WR_PTR32(cur, 0, NULL);
        AV1_S73_WR_PTR32(cur, 4, prev);
    }
    av1_s73ac_g_00424b48 = cur;
    av1_s73ac_00193e08(cur, buf, a2);
    av1_s73ac_001947e8(cur, a0);
    return cur;
}

/* 0x001beff8 (228 B) */
void av1_s73ac_001beff8(u8 *self, s32 idx) {
    u8 *g = av1_s73ac_g_00421f38;
    u8 *slot = AV1_S73_OFF(AV1_S73_RD_U8P(self, 0xa4), idx * 4);
    u8 *sub;
    AV1_S73_WR_S32(AV1_S73_RD_PTR(slot, 0), 0x14, 0);
    sub = AV1_S73_RD_U8P(AV1_S73_OFF(self, AV1_S73_RD_S32(self, 0x32c) * 4), 0x42c);
    if (AV1_S73_RD_U32(sub, 0xff4) == AV1_S73_RD_U32(g, 0x3914)) {
        u8 ok = 1U;
        if (AV1_S73_RD_PTR(g, 0x2c) != NULL) {
            ok = (av1_s73ac_0014e660(AV1_S73_RD_PTR(g, 0x2c), AV1_S73_RD_U128(self, 0x40)) == 0U) ? 1U : 0U;
        }
        if (ok != 0U) {
            AV1_S73_WR_S32(AV1_S73_RD_PTR(AV1_S73_OFF(AV1_S73_RD_U8P(self, 0xa4), idx * 4), 0), 0x14, 1);
        }
    }
    if (AV1_S73_RD_S32(AV1_S73_RD_PTR(AV1_S73_OFF(AV1_S73_RD_U8P(self, 0xa4), idx * 4), 0), 0x14) == 0) {
        void *p0 = AV1_S73_RD_PTR(self, 0x41cc);
        void *p1;
        if (p0 != NULL) {
            av1_s73ac_0029d018(p0, 0);
        }
        p1 = AV1_S73_RD_PTR(self, 0x41d0);
        if (p1 != NULL) {
            av1_s73ac_0029d018(p1, 0);
        }
    }
}

/* 0x0018a0c8 (248 B) */
void av1_s73ac_0018a0c8(u8 *self) {
    u8 *p;
    void *sub;
    av1_s73ac_00185ed8(self);
    p = (u8 *)av1_s73ac_002eeab8(self);
    if (p != NULL) {
        u32 tag = av1_s73ac_g_0042c820;
        if ((AV1_S73_RD_U32(p, 0) & av1_s73ac_g_0042c824_lui[0]) == tag) {
            const u8 *vt = AV1_S73_RD_CPTR(p, 0x30);
            AV1_S73_VCALL_V1P(vt, 0x18c, AV1_S73_OFF(p, AV1_S73_RD_S16(vt, 0x188)), self);
        }
        av1_s73ac_002eea88(self, NULL);
    }
    sub = AV1_S73_RD_PTR(self, 0x804);
    if (sub != NULL) {
        av1_s73ac_0018a0c8((u8 *)sub);
        AV1_S73_WR_PTR32(self, 0x804, NULL);
    }
    av1_s73ac_00182e08(self);
    if (AV1_S73_RD_U32(self, 0x834) == 0xffffffffU && AV1_S73_RD_U8(self, 0x813) == 0U) {
        av1_s73ac_002dc8b8(self, 0.0f);
    }
    if (AV1_S73_RD_U8(self, 0x813) != 0U) {
        AV1_S73_WR_F32(self, 0x7f8, AV1_S73_RD_F32(self, 0x818));
        av1_s73ac_00183c70(self);
    }
    {
        void *a0p = av1_s73ac_g_004442a8;
        av1_s73ac_002c3920(a0p, (void *)0x00080024, NULL, self, 0);
    }
}

/* 0x00173fd8 (256 B) */
void av1_s73ac_00173fd8(void *self, void *a1) {
    u8 *p = (u8 *)av1_s73ac_002be098(self, a1);
    f32 f22 = av1_s73ac_002be0f8_p(self, a1);
    f32 f21 = av1_s73ac_002be0f8_p(self, a1);
    f32 f20 = av1_s73ac_002be0f8_p(self, a1);
    f32 res;
    u8 *sub = AV1_S73_RD_U8P(self, 0xc8);
#if defined(__mips__)
    f32 local;
#else
    f32 local = 0.0f;
#endif
    av1_s73ac_00136bf8(av1_s73ac_g_00421f38, AV1_S73_RD_U128(sub, 0x40), &local);
    res = local;
    if (res < f20) {
        if (p == NULL) {
            p = (u8 *)1;
        }
    } else if (f21 < res) {
        p = NULL;
    }
    av1_s73ac_002bdf98(self, a1, AV1_S73_PTR2S32(p));
    av1_s73ac_002be098(self, a1);
    av1_s73ac_002bdfe0(self, a1, f22);
}

/* 0x0017c760 (256 B) */
void av1_s73ac_0017c760(void) {
    u8 *g = av1_s73ac_g_00423460;
    if (g != NULL && AV1_S73_RD_S32(g, 4) > 0) {
        s32 i;
        u8 *arr;
        av1_s73ac_0022a780(av1_s73ac_arr_004283ac_lui[0], (const char *)(void *)av1_s73ac_str_003f96b8);
        for (i = 0; i < AV1_S73_RD_S32(av1_s73ac_g_00423460, 4); i++) {
            u8 *p = av1_s73ac_g_00423460;
            s32 idx;
            if (i < 0) {
                idx = AV1_S73_RD_S32(p, 4) - 1;
            } else if (i < AV1_S73_RD_S32(p, 4)) {
                idx = i;
            } else {
                idx = 0;
            }
            av1_s73ac_002aa0b8(AV1_S73_RD_PTR(AV1_S73_RD_U8P(p, 0), idx * 4));
        }
        arr = av1_s73ac_g_00423460;
        if (AV1_S73_RD_PTR(arr, 0) != NULL) {
            av1_s73ac_0021d2b8(AV1_S73_RD_PTR(arr, 0));
        }
        g = av1_s73ac_g_00423460;
        AV1_S73_WR_PTR32(arr, 0, NULL);
        AV1_S73_WR_S32(arr, 4, 0);
        AV1_S73_WR_S32(arr, 8, 0);
        if (g != NULL) {
            if (AV1_S73_RD_PTR(g, 0) != NULL) {
                av1_s73ac_0021d2b8(AV1_S73_RD_PTR(g, 0));
            }
            av1_s73ac_0021d2b8(g);
        }
        av1_s73ac_g_00423460 = NULL;
    }
}

/* 0x00180708 (260 B) */
void av1_s73ac_00180708(void *self, void *a1) {
#if defined(__mips__)
    u8 f0;
    u8 f1;
    u8 f2;
#else
    u8 f0 = 0U;
    u8 f1 = 0U;
    u8 f2 = 0U;
#endif
    void *p0 = av1_s73ac_002be150(self, a1, &f0);
    void *p1 = av1_s73ac_002be150(self, a1, &f1);
    void *p2 = av1_s73ac_002be150(self, a1, &f2);
    s32 r = AV1_S73_PTR2S32(av1_s73ac_00123770(AV1_S73_OFF(av1_s73ac_g_00421628, 0x104), p0, p1, AV1_S73_I2P(av1_s73ac_00122298(AV1_S73_RD_PTR(av1_s73ac_g_00421f38, 0x218), p2))));
    av1_s73ac_002bdf98(self, a1, r);
    if (f0 != 0U && p0 != NULL) av1_s73ac_0021d348(p0);
    if (f1 != 0U && p1 != NULL) av1_s73ac_0021d348(p1);
    if (f2 != 0U && p2 != NULL) av1_s73ac_0021d348(p2);
}

/* 0x001b1d68 (260 B) */
void av1_s73ac_001b1d68(u8 *self, u8 a1) {
    if (a1 != AV1_S73_RD_U8(self, 0x1b0)) {
        if (a1 == 0U) {
            const u8 *vt;
            av1_s73ac_002249d0(AV1_S73_RD_F32(self, 0x1c0));
            av1_s73ac_002249e0(self, AV1_S73_RD_F32(self, 0x1c4));
            av1_s73ac_00224a40(self, 0, 0.5f);
            vt = AV1_S73_RD_CPTR(self, 0xc);
            AV1_S73_VCALL_V1I(vt, 0x34, AV1_S73_OFF(self, AV1_S73_RD_S16(vt, 0x30)), 0);
            av1_s73ac_001b1d10(self, 0);
            AV1_S73_WR_U8(self, 0x1b0, 0U);
        } else {
            f32 g = av1_s73ac_g_00428184 + av1_s73ac_g_00428184;
            const u8 *vt;
            AV1_S73_WR_F32(self, 0x1c4, av1_s73ac_002249e0(self, 0.0f));
            AV1_S73_WR_F32(self, 0x1c0, av1_s73ac_002249d0(g));
            av1_s73ac_00224a40(self, 0, 1.0f);
            vt = AV1_S73_RD_CPTR(self, 0xc);
            AV1_S73_VCALL_V1I(vt, 0x34, AV1_S73_OFF(self, AV1_S73_RD_S16(vt, 0x30)), 0);
            av1_s73ac_001b1bd8(self, 0.0f);
            av1_s73ac_001b1d10(self, 1);
            AV1_S73_WR_U8(self, 0x1b0, 1U);
        }
    }
}

/* 0x00207f20 (260 B) */
void av1_s73ac_00207f20(u8 *self) {
    void *p;
    u8 *sub;
    u8 *m;
    s32 r = 0;
    u8 *mgr;
    s32 zero = 0;
    u8 *obj;
    const u8 *vt;
    av1_s73ac_002083b8(self);
    av1_s73ac_00288480(AV1_S73_OFF(self, 0x70));
    p = AV1_S73_RD_PTR(self, 0x50);
    if (p != NULL) {
        av1_s73ac_002aa0b8(p);
        AV1_S73_WR_PTR32(self, 0x50, NULL);
    }
    p = AV1_S73_RD_PTR(self, 0x54);
    if (p != NULL) {
        av1_s73ac_002aa0b8(p);
        AV1_S73_WR_PTR32(self, 0x54, NULL);
    }
    sub = AV1_S73_RD_U8P(AV1_S73_RD_U8P(self, 0), 0x3e3c);
    m = AV1_S73_RD_U8P(sub, 0x84);
    if (m != NULL) {
        const u8 *vt2 = AV1_S73_RD_CPTR(m, 0xc);
        r = AV1_S73_VCALL_I0(vt2, 0x2c, AV1_S73_OFF(m, AV1_S73_RD_S16(vt2, 0x28)));
    }
    if (r == 10) {
        mgr = (u8 *)av1_s73ac_00226b80(AV1_S73_OFF(sub, 0x74), 10);
    } else {
        mgr = (u8 *)av1_s73ac_00226b80(AV1_S73_OFF(av1_s73ac_g_0042820c, 0x74), 10);
    }
    (void)mgr;
    mgr = (u8 *)av1_s73ac_00226b80(AV1_S73_OFF(av1_s73ac_arr_0042820c_lui[0], 0x74), 10);
    av1_s73ac_001afee8(mgr, AV1_S73_RD_F32(self, 0x1c));
    av1_s73ac_001b0088(mgr, 1);
    obj = AV1_S73_RD_U8P(AV1_S73_RD_U8P(self, 0), 0x41c);
    vt = AV1_S73_RD_CPTR(obj, 4);
    AV1_S73_VCALL_V1P(vt, 0xc, AV1_S73_OFF(obj, AV1_S73_RD_S16(vt, 8)), &zero);
    AV1_S73_WR_S32(AV1_S73_RD_PTR(self, 0), 0x28, 0);
}

/* 0x001c9f80 (264 B) */
void av1_s73ac_001c9f80(u8 *self) {
    u8 *base = AV1_S73_RD_U8P(self, 0);
    if (AV1_S73_RD_S32(base, 0x4330) > 0) {
        const u8 *vt = AV1_S73_RD_CPTR(base, 0x30);
#if defined(__mips__)
        void *local;
#else
        void *local = NULL;
#endif
        AV1_S73_VCALL_V1I(vt, 0x64, AV1_S73_OFF(base, AV1_S73_RD_S16(vt, 0x60)), 1);
        AV1_S73_WR_F32(AV1_S73_RD_PTR(self, 0), 0x4334, 1.0f);
        av1_s73ac_00136e80(av1_s73ac_g_00421f38, 0);
        av1_s73ac_002a2f48_13(av1_s73ac_str_00426128, AV1_S73_OFF(AV1_S73_RD_U8P(self, 0), 0x40), 0, 0, 0, 0, 0, -1, 0.0f, 1.0f, 1.0f, 1.0f, 0);
        av1_s73ac_00287fe0(av1_s73ac_str_00426138, &local, 1.0f, 0.0f);
        av1_s73ac_00288420(local, 1.0f, 1.0f);
        if (local != NULL) {
            av1_s73ac_00355698(local, 3);
        }
        av1_s73ac_001c21d0(AV1_S73_RD_U8P(self, 0));
    }
    base = AV1_S73_RD_U8P(self, 0);
    AV1_S73_WR_S32(base, 0x4330, AV1_S73_RD_S32(base, 0x4330) + 1);
}

/* 0x0017a258 (268 B) */
void av1_s73ac_0017a258(void) {
    u8 *g = av1_s73ac_g_0042409c;
    if (g != NULL) {
        s32 i;
        for (i = 0; i < 3; i++) {
            s32 j;
            u8 *p0 = AV1_S73_OFF(g, i * 48 + 0x28);
            u8 *p1 = AV1_S73_OFF(g, i * 48 + 0x2c);
            u8 *p2 = AV1_S73_OFF(g, i * 48 + 0x30);
            u8 *q;
            av1_s73ac_002b2da0(AV1_S73_RD_PTR(p0, 0));
            av1_s73ac_002b2da0(AV1_S73_RD_PTR(p1, 0));
            av1_s73ac_002b2da0(AV1_S73_RD_PTR(p2, 0));
            AV1_S73_WR_PTR32(p0, 0, NULL);
            AV1_S73_WR_PTR32(p1, 0, NULL);
            AV1_S73_WR_PTR32(p2, 0, NULL);
            q = AV1_S73_OFF(g, 0x94);
            for (j = 3; j >= 0; j--) {
                if (AV1_S73_RD_PTR(q, 0) != NULL) {
                    av1_s73ac_002b2da0(AV1_S73_RD_PTR(q, 0));
                    AV1_S73_WR_PTR32(q, 0, NULL);
                }
                q += 4;
            }
        }
        av1_s73ac_0021d2b8(g);
        av1_s73ac_g_0042409c = NULL;
    }
}

/* 0x001c5210 (268 B) */
void av1_s73ac_001c5210(u8 *self) {
    u8 *sub = AV1_S73_RD_U8P(AV1_S73_RD_U8P(self, 0x380), 0x4494);
    u8 *base;
    u8 *state;
    av1_s73ac_0018fa18(sub);
    sub = AV1_S73_RD_U8P(AV1_S73_RD_U8P(self, 0x380), 0x4494);
    AV1_S73_WR_U8(sub, 0x660, 1U);
    av1_s73ac_0032ee80(sub);
    base = AV1_S73_RD_U8P(self, 0x380);
    sub = AV1_S73_RD_U8P(base, 0x4494);
    av1_s73ac_001c4ad8(self, AV1_S73_RD_PTR(AV1_S73_RD_U8P(sub, 0x65c), 0x1c), AV1_S73_RD_PTR(sub, 0x684), 0);
    base = AV1_S73_RD_U8P(self, 0x380);
    if (AV1_S73_RD_S32(AV1_S73_RD_U8P(base, 0x4494), 0x654) == 30) {
        AV1_S73_WR_F32(base, 0x44e8, 1.0f);
        av1_s73ac_002db940(AV1_S73_RD_PTR(AV1_S73_RD_U8P(self, 0x380), 0xbc));
        av1_s73ac_0013dd08(av1_s73ac_g_00421f38, av1_s73ac_str_003fc358, 2);
        base = AV1_S73_RD_U8P(self, 0x380);
    }
    state = AV1_S73_RD_U8P(base, 0x3e48);
    if ((((u64)AV1_S73_RD_U32(AV1_S73_RD_U8P(state, 0x30c), AV1_S73_RD_S32(state, 0x318) * 208) >> 3) & 1U) == 0U) {
        av1_s73ac_002dc8b8(AV1_S73_RD_PTR(base, 0x4494), 0.0f);
        AV1_S73_WR_PTR32(AV1_S73_RD_U8P(self, 0x380), 0x4494, NULL);
    } else {
        u8 *obj = AV1_S73_RD_U8P(base, 0x4494);
        const u8 *vt = AV1_S73_RD_CPTR(obj, 0x30);
        AV1_S73_VCALL_V1I(vt, 0x64, AV1_S73_OFF(obj, AV1_S73_RD_S16(vt, 0x60)), 1);
    }
}

/* 0x001c56a0 (272 B) */
void *av1_s73ac_001c56a0(u8 *self) {
    u8 OPENTAK_ALIGNED(8) buf[8];
    u8 *sub = AV1_S73_OFF(self, 0x48);
    AV1_S73_WR_PTR32(self, 0x48, av1_s73ac_vt_004040f0);
    av1_s73ac_00380e38(buf, 0, 8);
    AV1_S73_WR_PTR32(sub, 4, NULL);
#if defined(__mips__)
    *(u64 *)AV1_S73_OFF(self, 0x50) = *(u64 *)buf;
#else
    memcpy(AV1_S73_OFF(self, 0x50), buf, 8);
#endif
    AV1_S73_WR_PTR32(self, 0, NULL);
    AV1_S73_WR_PTR32(self, 0x58, NULL);
    if (av1_s73ac_g_00425f28 == 0) {
        void *a = av1_s73ac_0021d158(12);
        void *b;
        void *c;
        av1_s73ac_002c6028(a);
        av1_s73ac_g_00425f2c = (u8 *)a;
        av1_s73ac_002c6130(a, av1_s73ac_str_003fc448);
        b = av1_s73ac_001c5f80(av1_s73ac_0021d158(36));
        av1_s73ac_g_0042d284 = b;
        av1_s73ac_001c6008((u8 *)b, (s32 *)(void *)av1_s73ac_g_00425f2c, (s32 *)av1_s73ac_arr_0042ae8c_lui[0]);
        c = av1_s73ac_001fe0b0((u8 *)av1_s73ac_0021d158(48));
        av1_s73ac_g_0042d288 = c;
        av1_s73ac_g_00426fb8 = (u8 *)c;
        av1_s73ac_002c6af8(av1_s73ac_arr_0042d284_lui[0], c);
        av1_s73ac_002c67e8(av1_s73ac_arr_0042d284_lui[0], av1_s73ac_str_003fc460);
        av1_s73ac_001fea10(av1_s73ac_g_0042d288);
    }
    av1_s73ac_g_00425f28++;
    return self;
}

/* 0x00168cf8 (280 B) */
void av1_s73ac_00168cf8(void *self, void *a1) {
    u8 *p = (u8 *)av1_s73ac_002be098(self, a1);
    u8 *obj = AV1_S73_RD_U8P(p, 0xc8);
    s32 local = 0;
    void *q;
    av1_s73ac_002c26f0(AV1_S73_RD_S32(AV1_S73_RD_U8P(obj, 0xa4), 0x174), av1_s73ac_001781a0, obj, 3, 2, 0, &local);
    av1_s73ac_002dcd88(obj, av1_s73ac_str_00420af0, &av1_s73ac_g_00421618);
    av1_s73ac_002dcd88(obj, av1_s73ac_str_00421d60, &av1_s73ac_g_00421619);
    av1_s73ac_002dcd88(obj, av1_s73ac_str_00423cf0, &av1_s73ac_g_0042161a);
    q = av1_s73ac_002dcdb8(obj, av1_s73ac_g_00421619);
    av1_s73ac_002c0568(q, av1_s73ac_str_0042e480);
    q = av1_s73ac_002dcdb8(obj, av1_s73ac_g_00421618);
    av1_s73ac_002c0568(q, av1_s73ac_str_0042e4c0);
    av1_s73ac_g_0042161c = av1_s73ac_002be650(AV1_S73_RD_PTR(obj, 0xa4), 3, av1_s73ac_str_00423cf8);
    av1_s73ac_g_00421620 = av1_s73ac_002be650(AV1_S73_RD_PTR(obj, 0xa4), 0, av1_s73ac_str_00423c50);
    av1_s73ac_002bdf98(self, a1, local);
}

/* 0x00172670 (284 B) */
void av1_s73ac_00172670(void *a0) {
    u8 *p = (u8 *)av1_s73ac_002be098(a0, NULL);
    if (p != NULL) {
        u8 *sub = AV1_S73_RD_U8P(a0, 0xc8);
#if defined(__mips__)
        u8 OPENTAK_ALIGNED(8) buf[16];
#else
        u8 OPENTAK_ALIGNED(8) buf[16] = {0};
#endif
        void *res = av1_s73ac_00136bf8(av1_s73ac_g_00421f38, AV1_S73_RD_U128(sub, 0x40), buf);
        if (res == p) {
            av1_s73ac_002a2f48_13(av1_s73ac_str_00423fd8, AV1_S73_OFF(p, 0x40), AV1_S73_PTR2S32(AV1_S73_OFF(p, 0x80)), 0, 0, 0, 0, -1, 0.0f, 1.0f, 1.0f, 1.0f, 0);
            av1_s73ac_001c44f0(AV1_S73_RD_PTR(p, 0x3e48), 0x1a, 0, 1);
            av1_s73ac_0013dd08(av1_s73ac_g_00421f38, av1_s73ac_str_003f94e8, 12);
        } else {
            av1_s73ac_002a2f48_13(av1_s73ac_str_00423fe8, AV1_S73_OFF(p, 0x40), 0, 0, 0, 0, 0, -1, 0.0f, 1.0f, 1.0f, 1.0f, 0);
            av1_s73ac_002c3a80(av1_s73ac_g_004442a8, (void *)0x000200aa, NULL, sub, p);
        }
    }
}

/* 0x0017af30 (292 B) */
void av1_s73ac_0017af30(void *self, void *a1) {
    s32 counts[3];
    u8 *cur;
    av1_s73ac_00380e38(counts, 0, 12);
    cur = AV1_S73_RD_U8P(av1_s73ac_arr_0042ad84_lui[0], 0x14);
    while (cur != NULL) {
        u8 *obj = AV1_S73_RD_U8P(cur, 0);
        if (obj != NULL && (AV1_S73_RD_U32(obj, 0) & av1_s73ac_g_0042c824_lui[0]) == av1_s73ac_g_0042c820) {
            if (AV1_S73_RD_S32(obj, 0x268) == 104) {
                s32 idx = av1_s73ac_002be530(AV1_S73_RD_PTR(obj, 0xa4), (void *)3, av1_s73ac_str_004240a8) - 1;
                if ((u32)idx < 3U) {
                    counts[idx]++;
                }
            }
        }
        cur = (cur != NULL) ? AV1_S73_RD_U8P(cur, 0x14) : AV1_S73_RD_U8P(av1_s73ac_g_0042ad84, 0x14);
    }
    av1_s73ac_002bdf98(self, a1, counts[2]);
    av1_s73ac_002bdf98(self, a1, counts[1]);
    av1_s73ac_002bdf98(self, a1, counts[0]);
}

/* 0x0017ddb0 (316 B) */
void av1_s73ac_0017ddb0(void *self, void *a1) {
    u8 *mgr = (u8 *)av1_s73ac_00136bf0();
#if defined(__mips__)
    u8 flag;
#else
    u8 flag = 0U;
#endif
    void *p = av1_s73ac_002be150(self, a1, &flag);
    s32 id = av1_s73ac_00122298(AV1_S73_RD_PTR(mgr, 0x218), p);
    if (id == 13) {
        if (av1_s73ac_001238f8(AV1_S73_OFF(av1_s73ac_g_00421628, 0x104), av1_s73ac_str_003f96d0) == 0) {
            av1_s73ac_00123920(AV1_S73_OFF(av1_s73ac_g_00421628, 0x104), av1_s73ac_str_003f96d0, 1);
            id = 52;
        }
    } else if (id == 17) {
        if (av1_s73ac_001238f8(AV1_S73_OFF(av1_s73ac_g_00421628, 0x104), av1_s73ac_str_003f96e8) == 0) {
            av1_s73ac_00123920(AV1_S73_OFF(av1_s73ac_g_00421628, 0x104), av1_s73ac_str_003f96e8, 1);
            id = 53;
        }
    }
    if (flag != 0U && p != NULL) {
        av1_s73ac_0021d348(p);
    }
    av1_s73ac_00141040(AV1_S73_RD_PTR(av1_s73ac_g_00421628, 0x51e0), id);
    av1_s73ac_00137c18(mgr, 1, 0.75f);
    av1_s73ac_00138808(mgr, id, 0);
}
