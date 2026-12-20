#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7.3 Engine & Physics (-O2 -G0 -snas -fno-common). */

#if defined(__mips__)
#define AV1_OFF(b, o)           ((u8 *)(b) + (o))
#define AV1_COFF(b, o)          ((const u8 *)(b) + (o))
#define AV1_RD_PTR32(b, o)      (*(u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_CPTR(b, o)       (*(const u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_S8(b, o)         (*(const s8 *)((const u8 *)(b) + (o)))
#define AV1_RD_U8(b, o)         (*(const u8 *)((const u8 *)(b) + (o)))
#define AV1_RD_S16(b, o)        (*(const s16 *)((const u8 *)(b) + (o)))
#define AV1_RD_U16(b, o)        (*(const u16 *)((const u8 *)(b) + (o)))
#define AV1_RD_S32(b, o)        (*(const s32 *)((const u8 *)(b) + (o)))
#define AV1_RD_U32(b, o)        (*(const u32 *)((const u8 *)(b) + (o)))
#define AV1_RD_U64(b, o)        (*(const u64 *)((const u8 *)(b) + (o)))
#define AV1_RD_F32(b, o)        (*(const f32 *)((const u8 *)(b) + (o)))
#define AV1_WR_U8(b, o, v)      (*(u8 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_S16(b, o, v)     (*(s16 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U16(b, o, v)     (*(u16 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_S32(b, o, v)     (*(s32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U32(b, o, v)     (*(u32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U64(b, o, v)     (*(u64 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_F32(b, o, v)     (*(f32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_PTR32(b, o, v)   (*(const void **)((u8 *)(b) + (o)) = (v))
#define AV1_VCALL_V0(vt, o, obj)     ((*(void (*const *)(void *))((const u8 *)(vt) + (o)))((obj)))
#define AV1_VCALL_V1(vt, o, obj, a1) ((*(void (*const *)(void *, s32))((const u8 *)(vt) + (o)))((obj), (a1)))
#define AV1_VCALL_P0(vt, o, obj)     ((*(void *(*const *)(void *))((const u8 *)(vt) + (o)))((obj)))
#define AV1_VCALL_I2(vt, o, obj, a1, a2) ((*(s32 (*const *)(void *, void *, void *))((const u8 *)(vt) + (o)))((obj), (a1), (a2)))
#define AV1_VCALL_V1F(vt, o, obj, a1) ((*(void (*const *)(void *, f32))((const u8 *)(vt) + (o)))((obj), (a1)))
#define AV1_VCALL_U128(vt, o, obj)   ((*(Av1S73PhU128 (*const *)(void *))((const u8 *)(vt) + (o)))((obj)))
#define AV1_LOOP_GUARD(steps)
typedef struct {
    void **data;
    s32 count;
} Av1S73PhVec;
typedef unsigned int Av1S73PhU128 __attribute__((mode(TI)));
typedef struct { char s[5]; } Av1S73PhStr5;
typedef struct { u64 v; } Av1S73PhStr8;
typedef struct { f32 x, y, z; } Av1S73PhVec12;
typedef struct { f32 x0, y0, x1, y1; } Av1S73PhBBox16;
typedef struct { Av1S73PhU128 q[3]; } Av1S73PhHit48;
typedef struct { u8 d[0xc]; } Av1S73PhCell0c;
typedef struct { Av1S73PhCell0c col[7]; } Av1S73PhRow54;
static __inline__ void **av1_s73ph_vec_at(Av1S73PhVec *v, s32 idx) {
    if (idx < 0) {
        idx = v->count - 1;
    } else if (idx >= v->count) {
        return NULL;
    }
    return v->data + idx;
}
static __inline__ void *av1_s73ph_vec8_at(Av1S73PhVec *v, s32 idx) {
    if (idx < 0) {
        idx = v->count - 1;
    } else if (idx >= v->count) {
        return NULL;
    }
    return (Av1S73PhStr8 *)v->data + idx;
}
static __inline__ f32 av1_s73ph_sqrtf(f32 x) {
    f32 r;
    __asm__("sqrt.s %0, %1" : "=f"(r) : "f"(x));
    return r;
}
#else
#include <math.h>
#include <stdint.h>
#include <string.h>
#if defined(__GNUC__) || defined(__clang__)
#define AV1_S73PH_SNAS_UNUSED __attribute__((unused))
#else
#define AV1_S73PH_SNAS_UNUSED
#endif
extern void av1_s73ph_ptr32_write(void *base, s32 off, const void *val);
extern void *av1_s73ph_ptr32_read(const void *base, s32 off);
static inline AV1_S73PH_SNAS_UNUSED u8 *av1_s73ph_sn_off(void *b, s32 o) {
    return (b != NULL) ? ((u8 *)b + (s64)o) : NULL;
}
static inline AV1_S73PH_SNAS_UNUSED s8 av1_s73ph_sn_rd_s8(const void *b, s32 o) {
    s8 v = 0;
    if (b == NULL) { return 0; }
    memcpy(&v, (const u8 *)b + (s64)o, sizeof(v));
    return v;
}
static inline AV1_S73PH_SNAS_UNUSED u8 av1_s73ph_sn_rd_u8(const void *b, s32 o) {
    u8 v = 0U;
    if (b == NULL) { return 0U; }
    memcpy(&v, (const u8 *)b + (s64)o, sizeof(v));
    return v;
}
static inline AV1_S73PH_SNAS_UNUSED s16 av1_s73ph_sn_rd_s16(const void *b, s32 o) {
    s16 v = 0;
    if (b == NULL) { return 0; }
    memcpy(&v, (const u8 *)b + (s64)o, sizeof(v));
    return v;
}
static inline AV1_S73PH_SNAS_UNUSED u16 av1_s73ph_sn_rd_u16(const void *b, s32 o) {
    u16 v = 0U;
    if (b == NULL) { return 0U; }
    memcpy(&v, (const u8 *)b + (s64)o, sizeof(v));
    return v;
}
static inline AV1_S73PH_SNAS_UNUSED s32 av1_s73ph_sn_rd_s32(const void *b, s32 o) {
    s32 v = 0;
    if (b == NULL) { return 0; }
    memcpy(&v, (const u8 *)b + (s64)o, sizeof(v));
    return v;
}
static inline AV1_S73PH_SNAS_UNUSED u32 av1_s73ph_sn_rd_u32(const void *b, s32 o) {
    u32 v = 0U;
    if (b == NULL) { return 0U; }
    memcpy(&v, (const u8 *)b + (s64)o, sizeof(v));
    return v;
}
static inline AV1_S73PH_SNAS_UNUSED u64 av1_s73ph_sn_rd_u64(const void *b, s32 o) {
    u64 v = 0ULL;
    if (b == NULL) { return 0ULL; }
    memcpy(&v, (const u8 *)b + (s64)o, sizeof(v));
    return v;
}
static inline AV1_S73PH_SNAS_UNUSED f32 av1_s73ph_sn_rd_f32(const void *b, s32 o) {
    f32 v = 0.0f;
    if (b == NULL) { return 0.0f; }
    memcpy(&v, (const u8 *)b + (s64)o, sizeof(v));
    return v;
}
static inline AV1_S73PH_SNAS_UNUSED void av1_s73ph_sn_wr_u8(void *b, s32 o, u8 v) {
    if (b == NULL) { return; }
    memcpy((u8 *)b + (s64)o, &v, sizeof(v));
}
static inline AV1_S73PH_SNAS_UNUSED void av1_s73ph_sn_wr_s16(void *b, s32 o, s16 v) {
    if (b == NULL) { return; }
    memcpy((u8 *)b + (s64)o, &v, sizeof(v));
}
static inline AV1_S73PH_SNAS_UNUSED void av1_s73ph_sn_wr_u16(void *b, s32 o, u16 v) {
    if (b == NULL) { return; }
    memcpy((u8 *)b + (s64)o, &v, sizeof(v));
}
static inline AV1_S73PH_SNAS_UNUSED void av1_s73ph_sn_wr_s32(void *b, s32 o, s32 v) {
    if (b == NULL) { return; }
    memcpy((u8 *)b + (s64)o, &v, sizeof(v));
}
static inline AV1_S73PH_SNAS_UNUSED void av1_s73ph_sn_wr_u32(void *b, s32 o, u32 v) {
    if (b == NULL) { return; }
    memcpy((u8 *)b + (s64)o, &v, sizeof(v));
}
static inline AV1_S73PH_SNAS_UNUSED void av1_s73ph_sn_wr_u64(void *b, s32 o, u64 v) {
    if (b == NULL) { return; }
    memcpy((u8 *)b + (s64)o, &v, sizeof(v));
}
static inline AV1_S73PH_SNAS_UNUSED void av1_s73ph_sn_wr_f32(void *b, s32 o, f32 v) {
    if (b == NULL) { return; }
    memcpy((u8 *)b + (s64)o, &v, sizeof(v));
}
typedef void (*Av1S73PhSnVFnV0)(void *);
typedef void (*Av1S73PhSnVFnV1)(void *, s32);
typedef void *(*Av1S73PhSnVFnP0)(void *);
typedef s32 (*Av1S73PhSnVFnI2)(void *, void *, void *);
typedef void (*Av1S73PhSnVFnV1F)(void *, f32);
static inline AV1_S73PH_SNAS_UNUSED void av1_s73ph_sn_vcall_v0(const void *vt, s32 o, void *obj) {
    Av1S73PhSnVFnV0 fn = NULL;
    if (vt == NULL) { return; }
    memcpy(&fn, (const u8 *)vt + (s64)o, sizeof(fn));
    if (fn != NULL) { fn(obj); }
}
static inline AV1_S73PH_SNAS_UNUSED void av1_s73ph_sn_vcall_v1(const void *vt, s32 o, void *obj, s32 a1) {
    Av1S73PhSnVFnV1 fn = NULL;
    if (vt == NULL) { return; }
    memcpy(&fn, (const u8 *)vt + (s64)o, sizeof(fn));
    if (fn != NULL) { fn(obj, a1); }
}
static inline AV1_S73PH_SNAS_UNUSED void *av1_s73ph_sn_vcall_p0(const void *vt, s32 o, void *obj) {
    Av1S73PhSnVFnP0 fn = NULL;
    if (vt == NULL) { return NULL; }
    memcpy(&fn, (const u8 *)vt + (s64)o, sizeof(fn));
    return (fn != NULL) ? fn(obj) : NULL;
}
static inline AV1_S73PH_SNAS_UNUSED s32 av1_s73ph_sn_vcall_i2(const void *vt, s32 o, void *obj, void *a1, void *a2) {
    Av1S73PhSnVFnI2 fn = NULL;
    if (vt == NULL) { return 0; }
    memcpy(&fn, (const u8 *)vt + (s64)o, sizeof(fn));
    return (fn != NULL) ? fn(obj, a1, a2) : 0;
}
static inline AV1_S73PH_SNAS_UNUSED void av1_s73ph_sn_vcall_v1f(const void *vt, s32 o, void *obj, f32 a1) {
    Av1S73PhSnVFnV1F fn = NULL;
    if (vt == NULL || obj == NULL) { return; }
    memcpy(&fn, (const u8 *)vt + (s64)o, sizeof(fn));
    if (fn != NULL) { fn(obj, a1); }
}
static inline AV1_S73PH_SNAS_UNUSED void *av1_s73ph_vec_at_read(const void *vec, s32 idx) {
    s32 cnt;
    const u8 *data;
    if (vec == NULL) { return NULL; }
    cnt = av1_s73ph_sn_rd_s32(vec, 4);
    if (idx < 0) {
        idx = cnt - 1;
    } else if (idx >= cnt) {
        return NULL;
    }
    if (idx < 0) { return NULL; }
    data = (const u8 *)av1_s73ph_ptr32_read(vec, 0);
    return (data != NULL) ? av1_s73ph_ptr32_read(data, idx * 4) : NULL;
}
static inline AV1_S73PH_SNAS_UNUSED f32 av1_s73ph_sqrtf(f32 x) {
    return (x > 0.0f) ? sqrtf(x) : 0.0f;
}
#define AV1_OFF(b, o)           av1_s73ph_sn_off((b), (o))
#define AV1_RD_PTR32(b, o)      ((u8 *)av1_s73ph_ptr32_read((b), (o)))
#define AV1_RD_CPTR(b, o)       ((const u8 *)av1_s73ph_ptr32_read((b), (o)))
#define AV1_RD_S8(b, o)         av1_s73ph_sn_rd_s8((b), (o))
#define AV1_RD_U8(b, o)         av1_s73ph_sn_rd_u8((b), (o))
#define AV1_RD_S16(b, o)        av1_s73ph_sn_rd_s16((b), (o))
#define AV1_RD_U16(b, o)        av1_s73ph_sn_rd_u16((b), (o))
#define AV1_RD_S32(b, o)        av1_s73ph_sn_rd_s32((b), (o))
#define AV1_RD_U32(b, o)        av1_s73ph_sn_rd_u32((b), (o))
#define AV1_RD_U64(b, o)        av1_s73ph_sn_rd_u64((b), (o))
#define AV1_RD_F32(b, o)        av1_s73ph_sn_rd_f32((b), (o))
#define AV1_WR_U8(b, o, v)      av1_s73ph_sn_wr_u8((b), (o), (v))
#define AV1_WR_S16(b, o, v)     av1_s73ph_sn_wr_s16((b), (o), (v))
#define AV1_WR_U16(b, o, v)     av1_s73ph_sn_wr_u16((b), (o), (v))
#define AV1_WR_S32(b, o, v)     av1_s73ph_sn_wr_s32((b), (o), (v))
#define AV1_WR_U32(b, o, v)     av1_s73ph_sn_wr_u32((b), (o), (v))
#define AV1_WR_U64(b, o, v)     av1_s73ph_sn_wr_u64((b), (o), (v))
#define AV1_WR_F32(b, o, v)     av1_s73ph_sn_wr_f32((b), (o), (v))
#define AV1_WR_PTR32(b, o, v)   av1_s73ph_ptr32_write((b), (o), (v))
#define AV1_VCALL_V0(vt, o, obj)     av1_s73ph_sn_vcall_v0((vt), (o), (obj))
#define AV1_VCALL_V1(vt, o, obj, a1) av1_s73ph_sn_vcall_v1((vt), (o), (obj), (a1))
#define AV1_VCALL_P0(vt, o, obj)     av1_s73ph_sn_vcall_p0((vt), (o), (obj))
#define AV1_VCALL_I2(vt, o, obj, a1, a2) av1_s73ph_sn_vcall_i2((vt), (o), (obj), (a1), (a2))
#define AV1_VCALL_V1F(vt, o, obj, a1) av1_s73ph_sn_vcall_v1f((vt), (o), (obj), (a1))
#define AV1_LOOP_GUARD(steps)   && ((steps) < 4096U)
extern u8 av1_s73ph_host_spr[16384];
#endif

extern void *av1_s73ph_g_004283ac;
extern u32 av1_s73ph_g_004285bc;
extern u8 av1_s73ph_g_00428fe8[16];
extern void *av1_s73ph_g_004290bc;
extern f32 av1_s73ph_g_0042b844;
extern f32 av1_s73ph_g_0042d2bc;
extern f32 av1_s73ph_g_0042d2c0;
extern f32 av1_s73ph_g_0045f590[16];
extern s16 av1_s73ph_g_0045f5d0[32];
extern u8 av1_s73ph_g_0041e8a9[256];
extern u8 av1_s73ph_g_00428468[16];
extern u8 av1_s73ph_g_00428498[16];
extern u8 av1_s73ph_g_004284a8[16];
extern u8 av1_s73ph_g_004284b8[16];
extern u8 av1_s73ph_g_004284e8[16];
extern u8 av1_s73ph_g_004284f8[16];
extern u8 av1_s73ph_g_00428560[16];
extern u8 av1_s73ph_g_00428568[16];
extern u8 av1_s73ph_g_00428570[16];
extern u8 av1_s73ph_g_00428580[16];
extern u8 av1_s73ph_g_00428c28[16];
extern u8 av1_s73ph_g_00428c38[16];
extern u8 av1_s73ph_g_00428c48[16];
extern u8 av1_s73ph_g_00428c50[16];
extern u8 av1_s73ph_g_00428ed0[16];
extern u8 av1_s73ph_g_00428f18[16];
extern u8 av1_s73ph_g_00428f20[16];
extern u8 av1_s73ph_g_00428f30[16];
extern u8 av1_s73ph_g_00428f40[16];
extern u8 av1_s73ph_g_00428f50[16];
extern u8 av1_s73ph_g_00428f58[16];
extern u8 av1_s73ph_g_00428f68[16];
extern u8 av1_s73ph_g_00428f78[16];
extern u8 av1_s73ph_g_00428f88[16];
extern u8 av1_s73ph_g_00428f98[16];
extern u8 av1_s73ph_g_00428fa0[16];
extern u8 av1_s73ph_g_00428fb0[16];
extern u8 av1_s73ph_g_00428fc0[16];
extern u8 av1_s73ph_g_00428fd0[16];
extern u8 av1_s73ph_g_00428fd8[16];
extern u8 av1_s73ph_g_00428ff8[16];
extern u8 av1_s73ph_g_00429008[16];
extern u8 av1_s73ph_g_00429020[16];
extern u8 av1_s73ph_g_00429028[16];
extern void *av1_s73ph_g_0042cca4[4];
extern u8 av1_s73ph_g_003e5700[256];
extern u8 av1_s73ph_g_004371b0[384];
extern u8 av1_s73ph_g_00437330[1024];
extern u8 av1_s73ph_g_004374b0[256];
extern u8 av1_s73ph_g_004374e8[16];
extern u8 av1_s73ph_g_004374ec[16];
extern u8 av1_s73ph_g_00437580[64];
extern u8 av1_s73ph_g_00437758[64];
extern u8 av1_s73ph_g_0043f910[256];
extern f32 av1_s73ph_g_0043f9bc[4];
extern f32 av1_s73ph_g_0043f9c4[4];
extern u8 av1_s73ph_g_0045ed90[4096];
extern const u8 av1_s73ph_ro_0040e2d0[];
extern const u8 av1_s73ph_ro_0040e2e8[];
extern const u8 av1_s73ph_ro_0040e300[];
extern const u8 av1_s73ph_ro_0040f308[];
extern const u8 av1_s73ph_ro_0040f358[];
extern const u8 av1_s73ph_ro_0040f3a0[];
extern const u8 av1_s73ph_ro_0040f3f0[];
extern const u8 av1_s73ph_ro_0040f438[];
extern const u8 av1_s73ph_ro_0040f678[];
extern const u8 av1_s73ph_ro_0040f988[];
extern const u8 av1_s73ph_ro_00410090[];
extern const u8 av1_s73ph_ro_004100d8[];
extern const u8 av1_s73ph_ro_004100f8[];
extern const u8 av1_s73ph_ro_00410118[];
extern const u8 av1_s73ph_ro_004102c0[];
extern const u8 av1_s73ph_ro_004102f0[];
extern const u8 av1_s73ph_ro_004103d8[];
extern const u8 av1_s73ph_ro_00410420[];
extern const u8 av1_s73ph_ro_00429470[];

extern void *av1_s73ph_c_0021d098_vp(void *);
extern void *av1_s73ph_c_0021d158_pi(s32);
extern void *av1_s73ph_c_0021d208_pi(s32);
extern void  av1_s73ph_c_0021d2b8_vp(void *);
extern void  av1_s73ph_c_0021d348_vp(void *);
extern void  av1_s73ph_c_00222528_v0(void);
extern s32   av1_s73ph_c_0022c040_ip(void *, const void *);
extern s32   av1_s73ph_c_0022ce28_ipp(s32, const void *);
extern s32   av1_s73ph_c_0022d6c0_ip(void *);
extern void  av1_s73ph_c_00241290_vp(void *);
extern void  av1_s73ph_c_00243ab0_vp(void *);
extern s32   av1_s73ph_c_0024d540_ip(void *);
extern s32   av1_s73ph_c_0024d570_i0(void);
extern void  av1_s73ph_c_0024d578_viii(s32, s32, s32);
extern void  av1_s73ph_c_0024d6c0_v7(s32, s32, s32, s32, s32, s32, s32);
extern void  av1_s73ph_c_0024d818_v0(void);
extern void  av1_s73ph_c_00252c58_vis(void *, s16);
extern void  av1_s73ph_c_00253b30_v0(void);
extern void  av1_s73ph_c_00253ec8_vp(void *);
extern s32   av1_s73ph_c_00254680_ipp4(void *, void *, s16, s16);
extern void  av1_s73ph_c_00254ac8_v0(void);
extern void  av1_s73ph_c_00258298_vp(void *);
extern void  av1_s73ph_c_002582c0_vpi(void *, s32);
extern void  av1_s73ph_0025a838(s32);
extern void  av1_s73ph_c_0025ae58_vp(void *);
extern void  av1_s73ph_c_0025bf80_vp(void *);
extern void  av1_s73ph_0025c7e8(u16, void *, void *);
extern s32   av1_s73ph_0025cb48(u16);
extern void  av1_s73ph_c_0025d278_vp(void *);
extern void  av1_s73ph_c_0025d288_vpi(void *, s32);
extern void  av1_s73ph_c_00268f78_vpi(void *, s32);
extern void  av1_s73ph_c_002695f0_vp2(void *, void *);
extern void  av1_s73ph_c_0026aff0_vpp(void *, void *);
extern void  av1_s73ph_c_0026d978_vppp(void *, void *, void *);
extern void  av1_s73ph_c_00271318_vp(void *);
extern void  av1_s73ph_c_00272c58_vpp(void *, void *);
extern void  av1_s73ph_c_002747a0_vpp(void *, void *);
extern void  av1_s73ph_c_0027c238_fpp(f32, void *, void *);
extern s32   av1_s73ph_c_0027e368_ippp(void *, void *, void *);
extern void  av1_s73ph_c_0027f688_vpp(void *, void *);
extern void  av1_s73ph_c_00282450_vpppp(void *, s32, void *, void *);
extern void  av1_s73ph_c_00282908_vp(void *);
extern void  av1_s73ph_c_00282968_vp(void *);
extern void  av1_s73ph_c_002829c8_vp5(void *, const void *, s32, s32, s32);
extern void *av1_s73ph_c_0028e020_piu(void *, u32);
extern void  av1_s73ph_c_002ae3e8_vpii(void *, s32, s32);
extern void  av1_s73ph_c_002ae948_vpi(void *, s32);
extern void  av1_s73ph_c_00380e38_vpii(void *, s32, s32);
extern void  av1_s73ph_c_00380ef8_vpp(void *, const void *);
extern s32   av1_s73ph_c_003811d0_ipp(const void *, const void *);
extern void  av1_s73ph_c_0038131c_vpp(void *, const void *);
extern s32   av1_s73ph_c_00381438_ip(const void *);
extern s32   av1_s73ph_c_003821d0_vppp(void *, const void *, ...);
extern void  av1_s73ph_c_00396fe8_v5(s32, s32, s32, s32, s32);
extern void  av1_s73ph_c_0022a6e0_vpp(void *, const void *, ...);
extern void  av1_s73ph_c_0022a950_vpp(void *, void *);
extern void  av1_s73ph_c_0022ad28_vp3(void *, void *, void *);
extern void *av1_s73ph_c_0022af58_pp2(void *, void *);
extern void  av1_s73ph_c_0025eaa8_vp3(void *, void *, void *);
extern void  av1_s73ph_c_0025f798_vp3(const void *, const void *, void *);
extern void *av1_s73ph_c_0025f888_pp2(void *, void *);
extern void  av1_s73ph_c_002626d8_f2pp(f32, f32, void *, void *);
extern void  av1_s73ph_c_00262738_f4p3(f32, f32, f32, f32, void *, void *, void *);
extern void *av1_s73ph_c_00266730_p3(void *, s32, s32);
extern void  av1_s73ph_c_0026c540_vp(void *);
extern void  av1_s73ph_c_0027d390_vpp(void *, void *);
extern void *av1_s73ph_c_002d2be0_pp(void *);
extern s32   av1_s73ph_c_002d2fc8_ippi(void *, void *, s32);
extern s32   av1_s73ph_c_00385298_ipp(const void *, const void *);
extern void  av1_s73ph_c_002174f0_vp(const void *, ...);
extern void *av1_s73ph_c_0021ca78_piii(u32, u32, u32);
extern void  av1_s73ph_c_00220980_vi(s32);
extern void  av1_s73ph_c_00220ae0_vi(s32);
extern void  av1_s73ph_c_0022a730_vppp(void *, const void *, ...);
extern void  av1_s73ph_c_0022a780_vppp(void *, const void *, ...);
extern s32   av1_s73ph_c_0022a7d8_ip2(void *, void *);
extern void *av1_s73ph_c_0022aae0_pp2(void *, const void *);
extern s32   av1_s73ph_c_0022ad68_ipp(void *, const void *);
extern void  av1_s73ph_c_0022adc8_vp2(void *, const void *);
extern const char *av1_s73ph_c_0022ce70_pp(const char *, const char *);
extern void *av1_s73ph_c_0022ec28_p3(void *, const char *, s32);
extern void  av1_s73ph_c_0022ee80_vpi(void *, s32);
extern void *av1_s73ph_c_0022efe8_p2(void *, void *);
extern void  av1_s73ph_c_002324b8_vp(void *);
extern void  av1_s73ph_c_00246880_vp(void *);
extern void  av1_s73ph_c_00248b80_vp(void *);
extern void  av1_s73ph_c_0024b350_vp3(void *, void *, s32);
extern s32   av1_s73ph_c_0024b828_ip2(void *, void *);
extern u32   av1_s73ph_c_0024bc68_u3(void *, u32, u32);
extern void  av1_s73ph_c_0024c1b0_vp3(void *, void *, s32);
extern void  av1_s73ph_c_002548c0_v0(void);
extern void  av1_s73ph_c_00256f20_vp(void *);
extern void  av1_s73ph_c_0025ab20_v0(void);
extern u16   av1_s73ph_0025ab70(void);
extern void  av1_s73ph_c_0025bcf8_vp(void *);
extern void  av1_s73ph_c_0025c428_v8(u16, s32, s32, s32, s32, void *, s32);
extern void  av1_s73ph_c_0025dc70_vp3(void *, void *, void *);
extern void  av1_s73ph_c_00268098_vpp(void *, void *);
extern void  av1_s73ph_c_002681f8_vp(void *);
extern void  av1_s73ph_c_00268208_vp(void *);
extern s32   av1_s73ph_c_00268218_ip4(void *, void *, void *, void *);
extern void *av1_s73ph_c_00269100_p2(void *, void *);
extern void  av1_s73ph_c_0026d020_vpf3(void *, f32, f32, f32);
extern void  av1_s73ph_c_0026d198_vp3(void *, void *, s32);
extern void  av1_s73ph_c_00285580_vp(void *);
extern void *av1_s73ph_c_002c4608_p3(void *, void *, s32);
extern void  av1_s73ph_c_002c6828_vp2(void *, const void *);
extern s32   av1_s73ph_c_002c6b10_ip3(void *, void *, s32);
extern void  av1_s73ph_c_00380d34_vppi(void *, const void *, s32);
extern s32   av1_s73ph_c_00382258_ipp3(const void *, const void *, ...);
extern void  av1_s73ph_c_0038b6e0_vi(s32);
extern void  av1_s73ph_c_002269d0_vp4(void *, const void *, void *, void *);
extern void  av1_s73ph_c_0022f660_vp(const void *);
extern s32   av1_s73ph_0024bba0(void *);
extern void  av1_s73ph_0025beb8(void *);
extern void  av1_s73ph_00273b00(void *, void *, f32);
extern void  av1_s73ph_c_0023e240_vp(void *);
extern void  av1_s73ph_c_00245cc0_vp(void *);
extern s16   av1_s73ph_c_00253cd0_spi(void *, s32);
extern void  av1_s73ph_c_002583e0_v8(void *, s32, s16, u8, u8, u8, u8, s32);
extern s32   av1_s73ph_c_00258438_i4(void *, s32, const void *, s32);
extern void  av1_s73ph_c_00258550_vpppf(void *, void *, void *, f32);
extern s32   av1_s73ph_c_00258f30_ippi(void *, const void *, s32);
extern void  av1_s73ph_0025abc8(u16, s32);
extern void  av1_s73ph_002582c0(void *, u32);
extern s32   av1_s73ph_c_00267d70_ipp(void *, void *);
extern void  av1_s73ph_c_00269388_vpi(void *, s32);
extern void  av1_s73ph_c_0026d258_vp3(void *, void *, s32);
extern void  av1_s73ph_c_0026f968_vpi(void *, s32);
extern void *av1_s73ph_c_002743a0_pp2(void *, void *);
extern void  av1_s73ph_c_00277c88_vp(void *);
extern void  av1_s73ph_c_0027b940_vp(void *);
extern void  av1_s73ph_c_00282918_vpi(void *, s32);
extern void  av1_s73ph_c_00282978_vpi(void *, s32);
extern void  av1_s73ph_c_00286768_vp(void *);
extern void *av1_s73ph_c_0028c110_pii(const void *, s32, s32);
extern void *av1_s73ph_c_0028d5c0_p4(s32, const void *, void *, s32);
extern void  av1_s73ph_c_002b28c0_v7(void *, s32, s32, s32, s32, s32, void *);
extern void  av1_s73ph_c_002b2cd8_vp(void *);
extern void  av1_s73ph_c_002b2d18_vi(s32);
extern void  av1_s73ph_c_002b2d60_vi(s32);
extern void  av1_s73ph_c_002b2da0_vp(void *);
extern void  av1_s73ph_c_002b2e10_vi(s32);
#if defined(__mips__)
extern void  av1_s73ph_c_002855b0_v3(Av1S73PhU128, Av1S73PhU128, void *);
#else
extern void  av1_s73ph_c_002855b0_v3(const void *, const void *, void *);
#endif

/* 0x0022aa80 (92B) */
void *av1_s73ph_0022aa80(void *self, const void *key) {
    s32 idx = av1_s73ph_c_0022c040_ip(self, key);
    if (idx < 0) {
        return NULL;
    }
#if defined(__mips__)
    return *av1_s73ph_vec_at(*(Av1S73PhVec **)((u8 *)self + 8), idx);
#else
    return av1_s73ph_vec_at_read(AV1_RD_PTR32(self, 8), idx);
#endif
}

/* 0x0022dc28 (120B) */
s32 av1_s73ph_0022dc28(void *self) {
    s32 v;
    if ((AV1_RD_U32(self, 0) & 1U) != 0U) {
        return 0;
    }
    v = av1_s73ph_c_0022d6c0_ip(self);
    if (AV1_RD_S8(self, 0x40) != 0) {
        AV1_WR_U8(AV1_RD_PTR32(self, 0x44), 0, (u8)v);
    } else if (v >= 0) {
        AV1_WR_U8(AV1_RD_PTR32(self, 0x44), 0, (u8)(v & 0x7f));
    } else {
        AV1_WR_U8(AV1_RD_PTR32(self, 0x44), 0, (u8)(-(((-v) & 0x7f))));
    }
    return 1;
}

/* 0x0022fcf8 (20B) */
f32 av1_s73ph_0022fcf8(f32 a, s32 b_bits) {
#if defined(__mips__)
    union { s32 i; f32 f; } u;
    u.i = b_bits;
    return a / u.f;
#else
    f32 b = 0.0f;
    memcpy(&b, &b_bits, sizeof(b));
    return (b != 0.0f) ? (a / b) : 0.0f;
#endif
}

/* 0x00243a60 (80B) */
#if defined(__mips__)
Av1S73PhU128 av1_s73ph_00243a60(void *self) {
    if ((AV1_RD_U32(self, 0x38) & 2U) == 0U) {
        if ((AV1_RD_U32(self, 0x38) & 1U) == 0U) {
            av1_s73ph_c_00241290_vp(self);
        }
        av1_s73ph_c_00243ab0_vp(self);
    }
    return *(const Av1S73PhU128 *)((const u8 *)self + 0x8a0);
}
#else
u64 av1_s73ph_00243a60(void *self) {
    if ((AV1_RD_U32(self, 0x38) & 2U) == 0U) {
        if ((AV1_RD_U32(self, 0x38) & 1U) == 0U) {
            av1_s73ph_c_00241290_vp(self);
        }
        av1_s73ph_c_00243ab0_vp(self);
    }
    return AV1_RD_U64(self, 0x8a0);
}
#endif

/* 0x00243b38 (104B) */
s32 av1_s73ph_00243b38(void *self, void *out) {
    u8 *p;
    s32 n;
    if ((AV1_RD_U32(self, 0x38) & 1U) == 0U) {
        av1_s73ph_c_00241290_vp(self);
    }
    p = AV1_RD_PTR32(self, 0x4c);
    n = (p != NULL) ? AV1_RD_S32(p, 0x24) : 0;
    if (n > 0) {
        AV1_WR_U32(out, 0x84, 0U);
        AV1_WR_U32(out, 0, 0U);
        return 1;
    }
    return 0;
}

/* 0x0024d890 (112B) */
void av1_s73ph_0024d890(void) {
    s32 i;
    for (i = 0; i < av1_s73ph_c_0024d570_i0(); i++) {
        av1_s73ph_c_0024d6c0_v7(i, 0, 0, 0, 0, 0, 0);
        av1_s73ph_c_0024d578_viii(i, 6, 0);
    }
}

/* 0x00253288 (132B) */
void av1_s73ph_00253288(s32 arg) {
    u8 *cur = AV1_RD_PTR32(av1_s73ph_g_00437580, 0);
    while (cur != NULL) {
        u8 *next = AV1_RD_PTR32(cur, 0);
        av1_s73ph_c_00253ec8_vp(cur);
        cur = next;
    }
    av1_s73ph_c_00254ac8_v0();
    av1_s73ph_c_0025bf80_vp(av1_s73ph_g_004374b0);
    av1_s73ph_c_00253b30_v0();
    av1_s73ph_0025a838(arg);
}

/* 0x00253358 (136B) */
void av1_s73ph_00253358(void) {
    s16 ms;
    u8 *cur;
    av1_s73ph_c_00222528_v0();
    av1_s73ph_c_0025ae58_vp(av1_s73ph_g_004374b0);
    ms = (s16)(s32)(av1_s73ph_g_0043f9bc[0] * 1000.0f);
    for (cur = AV1_RD_PTR32(av1_s73ph_g_00437580, 0); cur != NULL; cur = AV1_RD_PTR32(cur, 0)) {
        av1_s73ph_c_00252c58_vis(cur, ms);
    }
}

/* 0x002533e8 (76B) */
void av1_s73ph_002533e8(void *node, s32 base_off) {
#if !defined(__mips__)
    if (node == NULL) {
        return;
    }
#endif
    {
        s32 p0c = AV1_RD_S32(node, 0xc);
        s32 p1c;
        s32 p04;
        if (p0c != 0) {
            AV1_WR_S32(node, 0xc, base_off + p0c);
        }
        p1c = AV1_RD_S32(node, 0x1c);
        if (p1c != 0) {
            AV1_WR_S32(node, 0x1c, base_off + p1c);
        }
        p04 = AV1_RD_S32(node, 4);
        if (p04 != 0) {
            AV1_WR_S32(node, 4, base_off + p04);
#if defined(__mips__)
            av1_s73ph_002533e8((void *)(base_off + p04), base_off);
#endif
        }
    }
}

/* 0x002541a0 (168B) */
void *av1_s73ph_002541a0(u32 id, s32 sub) {
    u8 *tbl = AV1_RD_PTR32(av1_s73ph_g_004374e8, 0);
    if (tbl != NULL) {
        u32 cnt;
        if ((id & 0xff000000U) != 0U) {
            tbl = AV1_RD_PTR32(av1_s73ph_g_004374ec, 0);
        }
        cnt = (u32)AV1_RD_U8(tbl, 0) | ((u32)AV1_RD_U8(tbl, 1) << 8);
        if ((s32)(id & 0x00ffffffU) < (s32)cnt) {
            u8 *ent = (u8 *)av1_s73ph_c_0028e020_piu(tbl, id & 0x00ffffffU);
            if (sub < (s32)AV1_RD_U8(ent, 4)) {
                return AV1_OFF(ent, sub * 0x28 + 6);
            }
        }
    }
    return NULL;
}

/* 0x00254790 (136B) */
s32 av1_s73ph_00254790(void *self, u16 idx, s16 a2, s16 a3) {
    u8 *cur = AV1_RD_PTR32(self, 0x38);
    if (cur != NULL) {
        s16 target = AV1_RD_S16(AV1_RD_PTR32(self, 0x2c), (s32)idx * 2);
        while (AV1_RD_S16(cur, 0x10) != target) {
            cur = AV1_RD_PTR32(cur, 0);
            if (cur == NULL) {
                return 0;
            }
        }
        if (cur != NULL) {
            return av1_s73ph_c_00254680_ipp4(self, cur, a2, a3);
        }
    }
    return 0;
}

/* 0x00257f38 (80B) */
void av1_s73ph_00257f38(void) {
    s32 i;
    for (i = 0; i < 32; i++) {
        u8 *ent = AV1_OFF(av1_s73ph_g_004371b0, i * 12);
        if (AV1_RD_U8(ent, 8) == 0U) {
            AV1_WR_U32(ent, 0, 1U);
        }
    }
    av1_s73ph_c_0024d818_v0();
}

/* 0x00258208 (144B) */
s32 av1_s73ph_00258208(void *self, u32 val) {
    u8 *p;
    s32 i;
    AV1_WR_U32(self, 0xc, val);
    p = (u8 *)av1_s73ph_c_0021d158_pi(0xb8);
    AV1_WR_PTR32(self, 0x14, p);
    if (AV1_RD_PTR32(self, 0x14) == NULL) {
        return 0;
    }
    AV1_WR_U8(p, 0x8c, 0U);
    AV1_WR_U32(p, 4, AV1_RD_U32(self, 0xc));
    AV1_WR_U32(p, 0x68, 0U);
    AV1_WR_U32(p, 0x18, 0U);
    AV1_WR_U32(p, 0x1c, 0U);
    AV1_WR_U32(p, 8, 0U);
    AV1_WR_U32(p, 0x20, 0U);
    AV1_WR_U32(p, 0x44, 0U);
    AV1_WR_U32(p, 0x2c, 0U);
    for (i = 0; i < 8; i++) {
        AV1_WR_U16(AV1_RD_PTR32(self, 0x14), 0x6c + i * 2, 0xffffU);
    }
    return 1;
}

/* 0x0025adc0 (148B) */
s32 av1_s73ph_0025adc0(u16 id, void *rec) {
    s32 pair[2];
    u32 flags;
    av1_s73ph_0025c7e8(id, &pair[0], &pair[1]);
    flags = AV1_RD_U32(rec, 0) & 0x38U;
    if (flags == 8U || flags == 0x28U) {
        av1_s73ph_c_00396fe8_v5(pair[1], AV1_RD_S16(rec, 0x20), AV1_RD_S16(rec, 0x22), AV1_RD_S32(rec, 0x1c), 0);
    }
    av1_s73ph_c_00396fe8_v5(pair[0], AV1_RD_S16(rec, 0x10), AV1_RD_S16(rec, 0x12), AV1_RD_S32(rec, 0xc), av1_s73ph_0025cb48(id));
    return 1;
}

/* 0x0025d800 (80B) */
void *av1_s73ph_0025d800(void *self) {
    u8 *s1 = AV1_OFF(self, 4);
    u8 *s2 = AV1_OFF(self, 0x14);
    u8 *s3 = AV1_OFF(self, 0x24);
    AV1_WR_U32(s1, 4, 0U);
    AV1_WR_U32(self, 4, 0U);
    AV1_WR_U32(s1, 0xc, 0U);
    AV1_WR_U8(s1, 8, 0U);
    AV1_WR_U32(s2, 4, 0U);
    AV1_WR_U32(self, 0x14, 0U);
    AV1_WR_U32(s2, 0xc, 0U);
    AV1_WR_U8(s2, 8, 0U);
    AV1_WR_U32(s3, 4, 0U);
    AV1_WR_U32(self, 0x24, 0U);
    AV1_WR_U32(s3, 0xc, 0U);
    AV1_WR_U8(s3, 8, 0U);
    AV1_WR_U32(self, 0x34, AV1_RD_U32(av1_s73ph_g_00428fd8, 0));
    return self;
}

/* 0x0025dbb0 (88B) */
s32 av1_s73ph_0025dbb0(void *self, void *node) {
    u8 *list;
    if (node == NULL) {
        return 0;
    }
    list = AV1_OFF(self, 4);
    if (AV1_RD_PTR32(self, 4) == NULL) {
        AV1_WR_PTR32(list, 4, node);
        AV1_WR_PTR32(self, 4, node);
        AV1_WR_PTR32(node, 0x3d4, NULL);
        AV1_WR_PTR32(node, 0x3d0, NULL);
    } else {
        AV1_WR_PTR32(node, 0x3d4, NULL);
        AV1_WR_PTR32(node, 0x3d0, AV1_RD_PTR32(list, 4));
        AV1_WR_PTR32(AV1_RD_PTR32(list, 4), 0x3d4, node);
        AV1_WR_PTR32(list, 4, node);
    }
    AV1_WR_S32(list, 0xc, AV1_RD_S32(list, 0xc) + 1);
    return 1;
}

/* 0x0025f798 (108B) */
void av1_s73ph_0025f798(void *a0, void *a1, const char *s, char *dst) {
    s32 len;
    (void)a0;
    (void)a1;
    av1_s73ph_c_0038131c_vpp(dst, a1);
    len = av1_s73ph_c_00381438_ip(dst);
    if (len > 0 && dst[len - 1] != '\\') {
        av1_s73ph_c_00380ef8_vpp(dst, av1_s73ph_g_00428ed0);
    }
    av1_s73ph_c_00380ef8_vpp(dst, s);
}

/* 0x002626d8 (96B) */
void av1_s73ph_002626d8(f32 a, f32 b, void *self, s32 mode) {
    if (a == 0.0f || b == 0.0f) {
        mode = 0;
    }
    AV1_WR_F32(self, 0x114, b);
    AV1_WR_S32(self, 0x10c, mode);
    AV1_WR_F32(self, 0x110, a);
    if ((u32)(mode - 4) < 2U) {
        av1_s73ph_c_00268f78_vpi(AV1_OFF(self, 0x118), 0x80);
    }
}

/* 0x00265868 (44B) */
s32 av1_s73ph_00265868(s32 a0, s32 val) {
    (void)a0;
    if (val > 0) {
        if (val < 3) {
            return 1;
        }
        if (val < 6) {
            return 2;
        }
    }
    return 0;
}

/* 0x00266ff0 (144B) */
void *av1_s73ph_00266ff0(void *self) {
    u8 *vec;
    void *buf;
    AV1_WR_PTR32(self, 0, av1_s73ph_ro_004102c0);
    vec = (u8 *)av1_s73ph_c_0021d158_pi(0x14);
    buf = av1_s73ph_c_0021d208_pi(0x20);
    AV1_WR_PTR32(vec, 0, buf);
    AV1_WR_PTR32(self, 4, vec);
    AV1_WR_U32(vec, 0xc, 8U);
    AV1_WR_U32(vec, 8, 8U);
    AV1_WR_U32(vec, 4, 0U);
    AV1_WR_U8(vec, 0x10, 0U);
    AV1_WR_U8(vec, 0x11, 0U);
    AV1_WR_U32(self, 8, 1U);
    AV1_WR_U8(AV1_RD_PTR32(self, 4), 0x11, 1U);
    return self;
}

/* 0x002673b8 (112B) */
void av1_s73ph_002673b8(void *self, s32 count) {
    void *old = AV1_RD_PTR32(self, 0x2c);
    s32 i;
    if (old != NULL) {
        av1_s73ph_c_0021d348_vp(old);
    }
    AV1_WR_PTR32(self, 0x2c, av1_s73ph_c_0021d208_pi(count << 1));
    for (i = 0; i < count; i++) {
        AV1_WR_U16(AV1_RD_PTR32(self, 0x2c), i * 2, 0xffffU);
    }
}

/* 0x00267df8 (104B) */
s32 av1_s73ph_00267df8(f32 scale, s32 a0, void *obj) {
    f32 v;
    f32 root;
    f32 scaled;
    (void)a0;
    if (obj == NULL) {
        return 0;
    }
    v = AV1_RD_F32(obj, 0x164);
    if (v == 0.0f) {
        return 0;
    }
    root = av1_s73ph_sqrtf(v);
    scaled = scale * root;
    AV1_WR_F32(obj, 0x170, scaled);
    AV1_WR_F32(obj, 0x174, 1.0f / (root - scaled));
    return 1;
}

/* 0x0026a9c8 (80B) */
void av1_s73ph_0026a9c8(void *self, void *arg) {
    void *p;
#if !defined(__mips__)
    u32 steps = 0U;
    if (self == NULL) { return; }
#endif
    for (p = AV1_RD_PTR32(self, 0x14); p != NULL AV1_LOOP_GUARD(steps); p = AV1_RD_PTR32(p, 0x58)) {
        av1_s73ph_c_002695f0_vp2(p, arg);
#if !defined(__mips__)
        steps++;
#endif
    }
}

/* 0x0026b170 (76B) */
void av1_s73ph_0026b170(void *self) {
    u8 *child;
#if !defined(__mips__)
    u32 steps = 0U;
    if (self == NULL) { return; }
#endif
    while ((child = AV1_RD_PTR32(self, 0x44)) != NULL AV1_LOOP_GUARD(steps)) {
        av1_s73ph_c_0026aff0_vpp(self, child);
#if !defined(__mips__)
        steps++;
#endif
    }
}

/* 0x0026d1f8 (96B) */
void av1_s73ph_0026d1f8(void *a0, u8 *arr, s32 count) {
    s32 i;
    (void)a0;
    for (i = 0; i < count; i++) {
        av1_s73ph_c_002ae3e8_vpii(arr, 0, 0);
        arr += 0x220;
    }
}

/* 0x0026d258 (92B) */
void av1_s73ph_0026d258(void *a0, u8 *arr, s32 count) {
    s32 i;
    (void)a0;
    for (i = 0; i < count; i++) {
        av1_s73ph_c_002ae948_vpi(arr, 0);
        arr += 0x220;
    }
}

/* 0x0026d900 (116B) */
void av1_s73ph_0026d900(void *a0, void *obj) {
    s32 i = 0;
    s32 off;
    if (AV1_RD_S32(obj, 0x68) > 0) {
        off = 0;
        do {
            av1_s73ph_c_0026d978_vppp(a0, obj, AV1_OFF(AV1_RD_PTR32(obj, 100), off));
            i++;
            off += 0x220;
        } while (i < AV1_RD_S32(obj, 0x68));
    }
}

/* 0x00271060 (124B) */
void av1_s73ph_00271060(f32 start, f32 dur, void *self, u32 id) {
    s32 n = AV1_RD_S32(self, 0x50);
    if (n + 1 < 4) {
        u8 *slot = AV1_OFF(self, n * 0x14);
        if (AV1_RD_F32(slot, 4) < av1_s73ph_g_0043f9c4[0]) {
            f32 t = av1_s73ph_g_0043f9c4[0] + start;
            AV1_WR_U32(slot, 0, id);
            AV1_WR_U32(slot, 0x10, 0U);
            AV1_WR_F32(slot, 8, t);
            AV1_WR_F32(slot, 4, t + dur);
        }
        AV1_WR_S32(self, 0x50, AV1_RD_S32(self, 0x50) + 1);
        av1_s73ph_c_00271318_vp(self);
    }
}

/* 0x00272b40 (84B) */
s32 av1_s73ph_00272b40(void *self, void *node) {
    if (node == NULL) {
        return 0;
    }
    if (AV1_RD_PTR32(self, 0) == NULL) {
        AV1_WR_PTR32(self, 4, node);
        AV1_WR_PTR32(self, 0, node);
        AV1_WR_PTR32(node, 4, NULL);
        AV1_WR_PTR32(node, 0, NULL);
    } else {
        AV1_WR_PTR32(node, 4, NULL);
        AV1_WR_PTR32(node, 0, AV1_RD_PTR32(self, 4));
        AV1_WR_PTR32(AV1_RD_PTR32(self, 4), 4, node);
        AV1_WR_PTR32(self, 4, node);
    }
    AV1_WR_S32(self, 0xc, AV1_RD_S32(self, 0xc) + 1);
    return 1;
}

/* 0x00273558 (148B) */
void av1_s73ph_00273558(void *self, u32 flags) {
    AV1_WR_PTR32(self, 0, av1_s73ph_ro_00410090);
    av1_s73ph_c_002582c0_vpi(AV1_OFF(self, 0x4c), 2);
    av1_s73ph_c_0025d288_vpi(AV1_OFF(self, 0x48), 2);
    AV1_WR_PTR32(self, 0, av1_s73ph_ro_004103d8);
    av1_s73ph_c_002ae948_vpi(AV1_RD_PTR32(self, 0x40), 0);
    av1_s73ph_c_0021d098_vp(AV1_RD_PTR32(self, 0x40));
    av1_s73ph_c_0021d098_vp(AV1_RD_PTR32(self, 0x44));
    AV1_WR_PTR32(self, 0, av1_s73ph_ro_00410420);
    if ((flags & 1U) != 0U) {
        av1_s73ph_c_0021d2b8_vp(self);
    }
}

/* 0x002739e8 (200B) */
void av1_s73ph_002739e8(void *self, void *node) {
    u8 *head;
    if (node == NULL) {
        return;
    }
    head = AV1_OFF(self, 0x40);
    if (AV1_RD_PTR32(self, 0x40) == node) {
        AV1_WR_PTR32(self, 0x40, AV1_RD_PTR32(node, 0x7c));
    } else {
        AV1_WR_PTR32(AV1_RD_PTR32(node, 0x80), 0x7c, AV1_RD_PTR32(node, 0x7c));
    }
    if (AV1_RD_PTR32(head, 4) == node) {
        AV1_WR_PTR32(head, 4, AV1_RD_PTR32(node, 0x80));
    } else {
        AV1_WR_PTR32(AV1_RD_PTR32(node, 0x7c), 0x80, AV1_RD_PTR32(node, 0x80));
    }
    if (AV1_RD_U8(head, 8) != 0U) {
        if (node != NULL) {
            const u8 *vt = AV1_RD_CPTR(node, 0);
            AV1_VCALL_V1(vt, 0xc, AV1_OFF(node, AV1_RD_S16(vt, 8)), 3);
        }
    } else {
        AV1_WR_PTR32(node, 0x80, NULL);
        AV1_WR_PTR32(node, 0x7c, NULL);
    }
    AV1_WR_S32(head, 0xc, AV1_RD_S32(head, 0xc) - 1);
    av1_s73ph_c_002747a0_vpp(AV1_RD_PTR32(self, 0), node);
}

/* 0x00273ab0 (76B) */
void av1_s73ph_00273ab0(void *self) {
    u8 *child;
#if !defined(__mips__)
    u32 steps = 0U;
    if (self == NULL) { return; }
#endif
    while ((child = AV1_RD_PTR32(self, 0x40)) != NULL AV1_LOOP_GUARD(steps)) {
        av1_s73ph_002739e8(self, child);
#if !defined(__mips__)
        steps++;
#endif
    }
}

/* 0x00274290 (116B) */
void av1_s73ph_00274290(void *self, s32 idx) {
    void *obj = av1_s73ph_c_0021d158_pi(0x40);
#if defined(__mips__)
    void *item = *av1_s73ph_vec_at(*(Av1S73PhVec **)((u8 *)self + 0x1c), idx);
#else
    void *item = av1_s73ph_vec_at_read(AV1_RD_PTR32(self, 0x1c), idx);
#endif
    av1_s73ph_c_00272c58_vpp(obj, item);
}

/* 0x00274308 (148B) */
void av1_s73ph_00274308(void *self) {
    s32 i = 0;
#if defined(__mips__)
    while (i < (*(Av1S73PhVec **)((u8 *)self + 0x1c))->count) {
        void *item = *av1_s73ph_vec_at(*(Av1S73PhVec **)((u8 *)self + 0x1c), i);
        i++;
        av1_s73ph_00273ab0(item);
    }
#else
    while (i < AV1_RD_S32(AV1_RD_PTR32(self, 0x1c), 4)) {
        void *item = av1_s73ph_vec_at_read(AV1_RD_PTR32(self, 0x1c), i);
        i++;
        av1_s73ph_00273ab0(item);
    }
#endif
}

/* 0x00277af0 (180B) */
void *av1_s73ph_00277af0(void *self) {
    AV1_WR_PTR32(self, 0, av1_s73ph_ro_004102f0);
    AV1_WR_U8(self, 0x13c, 0U);
    AV1_WR_U32(self, 0x140, 0U);
    AV1_WR_U32(self, 0x144, 0U);
    AV1_WR_F32(self, 0x150, 1.0f);
    AV1_WR_F32(self, 0x14c, 1.0f);
    AV1_WR_U32(self, 0x148, 0U);
    av1_s73ph_c_00282908_vp(AV1_OFF(self, 0x174));
    AV1_WR_U32(self, 0x18c, 0U);
    AV1_WR_U32(self, 0x190, 0U);
    AV1_WR_U32(self, 0x194, 0U);
    AV1_WR_U32(self, 0x198, 0U);
    AV1_WR_U8(self, 0x1a0, 0U);
    av1_s73ph_c_00282968_vp(AV1_OFF(self, 0x1a4));
    av1_s73ph_c_00258298_vp(AV1_OFF(self, 0x1bc));
    av1_s73ph_c_0025d278_vp(AV1_OFF(self, 0x1d8));
    av1_s73ph_c_00282908_vp(AV1_OFF(self, 0x1e0));
    AV1_WR_U32(self, 0x1f8, 0U);
    AV1_WR_U8(self, 0x209, 0U);
    AV1_WR_U32(self, 0x204, 4U);
    AV1_WR_U32(self, 0x1fc, 0U);
    AV1_WR_U32(self, 0x200, 0U);
    AV1_WR_U8(self, 0x208, 0U);
    AV1_WR_U16(self, 0x1dc, 0U);
    return self;
}

/* 0x00278de8 (180B) */
void av1_s73ph_00278de8(void *self, u32 mask) {
    s32 n = AV1_RD_S32(self, 0x1a4);
    s32 i;
    for (i = 0; i < n; i++) {
        if ((mask & 4U) != 0U) {
            AV1_WR_U8(AV1_RD_PTR32(self, 0x1b8), i * AV1_RD_S32(self, 0x1a4), 0U);
        }
        if ((mask & 1U) != 0U) {
            AV1_WR_U8(AV1_RD_PTR32(self, 0x1b8), i, 0U);
        }
        if ((mask & 8U) != 0U) {
            AV1_WR_U8(AV1_RD_PTR32(self, 0x1b8), AV1_RD_S32(self, 0x1a8) + i * AV1_RD_S32(self, 0x1a4), 0U);
        }
        if ((mask & 2U) != 0U) {
            AV1_WR_U8(AV1_RD_PTR32(self, 0x1b8), AV1_RD_S32(self, 0x1a8) * AV1_RD_S32(self, 0x1a4) + i, 0U);
        }
    }
}

/* 0x0027a908 (184B) */
void *av1_s73ph_0027a908(void *self) {
    u8 *v1;
    u8 *v2;
    void *d1;
    void *d2;
    v1 = (u8 *)av1_s73ph_c_0021d158_pi(0x14);
    d1 = av1_s73ph_c_0021d208_pi(0x20);
    AV1_WR_PTR32(self, 0, v1);
    AV1_WR_U32(self, 4, 1U);
    AV1_WR_U32(v1, 0xc, 8U);
    AV1_WR_U32(v1, 8, 8U);
    AV1_WR_PTR32(v1, 0, d1);
    AV1_WR_U32(v1, 4, 0U);
    AV1_WR_U8(v1, 0x10, 0U);
    AV1_WR_U8(v1, 0x11, 0U);
    v2 = (u8 *)av1_s73ph_c_0021d158_pi(0x14);
    d2 = av1_s73ph_c_0021d208_pi(4);
    AV1_WR_PTR32(v2, 0, d2);
    AV1_WR_PTR32(self, 8, v2);
    AV1_WR_U32(v2, 8, 1U);
    AV1_WR_U32(v2, 0xc, 1U);
    AV1_WR_U32(v2, 4, 0U);
    AV1_WR_U8(v2, 0x10, 0U);
    AV1_WR_U8(v2, 0x11, 0U);
    AV1_WR_U32(self, 0xc, 1U);
    return self;
}

/* 0x0027b0c8 (180B) */
void av1_s73ph_0027b0c8(void *self, void *arg) {
    f32 dt = av1_s73ph_g_0043f9bc[0];
    u32 i;
#if defined(__mips__)
    u32 count = (u32)(*(Av1S73PhVec **)self)->count;
    for (i = 0U; i < count; i++) {
        av1_s73ph_c_0027c238_fpp(dt, *av1_s73ph_vec_at(*(Av1S73PhVec **)self, (s32)i), arg);
    }
#else
    u32 count = AV1_RD_U32(AV1_RD_PTR32(self, 0), 4);
    for (i = 0U; i < count; i++) {
        av1_s73ph_c_0027c238_fpp(dt, av1_s73ph_vec_at_read(AV1_RD_PTR32(self, 0), (s32)i), arg);
    }
#endif
}

/* 0x0027b180 (192B) */
s32 av1_s73ph_0027b180(void *self, void *a1, void *a2) {
    u32 i;
#if defined(__mips__)
    u32 count = (u32)(*(Av1S73PhVec **)self)->count;
    for (i = 0U; i < count; i++) {
        if (av1_s73ph_c_0027e368_ippp(*av1_s73ph_vec_at(*(Av1S73PhVec **)self, (s32)i), a1, a2) != 0) {
            return (s32)i;
        }
    }
#else
    u32 count = AV1_RD_U32(AV1_RD_PTR32(self, 0), 4);
    for (i = 0U; i < count; i++) {
        if (av1_s73ph_c_0027e368_ippp(av1_s73ph_vec_at_read(AV1_RD_PTR32(self, 0), (s32)i), a1, a2) != 0) {
            return (s32)i;
        }
    }
#endif
    return -1;
}

/* 0x0027b240 (164B) */
void av1_s73ph_0027b240(void *self, void *arg) {
    u32 i;
#if defined(__mips__)
    u32 count = (u32)(*(Av1S73PhVec **)self)->count;
    for (i = 0U; i < count; i++) {
        av1_s73ph_c_0027f688_vpp(*av1_s73ph_vec_at(*(Av1S73PhVec **)self, (s32)i), arg);
    }
#else
    u32 count = AV1_RD_U32(AV1_RD_PTR32(self, 0), 4);
    for (i = 0U; i < count; i++) {
        av1_s73ph_c_0027f688_vpp(av1_s73ph_vec_at_read(AV1_RD_PTR32(self, 0), (s32)i), arg);
    }
#endif
}

/* 0x0027b368 (140B) */
void av1_s73ph_0027b368(void *self, s32 idx, s32 sub, void *a3, void *t0) {
#if defined(__mips__)
    if (sub >= 0 && sub < (*(Av1S73PhVec **)av1_s73ph_g_0042cca4[0])->count) {
        Av1S73PhVec *v = *(Av1S73PhVec **)((u8 *)self + 8);
        if (idx >= 0 && idx < v->count) {
            av1_s73ph_c_00282450_vpppp(*av1_s73ph_vec_at(v, idx), sub, a3, t0);
        }
    }
#else
    if (sub >= 0 && sub < AV1_RD_S32(AV1_RD_PTR32(av1_s73ph_g_0042cca4[0], 0), 4)) {
        void *v = AV1_RD_PTR32(self, 8);
        if (idx >= 0 && idx < AV1_RD_S32(v, 4)) {
            av1_s73ph_c_00282450_vpppp(av1_s73ph_vec_at_read(v, idx), sub, a3, t0);
        }
    }
#endif
}

/* 0x0027b3f8 (80B) */
void av1_s73ph_0027b3f8(void *self, s32 idx, f32 f13c, f32 f140) {
#if defined(__mips__)
    u8 *elem = (u8 *)*av1_s73ph_vec_at(*(Av1S73PhVec **)self, idx);
#else
    u8 *elem = (u8 *)av1_s73ph_vec_at_read(AV1_RD_PTR32(self, 0), idx);
#endif
    if (elem != NULL) {
        AV1_WR_F32(elem, 0x13c, f13c);
        AV1_WR_F32(elem, 0x140, f140);
    }
}

/* 0x0027b450 (60B) */
void *av1_s73ph_0027b450(void *self, s32 idx) {
#if defined(__mips__)
    return *av1_s73ph_vec_at(*(Av1S73PhVec **)self, idx);
#else
    return av1_s73ph_vec_at_read(AV1_RD_PTR32(self, 0), idx);
#endif
}

/* 0x0027b490 (80B) */
f32 av1_s73ph_0027b490(void *self, s32 idx) {
#if defined(__mips__)
    u8 *elem = (u8 *)*av1_s73ph_vec_at(*(Av1S73PhVec **)self, idx);
#else
    u8 *elem = (u8 *)av1_s73ph_vec_at_read(AV1_RD_PTR32(self, 0), idx);
#endif
    return (elem != NULL) ? AV1_RD_F32(elem, 0x138) : -1.0f;
}

/* 0x0027b4e0 (192B) */
s32 av1_s73ph_0027b4e0(void *self, const char *name) {
    s32 i;
#if defined(__mips__)
    s32 count = (*(Av1S73PhVec **)self)->count;
    for (i = 0; i < count; i++) {
        u8 *elem = (u8 *)*av1_s73ph_vec_at(*(Av1S73PhVec **)self, i);
        const char *s = *(const char **)(elem + 0x2e4);
        if (s != NULL && av1_s73ph_c_003811d0_ipp(s, name) == 0) {
            return i;
        }
    }
#else
    s32 count = AV1_RD_S32(AV1_RD_PTR32(self, 0), 4);
    for (i = 0; i < count; i++) {
        u8 *elem = (u8 *)av1_s73ph_vec_at_read(AV1_RD_PTR32(self, 0), i);
        const char *s = (const char *)AV1_RD_PTR32(elem, 0x2e4);
        if (s != NULL && av1_s73ph_c_003811d0_ipp(s, name) == 0) {
            return i;
        }
    }
#endif
    return -1;
}

/* 0x0027b8f0 (76B) */
void av1_s73ph_0027b8f0(void *self, s32 x, s32 y, f32 val) {
    s32 lim;
    if (x > 0) {
        lim = AV1_RD_S32(self, 0x178);
        if (x < lim && y > 0 && y < lim) {
            s32 stride = AV1_RD_S32(self, 0x174);
            u8 *grid = AV1_RD_PTR32(self, 0x18c);
            AV1_WR_F32(AV1_OFF(grid, (y * stride + x) * 4), 0, val);
        }
    }
}

/* 0x0027b958 (104B) */
f32 av1_s73ph_0027b958(void *self, s32 x, s32 y, f32 *out_cnt) {
    s32 w;
    if (x >= 0) {
        w = AV1_RD_S32(self, 0x174);
        if (x < w && y >= 0 && y < w) {
            *out_cnt += 1.0f;
            return AV1_RD_F32(AV1_RD_PTR32(self, 0x188), (y * AV1_RD_S32(self, 0x174) + x) * 4);
        }
    }
    return 0.0f;
}

/* 0x0027e318 (76B) */
void *av1_s73ph_0027e318(const char *s1, s32 d1, s32 d2, const char *s2) {
    av1_s73ph_c_003821d0_vppp(av1_s73ph_g_0043f910, av1_s73ph_ro_00429470, s1, d1, d2, s2);
    return av1_s73ph_g_0043f910;
}

/* 0x0022c240 (72B) */
s32 av1_s73ph_0022c240(void *self) {
#if defined(__mips__)
    Av1S73PhVec *v = *(Av1S73PhVec **)((u8 *)self + 8);
    void *ctx = (v->count > 0) ? *v->data : NULL;
    AV1_WR_PTR32(self, 0x10, ctx);
#else
    void *v = AV1_RD_PTR32(self, 8);
    void *ctx = (AV1_RD_S32(v, 4) > 0) ? av1_s73ph_ptr32_read(av1_s73ph_ptr32_read(v, 0), 0) : NULL;
    AV1_WR_PTR32(self, 0x10, ctx);
#endif
    av1_s73ph_c_0022a780_vppp(self, av1_s73ph_ro_0040e2d0);
    return 1;
}

/* 0x0022c360 (76B) */
s32 av1_s73ph_0022c360(void *self) {
    av1_s73ph_c_0022a780_vppp(self, av1_s73ph_ro_0040e2d0);
#if defined(__mips__)
    AV1_WR_PTR32(self, 0x10, *av1_s73ph_vec_at(*(Av1S73PhVec **)((u8 *)self + 8), 0));
#else
    {
        void *v = AV1_RD_PTR32(self, 8);
        AV1_WR_PTR32(self, 0x10, (AV1_RD_S32(v, 4) > 0) ? av1_s73ph_ptr32_read(av1_s73ph_ptr32_read(v, 0), 0) : NULL);
    }
#endif
    return 1;
}

/* 0x0022c540 (148B) */
s32 av1_s73ph_0022c540(void *self) {
    s32 i;
    av1_s73ph_c_0022a6e0_vpp(self, av1_s73ph_g_004284e8);
    for (i = 0; i < AV1_RD_S32(self, 0x20); i++) {
        s32 off = i << 4;
        u8 *arr = AV1_RD_PTR32(self, 0x1c);
        u8 *item = AV1_OFF(arr, off);
        av1_s73ph_c_0022a6e0_vpp(self, av1_s73ph_g_004284f8, AV1_RD_PTR32(item, 8), AV1_RD_PTR32(item, 0xc));
    }
    av1_s73ph_c_0022a6e0_vpp(self, av1_s73ph_g_00428498);
    return 1;
}

/* 0x0022ceb0 (108B) */
void av1_s73ph_0022ceb0(char *s) {
    s32 len = av1_s73ph_c_00381438_ip(s);
    char *p = len + s;
    for (; len > 0; ) {
        if (av1_s73ph_c_0022ce28_ipp((s32)p[-1], av1_s73ph_g_00428560) == 0) {
            break;
        }
        len--;
        p--;
        *p = '\0';
    }
}

/* 0x0022d1b0 (112B) */
s32 av1_s73ph_0022d1b0(const char *s) {
    s32 n = av1_s73ph_c_00381438_ip(s) - 1;
    if (n > 0) {
        s32 i = 0;
        while (i < n) {
            if (s[i] == '\\') {
                return 1;
            }
            i++;
        }
    }
    return 0;
}

/* 0x0022db08 (120B) */
s32 av1_s73ph_0022db08(void *self) {
    s32 val;
    if ((AV1_RD_U32(self, 0) & 1U) != 0U) {
        return 0;
    }
    val = av1_s73ph_c_0022d6c0_ip(self);
    if (AV1_RD_U8(self, 0x40) != 0U) {
        AV1_WR_S16(AV1_RD_PTR32(self, 0x44), 0, (s16)val);
    } else {
        s32 mag = (val < 0) ? -((s32)((u32)(-val) & 0x7fffU)) : (val & 0x7fff);
        AV1_WR_S16(AV1_RD_PTR32(self, 0x44), 0, (s16)mag);
    }
    return 1;
}

/* 0x00249850 (136B) */
void *av1_s73ph_00249850(void *self) {
    u8 *p = AV1_OFF(self, 0x74);
    s32 i = 31;
    do {
        s32 j = 7;
        u8 *q;
        AV1_WR_U32(p, 0, 0U);
        q = AV1_OFF(p, 0x24);
        p = AV1_OFF(p, 0x38);
        do {
            AV1_WR_U32(q, 0, 0U);
            j--;
            q = AV1_OFF(q, -4);
        } while (j >= 0);
        i--;
    } while (i != -1);
    AV1_WR_U32(self, 0x774, 0U);
    AV1_WR_U32(self, 0x778, 0U);
    AV1_WR_U32(self, 0x77c, 0U);
    AV1_WR_U32(self, 0x780, 0U);
    AV1_WR_PTR32(self, 0x778, AV1_OFF(self, 0x78c));
    AV1_WR_U32(self, 0x77c, 0x80U);
    AV1_WR_U32(self, 0x788, 0U);
    AV1_WR_U32(self, 0x780, 0U);
    AV1_WR_U32(self, 0x784, 0U);
    return self;
}

/* 0x0024d928 (64B) */
void av1_s73ph_0024d928(s32 a0, s32 a1, u32 val) {
#if defined(__mips__)
    u8 *p = (u8 *)&((Av1S73PhRow54 *)av1_s73ph_g_00437330)[a0].col[a1];
#else
    u8 *p = AV1_OFF(av1_s73ph_g_00437330, a0 * 0x54 + a1 * 0xc);
#endif
    AV1_WR_U32(p, 0, val);
    AV1_WR_U32(p, 4, 0U);
    av1_s73ph_c_0024d540_ip(p);
}

/* 0x00252e90 (68B) */
void av1_s73ph_00252e90(void *self, u16 idx) {
    u8 *anim = AV1_RD_PTR32(self, 0x10);
    if (anim != NULL && (u32)idx >= AV1_RD_U32(anim, 0xc)) {
        do {
            idx = (u16)((u32)idx - (u32)AV1_RD_U16(anim, 0xc));
        } while ((u32)idx >= AV1_RD_U32(anim, 0xc));
    }
    AV1_WR_U16(self, 0xc, idx);
}

/* 0x00252ed8 (148B) */
void av1_s73ph_00252ed8(void *self) {
    u16 flags;
    if (AV1_RD_F32(self, 0x18) != 0.0f ||
        AV1_RD_F32(self, 0x1c) != 0.0f ||
        AV1_RD_F32(self, 0x20) != 0.0f ||
        AV1_RD_F32(self, 0x24) != 0.0f ||
        AV1_RD_F32(self, 0x28) != 0.0f ||
        AV1_RD_F32(self, 0x2c) != 0.0f) {
        flags = (u16)(AV1_RD_U16(self, 0xe) | 1U);
    } else {
        flags = (u16)(AV1_RD_U16(self, 0xe) & 0xfffeU);
    }
    AV1_WR_U16(self, 0xe, flags);
}

/* 0x00254890 (48B) */
void av1_s73ph_00254890(const void *src) {
    AV1_WR_S16(av1_s73ph_g_004374b0, 0x32, 1);
    av1_s73ph_c_0038131c_vpp(AV1_OFF(av1_s73ph_g_004374b0, 0xe), src);
}

/* 0x00254e58 (100B) */
u32 av1_s73ph_00254e58(s32 idx) {
    u8 *slot = AV1_OFF(av1_s73ph_g_004374b0, idx << 2);
    u8 *head = AV1_RD_PTR32(slot, 0x98);
    if (head != NULL) {
        s32 n = AV1_RD_S32(slot, 0xa4);
        s32 i = 0;
        u8 *cur = head;
        if (n > 0) {
            do {
                if (AV1_RD_U8(cur, 0x14) != 0U) {
                    AV1_WR_U8(cur, 0x14, 0U);
                    return (u32)i | 0x8000U;
                }
                i++;
                cur = AV1_OFF(cur, 0x18);
            } while (i < n);
        }
    }
    return 0U;
}

/* 0x00255310 (112B) */
s32 av1_s73ph_00255310(void) {
    s32 w = 511;
    do {
        u32 bits = AV1_RD_U32(av1_s73ph_g_0045ed90, w * 4);
        if (bits != 0U) {
            s32 b = 31;
            do {
                if (((bits >> b) & 1U) != 0U) {
                    return (w << 5) + b;
                }
                b--;
            } while (b >= 0);
        }
        w--;
    } while (w >= 0);
    return -1;
}

/* 0x0025e460 (148B) */
void *av1_s73ph_0025e460(void *a0, void *a1, void *a2, void *a3) {
    u8 buf[256];
    void *res;
    av1_s73ph_c_0025eaa8_vp3(a0, a2, a3);
    av1_s73ph_c_0025f798_vp3(a0, a1, a2);
    av1_s73ph_c_0022ad28_vp3(av1_s73ph_g_004283ac, a2, buf);
    res = av1_s73ph_c_0022af58_pp2(av1_s73ph_g_004283ac, a2);
    av1_s73ph_c_0022a950_vpp(av1_s73ph_g_004283ac, a2);
    return res;
}

/* 0x0025e4f8 (72B) */
s32 av1_s73ph_0025e4f8(s32 a0, void *obj) {
    (void)a0;
    if (AV1_RD_S32(obj, 0x60) >= 2 && AV1_RD_S32(obj, 100) >= 2) {
        if (AV1_RD_S8(obj, 0x20) != 0) {
            if (AV1_RD_S8(obj, 0x40) == 0) {
                return 2;
            }
            return 1;
        }
        return 1;
    }
    return 0;
}

/* 0x0025fa60 (148B) */
s32 av1_s73ph_0025fa60(s32 a0, const char *s) {
    (void)a0;
    if (av1_s73ph_c_00385298_ipp(s, av1_s73ph_g_00428f50) == 0) {
        return 2;
    }
    if (av1_s73ph_c_00385298_ipp(s, av1_s73ph_g_00428c48) == 0) {
        return 6;
    }
    if (av1_s73ph_c_00385298_ipp(s, av1_s73ph_g_00428f58) != 0) {
        return (av1_s73ph_c_00385298_ipp(s, av1_s73ph_g_00428f68) != 0) ? 1 : 7;
    }
    return 3;
}

/* 0x0025fd00 (156B) */
s32 av1_s73ph_0025fd00(void *a0, void *a1, void *a2) {
    void *m0 = av1_s73ph_c_0025f888_pp2(a0, AV1_OFF(a2, 0xe4));
    void *m1;
    void *m2;
    av1_s73ph_c_002626d8_f2pp(AV1_RD_F32(a2, 0xe4), AV1_RD_F32(a2, 0xe8), a1, m0);
    m1 = av1_s73ph_c_0025f888_pp2(a0, AV1_OFF(a2, 0x10c));
    m2 = av1_s73ph_c_0025f888_pp2(a0, AV1_OFF(a2, 0x134));
    av1_s73ph_c_00262738_f4p3(AV1_RD_F32(a2, 0x10c), AV1_RD_F32(a2, 0x110), AV1_RD_F32(a2, 0x134), AV1_RD_F32(a2, 0x138), a1, m1, m2);
    return 1;
}

/* 0x00260018 (144B) */
void *av1_s73ph_00260018(void *a0, void *a1, void *a2) {
    void *obj = av1_s73ph_c_002d2be0_pp(a0);
    if (obj != NULL) {
        s32 u = av1_s73ph_c_002d2fc8_ippi(obj, AV1_OFF(a2, 0x20), -1);
        s32 v = av1_s73ph_c_002d2fc8_ippi(obj, AV1_OFF(a2, 0x40), -1);
        if (u != 0 && v != 0) {
            return av1_s73ph_c_00266730_p3(a1, u, v);
        }
    }
    return NULL;
}

/* 0x0026a740 (132B) */
void *av1_s73ph_0026a740(void *self) {
    void *buf = av1_s73ph_c_0021d208_pi(0x20);
    u8 *p;
    AV1_WR_U32(self, 0xc, 4U);
    AV1_WR_U8(self, 0x10, 1U);
    AV1_WR_PTR32(self, 0, buf);
    AV1_WR_U32(self, 4, 0U);
    AV1_WR_U32(self, 8, 4U);
    AV1_WR_U8(self, 0x11, 0U);
    if (buf != NULL) {
        av1_s73ph_c_00380e38_vpii(buf, 0, 0x20);
    }
    p = AV1_OFF(self, 0x14);
    AV1_WR_U32(p, 4, 0U);
    AV1_WR_U32(self, 0x14, 0U);
    AV1_WR_U32(p, 0xc, 0U);
    AV1_WR_U8(p, 8, 0U);
    return self;
}

/* 0x0026ac18 (64B) */
void *av1_s73ph_0026ac18(void *self, s32 idx) {
    if (idx < 0 || idx >= AV1_RD_S32(self, 4)) {
        return NULL;
    }
#if defined(__mips__)
    return av1_s73ph_vec8_at((Av1S73PhVec *)self, idx);
#else
    return AV1_OFF(AV1_RD_PTR32(self, 0), idx << 3);
#endif
}

/* 0x0026ac58 (156B) */
void *av1_s73ph_0026ac58(void *self) {
    s32 i;
    u8 *p = AV1_OFF(self, 0x1c);
    u8 *list;
    AV1_WR_PTR32(self, 8, av1_s73ph_ro_004100f8);
    for (i = 9; i != -1; i--) {
        av1_s73ph_c_0026c540_vp(p);
        p = AV1_OFF(p, 4);
    }
    list = AV1_OFF(self, 0x44);
    AV1_WR_U32(list, 4, 0U);
    AV1_WR_U32(self, 0x44, 0U);
    AV1_WR_U8(list, 8, 1U);
    AV1_WR_U32(list, 0xc, 0U);
    AV1_WR_U32(self, 0xc, 0U);
    AV1_WR_U32(self, 0x10, 0U);
    AV1_WR_U32(self, 0x14, 0U);
    AV1_WR_U32(self, 0x18, 0U);
    return self;
}

/* 0x00271858 (160B) */
f32 av1_s73ph_00271858(void *self, f32 x) {
    f32 v = x + 4096.0f;
    s32 iv = (s32)v;
    f32 f = v - (f32)iv;
    s32 i0 = iv & 0xff;
    s32 i1 = (iv + 1) & 0xff;
    f32 a = AV1_RD_F32(self, 0x3840 + AV1_RD_S32(self, i0 << 2) * 4);
    f32 b = AV1_RD_F32(self, 0x3840 + AV1_RD_S32(self, i1 << 2) * 4);
    f32 af = f * a;
    return af + (f * f * (3.0f - 2.0f * f)) * ((f - 1.0f) * b - af);
}

/* 0x0027e9f8 (116B) */
void av1_s73ph_0027e9f8(const char *a, const char *b, char *dst) {
    s32 len;
    av1_s73ph_c_0038131c_vpp(dst, a);
    len = av1_s73ph_c_00381438_ip(dst);
    if (len > 0 && dst[len - 1] != '\\') {
        av1_s73ph_c_00380ef8_vpp(dst, av1_s73ph_g_00428ed0);
    }
    av1_s73ph_c_00380ef8_vpp(dst, b);
}

/* 0x0027f130 (144B) */
void av1_s73ph_0027f130(void *self, f32 dt) {
    f32 step = dt * (1.0f / AV1_RD_F32(self, 0x2c4));
    s32 i = 0;
    s32 off = 0;
    while (i < AV1_RD_S32(self, 0x2b4)) {
        u8 *p;
        i++;
        p = AV1_OFF(AV1_RD_PTR32(self, 0x2ac), off);
        AV1_WR_F32(p, 0x10, AV1_RD_F32(p, 0x10) - step);
        p = AV1_OFF(AV1_RD_PTR32(self, 0x2ac), off);
        AV1_WR_F32(p, 0, AV1_RD_F32(p, 0) + AV1_RD_F32(p, 8) * dt);
        AV1_WR_F32(p, 4, AV1_RD_F32(p, 4) + AV1_RD_F32(p, 0xc) * dt);
        off += 0x18;
    }
}

/* 0x0022a950 (300B) */
s32 av1_s73ph_0022a950(void *self, const void *key) {
    s32 idx = av1_s73ph_c_0022c040_ip(self, key);
    u8 *vec;
    s32 rem;
    if (idx <= 0) {
        return 0;
    }
    if (AV1_RD_U32(self, 0xc) != 0U) {
#if defined(__mips__)
        void **slot = av1_s73ph_vec_at(*(Av1S73PhVec **)((u8 *)self + 8), idx);
        void *item = (slot != NULL) ? *slot : NULL;
#else
        void *item = av1_s73ph_vec_at_read(AV1_RD_PTR32(self, 8), idx);
#endif
        if (item != NULL) {
            av1_s73ph_c_0022ee80_vpi(item, 3);
        }
    }
    vec = AV1_RD_PTR32(self, 8);
#if defined(__mips__)
    if (idx < 0) {
        idx = ((Av1S73PhVec *)vec)->count - 1;
    } else if (idx >= ((Av1S73PhVec *)vec)->count) {
        return 0;
    }
#else
    if (idx < 0) {
        idx = AV1_RD_S32(vec, 4) - 1;
    } else if (idx >= AV1_RD_S32(vec, 4)) {
        return 0;
    }
#endif
    rem = AV1_RD_S32(vec, 4) - (idx + 1);
    if (rem > 0) {
        u8 *dst = AV1_OFF(AV1_RD_PTR32(vec, 0), idx * 4);
        av1_s73ph_c_00380d34_vppi(dst, AV1_OFF(dst, 4), rem * 4);
    }
    AV1_WR_S32(vec, 4, AV1_RD_S32(vec, 4) - 1);
    if (AV1_RD_U8(vec, 0x10) != 0U) {
        av1_s73ph_c_00380e38_vpii(AV1_OFF(AV1_RD_PTR32(vec, 0), AV1_RD_S32(vec, 4) * 4), 0, 4);
    }
    return 1;
}

/* 0x0022cf20 (196B) */
void *av1_s73ph_0022cf20(void *self, const char *name) {
    void *ctx;
    if (name == NULL) {
#if defined(__mips__)
        Av1S73PhVec *v = *(Av1S73PhVec **)((u8 *)self + 8);
        ctx = (v->count > 0) ? *v->data : NULL;
#else
        void *v = AV1_RD_PTR32(self, 8);
        ctx = (AV1_RD_S32(v, 4) > 0) ? av1_s73ph_ptr32_read(av1_s73ph_ptr32_read(v, 0), 0) : NULL;
#endif
    } else if (name[0] == '\0') {
        ctx = AV1_RD_PTR32(self, 0x10);
    } else {
        ctx = av1_s73ph_0022aa80(self, name);
    }
    if (ctx == NULL) {
        ctx = av1_s73ph_c_0022ec28_p3(av1_s73ph_c_0021d158_pi(0x34), name, 0);
        if (av1_s73ph_c_0022a7d8_ip2(self, ctx) == 0) {
            if (ctx != NULL) {
                av1_s73ph_c_0022ee80_vpi(ctx, 3);
            }
            return NULL;
        }
    }
    return ctx;
}

/* 0x0022ad28 (92B) */
void *av1_s73ph_0022ad28(void *self, const char *name, void *out) {
    void *ctx = av1_s73ph_0022cf20(self, name);
    if (ctx != NULL) {
        return av1_s73ph_c_0022efe8_p2(ctx, out);
    }
    return NULL;
}

/* 0x0022c288 (216B) */
void *av1_s73ph_0022c288(void *self, s32 a1, const char *name) {
    (void)a1;
    if (name[0] == '\0') {
#if defined(__mips__)
        Av1S73PhVec *v = *(Av1S73PhVec **)((u8 *)self + 8);
        void *gctx = (v->count > 0) ? *v->data : NULL;
#else
        void *v = AV1_RD_PTR32(self, 8);
        void *gctx = (AV1_RD_S32(v, 4) > 0) ? av1_s73ph_ptr32_read(av1_s73ph_ptr32_read(v, 0), 0) : NULL;
#endif
        if (AV1_RD_PTR32(self, 0x10) == gctx) {
            av1_s73ph_c_0022a6e0_vpp(self, av1_s73ph_g_004284a8);
        } else {
            av1_s73ph_c_0022a6e0_vpp(self, av1_s73ph_g_004284b8);
        }
        return (void *)1;
    } else {
        void *ctx = av1_s73ph_c_0022aae0_pp2(self, name);
        if (ctx != NULL) {
            av1_s73ph_c_0022a780_vppp(self, av1_s73ph_ro_0040e2e8, name);
        } else {
            av1_s73ph_c_0022a730_vppp(self, av1_s73ph_ro_0040e300, name);
        }
        return ctx;
    }
}

/* 0x0022cd78 (176B) */
const char *av1_s73ph_0022cd78(const char *s, const char *delims, char *dst, s32 max_len, char *out_delim) {
    const char *p = av1_s73ph_c_0022ce70_pp(s, delims);
    while (*p != '\0' && av1_s73ph_c_0022ce28_ipp((s32)*p, delims) == 0 && max_len > 0) {
        *dst++ = *p++;
        max_len--;
    }
    *dst = '\0';
    if (out_delim != NULL) {
        *out_delim = (char)av1_s73ph_c_0022ce28_ipp((s32)*p, delims);
    }
    return av1_s73ph_c_0022ce70_pp((av1_s73ph_c_0022ce28_ipp((s32)*p, delims) != 0) ? (p + 1) : p, delims);
}

/* 0x0022cfe8 (232B) */
s32 av1_s73ph_0022cfe8(void *a0, const char *src, char **dst) {
    (void)a0;
    if (*dst != NULL) {
        av1_s73ph_c_0021d348_vp(*dst);
    }
    *dst = NULL;
    if (src != NULL) {
        while (*src == ' ') {
            src++;
        }
        if (*src != '\0') {
            char *buf = (char *)av1_s73ph_c_0021d208_pi(av1_s73ph_c_00381438_ip(src) + 2);
            *dst = buf;
            if (buf == NULL) {
                return 0;
            }
            av1_s73ph_c_0038131c_vpp(buf, src);
            av1_s73ph_0022ceb0(*dst);
            if ((*dst)[av1_s73ph_c_00381438_ip(*dst) - 1] != '\\') {
                av1_s73ph_c_00380ef8_vpp(*dst, av1_s73ph_g_00428568);
            }
        }
    }
    return 1;
}

/* 0x0022d0d0 (220B) */
void av1_s73ph_0022d0d0(void *self, const char *name, char *dst) {
    if (av1_s73ph_0022d1b0(name) == 0 && AV1_RD_PTR32(self, 0x24) != NULL) {
        av1_s73ph_c_0038131c_vpp(dst, AV1_RD_PTR32(self, 0x24));
        av1_s73ph_c_00380ef8_vpp(dst, name);
    } else {
        av1_s73ph_c_0038131c_vpp(dst, name);
    }
    av1_s73ph_0022ceb0(dst);
    {
        s32 start = av1_s73ph_c_00381438_ip(dst) - 5;
        char *p = (start > 0) ? (dst + start) : dst;
        while (*p != '\0') {
            if (*p == '.') {
                return;
            }
            p++;
        }
        av1_s73ph_c_00380ef8_vpp(dst, av1_s73ph_g_00428570);
    }
}

/* 0x0022d480 (144B) */
void av1_s73ph_0022d480(void *self, const char *s) {
    if (s != NULL && s[0] != '\0') {
        char *p = (char *)av1_s73ph_c_0021d208_pi(av1_s73ph_c_00381438_ip(s) + 1);
        AV1_WR_PTR32(self, 0x44, p);
        av1_s73ph_c_0038131c_vpp(p, s);
    } else {
        void *p = av1_s73ph_c_0021d208_pi(5);
        AV1_WR_PTR32(self, 0x44, p);
#if defined(__mips__)
        *(Av1S73PhStr5 *)p = *(const Av1S73PhStr5 *)av1_s73ph_g_00428468;
#else
        if (p != NULL) { memcpy(p, av1_s73ph_g_00428468, 5); }
#endif
    }
}

/* 0x0022de50 (168B) */
s32 av1_s73ph_0022de50(void *self, const char *s) {
    s32 c;
    u8 *dst;
    if ((AV1_RD_U32(self, 0) & 1U) != 0U) {
        return 0;
    }
    c = (s32)s[0];
    dst = AV1_RD_PTR32(self, 0x40);
    c = (s32)(char)((AV1_RD_U8(av1_s73ph_g_0041e8a9, c) & 1U) != 0U ? (c + 32) : c);
    if (c == 't' || c == 'y' || c == '1' || av1_s73ph_c_00385298_ipp(s, av1_s73ph_g_00428580) == 0) {
        AV1_WR_U8(dst, 0, 1U);
    } else {
        AV1_WR_U8(dst, 0, 0U);
    }
    return 1;
}

/* 0x0022dfb0 (204B) */
s32 av1_s73ph_0022dfb0(void *self, const char *s) {
    u8 *dst;
    if ((AV1_RD_U32(self, 0) & 1U) != 0U) {
        return 0;
    }
    if (s == NULL || s[0] == '\0') {
        dst = AV1_RD_PTR32(self, 0x40);
        AV1_WR_U8(dst, 0, (u8)(AV1_RD_U8(dst, 0) ^ 1U));
    } else {
        s32 c = (s32)s[0];
        dst = AV1_RD_PTR32(self, 0x40);
        c = (s32)(char)((AV1_RD_U8(av1_s73ph_g_0041e8a9, c) & 1U) != 0U ? (c + 32) : c);
        if (c == 't' || c == 'y' || c == '1' || av1_s73ph_c_00385298_ipp(s, av1_s73ph_g_00428580) == 0) {
            AV1_WR_U8(dst, 0, 1U);
        } else {
            AV1_WR_U8(dst, 0, 0U);
        }
    }
    return 1;
}

/* 0x0022f2b0 (200B) */
s32 av1_s73ph_0022f2b0(void *self, const char *name) {
    s32 i;
#if defined(__mips__)
    s32 count = (*(Av1S73PhVec **)((u8 *)self + 0x28))->count;
    for (i = 0; i < count; i++) {
        u8 *item = (u8 *)*av1_s73ph_vec_at(*(Av1S73PhVec **)((u8 *)self + 0x28), i);
        const u8 *vt = AV1_RD_CPTR(item, 4);
        const char *nm = (const char *)AV1_VCALL_P0(vt, 0x14, AV1_OFF(item, AV1_RD_S16(vt, 0x10)));
        if (av1_s73ph_c_00385298_ipp(nm, name) == 0) {
            return i;
        }
    }
#else
    s32 count = AV1_RD_S32(AV1_RD_PTR32(self, 0x28), 4);
    for (i = 0; i < count; i++) {
        u8 *item = (u8 *)av1_s73ph_vec_at_read(AV1_RD_PTR32(self, 0x28), i);
        const u8 *vt = AV1_RD_CPTR(item, 4);
        const char *nm = (const char *)AV1_VCALL_P0(vt, 0x14, AV1_OFF(item, AV1_RD_S16(vt, 0x10)));
        if (av1_s73ph_c_00385298_ipp(nm, name) == 0) {
            return i;
        }
    }
#endif
    return -1;
}

/* 0x0023e830 (152B) */
void *av1_s73ph_0023e830(void *self, void *src_wrap) {
    void *src = AV1_RD_PTR32(src_wrap, 0);
    AV1_WR_U32(self, 0, 2U);
    if (src != NULL) {
        f32 x, y, z;
#if defined(__mips__)
        *(Av1S73PhVec12 *)((u8 *)self + 4) = *(const Av1S73PhVec12 *)src;
        *(Av1S73PhVec12 *)((u8 *)self + 0x10) = *(const Av1S73PhVec12 *)((const u8 *)src + 0xc);
#else
        memcpy(AV1_OFF(self, 4), src, 12);
        memcpy(AV1_OFF(self, 0x10), AV1_OFF(src, 0xc), 12);
#endif
        x = AV1_RD_F32(self, 0x10);
        y = AV1_RD_F32(self, 0x14);
        z = AV1_RD_F32(self, 0x18);
        AV1_WR_F32(self, 0x1c, av1_s73ph_sqrtf(x * x + y * y + z * z));
    }
    return self;
}

/* 0x002467b0 (204B) */
void av1_s73ph_002467b0(void *self) {
    u32 off;
    u32 i;
    off = AV1_RD_U32(self, 0x20);
    if (off != 0U) {
        u32 cnt;
        AV1_WR_PTR32(self, 0x20, AV1_OFF(self, (s32)off));
        cnt = AV1_RD_U32(self, 0x24);
        if (cnt != 0U) {
            u32 s = 0U;
            for (i = 0U; i < cnt; i++) {
                av1_s73ph_c_00246880_vp(AV1_OFF(AV1_RD_PTR32(self, 0x20), (s32)s));
                s += 0x5cU;
            }
        }
    }
    off = AV1_RD_U32(self, 0x10);
    if (off != 0U) {
        void *c = AV1_OFF(self, (s32)off);
        AV1_WR_PTR32(self, 0x10, c);
        av1_s73ph_002467b0(c);
    }
    off = AV1_RD_U32(self, 0x14);
    if (off != 0U) {
        void *c = AV1_OFF(self, (s32)off);
        AV1_WR_PTR32(self, 0x14, c);
        av1_s73ph_002467b0(c);
    }
    off = AV1_RD_U32(self, 0x18);
    if (off != 0U) {
        void *c = AV1_OFF(self, (s32)off);
        AV1_WR_PTR32(self, 0x18, c);
        av1_s73ph_002467b0(c);
    }
    off = AV1_RD_U32(self, 0x1c);
    if (off != 0U) {
        void *c = AV1_OFF(self, (s32)off);
        AV1_WR_PTR32(self, 0x1c, c);
        av1_s73ph_002467b0(c);
    }
}

/* 0x00245ee8 (220B) */
void *av1_s73ph_00245ee8(void *self, void *a1, const s32 *counts, void *base_ptr) {
    const s32 *pc = counts + 1;
    s32 i;
    u8 *cur = (u8 *)base_ptr;
    AV1_WR_PTR32(self, 0, a1);
    AV1_WR_S32(self, 0x104, 0);
    for (i = 0; i < 32; i++) {
        if (*pc != 0) {
            s32 k = AV1_RD_S32(self, 0x104);
            AV1_WR_PTR32(AV1_OFF(self, 8 + k * 8), 0, cur);
            AV1_WR_S32(AV1_OFF(self, 4 + AV1_RD_S32(self, 0x104) * 8), 0, 1 << i);
            av1_s73ph_002467b0(AV1_RD_PTR32(AV1_OFF(self, 8 + AV1_RD_S32(self, 0x104) * 8), 0));
            AV1_WR_S32(self, 0x104, AV1_RD_S32(self, 0x104) + 1);
            cur = AV1_OFF(cur, *pc);
        }
        pc++;
    }
    return self;
}

/* 0x00248bd0 (188B) */
void av1_s73ph_00248bd0(void *self, u32 a1, void *a2) {
    s32 i;
    u8 *p;
    AV1_WR_U32(self, 0, a1);
    AV1_WR_PTR32(self, 8, AV1_OFF(a2, 0x40));
    AV1_WR_PTR32(self, 4, a2);
    for (i = AV1_RD_S32(a2, 0x30) - 1; i >= 0; i--) {
    }
    p = AV1_RD_PTR32(self, 4);
    {
        u8 *arr = AV1_OFF(AV1_RD_PTR32(self, 8), AV1_RD_S32(p, 0x30) * 0x38);
        AV1_WR_PTR32(self, 0xc, arr);
        av1_s73ph_c_0024b350_vp3(arr, a2, 0x38);
    }
    p = AV1_OFF(self, 0x10);
    AV1_WR_PTR32(self, 0x10, NULL);
    AV1_WR_U32(p, 8, AV1_RD_U32(AV1_RD_PTR32(self, 4), 0x30));
    AV1_WR_PTR32(p, 4, AV1_RD_PTR32(self, 8));
    av1_s73ph_c_0024c1b0_vp3(AV1_OFF(self, 0x1c), AV1_RD_PTR32(self, 8), AV1_RD_S32(AV1_RD_PTR32(self, 4), 0x30));
}

/* 0x00249008 (224B) */
void av1_s73ph_00249008(void *a0, void *wrap) {
    u8 *obj = AV1_RD_PTR32(wrap, 4);
    (void)a0;
    if (obj != NULL) {
        u8 *owner = AV1_RD_PTR32(obj, 0);
        if (owner != NULL) {
            const u8 *vt = AV1_RD_CPTR(obj, 0x10);
            AV1_VCALL_V1(vt, 0xc, AV1_OFF(obj, AV1_RD_S16(vt, 8)), 2);
            if (AV1_RD_U32(obj, 0xc) == AV1_RD_U32(owner, 0xc)) {
                u32 idx = AV1_RD_U32(obj, 4);
                AV1_WR_U32(owner, 0x10, idx);
                if (idx == 0xffffffffU) {
                    AV1_WR_U32(owner, 0xc, 0U);
                } else {
                    u8 *next = AV1_OFF(AV1_RD_PTR32(owner, 0), (s32)idx);
                    u32 v = AV1_RD_U32(next, 0xc);
                    AV1_WR_U32(owner, 0xc, v);
                    AV1_WR_U32(next, 8, v);
                }
            } else {
                u32 off = AV1_RD_U32(obj, 8);
                u32 next_off = AV1_RD_U32(obj, 4);
                AV1_WR_U32(AV1_OFF(AV1_RD_PTR32(owner, 0), (s32)off), 4, next_off);
                if (next_off != 0xffffffffU) {
                    AV1_WR_U32(AV1_OFF(AV1_RD_PTR32(owner, 0), (s32)next_off), 8, AV1_RD_U32(obj, 8));
                }
            }
        } else {
            const u8 *vt = AV1_RD_CPTR(obj, 0x10);
            AV1_VCALL_V1(vt, 0xc, AV1_OFF(obj, AV1_RD_S16(vt, 8)), 3);
        }
    }
}

/* 0x002531c8 (188B) */
void av1_s73ph_002531c8(void) {
    u8 *p;
    u8 *g = av1_s73ph_g_004374b0;
#if !defined(__mips__)
    u32 steps = 0U;
#endif
    av1_s73ph_c_0025ab20_v0();
    av1_s73ph_c_002548c0_v0();
    av1_s73ph_0025beb8(g);
    av1_s73ph_c_0025bcf8_vp(g);
    p = AV1_RD_PTR32(g, 0xc4);
    while (p != NULL AV1_LOOP_GUARD(steps)) {
        if (AV1_RD_U8(p, 0x34) != 0U) {
            u32 i;
            for (i = 0U; i < AV1_RD_U32(p, 0x44); i++) {
                u8 *ent = AV1_OFF(AV1_RD_PTR32(p, 0x48), (s32)(i * 0x24U));
                if (AV1_RD_U32(ent, 0xc) != 0U) {
                    u32 vram = AV1_RD_U32(ent, 0);
                    if (vram < AV1_RD_U32(av1_s73ph_g_003e5700, 0x70)) {
                        AV1_WR_U32(av1_s73ph_g_003e5700, 0x70, vram);
                    }
                }
            }
        }
        p = AV1_RD_PTR32(p, 0);
#if !defined(__mips__)
        steps++;
#endif
    }
}

/* 0x00253438 (188B) */
void av1_s73ph_00253438(s32 verbose) {
    u32 tex = AV1_RD_U32(av1_s73ph_g_003e5700, 0x68);
    u32 dyn = AV1_RD_U32(av1_s73ph_g_003e5700, 0x70);
    if (tex >= dyn) {
        av1_s73ph_c_002174f0_vp(av1_s73ph_ro_0040f308);
        av1_s73ph_c_002174f0_vp(av1_s73ph_ro_0040f358, AV1_RD_U32(av1_s73ph_g_003e5700, 0x68), AV1_RD_U32(av1_s73ph_g_003e5700, 0x70), (s32)(AV1_RD_U32(av1_s73ph_g_003e5700, 0x68) - AV1_RD_U32(av1_s73ph_g_003e5700, 0x70)) << 8);
        av1_s73ph_c_002174f0_vp(av1_s73ph_ro_0040f308);
    } else if (verbose != 0) {
        av1_s73ph_c_002174f0_vp(av1_s73ph_ro_0040f3a0);
        av1_s73ph_c_002174f0_vp(av1_s73ph_ro_0040f3f0, AV1_RD_U32(av1_s73ph_g_003e5700, 0x68), AV1_RD_U32(av1_s73ph_g_003e5700, 0x70), (s32)(AV1_RD_U32(av1_s73ph_g_003e5700, 0x70) - AV1_RD_U32(av1_s73ph_g_003e5700, 0x68)) << 8);
        av1_s73ph_c_002174f0_vp(av1_s73ph_ro_0040f438);
    }
}

/* 0x002575a8 (220B) */
void av1_s73ph_002575a8(f32 a, f32 b, f32 c, f32 d, f32 e, f32 f) {
    f32 m[16];
    f32 ab = b - a;
    f32 dc = c - d;
    f32 fe = f - e;
    m[1] = 0.0f;
    m[2] = 0.0f;
    m[3] = 0.0f;
    m[4] = 0.0f;
    m[6] = 0.0f;
    m[7] = 0.0f;
    m[8] = 0.0f;
    m[9] = 0.0f;
    m[11] = 0.0f;
    m[15] = 1.0f;
    m[0] = 2.0f / ab;
    m[5] = 2.0f / dc;
    m[10] = -2.0f / fe;
    m[12] = -(b + a) / ab;
    m[13] = -(c + d) / dc;
    m[14] = -(f + e) / fe;
    av1_s73ph_c_00256f20_vp(m);
}

/* 0x002582c0 (212B) */
void av1_s73ph_002582c0(void *self, u32 flags) {
    u8 *p;
    AV1_WR_PTR32(self, 0x18, av1_s73ph_ro_0040f988);
    p = AV1_RD_PTR32(self, 0x14);
    if (p != NULL) {
        u32 i;
        if (AV1_RD_PTR32(p, 0x44) != NULL) {
            av1_s73ph_c_0021d098_vp(AV1_RD_PTR32(p, 0x44));
        }
        if (AV1_RD_PTR32(AV1_RD_PTR32(self, 0x14), 0x2c) != NULL) {
            av1_s73ph_c_0021d098_vp(AV1_RD_PTR32(AV1_RD_PTR32(self, 0x14), 0x2c));
        }
        for (i = 0U; i < AV1_RD_U32(AV1_RD_PTR32(self, 0x14), 0x20); i++) {
            s32 off = (s32)(i * 4U);
            u8 *base = AV1_RD_PTR32(self, 0x14);
            void *tex = AV1_RD_PTR32(AV1_OFF(base, off), 0x48);
            if (tex != NULL) {
                av1_s73ph_c_0021d098_vp(tex);
            }
        }
        av1_s73ph_c_0021d2b8_vp(AV1_RD_PTR32(self, 0x14));
    }
    if ((flags & 1U) != 0U) {
        av1_s73ph_c_0021d2b8_vp(self);
    }
}

/* 0x00258488 (196B) */
void av1_s73ph_00258488(void *self, void *target) {
    u32 i;
    for (i = 0U; i < AV1_RD_U32(AV1_RD_PTR32(self, 0x14), 0x18); i++) {
        u8 *p = AV1_RD_PTR32(self, 0x14);
        u8 *arr = AV1_RD_PTR32(p, 0x2c);
        if (AV1_RD_PTR32(AV1_OFF(arr, (s32)(i * 0x18U)), 0) == target) {
            av1_s73ph_c_00380d34_vppi(AV1_OFF(arr, (s32)(i * 0x18U)), AV1_OFF(arr, (s32)((i + 1U) * 0x18U)), (s32)((AV1_RD_U32(p, 0x1c) - i) * 0x18U));
            p = AV1_RD_PTR32(self, 0x14);
            AV1_WR_U32(p, 0x18, AV1_RD_U32(p, 0x18) - 1U);
        }
    }
}

/* 0x0025beb8 (200B) */
void av1_s73ph_0025beb8(void *self) {
    u8 buf[256];
    s32 i;
    u16 id;
    av1_s73ph_c_002174f0_vp(av1_s73ph_ro_0040f678, AV1_RD_U32(av1_s73ph_g_003e5700, 0x68));
    av1_s73ph_c_00380e38_vpii(buf, 0xff, 0x100);
    for (i = 252; i >= 0; i -= 4) {
        buf[i + 3] = 0x80U;
    }
    av1_s73ph_c_0038b6e0_vi(0);
    id = av1_s73ph_0025ab70();
    AV1_WR_U16(self, 4, id);
    av1_s73ph_c_0025c428_v8(id, 0, AV1_RD_S32(av1_s73ph_g_003e5700, 0x68), 8, 8, buf, 0);
    {
        s32 next = AV1_RD_S32(av1_s73ph_g_003e5700, 0x68) + 1;
        AV1_WR_S32(av1_s73ph_g_003e5700, 100, next);
        AV1_WR_S32(av1_s73ph_g_003e5700, 0x68, next);
    }
}

/* 0x0025d6f0 (232B) */
void *av1_s73ph_0025d6f0(void *self) {
    s32 i;
    for (i = 7; i != -1; i--) {}
    for (i = 7; i != -1; i--) {}
    for (i = 7; i != -1; i--) {}
    for (i = 3; i != -1; i--) {}
    for (i = 1; i != -1; i--) {
        s32 j;
        for (j = 6; j != -1; j--) {}
    }
    return self;
}

/* 0x0025dd78 (176B) */
s32 av1_s73ph_0025dd78(void *a0, void *a1) {
    char name[256];
    char path[256];
    s32 i;
    for (i = 0; i < 16; i++) {
        av1_s73ph_c_003821d0_vppp(name, av1_s73ph_g_00428c50, i);
        av1_s73ph_c_0025f798_vp3(a0, a1, path);
        if (av1_s73ph_c_0022ad68_ipp(av1_s73ph_g_004283ac, path) != 0) {
            av1_s73ph_c_0025dc70_vp3(a0, a1, name);
        }
    }
    return 1;
}

/* 0x0025dee0 (160B) */
void av1_s73ph_0025dee0(void *self, void *target) {
    u8 *head;
    u8 *cur;
    u8 *list;
    if (target == NULL) {
        return;
    }
    head = AV1_RD_PTR32(self, 0x14);
    cur = head;
    while (cur != NULL) {
        if (AV1_RD_PTR32(cur, 0) == target) {
            list = AV1_OFF(self, 0x14);
            if (head == cur) {
                AV1_WR_PTR32(self, 0x14, AV1_RD_PTR32(cur, 0x10));
            } else {
                AV1_WR_PTR32(AV1_RD_PTR32(cur, 0xc), 0x10, AV1_RD_PTR32(cur, 0x10));
            }
            if (AV1_RD_PTR32(list, 4) == cur) {
                AV1_WR_PTR32(list, 4, AV1_RD_PTR32(cur, 0xc));
            } else {
                AV1_WR_PTR32(AV1_RD_PTR32(cur, 0x10), 0xc, AV1_RD_PTR32(cur, 0xc));
            }
            AV1_WR_PTR32(cur, 0xc, NULL);
            AV1_WR_PTR32(cur, 0x10, NULL);
            AV1_WR_S32(list, 0xc, AV1_RD_S32(list, 0xc) - 1);
            av1_s73ph_c_0021d2b8_vp(cur);
            return;
        }
        cur = AV1_RD_PTR32(cur, 0x10);
    }
}

/* 0x0025de30 (176B) */
void av1_s73ph_0025de30(void *self, void *target, f32 a, f32 b) {
    u8 *node;
    u8 *list;
    if (target == NULL) {
        return;
    }
    av1_s73ph_0025dee0(self, target);
    node = (u8 *)av1_s73ph_c_0021d158_pi(0x14);
    if (node == NULL) {
        return;
    }
    AV1_WR_PTR32(node, 0, target);
    AV1_WR_F32(node, 4, a);
    AV1_WR_F32(node, 8, b);
    list = AV1_OFF(self, 0x14);
    if (AV1_RD_PTR32(self, 0x14) == NULL) {
        AV1_WR_PTR32(list, 4, node);
        AV1_WR_PTR32(self, 0x14, node);
        AV1_WR_PTR32(node, 0xc, NULL);
        AV1_WR_PTR32(node, 0x10, NULL);
    } else {
        AV1_WR_PTR32(node, 0x10, NULL);
        AV1_WR_PTR32(node, 0xc, AV1_RD_PTR32(list, 4));
        AV1_WR_PTR32(AV1_RD_PTR32(list, 4), 0x10, node);
        AV1_WR_PTR32(list, 4, node);
    }
    AV1_WR_S32(list, 0xc, AV1_RD_S32(list, 0xc) + 1);
}

/* 0x0025e228 (204B) */
s32 av1_s73ph_0025e228(void *self, void *ray, void *out_hit) {
    u8 hit[48];
    u8 *cur;
#if !defined(__mips__)
    u32 steps = 0U;
#endif
    av1_s73ph_c_00220980_vi(0xf);
    AV1_WR_PTR32(out_hit, 0x20, NULL);
    AV1_WR_F32(out_hit, 0x24, 100000.0f);
    for (cur = AV1_RD_PTR32(self, 4); cur != NULL AV1_LOOP_GUARD(steps); cur = AV1_RD_PTR32(cur, 0x3d4)) {
        const u8 *vt = AV1_RD_CPTR(cur, 0);
        if (AV1_VCALL_I2(vt, 0x44, AV1_OFF(cur, AV1_RD_S16(vt, 0x40)), ray, hit) != 0) {
            if (AV1_RD_F32(hit, 0x24) < AV1_RD_F32(out_hit, 0x24)) {
#if defined(__mips__)
                *(Av1S73PhHit48 *)out_hit = *(const Av1S73PhHit48 *)hit;
#else
                memcpy(out_hit, hit, 48);
#endif
            }
        }
#if !defined(__mips__)
        steps++;
#endif
    }
    av1_s73ph_c_00220ae0_vi(0xf);
    return AV1_RD_PTR32(out_hit, 0x20) != NULL;
}

/* 0x0025f990 (204B) */
s32 av1_s73ph_0025f990(s32 a0, const char *s) {
    (void)a0;
    if (av1_s73ph_c_00385298_ipp(s, av1_s73ph_g_00428f18) == 0) {
        return 2;
    }
    if (av1_s73ph_c_00385298_ipp(s, av1_s73ph_g_00428c28) == 0) {
        return 3;
    }
    if (av1_s73ph_c_00385298_ipp(s, av1_s73ph_g_00428c38) == 0) {
        return 1;
    }
    if (av1_s73ph_c_00385298_ipp(s, av1_s73ph_g_00428f20) == 0) {
        return 5;
    }
    if (av1_s73ph_c_00385298_ipp(s, av1_s73ph_g_00428f30) != 0) {
        return (av1_s73ph_c_00385298_ipp(s, av1_s73ph_g_00428f40) != 0) ? -1 : 6;
    }
    return 4;
}

/* 0x0025faf8 (228B) */
s32 av1_s73ph_0025faf8(s32 a0, const char *s) {
    (void)a0;
    if (av1_s73ph_c_00385298_ipp(s, av1_s73ph_g_00428f78) == 0) {
        return 1;
    }
    if (av1_s73ph_c_00385298_ipp(s, av1_s73ph_g_00428f88) == 0) {
        return 2;
    }
    if (av1_s73ph_c_00385298_ipp(s, av1_s73ph_g_00428f98) == 0) {
        return 3;
    }
    if (av1_s73ph_c_00385298_ipp(s, av1_s73ph_g_00428fa0) == 0) {
        return 4;
    }
    if (av1_s73ph_c_00385298_ipp(s, av1_s73ph_g_00428fb0) == 0) {
        return 5;
    }
    if (av1_s73ph_c_00385298_ipp(s, av1_s73ph_g_00428fc0) != 0) {
        return (av1_s73ph_c_00385298_ipp(s, av1_s73ph_g_00428fd0) == 0) ? 7 : 0;
    }
    return 6;
}

/* 0x00262738 (224B) */
void av1_s73ph_00262738(f32 a0, f32 a1, f32 a2, f32 a3, void *self, s32 m1, s32 m2) {
    u8 *p;
    if (a0 == 0.0f || a1 == 0.0f) {
        m1 = 0;
    }
    p = AV1_OFF(self, 0xe4);
    AV1_WR_F32(p, 8, a1);
    AV1_WR_S32(p, 0, m1);
    AV1_WR_F32(p, 4, a0);
    if ((u32)(m1 - 4) < 2U) {
        av1_s73ph_c_00268f78_vpi(AV1_OFF(p, 0xc), 0x80);
    }
    if (a2 == 0.0f || a3 == 0.0f) {
        m2 = 0;
    }
    p = AV1_OFF(self, 0xf8);
    AV1_WR_F32(p, 8, a3);
    AV1_WR_S32(p, 0, m2);
    AV1_WR_F32(p, 4, a2);
    if ((u32)(m2 - 4) < 2U) {
        av1_s73ph_c_00268f78_vpi(AV1_OFF(p, 0xc), 0x80);
    }
}

/* 0x00267080 (164B) */
void av1_s73ph_00267080(void *self) {
    u32 i;
#if defined(__mips__)
    u32 count = (u32)(*(Av1S73PhVec **)((u8 *)self + 4))->count;
    for (i = 0U; i < count; i++) {
        u8 *item = (u8 *)*av1_s73ph_vec_at(*(Av1S73PhVec **)((u8 *)self + 4), (s32)i);
        const u8 *vt = AV1_RD_CPTR(item, 0);
        AV1_VCALL_V0(vt, 0x14, AV1_OFF(item, AV1_RD_S16(vt, 0x10)));
    }
#else
    u32 count = AV1_RD_U32(AV1_RD_PTR32(self, 4), 4);
    for (i = 0U; i < count; i++) {
        u8 *item = (u8 *)av1_s73ph_vec_at_read(AV1_RD_PTR32(self, 4), (s32)i);
        const u8 *vt = AV1_RD_CPTR(item, 0);
        AV1_VCALL_V0(vt, 0x14, AV1_OFF(item, AV1_RD_S16(vt, 0x10)));
    }
#endif
}

/* 0x00267128 (164B) */
void av1_s73ph_00267128(void *self) {
    u32 i;
#if defined(__mips__)
    u32 count = (u32)(*(Av1S73PhVec **)((u8 *)self + 4))->count;
    for (i = 0U; i < count; i++) {
        u8 *item = (u8 *)*av1_s73ph_vec_at(*(Av1S73PhVec **)((u8 *)self + 4), (s32)i);
        const u8 *vt = AV1_RD_CPTR(item, 0);
        AV1_VCALL_V0(vt, 0x1c, AV1_OFF(item, AV1_RD_S16(vt, 0x18)));
    }
#else
    u32 count = AV1_RD_U32(AV1_RD_PTR32(self, 4), 4);
    for (i = 0U; i < count; i++) {
        u8 *item = (u8 *)av1_s73ph_vec_at_read(AV1_RD_PTR32(self, 4), (s32)i);
        const u8 *vt = AV1_RD_CPTR(item, 0);
        AV1_VCALL_V0(vt, 0x1c, AV1_OFF(item, AV1_RD_S16(vt, 0x18)));
    }
#endif
}

/* 0x00267428 (152B) */
s32 av1_s73ph_00267428(void *self, const char *key, s32 idx) {
    char buf[80];
    u32 val;
    if (av1_s73ph_c_00385298_ipp(key, av1_s73ph_g_00428ff8) == 0) {
        if (av1_s73ph_c_002c6b10_ip3(AV1_RD_PTR32(self, 0), buf, 0x50) > 0) {
            if (av1_s73ph_c_00382258_ipp3(buf, av1_s73ph_g_00429008, &val) == 1) {
                AV1_WR_U16(AV1_RD_PTR32(self, 0x2c), idx * 2, (u16)val);
                return 1;
            }
        }
    }
    return 0;
}

/* 0x00267820 (148B) */
s32 av1_s73ph_00267820(void *self, const char *name) {
    char buf[112];
    s32 i = 0;
#if defined(__mips__)
    *(Av1S73PhStr8 *)buf = *(const Av1S73PhStr8 *)av1_s73ph_g_00429020;
#else
    memcpy(buf, av1_s73ph_g_00429020, 8);
#endif
    av1_s73ph_c_00380ef8_vpp(buf, name);
    while (buf[i] != '\0') {
        if (buf[i] == '.') {
            buf[i] = '\0';
            break;
        }
        i++;
    }
    av1_s73ph_c_00380ef8_vpp(buf, av1_s73ph_g_00429028);
    av1_s73ph_c_002c6828_vp2(AV1_RD_PTR32(self, 0), buf);
    return 1;
}

/* 0x00267a30 (188B) */
void av1_s73ph_00267a30(void *self) {
    u8 *p;
#if !defined(__mips__)
    u32 steps = 0U;
#endif
    while ((p = AV1_RD_PTR32(self, 0x10)) != NULL AV1_LOOP_GUARD(steps)) {
        av1_s73ph_c_00268098_vpp(self, p);
#if !defined(__mips__)
        steps++;
#endif
    }
#if !defined(__mips__)
    steps = 0U;
#endif
    while ((p = AV1_RD_PTR32(self, 0)) != NULL AV1_LOOP_GUARD(steps)) {
        if (AV1_RD_PTR32(self, 0) == p) {
            AV1_WR_PTR32(self, 0, AV1_RD_PTR32(p, 0xc));
        } else {
            AV1_WR_PTR32(AV1_RD_PTR32(p, 8), 0xc, AV1_RD_PTR32(p, 0xc));
        }
        if (AV1_RD_PTR32(self, 4) == p) {
            AV1_WR_PTR32(self, 4, AV1_RD_PTR32(p, 8));
        } else {
            AV1_WR_PTR32(AV1_RD_PTR32(p, 0xc), 8, AV1_RD_PTR32(p, 8));
        }
        AV1_WR_PTR32(p, 8, NULL);
        AV1_WR_PTR32(p, 0xc, NULL);
        AV1_WR_S32(self, 0xc, AV1_RD_S32(self, 0xc) - 1);
        av1_s73ph_c_0021d098_vp(p);
#if !defined(__mips__)
        steps++;
#endif
    }
}

/* 0x00267ba8 (188B) */
void *av1_s73ph_00267ba8(void *self, void *a1, void *a2) {
    void *found = av1_s73ph_c_002c4608_p3(a1, a2, 0);
    u8 *node;
    if (found == NULL) {
        return NULL;
    }
    node = (u8 *)av1_s73ph_c_0021ca78_piii(0x10U, 0x10U, 0U);
    if (node == NULL) {
        return NULL;
    }
#if defined(__mips__)
    *(Av1S73PhStr8 *)node = *(const Av1S73PhStr8 *)found;
#else
    memcpy(node, found, 8);
#endif
    if (AV1_RD_PTR32(self, 0) == NULL) {
        AV1_WR_PTR32(self, 4, node);
        AV1_WR_PTR32(self, 0, node);
        AV1_WR_PTR32(node, 0xc, NULL);
        AV1_WR_PTR32(node, 8, NULL);
    } else {
        AV1_WR_PTR32(node, 0xc, NULL);
        AV1_WR_PTR32(node, 8, AV1_RD_PTR32(self, 4));
        AV1_WR_PTR32(AV1_RD_PTR32(self, 4), 0xc, node);
        AV1_WR_PTR32(self, 4, node);
    }
    AV1_WR_S32(self, 0xc, AV1_RD_S32(self, 0xc) + 1);
    return node;
}

/* 0x0026a060 (172B) */
void av1_s73ph_0026a060(void *self, void *node) {
    u8 *list;
    if (node == NULL) {
        return;
    }
    av1_s73ph_c_002ae948_vpi(node, 0);
    av1_s73ph_c_00285580_vp(node);
    list = AV1_OFF(self, 0x34);
    if (AV1_RD_PTR32(self, 0x34) == node) {
        AV1_WR_PTR32(self, 0x34, AV1_RD_PTR32(node, 0xf8));
    } else {
        AV1_WR_PTR32(AV1_RD_PTR32(node, 0xf4), 0xf8, AV1_RD_PTR32(node, 0xf8));
    }
    if (AV1_RD_PTR32(list, 4) == node) {
        AV1_WR_PTR32(list, 4, AV1_RD_PTR32(node, 0xf4));
    } else {
        AV1_WR_PTR32(AV1_RD_PTR32(node, 0xf8), 0xf4, AV1_RD_PTR32(node, 0xf4));
    }
    AV1_WR_PTR32(node, 0xf4, NULL);
    AV1_WR_PTR32(node, 0xf8, NULL);
    AV1_WR_S32(list, 0xc, AV1_RD_S32(list, 0xc) - 1);
    AV1_WR_PTR32(node, 0, AV1_RD_PTR32(self, 0x44));
    AV1_WR_PTR32(self, 0x44, node);
}

/* 0x0026ab68 (168B) */
void *av1_s73ph_0026ab68(void *self, void *a1, void *a2) {
    u8 *node = (u8 *)av1_s73ph_c_00269100_p2(av1_s73ph_c_0021d158_pi(0x5c), self);
    u8 *list;
    if (node == NULL) {
        return NULL;
    }
    list = AV1_OFF(self, 0x14);
    if (AV1_RD_PTR32(self, 0x14) == NULL) {
        AV1_WR_PTR32(list, 4, node);
        AV1_WR_PTR32(self, 0x14, node);
        AV1_WR_PTR32(node, 0x58, NULL);
        AV1_WR_PTR32(node, 0x54, NULL);
    } else {
        AV1_WR_PTR32(node, 0x58, NULL);
        AV1_WR_PTR32(node, 0x54, AV1_RD_PTR32(list, 4));
        AV1_WR_PTR32(AV1_RD_PTR32(list, 4), 0x58, node);
        AV1_WR_PTR32(list, 4, node);
    }
    AV1_WR_S32(list, 0xc, AV1_RD_S32(list, 0xc) + 1);
    AV1_WR_PTR32(node, 0x10, a1);
    AV1_WR_PTR32(node, 0x2c, a2);
    return node;
}

/* 0x0026c948 (176B) */
void *av1_s73ph_0026c948(void *self) {
    s32 i;
    u8 *p;
    AV1_WR_U32(self, 4, 0U);
    AV1_WR_U32(self, 0, 0U);
    AV1_WR_U8(self, 8, 0U);
    AV1_WR_U32(self, 0xc, 0U);
    for (i = 7; i != -1; i--) {}
    p = AV1_OFF(self, 0x2a4);
    AV1_WR_U32(p, 4, 0U);
    AV1_WR_U32(self, 0x2a4, 0U);
    AV1_WR_U32(p, 0xc, 0U);
    AV1_WR_U8(p, 8, 0U);
    p = AV1_OFF(self, 0x2c0);
    AV1_WR_U32(p, 4, 0U);
    AV1_WR_U32(self, 0x2c0, 0U);
    AV1_WR_U32(p, 0xc, 0U);
    AV1_WR_U8(p, 8, 0U);
    AV1_WR_U32(self, 0x10, 0U);
    AV1_WR_U32(self, 0x2a0, 0U);
    av1_s73ph_c_0026d020_vpf3(self, 15.0f, 10.0f, 2.0f);
    return self;
}

/* 0x0026d3d0 (168B) */
void av1_s73ph_0026d3d0(void *self, void *node) {
    u8 *list;
    av1_s73ph_0026d258(self, (u8 *)AV1_RD_PTR32(node, 0x64), AV1_RD_S32(node, 0x68));
    av1_s73ph_c_0026d198_vp3(self, AV1_RD_PTR32(node, 0x64), AV1_RD_S32(node, 0x68));
    list = AV1_OFF(self, 0x2a4);
    if (AV1_RD_PTR32(self, 0x2a4) == node) {
        AV1_WR_PTR32(self, 0x2a4, AV1_RD_PTR32(node, 0x74));
    } else {
        AV1_WR_PTR32(AV1_RD_PTR32(node, 0x70), 0x74, AV1_RD_PTR32(node, 0x74));
    }
    if (AV1_RD_PTR32(list, 4) == node) {
        AV1_WR_PTR32(list, 4, AV1_RD_PTR32(node, 0x70));
    } else {
        AV1_WR_PTR32(AV1_RD_PTR32(node, 0x74), 0x70, AV1_RD_PTR32(node, 0x70));
    }
    AV1_WR_PTR32(node, 0x70, NULL);
    AV1_WR_PTR32(node, 0x74, NULL);
    AV1_WR_S32(list, 0xc, AV1_RD_S32(list, 0xc) - 1);
    av1_s73ph_c_0021d2b8_vp(node);
}

/* Wave 5 clean functions */

/* 0x0022fd10 (36B) */
f32 av1_s73ph_0022fd10(s32 a0, f32 f) {
    f32 x = 0.0f;
#if defined(__mips__)
    union { s32 i; f32 f; } u;
    u.i = a0;
    x = u.f;
#else
    memcpy(&x, &a0, sizeof(x));
#endif
    return 1.0f / (f * x);
}

/* 0x00210088 (72B) */
void av1_s73ph_00210088(void *self) {
    AV1_WR_F32(self, 0x3c, 1.0f / AV1_RD_F32(self, 0x38));
    AV1_WR_F32(self, 0x44, 1.0f / AV1_RD_F32(self, 0x40));
    AV1_WR_F32(self, 0x34, AV1_RD_F32(self, 0x30) * av1_s73ph_g_0042b844);
}

/* 0x0026fd00 (76B) */
void av1_s73ph_0026fd00(void *self) {
    void *p30 = AV1_RD_PTR32(self, 0x30);
    AV1_WR_U32(self, 0x28, 0U);
    AV1_WR_U8(self, 0xaf, 0U);
    AV1_WR_U8(self, 0xab, 0U);
    AV1_WR_U8(self, 0xa7, 0U);
    AV1_WR_U8(self, 0xa3, 0U);
    av1_s73ph_c_002b28c0_v7(p30, 0x44, 0x8000, 0x123, 0, 0, AV1_OFF(self, 0xa0));
}

/* 0x0022ad68 (92B) */
void av1_s73ph_0022ad68(void *self, const char *s) {
    char buf[512];
    if (av1_s73ph_g_004285bc != 0U) {
        av1_s73ph_c_0022f660_vp(s);
    } else {
        const char *arg = (s[0] != '\0') ? s : (const char *)AV1_RD_PTR32(self, 0x10);
        av1_s73ph_0022d0d0(self, arg, buf);
        av1_s73ph_c_00286768_vp(buf);
    }
}

/* 0x00229c58 (100B) */
void av1_s73ph_00229c58(void *self, void *a1) {
    u8 *obj = AV1_RD_PTR32(self, 0x10);
    const u8 *vt = AV1_RD_CPTR(obj, 0x30);
#if defined(__mips__)
    Av1S73PhU128 tmp = AV1_VCALL_U128(vt, 0x5c, AV1_OFF(obj, AV1_RD_S16(vt, 0x58)));
    av1_s73ph_c_002269d0_vp4(AV1_OFF(self, 0x20), &tmp, (void *)0x700023d0U, a1);
#else
    u8 tmp[16];
    void *res = AV1_VCALL_P0(vt, 0x5c, AV1_OFF(obj, AV1_RD_S16(vt, 0x58)));
    memset(tmp, 0, sizeof(tmp));
    if (res != NULL) { memcpy(tmp, res, sizeof(tmp)); }
    av1_s73ph_c_002269d0_vp4(AV1_OFF(self, 0x20), tmp, av1_s73ph_host_spr + 0x23d0, a1);
#endif
}

/* 0x00226b80 (132B) */
void *av1_s73ph_00226b80(void *self, void *target) {
    u8 *head = AV1_RD_PTR32(self, 0x10);
    u8 *cur = head;
#if !defined(__mips__)
    u32 steps = 0U;
#endif
    if (head != NULL) {
        do {
            const u8 *vt = AV1_RD_CPTR(cur, 0xc);
            if (AV1_VCALL_P0(vt, 0x2c, AV1_OFF(cur, AV1_RD_S16(vt, 0x28))) == target) {
                return cur;
            }
            cur = AV1_RD_PTR32(cur, 4);
            if (cur == AV1_RD_PTR32(self, 0x10)) {
                return NULL;
            }
#if !defined(__mips__)
            steps++;
#endif
        } while (cur != NULL AV1_LOOP_GUARD(steps));
    }
    return NULL;
}

#if defined(__mips__)
static __inline__ Av1S73PhBBox16 av1_s73ph_make_bbox(const void *p) {
    Av1S73PhBBox16 b;
    b.x0 = AV1_RD_F32(p, 4);
    b.y0 = AV1_RD_F32(p, 0xc);
    b.x1 = AV1_RD_F32(p, 0x10);
    b.y1 = AV1_RD_F32(p, 0x18);
    return b;
}
#endif

/* 0x00233c48 (132B) */
void av1_s73ph_00233c48(void *out, void **pp) {
#if defined(__mips__)
    void *p = *pp;
    if (p != NULL) {
        *(Av1S73PhBBox16 *)out = av1_s73ph_make_bbox(p);
    } else {
        AV1_WR_F32(out, 4, -10000.0f);
        AV1_WR_F32(out, 0xc, 10000.0f);
        AV1_WR_F32(out, 0, -10000.0f);
        AV1_WR_F32(out, 8, 10000.0f);
    }
#else
    void *p = (pp != NULL) ? *pp : NULL;
    if (p != NULL) {
        AV1_WR_F32(out, 0, AV1_RD_F32(p, 4));
        AV1_WR_F32(out, 4, AV1_RD_F32(p, 0xc));
        AV1_WR_F32(out, 8, AV1_RD_F32(p, 0x10));
        AV1_WR_F32(out, 0xc, AV1_RD_F32(p, 0x18));
    } else {
        AV1_WR_F32(out, 0, -10000.0f);
        AV1_WR_F32(out, 4, -10000.0f);
        AV1_WR_F32(out, 8, 10000.0f);
        AV1_WR_F32(out, 0xc, 10000.0f);
    }
#endif
}

/* 0x00249fb0 (168B) */
void av1_s73ph_00249fb0(void *a0, void *owner) {
    u8 *cur = AV1_RD_PTR32(owner, 0x28);
#if !defined(__mips__)
    u32 steps = 0U;
#endif
    (void)a0;
    while (cur != NULL AV1_LOOP_GUARD(steps)) {
        u8 *sub = AV1_RD_PTR32(cur, 0x28);
        switch (AV1_RD_S32(sub, 0x20)) {
            case 0: av1_s73ph_c_0023e240_vp(sub); break;
            case 2: av1_s73ph_c_00245cc0_vp(sub); break;
            case 5: av1_s73ph_c_002324b8_vp(sub); break;
            default: break;
        }
        cur = AV1_RD_PTR32(cur, 0x34);
#if !defined(__mips__)
        steps++;
#endif
    }
}

/* 0x00273798 (168B) */
void *av1_s73ph_00273798(void *self, u32 a1, const char *name, f32 rate) {
    u8 *sub = AV1_OFF(self, 0x40);
    char *p;
    void *h;
    AV1_WR_U32(self, 0, a1);
    AV1_WR_U32(sub, 4, 0U);
    AV1_WR_U32(self, 0x40, 0U);
    AV1_WR_U32(sub, 0xc, 0U);
    AV1_WR_U8(sub, 8, 1U);
    p = (char *)av1_s73ph_c_0021d208_pi(av1_s73ph_c_00381438_ip(name) + 1);
    AV1_WR_PTR32(self, 4, p);
    av1_s73ph_c_0038131c_vpp(p, name);
    h = av1_s73ph_c_0028c110_pii(name, 0, 0);
    AV1_WR_PTR32(self, 8, h);
    av1_s73ph_00273b00(self, h, rate);
    AV1_WR_U8(sub, 8, 0U);
    return self;
}

/* 0x002735f0 (172B) */
void av1_s73ph_002735f0(s32 count, f32 val) {
    f32 step = 1.0f / 15.0f;
    f32 c = (f32)count;
    s32 i;
    s16 *p;
    av1_s73ph_g_0042d2c0 = val;
    av1_s73ph_g_0042d2bc = 1.0f / (val * step);
    for (i = 0; i < 16; i++) {
        av1_s73ph_g_0045f590[i] = (f32)i * step * c;
    }
    p = &av1_s73ph_g_0045f5d0[31];
    for (i = 31; i >= 0; i--) {
        *p-- = (s16)i;
    }
}

/* 0x0022c040 (176B) */
s32 av1_s73ph_0022c040(void *self, const char *key) {
    s32 i = 0;
    u8 *v = AV1_RD_PTR32(self, 8);
    if (AV1_RD_S32(v, 4) > 0) {
        do {
#if defined(__mips__)
            void *item = *av1_s73ph_vec_at(*(Av1S73PhVec **)((u8 *)self + 8), i);
#else
            void *item = av1_s73ph_vec_at_read(AV1_RD_PTR32(self, 8), i);
#endif
            if (av1_s73ph_c_00385298_ipp(key, item) == 0) {
                return i;
            }
            i++;
            v = AV1_RD_PTR32(self, 8);
        } while (i < AV1_RD_S32(v, 4));
    }
    return -1;
}

/* 0x002752e8 (180B) */
void av1_s73ph_002752e8(void *a0, const void *src, void *dst) {
    u32 flags;
    (void)a0;
    av1_s73ph_c_00380e38_vpii(dst, 0, 0x40);
    if (AV1_RD_U8(src, 0) != 0U) {
        AV1_WR_U32(dst, 0, AV1_RD_U32(dst, 0) | 1U);
    }
    flags = AV1_RD_U32(dst, 0);
    if (AV1_RD_U8(src, 1) != 0U) {
        flags |= 4U;
    } else {
        flags |= 2U;
    }
    AV1_WR_U32(dst, 0, flags);
    AV1_WR_U64(dst, 4, AV1_RD_U64(src, 4));
    AV1_WR_U32(dst, 0xc, AV1_RD_U32(src, 0xc));
    AV1_WR_F32(dst, 0x10, AV1_RD_F32(src, 0x1c));
    AV1_WR_F32(dst, 0x14, AV1_RD_F32(src, 0x20));
    AV1_WR_F32(dst, 0x18, AV1_RD_F32(src, 0x10));
    AV1_WR_F32(dst, 0x1c, AV1_RD_F32(src, 0x14));
    AV1_WR_F32(dst, 0x20, AV1_RD_F32(src, 0x18));
}

/* 0x0024be98 (184B) */
void av1_s73ph_0024be98(void *self, void *a1) {
    u8 *f14;
    s32 n;
    s32 i;
    if (av1_s73ph_c_0024b828_ip2(self, a1) == 0) {
        return;
    }
    if (av1_s73ph_0024bba0(self) == 0) {
        return;
    }
    f14 = AV1_RD_PTR32(self, 0x14);
    n = AV1_RD_S32(f14, 0x24);
    for (i = 0; i < n; i++) {
        u8 *arr14 = AV1_RD_PTR32(AV1_RD_PTR32(self, 0x14), 0x2c);
        u8 *arr10 = AV1_RD_PTR32(AV1_RD_PTR32(self, 0x10), 0x2c);
        u8 *idx = AV1_OFF(arr14, i * 8);
        u8 *p0 = AV1_OFF(arr10, AV1_RD_S32(idx, 0) * 0x20);
        u8 *p1 = AV1_OFF(arr10, AV1_RD_S32(idx, 4) * 0x20);
#if defined(__mips__)
        av1_s73ph_c_002855b0_v3(*(const Av1S73PhU128 *)p0, *(const Av1S73PhU128 *)p1, a1);
#else
        av1_s73ph_c_002855b0_v3(p0, p1, a1);
#endif
    }
}

/* 0x00267af0 (184B) */
void av1_s73ph_00267af0(void *self, void *a1) {
    u8 *cur = AV1_RD_PTR32(self, 0x10);
    f32 out = 0.0f;
#if !defined(__mips__)
    u32 steps = 0U;
#endif
    while (cur != NULL AV1_LOOP_GUARD(steps)) {
        s32 flag = 0;
        if (av1_s73ph_c_00267d70_ipp(self, cur) != 0) {
            flag = 1;
        } else if (av1_s73ph_c_00268218_ip4(self, a1, cur, &out) == 0) {
            flag = 1;
        }
        if (flag != 0) {
            av1_s73ph_c_002681f8_vp(cur);
        } else {
            av1_s73ph_c_00268208_vp(cur);
            AV1_VCALL_V1F(cur, 0x184, cur, out);
        }
        cur = AV1_RD_PTR32(cur, 0x18c);
#if !defined(__mips__)
        steps++;
#endif
    }
}

/* 0x0026df90 (184B) */
void av1_s73ph_0026df90(void *self, void *node) {
    u8 *list;
    if (node == NULL) {
        return;
    }
    list = AV1_OFF(self, 0x2c0);
    if (AV1_RD_PTR32(self, 0x2c0) == node) {
        AV1_WR_PTR32(self, 0x2c0, AV1_RD_PTR32(node, 0x28));
    } else {
        AV1_WR_PTR32(AV1_RD_PTR32(node, 0x24), 0x28, AV1_RD_PTR32(node, 0x28));
    }
    if (AV1_RD_PTR32(list, 4) == node) {
        AV1_WR_PTR32(list, 4, AV1_RD_PTR32(node, 0x24));
    } else {
        AV1_WR_PTR32(AV1_RD_PTR32(node, 0x28), 0x24, AV1_RD_PTR32(node, 0x24));
    }
    AV1_WR_PTR32(node, 0x24, NULL);
    AV1_WR_PTR32(node, 0x28, NULL);
    AV1_WR_S32(list, 0xc, AV1_RD_S32(list, 0xc) - 1);
    if (AV1_RD_U8(node, 0x1a) != 0U) {
        av1_s73ph_c_0026d258_vp3(self, AV1_RD_PTR32(node, 0x1c), AV1_RD_S32(node, 0x20));
    }
    av1_s73ph_c_0026d198_vp3(self, AV1_RD_PTR32(node, 0x1c), AV1_RD_S32(node, 0x20));
    av1_s73ph_c_0021d2b8_vp(node);
}

/* 0x00270cb8 (184B) */
u8 av1_s73ph_00270cb8(void *self, s32 val) {
    if ((s32)AV1_RD_U8(self, 0x40) != val) {
        if (val != 0) {
            av1_s73ph_c_002b2d18_vi(0x44);
        } else {
            u32 i;
            s32 off = 0;
            for (i = 0U; i < AV1_RD_U32(self, 0x3c); i++) {
                av1_s73ph_0026fd00(AV1_OFF(AV1_RD_PTR32(self, 0x38), off));
                off += 0xb0;
            }
            av1_s73ph_c_002b2d60_vi(0x44);
        }
        AV1_WR_U8(self, 0x40, (u8)val);
    }
    if (AV1_RD_U8(self, 0x40) == 0U) {
        av1_s73ph_c_002b2cd8_vp(AV1_RD_PTR32(self, 0x44));
    }
    return AV1_RD_U8(self, 0x40);
}

/* 0x00273928 (192B) */
void *av1_s73ph_00273928(void *self) {
    u8 *node = (u8 *)av1_s73ph_c_002743a0_pp2(AV1_RD_PTR32(self, 0), self);
    if (node != NULL) {
        u8 *sub = AV1_OFF(node, 0x4c);
        u8 *hdr = AV1_OFF(self, 0xc);
        u8 *list;
        AV1_WR_U32(sub, 8, 0U);
        AV1_WR_U32(sub, 4, AV1_RD_U32(self, 0x3c));
        av1_s73ph_c_002583e0_v8(sub, 0, AV1_RD_S16(hdr, 6), AV1_RD_U8(hdr, 8), AV1_RD_U8(hdr, 10), AV1_RD_U8(hdr, 11), 1U, (s32)AV1_RD_U8(hdr, 9));
        AV1_WR_U32(node, 0x70, AV1_RD_U32(self, 0xc));
        list = AV1_OFF(self, 0x40);
        if (AV1_RD_PTR32(self, 0x40) == NULL) {
            AV1_WR_PTR32(list, 4, node);
            AV1_WR_PTR32(self, 0x40, node);
            AV1_WR_PTR32(node, 0x7c, NULL);
            AV1_WR_PTR32(node, 0x80, NULL);
        } else {
            u8 *tail = AV1_RD_PTR32(list, 4);
            AV1_WR_PTR32(node, 0x7c, NULL);
            AV1_WR_PTR32(node, 0x80, tail);
            AV1_WR_PTR32(tail, 0x7c, node);
            AV1_WR_PTR32(list, 4, node);
        }
        AV1_WR_S32(list, 0xc, AV1_RD_S32(list, 0xc) + 1);
    }
    return node;
}

/* 0x0024bba0 (196B) */
s32 av1_s73ph_0024bba0(void *self) {
    u8 *f14 = AV1_RD_PTR32(self, 0x14);
    s32 n;
    s32 off;
    if (f14 != NULL && AV1_RD_S32(f14, 0x24) > 0) {
        return 1;
    }
    n = AV1_RD_S32(AV1_RD_PTR32(self, 0xc), 0x24);
    off = 0;
    while (n > 0) {
        u8 *tri = AV1_OFF(AV1_RD_PTR32(AV1_RD_PTR32(self, 0xc), 0x2c), off);
        u32 a = AV1_RD_U32(tri, 0x50);
        u32 b = AV1_RD_U32(tri, 0x54);
        u32 c = AV1_RD_U32(tri, 0x58);
        off += 0x70;
        n--;
        AV1_WR_U32(tri, 0x5c, av1_s73ph_c_0024bc68_u3(self, a, b));
        AV1_WR_U32(tri, 0x60, av1_s73ph_c_0024bc68_u3(self, b, c));
        AV1_WR_U32(tri, 0x64, av1_s73ph_c_0024bc68_u3(self, c, a));
    }
    return 1;
}

/* 0x00273b00 (196B) */
void av1_s73ph_00273b00(void *self, void *handle, f32 alpha) {
    void *h;
    av1_s73ph_c_00380e38_vpii(AV1_OFF(self, 0xc), 0, 0x2e);
    AV1_WR_U8(self, 0xc, 0xffU);
    AV1_WR_U8(self, 0xd, 0xffU);
    AV1_WR_U8(self, 0xe, 0xffU);
    AV1_WR_U8(self, 0xf, (u8)(s32)(alpha * 255.0f));
    if (handle == NULL) {
        return;
    }
    h = av1_s73ph_c_0028d5c0_p4(0x82, av1_s73ph_g_00428fe8, handle, 0);
    AV1_WR_PTR32(self, 0x3c, h);
    if (h != NULL) {
        AV1_WR_U8(self, 0x10, 1U);
        AV1_WR_S16(self, 0x12, av1_s73ph_c_00253cd0_spi(h, 0));
        AV1_WR_U8(self, 0x14, 3U);
        AV1_WR_U8(self, 0x17, 1U);
        AV1_WR_U8(self, 0x19, 0U);
        AV1_WR_U8(self, 0x15, 1U);
        AV1_WR_U8(self, 0x16, 1U);
    }
}

/* 0x002741c8 (196B) */
s32 av1_s73ph_002741c8(void *self, const char *key) {
    s32 n;
    s32 i;
    if (key == NULL || key[0] == '\0') {
        return -1;
    }
    n = AV1_RD_S32(AV1_RD_PTR32(self, 0x1c), 4);
    for (i = 0; i < n; i++) {
#if defined(__mips__)
        void *item = *av1_s73ph_vec_at(*(Av1S73PhVec **)((u8 *)self + 0x1c), i);
#else
        void *item = av1_s73ph_vec_at_read(AV1_RD_PTR32(self, 0x1c), i);
#endif
        if (av1_s73ph_c_00385298_ipp(key, AV1_RD_PTR32(item, 4)) == 0) {
            return i;
        }
    }
    return -1;
}

/* 0x00272a70 (204B) */
void av1_s73ph_00272a70(void *self, u32 flags) {
    if (AV1_RD_U8(self, 8) != 0U) {
#if !defined(__mips__)
        u32 steps = 0U;
#endif
        while (AV1_RD_PTR32(self, 0) != NULL AV1_LOOP_GUARD(steps)) {
            u8 *head = AV1_RD_PTR32(self, 0);
            AV1_WR_PTR32(self, 0, AV1_RD_PTR32(head, 4));
            if (AV1_RD_PTR32(self, 4) == head) {
                AV1_WR_PTR32(self, 4, AV1_RD_PTR32(head, 0));
            } else {
                AV1_WR_PTR32(AV1_RD_PTR32(head, 4), 0, AV1_RD_PTR32(head, 0));
            }
            if (AV1_RD_U8(self, 8) != 0U) {
                if (head != NULL) {
                    const u8 *vt = AV1_RD_CPTR(head, 8);
                    AV1_VCALL_V1(vt, 0xc, AV1_OFF(head, AV1_RD_S16(vt, 8)), 3);
                }
            } else {
                AV1_WR_PTR32(head, 4, NULL);
                AV1_WR_PTR32(head, 0, NULL);
            }
            AV1_WR_S32(self, 0xc, AV1_RD_S32(self, 0xc) - 1);
#if !defined(__mips__)
            steps++;
#endif
        }
    }
    if ((flags & 1U) != 0U) {
        av1_s73ph_c_0021d2b8_vp(self);
    }
}

/* 0x002736a0 (208B) */
void av1_s73ph_002736a0(void *self, void *a1, void *a2, f32 rate) {
    s32 n;
    u8 *sub;
    s32 idx;
    if (AV1_RD_U8(av1_s73ph_g_004290bc, 0x28) == 0U) {
        return;
    }
    n = AV1_RD_S32(self, 0x68);
    if (n < 2) {
        return;
    }
    sub = AV1_OFF(self, 0x4c);
    idx = AV1_RD_S32(self, 0x6c);
    if (idx == -1) {
        idx = av1_s73ph_c_00258f30_ippi(sub, av1_s73ph_g_0045f5d0, (s32)((u32)(n << 1) & 0xfffeU));
        AV1_WR_S32(self, 0x6c, idx);
    } else {
        idx = av1_s73ph_c_00258438_i4(sub, idx, av1_s73ph_g_0045f5d0, (s32)((u32)(n << 1) & 0xfffeU));
        AV1_WR_S32(self, 0x6c, idx);
    }
    av1_s73ph_c_00258550_vpppf(sub, a1, a2, rate);
}

/* 0x0026fde0 (212B) */
void av1_s73ph_0026fde0(void *self, u32 flags) {
    u8 *arr;
    void *p44;
    AV1_WR_PTR32(self, 8, av1_s73ph_ro_004100d8);
    if (AV1_RD_PTR32(self, 0xc) != NULL) {
        av1_s73ph_c_002b2e10_vi(0x44);
    }
    arr = AV1_RD_PTR32(self, 0x38);
    if (arr != NULL) {
        s32 n = AV1_RD_S32(arr, -16);
        u8 *cur = AV1_OFF(arr, n * 0xb0);
        while (AV1_RD_PTR32(self, 0x38) != cur) {
            cur = AV1_OFF(cur, -0xb0);
            av1_s73ph_c_0026f968_vpi(cur, 0);
        }
        av1_s73ph_c_0021d348_vp(AV1_OFF(AV1_RD_PTR32(self, 0x38), -16));
    }
    p44 = AV1_RD_PTR32(self, 0x44);
    if (p44 != NULL) {
        av1_s73ph_c_002b2da0_vp(p44);
    }
    AV1_WR_PTR32(self, 8, av1_s73ph_ro_00410118);
    if ((flags & 1U) != 0U) {
        av1_s73ph_c_0021d2b8_vp(self);
    }
}

/* 0x0027b5c0 (212B) */
s32 av1_s73ph_0027b5c0(void *self, void *a1, f32 f0, f32 f1) {
    s32 n;
    u8 *base;
    s32 stride;
    u8 *b1, *b2, *b3;
    s32 i;
    if (a1 == NULL) {
        return 0;
    }
    AV1_WR_F32(self, 0x19c, f1);
    f0 = f0 * f0;
    av1_s73ph_c_002829c8_vp5(AV1_OFF(self, 0x174), a1, 0x10, 1, 0);
    n = AV1_RD_S32(self, 0x17c);
    base = AV1_RD_PTR32(self, 0x188);
    stride = n << 2;
    b1 = AV1_OFF(base, stride);
    AV1_WR_PTR32(self, 0x18c, base);
    b2 = AV1_OFF(b1, stride);
    AV1_WR_PTR32(self, 0x190, b1);
    b3 = AV1_OFF(b2, stride);
    AV1_WR_PTR32(self, 0x194, b2);
    AV1_WR_PTR32(self, 0x198, b3);
    for (i = 0; i < n; i++) {
        s32 off = i << 2;
        AV1_WR_U32(AV1_OFF(AV1_RD_PTR32(self, 0x18c), off), 0, 0U);
        AV1_WR_U32(AV1_OFF(AV1_RD_PTR32(self, 0x190), off), 0, 0U);
        AV1_WR_U32(AV1_OFF(AV1_RD_PTR32(self, 0x194), off), 0, 0U);
        AV1_WR_F32(AV1_OFF(AV1_RD_PTR32(self, 0x198), off), 0, f0);
    }
    return 1;
}

/* 0x00277ba8 (220B) */
void av1_s73ph_00277ba8(void *self, u32 flags) {
    u16 h;
    void *p;
    AV1_WR_PTR32(self, 0, av1_s73ph_ro_004102f0);
    av1_s73ph_c_0027b940_vp(self);
    av1_s73ph_c_00277c88_vp(self);
    if (AV1_RD_PTR32(self, 0x154) != NULL) {
        av1_s73ph_c_0021d348_vp(AV1_RD_PTR32(self, 0x154));
    }
    h = AV1_RD_U16(self, 0x1dc);
    if ((s16)h != 0) {
        av1_s73ph_0025abc8(h, 0);
    }
    p = AV1_RD_PTR32(self, 0x1f8);
    if (p != NULL) {
        av1_s73ph_c_0021d2b8_vp(p);
    }
    av1_s73ph_c_00282918_vpi(AV1_OFF(self, 0x1e0), 2);
    av1_s73ph_c_0025d288_vpi(AV1_OFF(self, 0x1d8), 2);
    av1_s73ph_002582c0(AV1_OFF(self, 0x1bc), 2U);
    av1_s73ph_c_00282978_vpi(AV1_OFF(self, 0x1a4), 2);
    av1_s73ph_c_00282918_vpi(AV1_OFF(self, 0x174), 2);
    AV1_WR_PTR32(self, 0, av1_s73ph_ro_00410420);
    if ((flags & 1U) != 0U) {
        av1_s73ph_c_0021d2b8_vp(self);
    }
}

/* 0x0026a7c8 (224B) */
void av1_s73ph_0026a7c8(void *self, u32 flags) {
    u8 *list = AV1_OFF(self, 0x14);
    void *p;
    if (AV1_RD_U8(list, 8) != 0U && AV1_RD_PTR32(self, 0x14) != NULL) {
#if !defined(__mips__)
        u32 steps = 0U;
#endif
        do {
            u8 *head = AV1_RD_PTR32(list, 0);
            AV1_WR_PTR32(list, 0, AV1_RD_PTR32(head, 0x58));
            if (AV1_RD_PTR32(list, 4) == head) {
                AV1_WR_PTR32(list, 4, AV1_RD_PTR32(head, 0x54));
            } else {
                AV1_WR_PTR32(AV1_RD_PTR32(head, 0x58), 0x54, AV1_RD_PTR32(head, 0x54));
            }
            if (AV1_RD_U8(list, 8) != 0U) {
                if (head != NULL) {
                    av1_s73ph_c_00269388_vpi(head, 3);
                }
            } else {
                AV1_WR_PTR32(head, 0x58, NULL);
                AV1_WR_PTR32(head, 0x54, NULL);
            }
            AV1_WR_S32(list, 0xc, AV1_RD_S32(list, 0xc) - 1);
#if !defined(__mips__)
            steps++;
#endif
        } while (AV1_RD_PTR32(list, 0) != NULL AV1_LOOP_GUARD(steps));
    }
    p = AV1_RD_PTR32(self, 0);
    if (p != NULL) {
        av1_s73ph_c_0021d2b8_vp(p);
    }
    if ((flags & 1U) != 0U) {
        av1_s73ph_c_0021d2b8_vp(self);
    }
}

/* 0x00273840 (228B) */
void av1_s73ph_00273840(void *self, u32 flags) {
    u8 *list;
    if (AV1_RD_PTR32(self, 4) != NULL) {
        av1_s73ph_c_0021d348_vp(AV1_RD_PTR32(self, 4));
    }
    list = AV1_OFF(self, 0x40);
    if (AV1_RD_U8(list, 8) != 0U && AV1_RD_PTR32(self, 0x40) != NULL) {
#if !defined(__mips__)
        u32 steps = 0U;
#endif
        do {
            u8 *head = AV1_RD_PTR32(list, 0);
            AV1_WR_PTR32(list, 0, AV1_RD_PTR32(head, 0x7c));
            if (AV1_RD_PTR32(list, 4) == head) {
                AV1_WR_PTR32(list, 4, AV1_RD_PTR32(head, 0x80));
            } else {
                AV1_WR_PTR32(AV1_RD_PTR32(head, 0x7c), 0x80, AV1_RD_PTR32(head, 0x80));
            }
            if (AV1_RD_U8(list, 8) != 0U) {
                if (head != NULL) {
                    const u8 *vt = AV1_RD_CPTR(head, 0);
                    AV1_VCALL_V1(vt, 0xc, AV1_OFF(head, AV1_RD_S16(vt, 8)), 3);
                }
            } else {
                AV1_WR_PTR32(head, 0x7c, NULL);
                AV1_WR_PTR32(head, 0x80, NULL);
            }
            AV1_WR_S32(list, 0xc, AV1_RD_S32(list, 0xc) - 1);
#if !defined(__mips__)
            steps++;
#endif
        } while (AV1_RD_PTR32(list, 0) != NULL AV1_LOOP_GUARD(steps));
    }
    if ((flags & 1U) != 0U) {
        av1_s73ph_c_0021d2b8_vp(self);
    }
}

/* 0x0024b518 (232B) */
void *av1_s73ph_0024b518(void *self, u32 a1, u32 *arr, u8 *p) {
    s32 i;
    u8 *cur = AV1_OFF(self, 4);
    AV1_WR_U32(self, 0, a1);
    for (i = 31; i >= 0; i--) {
        av1_s73ph_c_00248b80_vp(cur);
        cur = AV1_OFF(cur, 0x24);
    }
    AV1_WR_S32(self, 0x484, 0);
    for (i = 0; i < 32; i++) {
        if (arr[i] != 0U) {
            av1_s73ph_00248bd0(AV1_OFF(self, AV1_RD_S32(self, 0x484) * 0x24 + 4), 1U << i, p);
            AV1_WR_S32(self, 0x484, AV1_RD_S32(self, 0x484) + 1);
            p = AV1_OFF(p, arr[i]);
        }
    }
    return self;
}
