#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 8 Renderer (-O2 -G0 -fno-common). */

#if defined(__mips__)
#define AV1_S8RN_I2VP(x) ((void *)(x))
#else
#include <stdarg.h>
#include <stdint.h>
#include <string.h>
#define AV1_S8RN_I2VP(x) ((void *)(intptr_t)(x))
typedef void (*Av1S8RnAnyFn)(void);
extern void av1_s8rn_ptr32_write(void *base, s32 off, const void *val);
extern void *av1_s8rn_ptr32_read(const void *base, s32 off);
extern Av1S8RnAnyFn av1_s8rn_fn32_read(const void *base, s32 off);

static __attribute__((unused)) inline u8 *av1_s8rn_g0_off(void *base, s32 off) {
    return (base != NULL) ? ((u8 *)base + (s64)off) : NULL;
}
static __attribute__((unused)) inline s32 av1_s8rn_g0_rd_s32(const void *base, s32 off) {
    s32 v = 0;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static __attribute__((unused)) inline u32 av1_s8rn_g0_rd_u32(const void *base, s32 off) {
    u32 v = 0U;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static __attribute__((unused)) inline u16 av1_s8rn_g0_rd_u16(const void *base, s32 off) {
    u16 v = 0U;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static __attribute__((unused)) inline s8 av1_s8rn_g0_rd_s8(const void *base, s32 off) {
    s8 v = 0;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static __attribute__((unused)) inline u8 av1_s8rn_g0_rd_u8(const void *base, s32 off) {
    u8 v = 0U;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static __attribute__((unused)) inline void av1_s8rn_g0_wr_s32(void *base, s32 off, s32 v) {
    if (base != NULL) { memcpy((u8 *)base + (s64)off, &v, sizeof(v)); }
}
static __attribute__((unused)) inline void av1_s8rn_g0_wr_u32(void *base, s32 off, u32 v) {
    if (base != NULL) { memcpy((u8 *)base + (s64)off, &v, sizeof(v)); }
}
static __attribute__((unused)) inline void av1_s8rn_g0_wr_u64(void *base, s32 off, u64 v) {
    if (base != NULL) { memcpy((u8 *)base + (s64)off, &v, sizeof(v)); }
}
static __attribute__((unused)) inline void av1_s8rn_g0_wr_f32(void *base, s32 off, f32 v) {
    if (base != NULL) { memcpy((u8 *)base + (s64)off, &v, sizeof(v)); }
}
static __attribute__((unused)) inline void av1_s8rn_g0_wr_s16(void *base, s32 off, s16 v) {
    if (base != NULL) { memcpy((u8 *)base + (s64)off, &v, sizeof(v)); }
}
static __attribute__((unused)) inline void av1_s8rn_g0_wr_u16(void *base, s32 off, u16 v) {
    if (base != NULL) { memcpy((u8 *)base + (s64)off, &v, sizeof(v)); }
}
static __attribute__((unused)) inline void av1_s8rn_g0_wr_u8(void *base, s32 off, u8 v) {
    if (base != NULL) { memcpy((u8 *)base + (s64)off, &v, sizeof(v)); }
}
#define AV1_S8RN_OFF(b, o)         av1_s8rn_g0_off((b), (o))
#define AV1_S8RN_RD_PTR32(b, o)    ((u8 *)av1_s8rn_ptr32_read((b), (o)))
#define AV1_S8RN_WR_PTR32(b, o, v) av1_s8rn_ptr32_write((b), (o), (v))
#define AV1_S8RN_RD_S32(b, o)      av1_s8rn_g0_rd_s32((b), (o))
#define AV1_S8RN_RD_U32(b, o)      av1_s8rn_g0_rd_u32((b), (o))
#define AV1_S8RN_RD_U16(b, o)      av1_s8rn_g0_rd_u16((b), (o))
#define AV1_S8RN_RD_S8(b, o)       av1_s8rn_g0_rd_s8((b), (o))
#define AV1_S8RN_RD_U8(b, o)       av1_s8rn_g0_rd_u8((b), (o))
#define AV1_S8RN_WR_S32(b, o, v)   av1_s8rn_g0_wr_s32((b), (o), (v))
#define AV1_S8RN_WR_U32(b, o, v)   av1_s8rn_g0_wr_u32((b), (o), (v))
#define AV1_S8RN_WR_U64(b, o, v)   av1_s8rn_g0_wr_u64((b), (o), (v))
#define AV1_S8RN_WR_F32(b, o, v)   av1_s8rn_g0_wr_f32((b), (o), (v))
#define AV1_S8RN_WR_S16(b, o, v)   av1_s8rn_g0_wr_s16((b), (o), (v))
#define AV1_S8RN_WR_U16(b, o, v)   av1_s8rn_g0_wr_u16((b), (o), (v))
#define AV1_S8RN_WR_U8(b, o, v)    av1_s8rn_g0_wr_u8((b), (o), (v))
#endif

extern volatile u32 av1_s8rn_g_70002080;
extern volatile u32 av1_s8rn_g_70002084;
extern u8 av1_s8rn_g_003e5700[];

extern void av1_s8rn_c_0022bfe8_viipp(void *a0, s32 a1, void *a2, void *a3);
extern void av1_s8rn_c_00253438_vi(s32 a0);
extern void av1_s8rn_c_0026d978_vppp(void *a0, void *a1, void *a2);

s32 av1_s8rn_002875e8(void) { return 0; }
s32 av1_s8rn_002875f0(void) { return 0x0a; }
s32 av1_s8rn_002875f8(void) { return 0x20; }
s32 av1_s8rn_00287600(void) { return 0x2e; }
s32 av1_s8rn_00287608(void) { return 0x5b; }
s32 av1_s8rn_00287610(void) { return 0x5d; }
s32 av1_s8rn_00287618(void) { return 0x2d; }
s32 av1_s8rn_00287620(void) { return 0x2a; }

u32 av1_s8rn_002231b0(void) {
    return (av1_s8rn_g_70002084 < av1_s8rn_g_70002080);
}

u8 *av1_s8rn_00299bb0(u8 *obj) {
#if !defined(__mips__)
    u32 idx = AV1_S8RN_RD_U32(obj, 0x8c);
    u8 *base = AV1_S8RN_RD_PTR32(obj, 0x90);
    if (AV1_S8RN_RD_U8(obj, 0) == 0x0bU) {
        return AV1_S8RN_OFF(obj, 0x94 + (s32)AV1_S8RN_RD_U32(obj, 0x94));
    }
    return AV1_S8RN_OFF(base, (s32)(idx << 3));
#else
    typedef struct {
        u8 f0;
        u8 pad1[0x8b];
        u32 f8c;
        u8 *f90;
        u32 f94;
    } Obj9BB0;
    Obj9BB0 *o = (Obj9BB0 *)obj;
    u32 idx = o->f8c;
    u8 *base = o->f90;
    u8 *res = base + (idx << 3);
    if (o->f0 == 0x0bU) {
        u8 *p94 = (u8 *)&o->f94;
        res = p94 + o->f94;
    }
    return res;
#endif
}

void av1_s8rn_00253a48(u32 a0) {
#if !defined(__mips__)
    u8 *g = av1_s8rn_g_003e5700;
    u32 rem = 0x4000U - a0;
    if (rem < AV1_S8RN_RD_U32(g, 0x70)) {
        AV1_S8RN_WR_U32(g, 0x70, rem);
    }
    av1_s8rn_c_00253438_vi(0);
#else
    typedef struct {
        u8 pad0[0x70];
        u32 f70;
    } G3E5700;
    G3E5700 *g = (G3E5700 *)av1_s8rn_g_003e5700;
    u32 rem = 0x4000U - a0;
    if (rem < g->f70) {
        g->f70 = rem;
    }
    av1_s8rn_c_00253438_vi(0);
#endif
}

s32 av1_s8rn_0025e4f8(s32 unused, u8 *obj) {
#if !defined(__mips__)
    s8 b;
    (void)unused;
    if (AV1_S8RN_RD_S32(obj, 0x60) < 2 || AV1_S8RN_RD_S32(obj, 0x64) < 2) {
        return 0;
    }
    b = AV1_S8RN_RD_S8(obj, 0x20);
    if (b == 0) {
        return 1;
    }
    return (AV1_S8RN_RD_S8(obj, 0x40) != 0) ? 2 : 1;
#else
    typedef struct {
        u8 pad0[0x20];
        s8 f20;
        u8 pad21[0x1f];
        s8 f40;
        u8 pad41[0x1f];
        s32 f60;
        s32 f64;
    } ObjE4F8;
    ObjE4F8 *o = (ObjE4F8 *)obj;
    (void)unused;
    if (o->f60 < 2 || o->f64 < 2) {
        return 0;
    }
    if (o->f20 != 0 && o->f40 != 0) {
        return 2;
    }
    return 1;
#endif
}

void av1_s8rn_0022a6e0(void *a0, void *fmt, ...) {
#if defined(__mips__)
    void *ap = (void *)((u8 *)__builtin_next_arg(fmt) - 48);
    av1_s8rn_c_0022bfe8_viipp(a0, 0, fmt, ap);
#else
    va_list va;
    va_start(va, fmt);
    av1_s8rn_c_0022bfe8_viipp(a0, 0, fmt, &va);
    va_end(va);
#endif
}

void av1_s8rn_0022a730(void *a0, void *fmt, ...) {
#if defined(__mips__)
    void *ap = (void *)((u8 *)__builtin_next_arg(fmt) - 48);
    av1_s8rn_c_0022bfe8_viipp(a0, 1, fmt, ap);
#else
    va_list va;
    va_start(va, fmt);
    av1_s8rn_c_0022bfe8_viipp(a0, 1, fmt, &va);
    va_end(va);
#endif
}

void av1_s8rn_0022a780(void *a0, void *fmt, ...) {
#if defined(__mips__)
    void *ap = (void *)((u8 *)__builtin_next_arg(fmt) - 48);
    av1_s8rn_c_0022bfe8_viipp(a0, 2, fmt, ap);
#else
    va_list va;
    va_start(va, fmt);
    av1_s8rn_c_0022bfe8_viipp(a0, 2, fmt, &va);
    va_end(va);
#endif
}

void av1_s8rn_0026d900(void *a0, u8 *obj) {
#if !defined(__mips__)
    (void)a0;
    (void)obj;
#else
    typedef struct {
        u8 pad0[0x220];
    } ElemD900;
    typedef struct {
        u8 pad0[0x64];
        ElemD900 *f64;
        s32 f68;
    } ObjD900;
    ObjD900 *o = (ObjD900 *)obj;
    s32 i;
    for (i = 0; i < o->f68; i++) {
        av1_s8rn_c_0026d978_vppp(a0, o, &o->f64[i]);
    }
#endif
}
