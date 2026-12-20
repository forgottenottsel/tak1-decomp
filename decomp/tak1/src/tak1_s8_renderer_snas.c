#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 8 Renderer (-O2 -G0 -snas -fno-common). */

#if !defined(__mips__)
#include <stdarg.h>
#include <stdint.h>
#include <string.h>
typedef void (*Av1S8RnAnyFn)(void);
extern void av1_s8rn_ptr32_write(void *base, s32 off, const void *val);
extern void *av1_s8rn_ptr32_read(const void *base, s32 off);
extern Av1S8RnAnyFn av1_s8rn_fn32_read(const void *base, s32 off);

static __attribute__((unused)) inline u8 *av1_s8rn_sn_off(void *base, s32 off) {
    return (base != NULL) ? ((u8 *)base + (s64)off) : NULL;
}
static __attribute__((unused)) inline s32 av1_s8rn_sn_rd_s32(const void *base, s32 off) {
    s32 v = 0;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static __attribute__((unused)) inline u32 av1_s8rn_sn_rd_u32(const void *base, s32 off) {
    u32 v = 0U;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static __attribute__((unused)) inline s16 av1_s8rn_sn_rd_s16(const void *base, s32 off) {
    s16 v = 0;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static __attribute__((unused)) inline u16 av1_s8rn_sn_rd_u16(const void *base, s32 off) {
    u16 v = 0U;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static __attribute__((unused)) inline u8 av1_s8rn_sn_rd_u8(const void *base, s32 off) {
    u8 v = 0U;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static __attribute__((unused)) inline void av1_s8rn_sn_wr_s32(void *base, s32 off, s32 v) {
    if (base != NULL) { memcpy((u8 *)base + (s64)off, &v, sizeof(v)); }
}
static __attribute__((unused)) inline void av1_s8rn_sn_wr_u32(void *base, s32 off, u32 v) {
    if (base != NULL) { memcpy((u8 *)base + (s64)off, &v, sizeof(v)); }
}
static __attribute__((unused)) inline void av1_s8rn_sn_wr_u16(void *base, s32 off, u16 v) {
    if (base != NULL) { memcpy((u8 *)base + (s64)off, &v, sizeof(v)); }
}
static __attribute__((unused)) inline void av1_s8rn_sn_wr_u8(void *base, s32 off, u8 v) {
    if (base != NULL) { memcpy((u8 *)base + (s64)off, &v, sizeof(v)); }
}
#define AV1_S8RN_OFF(b, o)         av1_s8rn_sn_off((b), (o))
#define AV1_S8RN_RD_PTR32(b, o)    ((u8 *)av1_s8rn_ptr32_read((b), (o)))
#define AV1_S8RN_WR_PTR32(b, o, v) av1_s8rn_ptr32_write((b), (o), (v))
#define AV1_S8RN_RD_FN32(b, o)     av1_s8rn_fn32_read((b), (o))
#define AV1_S8RN_RD_S32(b, o)      av1_s8rn_sn_rd_s32((b), (o))
#define AV1_S8RN_RD_U32(b, o)      av1_s8rn_sn_rd_u32((b), (o))
#define AV1_S8RN_RD_S16(b, o)      av1_s8rn_sn_rd_s16((b), (o))
#define AV1_S8RN_RD_U16(b, o)      av1_s8rn_sn_rd_u16((b), (o))
#define AV1_S8RN_RD_U8(b, o)       av1_s8rn_sn_rd_u8((b), (o))
#define AV1_S8RN_WR_S32(b, o, v)   av1_s8rn_sn_wr_s32((b), (o), (v))
#define AV1_S8RN_WR_U32(b, o, v)   av1_s8rn_sn_wr_u32((b), (o), (v))
#define AV1_S8RN_WR_U16(b, o, v)   av1_s8rn_sn_wr_u16((b), (o), (v))
#define AV1_S8RN_WR_U8(b, o, v)    av1_s8rn_sn_wr_u8((b), (o), (v))
#define AV1_S8RN_I2VP(x)           ((void *)(intptr_t)(x))
#else
#define AV1_S8RN_I2VP(x)           ((void *)(x))
typedef unsigned int Av1S8RnU128 __attribute__((mode(TI)));
#endif

extern u8 av1_s8rn_g_00440c80[];
extern u8 av1_s8rn_g_00440f30[];
extern u8 av1_s8rn_g_0044117c[];
extern u8 av1_s8rn_g_00441188[];
extern u8 av1_s8rn_g_0044119c[];
extern u8 av1_s8rn_g_004412a8[];
extern u8 av1_s8rn_g_004412d0[];
extern u8 av1_s8rn_g_003e5700[];
extern u8 av1_s8rn_g_0040f678[];
extern u8 av1_s8rn_g_004102f0[];
extern u8 av1_s8rn_g_00410420[];
extern u8 av1_s8rn_g_00429020[];
extern const char av1_s8rn_g_00429028[];
extern u8 av1_s8rn_g_004373e0[];
extern u8 av1_s8rn_g_004374b0[];
extern f32 av1_s8rn_g_0043f9bc;

extern s32 av1_s8rn_c_002126d0_if(f32 x);
extern void av1_s8rn_c_002174f0_vpi(const void *a0, u32 a1);
extern void *av1_s8rn_c_0021ca78_puu(u32 a0, u32 a1, u32 a2);
extern u32 av1_s8rn_c_0021d098_up(void *p);
extern void *av1_s8rn_c_0021d158_pu(u32 n);
extern void av1_s8rn_c_0021d2b8_vp(void *p);
extern void av1_s8rn_c_0021d348_vp(void *p);
extern void av1_s8rn_c_0021f030_vpi(void *a0, s32 a1);
extern void av1_s8rn_c_0021f078_vppii(void *a0, void *a1, s32 a2, s32 a3);
extern void av1_s8rn_c_0021f1c8_vpp(void *a0, void *a1);
extern void *av1_s8rn_c_0021f320_pp(void *a0);
extern void av1_s8rn_c_0021f390_vpp(void *a0, void *a1);
extern void av1_s8rn_c_00222528_vv(void);
extern void av1_s8rn_c_002269d0_v4(void *a0, void *a1, void *a2, void *a3);
extern s32 av1_s8rn_c_0022ce28_ii(s32 c, void *tbl);
extern const char *av1_s8rn_c_0022ce70_pp(const char *s);
extern void *av1_s8rn_c_0023e8c8_v4(void *a0, void *a1, void *a2, void *a3);
extern void av1_s8rn_c_00246880_vp(void *a0);
extern u32 av1_s8rn_c_0024bc68_uuu(void *a0, u32 a1, u32 a2);
extern void av1_s8rn_c_00253a48_vu(u32 a0);
extern void av1_s8rn_c_00252c58_vpi(void *a0, s32 a1);
extern void av1_s8rn_c_002548c0_vv(void);
extern void av1_s8rn_c_0025ab20_vv(void);
extern u32 av1_s8rn_c_0025ab70_uv(void);
extern void av1_s8rn_c_0025abc8_vui(u32 a0, s32 a1);
extern void av1_s8rn_c_0025ae58_vp(void *a0);
extern void av1_s8rn_c_0025bcf8_vp(void *a0);
extern void av1_s8rn_c_0025beb8_vp(void *a0);
extern void av1_s8rn_c_0025c428_v7(u32 a0, s32 a1, u32 a2, s32 a3, s32 a4, void *a5, s32 a6);
extern void av1_s8rn_c_00258298_vp(void *a0);
extern void av1_s8rn_c_002582c0_vpi(void *a0, s32 a1);
extern void av1_s8rn_c_0025d278_vp(void *a0);
extern void av1_s8rn_c_0025d288_vpi(void *a0, s32 a1);
extern void av1_s8rn_c_00277c88_vp(void *a0);
extern void av1_s8rn_c_0027b940_vp(void *a0);
extern void av1_s8rn_c_00282908_vp(void *a0);
extern void av1_s8rn_c_00282918_vpi(void *a0, s32 a1);
extern void av1_s8rn_c_00282968_vp(void *a0);
extern void av1_s8rn_c_00282978_vpi(void *a0, s32 a1);
extern void av1_s8rn_c_002ae948_vpi(void *a0, s32 a1);
extern void av1_s8rn_c_0026fd00_vp(void *a0);
extern void av1_s8rn_c_00286bd8_vppu(void *a0, void *a1, u32 a2);
extern void av1_s8rn_c_0028b400_vv(void);
extern s32 av1_s8rn_c_0028b628_v7(void *a0, u32 a1, void *a2, s32 a3, s32 a4, s32 a5, u32 a6);
extern void av1_s8rn_c_0028b9d0_vp(void *a0);
extern void *av1_s8rn_c_0028ba78_pi(s32 a0);
extern void *av1_s8rn_c_0028baa0_pv(void);
extern s32 av1_s8rn_c_0028bc20_i8(void *a0, u32 a1, void *a2, s32 a3, s32 a4, s32 a5, void *a6, s32 a7);
extern s32 av1_s8rn_c_0028bca0_iv(void);
extern s32 av1_s8rn_c_0028bd78_iup(u32 a0, void *a1);
extern u32 av1_s8rn_c_0028c0d0_up(void *a0);
extern void av1_s8rn_c_0028d090_vpu(void *a0, u32 a1);
extern void *av1_s8rn_c_0028d5c0_p4(u32 a0, const char *a1, void *a2, s32 a3);
extern u32 av1_s8rn_c_0028d600_iuup(u32 a0, u32 a1, void *a2);
extern s32 av1_s8rn_c_0028e390_vp(void *a0);
extern s32 av1_s8rn_c_0028e3a0_vp(void *a0);
extern s32 av1_s8rn_c_0028e668_ipi(void *a0, s32 a1);
extern void av1_s8rn_c_0028f398_vpi(void *a0, s32 a1);
extern void av1_s8rn_c_00298da0_vppp(void *a0, void *a1, void *a2);
extern void av1_s8rn_c_00298f80_vp(void *a0);
extern void av1_s8rn_c_0029a8d0_vp(void *a0);
extern void av1_s8rn_c_0029aa40_vp(void *a0);
extern void av1_s8rn_c_0029d7b8_vu(u32 a0);
extern s32 av1_s8rn_c_0029d8a0_iu(u32 a0);
extern void av1_s8rn_c_0029ff90_vp(void *a0);
extern void av1_s8rn_c_0029ffd0_vp(void *a0);
extern void av1_s8rn_c_002a0f28_vp(void *a0);
extern void av1_s8rn_c_002a1420_vp(void *a0);
extern void av1_s8rn_c_002a2cd0_vui(u32 a0, s32 a1);
extern void av1_s8rn_c_002a8b38_vp(void *a0);
extern void av1_s8rn_c_002a8ba0_vp(void *a0);
extern void av1_s8rn_c_002aa0b8_vp(void *a0);
extern void av1_s8rn_c_002ae3e8_vpii(void *a0, s32 a1, s32 a2);
extern void av1_s8rn_c_002ae948_vpi(void *a0, s32 a1);
extern void av1_s8rn_c_002b2cd8_vp(void *a0);
extern void av1_s8rn_c_002b2d18_vi(s32 a0);
extern void av1_s8rn_c_002b2d60_vi(s32 a0);
extern s32 av1_s8rn_c_002c6828_ip(void *a0, const char *s);
extern void av1_s8rn_c_00377868_vp(void *a0);
extern void av1_s8rn_c_00380d34_vppi(void *a0, void *a1, s32 a2);
extern void av1_s8rn_c_00380e38_vpii(void *a0, s32 a1, s32 a2);
extern void av1_s8rn_c_00380ef8_vpp(void *a0, const void *a1);
extern void av1_s8rn_c_0038131c_vpp(char *dst, const char *src);
extern u32 av1_s8rn_c_00381438_up(const char *s);
extern void av1_s8rn_c_00381908_vppi(void *a0, void *a1, s32 a2);
extern void av1_s8rn_c_00383070_vppp(char *dst, const void *fmt, void *ap);
extern void av1_s8rn_c_0038b6e0_vi(s32 a0);
extern u8 av1_s8rn_g_700023d0[];
extern const char av1_s8rn_g_0040f308[];
extern const char av1_s8rn_g_0040f358[];
extern const char av1_s8rn_g_0040f3a0[];
extern const char av1_s8rn_g_0040f3f0[];
extern const char av1_s8rn_g_0040f438[];
extern const char av1_s8rn_g_00429678[];
extern const char av1_s8rn_g_00429680[];
extern void av1_s8rn_c_002174f0_vp4(const void *a0, ...);
extern const char av1_s8rn_g_00428570[];
extern s32 av1_s8rn_c_0022d1b0_ip(const char *s);
extern void av1_s8rn_c_0022ceb0_vp(char *s);
extern void *av1_s8rn_c_0025dbb0_ppp(void *a0, void *a1);
extern void av1_s8rn_c_0025e300_vpp(void *a0, void *a1);
extern s32 av1_s8rn_c_0025e460_i4(void *a0, void *a1, void *a2, void *a3);
extern void *av1_s8rn_c_0025e540_ppp(void *a0, void *a1);
extern void av1_s8rn_c_0028b818_vp(void *a0);
extern s32 av1_s8rn_c_00287628_ip(const char *path);
extern void av1_s8rn_c_002876a8_vp(char *path);

typedef struct OPENTAK_PACKED {
    u16 count;
    u16 flags;
    u32 offs[1];
} Av1S8RnRelocTbl;

void av1_s8rn_0028df88(Av1S8RnRelocTbl *t) {
    if ((t->flags & 1U) != 0U) {
        u16 i;
        t->flags |= 4U;
        for (i = 0U; (u32)i < (u32)t->count; i++) {
#if defined(__mips__)
            t->offs[i] = (u32)t + t->offs[i];
#else
            t->offs[i] = (u32)(uintptr_t)t + t->offs[i];
#endif
        }
    }
}

void *av1_s8rn_0028e020(Av1S8RnRelocTbl *t, u32 idx) {
    u16 f;
    if (t == NULL) {
        return NULL;
    }
    f = t->flags;
    idx &= 0x00ffffffU;
    switch (f & 3U) {
    case 1U:
#if defined(__mips__)
        return (void *)t->offs[idx];
#else
        return (void *)(uintptr_t)t->offs[idx];
#endif
    case 2U: {
        u32 stride = t->offs[0];
        u32 hdr = ((f & 8U) != 0U) ? 16U : 8U;
        return (u8 *)t + hdr + idx * stride;
    }
    default:
        return NULL;
    }
}

typedef struct OPENTAK_PACKED {
    u16 f0;
    u16 f2;
    u32 f4;
} Av1S8RnPacked8;

s32 av1_s8rn_0028df08(Av1S8RnRelocTbl *a0, Av1S8RnPacked8 *a1, void **out0, u32 *out1) {
    av1_s8rn_0028df88(a0);
    a1->f2 &= 0xfffeU;
    *out0 = a0;
    *out1 = a1->f4;
    return 1;
}
s32 av1_s8rn_0029a2a0(Av1S8RnRelocTbl *a0, Av1S8RnPacked8 *a1, void **out0, u32 *out1) {
    av1_s8rn_0028df88(a0);
    a1->f2 &= 0xfffeU;
    *out0 = a0;
    *out1 = a1->f4;
    return 1;
}
s32 av1_s8rn_0029a320(Av1S8RnRelocTbl *a0, Av1S8RnPacked8 *a1, void **out0, u32 *out1) {
    av1_s8rn_0028df88(a0);
    a1->f2 &= 0xfffeU;
    *out0 = a0;
    *out1 = a1->f4;
    return 1;
}
s32 av1_s8rn_0029a850(Av1S8RnRelocTbl *a0, Av1S8RnPacked8 *a1, void **out0, u32 *out1) {
    av1_s8rn_0028df88(a0);
    a1->f2 &= 0xfffeU;
    *out0 = a0;
    *out1 = a1->f4;
    return 1;
}
s32 av1_s8rn_0029ab50(Av1S8RnRelocTbl *a0, Av1S8RnPacked8 *a1, void **out0, u32 *out1) {
    av1_s8rn_0028df88(a0);
    a1->f2 &= 0xfffeU;
    *out0 = a0;
    *out1 = a1->f4;
    return 1;
}
s32 av1_s8rn_0029abd0(Av1S8RnRelocTbl *a0, Av1S8RnPacked8 *a1, void **out0, u32 *out1) {
    av1_s8rn_0028df88(a0);
    a1->f2 &= 0xfffeU;
    *out0 = a0;
    *out1 = a1->f4;
    return 1;
}
s32 av1_s8rn_0029ac50(Av1S8RnRelocTbl *a0, Av1S8RnPacked8 *a1, void **out0, u32 *out1) {
    av1_s8rn_0028df88(a0);
    a1->f2 &= 0xfffeU;
    *out0 = a0;
    *out1 = a1->f4;
    return 1;
}
s32 av1_s8rn_0029acd0(Av1S8RnRelocTbl *a0, Av1S8RnPacked8 *a1, void **out0, u32 *out1) {
    av1_s8rn_0028df88(a0);
    a1->f2 &= 0xfffeU;
    *out0 = a0;
    *out1 = a1->f4;
    return 1;
}
s32 av1_s8rn_0029af18(Av1S8RnRelocTbl *a0, Av1S8RnPacked8 *a1, void **out0, u32 *out1) {
    av1_s8rn_0028df88(a0);
    a1->f2 &= 0xfffeU;
    *out0 = a0;
    *out1 = a1->f4;
    return 1;
}
s32 av1_s8rn_0029b3d8(Av1S8RnRelocTbl *a0, Av1S8RnPacked8 *a1, void **out0, u32 *out1) {
    av1_s8rn_0028df88(a0);
    a1->f2 &= 0xfffeU;
    *out0 = a0;
    *out1 = a1->f4;
    return 1;
}

s32 av1_s8rn_0029a3a0(Av1S8RnRelocTbl *a0, Av1S8RnPacked8 *a1, void **out0, u32 *out1) {
    av1_s8rn_0028df88(a0);
    *out0 = a0;
    *out1 = a1->f4;
    return 1;
}
s32 av1_s8rn_0029a400(Av1S8RnRelocTbl *a0, Av1S8RnPacked8 *a1, void **out0, u32 *out1) {
    av1_s8rn_0028df88(a0);
    *out0 = a0;
    *out1 = a1->f4;
    return 1;
}
s32 av1_s8rn_0029a460(Av1S8RnRelocTbl *a0, Av1S8RnPacked8 *a1, void **out0, u32 *out1) {
    av1_s8rn_0028df88(a0);
    *out0 = a0;
    *out1 = a1->f4;
    return 1;
}

void av1_s8rn_00286cc8(void *a0, const void *fmt, ...) {
#if defined(__mips__)
    char buf[0x400];
    void *ap = (void *)((u8 *)__builtin_next_arg(fmt) - 48);
    av1_s8rn_c_00383070_vppp(buf, fmt, ap);
    av1_s8rn_c_00286bd8_vppu(a0, buf, av1_s8rn_c_00381438_up(buf));
#else
    char buf[0x400];
    va_list ap;
    va_start(ap, fmt);
    av1_s8rn_c_00383070_vppp(buf, fmt, &ap);
    va_end(ap);
    av1_s8rn_c_00286bd8_vppu(a0, buf, av1_s8rn_c_00381438_up(buf));
#endif
}

void av1_s8rn_00282890(u8 *obj) {
#if !defined(__mips__)
    u8 *vt = AV1_S8RN_RD_PTR32(obj, 0);
    if (AV1_S8RN_RD_U8(obj, 0x1c) != 0U) {
        if (vt != NULL) {
            typedef void (*Fn)(void *);
            Fn fn = (Fn)AV1_S8RN_RD_FN32(vt, 0x64);
            if (fn != NULL) { fn(AV1_S8RN_OFF(obj, (s32)AV1_S8RN_RD_S16(vt, 0x60))); }
        }
    } else {
        AV1_S8RN_WR_U8(obj, 0x1c, 1U);
        if (vt != NULL) {
            typedef void (*Fn)(void *);
            Fn fn1 = (Fn)AV1_S8RN_RD_FN32(vt, 0x64);
            Fn fn2;
            if (fn1 != NULL) { fn1(AV1_S8RN_OFF(obj, (s32)AV1_S8RN_RD_S16(vt, 0x60))); }
            vt = AV1_S8RN_RD_PTR32(obj, 0);
            if (vt != NULL) {
                fn2 = (Fn)AV1_S8RN_RD_FN32(vt, 0x6c);
                if (fn2 != NULL) { fn2(AV1_S8RN_OFF(obj, (s32)AV1_S8RN_RD_S16(vt, 0x68))); }
            }
        }
    }
#else
    typedef void (*VtFn2890)(void *);
    typedef struct {
        u8 pad0[0x60];
        s16 d60;
        u16 pad62;
        VtFn2890 fn64;
        s16 d68;
        u16 pad6a;
        VtFn2890 fn6c;
    } Vt2890;
    typedef struct {
        Vt2890 *vt;
        u8 pad4[0x18];
        u8 f1c;
    } Obj2890;
    Obj2890 *o = (Obj2890 *)obj;
    if (o->f1c != 0U) {
        o->vt->fn64((u8 *)o + o->vt->d60);
    } else {
        o->f1c = 1U;
        o->vt->fn64((u8 *)o + o->vt->d60);
        o->vt->fn6c((u8 *)o + o->vt->d68);
    }
#endif
}

void av1_s8rn_0029a610(u8 *obj, void *a1) {
#if !defined(__mips__)
    s32 i;
    for (i = 0; i < AV1_S8RN_RD_S32(obj, 0); i++) {
        u8 *it = AV1_S8RN_OFF(obj, 4 + i * 0x10);
        if ((AV1_S8RN_RD_U8(it, 0x0d) & 2U) == 0U) {
            AV1_S8RN_WR_PTR32(it, 0, av1_s8rn_0028e020((Av1S8RnRelocTbl *)a1, (u32)(uintptr_t)AV1_S8RN_RD_PTR32(it, 0)));
        }
    }
#else
    typedef struct {
        void *f0;
        u8 pad4[9];
        u8 f0d;
        u8 pad0e[2];
    } ItemA610;
    typedef struct {
        s32 count;
        ItemA610 items[1];
    } ObjA610;
    ObjA610 *o = (ObjA610 *)obj;
    s32 i;
    ItemA610 *it = o->items;
    for (i = 0; i < o->count; i++, it++) {
        if ((it->f0d & 2U) == 0U) {
            it->f0 = av1_s8rn_0028e020((Av1S8RnRelocTbl *)a1, (u32)it->f0);
        }
    }
#endif
}

u32 av1_s8rn_0029d810(void) {
#if !defined(__mips__)
    u8 *g = av1_s8rn_g_004412d0;
    u16 v = AV1_S8RN_RD_U16(g, 0x26);
    if (v > 0x9fffU) {
        AV1_S8RN_WR_U8(g, 0x24, 1U);
        v = 0x9000U;
        AV1_S8RN_WR_U16(g, 0x26, v);
    }
    while (av1_s8rn_c_0029d8a0_iu((u32)v) != 0) {
        v = (u16)(v + 1U);
        AV1_S8RN_WR_U16(g, 0x26, v);
    }
    AV1_S8RN_WR_U16(g, 0x26, (u16)(v + 1U));
    return (u32)v;
#else
    typedef struct {
        u8 pad0[0x24];
        u8 f24;
        u8 pad25;
        u16 f26;
    } G4412D0_D810;
    if (((G4412D0_D810 *)av1_s8rn_g_004412d0)->f26 > 0x9fffU) {
        ((G4412D0_D810 *)av1_s8rn_g_004412d0)->f24 = 1U;
        ((G4412D0_D810 *)av1_s8rn_g_004412d0)->f26 = 0x9000U;
    }
    while (av1_s8rn_c_0029d8a0_iu((u32)((G4412D0_D810 *)av1_s8rn_g_004412d0)->f26) != 0) {
        ((G4412D0_D810 *)av1_s8rn_g_004412d0)->f26 = (u16)(((G4412D0_D810 *)av1_s8rn_g_004412d0)->f26 + 1U);
    }
    return (u32)(((G4412D0_D810 *)av1_s8rn_g_004412d0)->f26++);
#endif
}

void av1_s8rn_0029ff00(u8 *obj) {
#if !defined(__mips__)
    if (AV1_S8RN_RD_U8(obj, 1) == 8U) {
        void *p54 = AV1_S8RN_RD_PTR32(obj, 0x54);
        void *p58;
        if (p54 != NULL) {
            av1_s8rn_c_002a0f28_vp(p54);
            AV1_S8RN_WR_PTR32(obj, 0x54, NULL);
        }
        p58 = AV1_S8RN_RD_PTR32(obj, 0x58);
        if (p58 != NULL) {
            av1_s8rn_c_002a0f28_vp(p58);
            AV1_S8RN_WR_PTR32(obj, 0x58, NULL);
        }
    }
    AV1_S8RN_WR_U32(obj, 4, 0U);
    AV1_S8RN_WR_U16(obj, 2, 0U);
    av1_s8rn_c_0021f1c8_vpp(av1_s8rn_g_004412d0 + 0x0c, obj);
    av1_s8rn_c_0021f390_vpp(av1_s8rn_g_004412d0, obj);
#else
    typedef struct {
        u8 f0;
        u8 f1;
        u16 f2;
        u32 f4;
        u8 pad8[0x4c];
        void *f54;
        void *f58;
    } ObjFF00;
    ObjFF00 *o = (ObjFF00 *)obj;
    if (o->f1 == 8U) {
        if (o->f54 != NULL) {
            av1_s8rn_c_002a0f28_vp(o->f54);
            o->f54 = NULL;
        }
        if (o->f58 != NULL) {
            av1_s8rn_c_002a0f28_vp(o->f58);
            o->f58 = NULL;
        }
    }
    o->f4 = 0U;
    o->f2 = 0U;
    av1_s8rn_c_0021f1c8_vpp(av1_s8rn_g_004412d0 + 0x0c, o);
    av1_s8rn_c_0021f390_vpp(av1_s8rn_g_004412d0, o);
#endif
}

s32 av1_s8rn_0028bcc8(void *a0, u16 a1, char *a2) {
    char *dup;
    u32 len;
    if (av1_s8rn_c_0028bd78_iup((u32)a1, a2) != 0) {
        return 1;
    }
    dup = (char *)av1_s8rn_c_0021ca78_puu(av1_s8rn_c_00381438_up(a2) + 1U, 0x10U, 0U);
    av1_s8rn_c_0038131c_vpp(dup, a2);
    len = av1_s8rn_c_00381438_up(a2);
    return av1_s8rn_c_0028b628_v7(a0, (u32)a1, dup, 0xfffd, 1, 0, len + 1U);
}

typedef struct Av1S8RnNodeB158 Av1S8RnNodeB158;
typedef struct Av1S8RnSlotB158 {
    u32 f0;
    Av1S8RnNodeB158 *head;
} Av1S8RnSlotB158;
struct Av1S8RnNodeB158 {
    u8 pad0[0xc4];
    Av1S8RnNodeB158 *fc4;
    Av1S8RnNodeB158 *fc8;
    Av1S8RnNodeB158 *fcc;
    u8 pad_d0[8];
    struct {
        u8 pad0[0xc8];
        u8 fc8;
    } *fd8;
};

s32 av1_s8rn_0029b208(void *a0, Av1S8RnPacked8 *a1, void **out0, u32 *out1) {
    u32 sz = av1_s8rn_c_0028c0d0_up(a1);
    u32 r = av1_s8rn_c_0028d600_iuup(0x60U, sz, NULL);
    av1_s8rn_c_00298da0_vppp(a0, a0, AV1_S8RN_I2VP(r));
    av1_s8rn_c_00298f80_vp(a0);
    a1->f2 &= 0xfffeU;
    *out0 = a0;
    *out1 = a1->f4;
    return 1;
}

typedef struct Av1S8RnNodeB8C8 {
    struct Av1S8RnNodeB8C8 *next;
    void *val;
    u16 f8;
    u16 fa;
    struct Av1S8RnNodeB8C8 *sub;
} Av1S8RnNodeB8C8;

void av1_s8rn_0028b8c8(void *a0, void *a1) {
#if !defined(__mips__)
    (void)a0; (void)a1;
#else
    Av1S8RnNodeB8C8 *p = *(Av1S8RnNodeB8C8 **)av1_s8rn_g_00441188;
    Av1S8RnNodeB8C8 *q;
    while (p != NULL && a0 != p->val) {
        p = p->next;
    }
    if (p == NULL) {
        return;
    }
    q = p->sub;
    while (q != NULL && q->val != a1) {
        q = q->next;
    }
    if (q == NULL) {
        return;
    }
    if ((q->fa & 1U) != 0U) {
        av1_s8rn_c_0021d098_up(q->val);
    }
    av1_s8rn_c_0028b9d0_vp(q);
    av1_s8rn_c_0021f1c8_vpp(&p->sub, q);
    av1_s8rn_c_0021f390_vpp(av1_s8rn_g_0044119c, q);
#endif
}

void *av1_s8rn_0028b748(void *a0, u16 a1) {
#if !defined(__mips__)
    (void)a0; (void)a1; return NULL;
#else
    Av1S8RnNodeB8C8 *p = *(Av1S8RnNodeB8C8 **)(av1_s8rn_g_0044117c + 0x0c);
    while (p != NULL && p->val != a0) {
        p = p->next;
    }
    if (p != NULL) {
        return p;
    }
    p = (Av1S8RnNodeB8C8 *)av1_s8rn_c_0021f320_pp(av1_s8rn_g_0044117c);
    if (p != NULL) {
        av1_s8rn_c_0021f390_vpp(av1_s8rn_g_0044117c + 0x0c, p);
        p->val = a0;
        p->f8 = a1;
        p->fa = 0U;
        av1_s8rn_c_0021f030_vpi(&p->sub, 0);
        return p;
    }
    av1_s8rn_c_0028b400_vv();
    return NULL;
#endif
}

s32 av1_s8rn_0029a690(Av1S8RnRelocTbl *a0, Av1S8RnPacked8 *a1, void **out0, u32 *out1) {
    u16 i;
    av1_s8rn_0028df88(a0);
    for (i = 0U; (u32)i < (u32)a0->count; i++) {
        av1_s8rn_c_0029a8d0_vp(av1_s8rn_0028e020(a0, (u32)i));
    }
    a1->f2 &= 0xfffeU;
    *out0 = a0;
    *out1 = a1->f4;
    return 1;
}

s32 av1_s8rn_0029a770(Av1S8RnRelocTbl *a0, Av1S8RnPacked8 *a1, void **out0, u32 *out1) {
    u16 i;
    av1_s8rn_0028df88(a0);
    for (i = 0U; (u32)i < (u32)a0->count; i++) {
        av1_s8rn_c_0029aa40_vp(av1_s8rn_0028e020(a0, (u32)i));
    }
    a1->f2 &= 0xfffeU;
    *out0 = a0;
    *out1 = a1->f4;
    return 1;
}

s32 av1_s8rn_0029d140(s32 count) {
#if !defined(__mips__)
    (void)count; return 1;
#else
    typedef struct {
        u8 f0;
        u8 f1;
        u16 f2;
        u8 pad4[0x28];
    } ElemD140;
    typedef struct {
        u8 pad0[0x18];
        ElemD140 *elems;
        void *f1c;
        u8 pad20[4];
    } G4412A8;
    G4412A8 *g = (G4412A8 *)av1_s8rn_g_004412a8;
    av1_s8rn_c_00380e38_vpii(g, 0, 0x24);
    if (count == 0) {
        return 1;
    }
    {
        s32 i;
        ElemD140 *e;
        g->elems = (ElemD140 *)av1_s8rn_c_0021ca78_puu((u32)(count * 0x2c), 0x10U, 0U);
        av1_s8rn_c_0021f030_vpi(g, 0x28);
        av1_s8rn_c_0021f078_vppii(g, g->elems, count, 0x2c);
        av1_s8rn_c_0021f030_vpi((u8 *)g + 0x0c, 0x28);
        g->f1c = av1_s8rn_c_0021ca78_puu((u32)(count << 2), 0x10U, 0U);
        e = g->elems;
        for (i = 0; i < count; i++, e++) {
            e->f0 = 8U;
            e->f1 = 0U;
            e->f2 = 0U;
        }
    }
    return 1;
#endif
}

void av1_s8rn_0029cf48(u8 *obj) {
#if !defined(__mips__)
    (void)obj;
#else
    typedef struct {
        u32 f0;
        u8 pad4[0x40];
        u16 f44;
        u16 pad46;
        u8 *f48;
    } ObjCF48;
    ObjCF48 *o = (ObjCF48 *)obj;
    switch ((s32)(o->f44 & 7U)) {
    case 1:
        av1_s8rn_c_002ae948_vpi(o->f48 + 0x10, 0);
        av1_s8rn_c_002a1420_vp(o->f48);
        o->f48 = NULL;
        break;
    case 2:
        av1_s8rn_c_002aa0b8_vp(o->f48);
        o->f48 = NULL;
        break;
    case 4:
        av1_s8rn_c_0029ff90_vp(o->f48);
        o->f48 = NULL;
        break;
    default:
        break;
    }
    o->f0 = 0U;
    o->f44 = 0U;
    av1_s8rn_c_0021f1c8_vpp(av1_s8rn_g_00440c80 + 0x0c, o);
    av1_s8rn_c_0021f390_vpp(av1_s8rn_g_00440c80, o);
#endif
}

void av1_s8rn_0029d018(u32 a0, s32 flag) {
#if !defined(__mips__)
    (void)a0; (void)flag;
#else
    typedef struct {
        u32 f0;
        u8 pad4[0x40];
        u16 f44;
        u16 pad46;
        u8 *f48;
        u32 pad4c;
    } ElemD018;
    u32 idx = a0 & 0xffffU;
    ElemD018 *base = *(ElemD018 **)(av1_s8rn_g_00440c80 + 0x18);
    ElemD018 *e = &base[idx];
    if (e->f0 == a0 && flag != (s32)(((e->f44 >> 3) ^ 1U) & 1U)) {
        if (flag != 0) {
            e->f44 &= 0xfff7U;
        } else {
            e->f44 |= 8U;
        }
        switch ((s32)(e->f44 & 7U)) {
        case 1:
            if (flag != 0) {
                av1_s8rn_c_0028e390_vp(e->f48 + 0x10);
            } else {
                av1_s8rn_c_0028e3a0_vp(e->f48 + 0x10);
            }
            break;
        case 2:
            if (flag != 0) {
                av1_s8rn_c_002a8b38_vp(e->f48);
            } else {
                av1_s8rn_c_002a8ba0_vp(e->f48);
            }
            break;
        case 4:
            av1_s8rn_c_0029ffd0_vp(e->f48);
            break;
        default:
            break;
        }
    }
#endif
}

s32 av1_s8rn_00282f70(u8 *obj, u8 *arg) {
#if !defined(__mips__)
    (void)obj; (void)arg; return 1;
#else
    typedef void (*VtFn2F70)(void *, void *, s32, void *);
    typedef struct {
        u8 pad0[0x10];
        s16 d10;
        u16 pad12;
        VtFn2F70 fn14;
    } Vt2F70;
    typedef struct {
        Vt2F70 *vt;
        u32 pad4;
        s32 n8;
        s32 nc;
    } Obj2F70;
    typedef struct {
        u32 pad0;
        void *f4;
        void *f8;
        s32 fc;
        u8 f10[4];
    } Arg2F70;
    Obj2F70 *o = (Obj2F70 *)obj;
    Arg2F70 *a = (Arg2F70 *)arg;
    s32 i;
    if (a->fc != 0) {
        for (i = 0; i < o->nc; i++) {
            o->vt->fn14((u8 *)o + o->vt->d10, a->f4, i, a->f10);
        }
    } else {
        for (i = 0; i < o->n8; i++) {
            o->vt->fn14((u8 *)o + o->vt->d10, (void *)i, (s32)a->f8, a->f10);
        }
    }
    return 1;
#endif
}

s32 av1_s8rn_0028cfa0(u8 *obj, s32 flag) {
#if !defined(__mips__)
    (void)obj; (void)flag; return 1;
#else
    typedef struct {
        u16 f0;
        u16 f2;
        void *f4;
        u8 pad8[8];
        u8 f10;
    } ObjCFA0;
    ObjCFA0 *o = (ObjCFA0 *)obj;
    u16 id;
    s32 p;
    if (o != NULL) {
        if ((o->f10 & 1U) != 0U && flag == 0) {
            return 0;
        }
        av1_s8rn_c_002a2cd0_vui((u32)o->f2, 0);
        av1_s8rn_c_0029d7b8_vu((u32)o->f0);
        p = av1_s8rn_c_0028bc20_i8(o, 0xfffeU, NULL, 0, (s32)&id, 0, NULL, 0);
        while (p != 0) {
            av1_s8rn_c_0028d090_vpu((void *)p, (u32)id);
            p = av1_s8rn_c_0028bca0_iv();
        }
        if (o->f4 != NULL) {
            av1_s8rn_c_0021d098_up(o->f4);
        }
        av1_s8rn_c_0028b818_vp(o);
        av1_s8rn_c_0021d098_up(o);
    }
    return 1;
#endif
}

void av1_s8rn_0028e3b0(u8 *obj) {
#if !defined(__mips__)
    (void)obj;
#else
    typedef struct {
        void *f0;
        u32 f4;
    } SlotE3B0;
    typedef struct {
        u8 f0;
        u8 f1;
        u8 pad2[0x7a];
        SlotE3B0 slots[2];
        u8 pad8c[0x14];
        void *fa0;
    } ObjE3B0;
    ObjE3B0 *o = (ObjE3B0 *)obj;
    s32 i;
    if (o->fa0 != NULL) {
        av1_s8rn_c_0028f398_vpi(o->fa0, 3);
        o->fa0 = NULL;
    }
    if ((o->f1 & 0x20U) == 0U) {
        for (i = 0; i < 2; i++) {
            if (av1_s8rn_c_0028e668_ipi(o, i) != 0) {
                if (o->slots[i].f0 != NULL) {
                    av1_s8rn_c_00377868_vp(o->slots[i].f0);
                    av1_s8rn_c_00380e38_vpii(&o->slots[i], 0, 8);
                }
                av1_s8rn_c_00380e38_vpii(&o->slots[i], 0, 8);
            }
        }
    }
#endif
}

void av1_s8rn_00299be8(u8 *base, u8 *node, void *a2, void *a3, u32 *mask) {
#if !defined(__mips__)
    (void)base; (void)node; (void)a2; (void)a3; (void)mask;
#else
    typedef struct {
        u8 pad0[0x80];
        s32 f80;
        s32 f84;
        u8 pad88[0x38];
        u32 fc0;
        void *fc4;
        u8 fc8;
    } Node9BE8;
    Node9BE8 *n = (Node9BE8 *)node;
    if (n->fc8 < 0x20U) {
        *mask |= (1U << n->fc8);
    }
    n->fc4 = a2;
    n->fc0 = 0U;
    if (n->f80 != 0) {
        u8 *child = base + (n->f80 * 0xf0);
        n->f80 = (s32)child;
        av1_s8rn_00299be8(base, child, n, a3, mask);
    }
    if (n->f84 != 0) {
        u8 *sib = base + (n->f84 * 0xf0);
        n->f84 = (s32)sib;
        av1_s8rn_00299be8(base, sib, a2, a3, mask);
    }
#endif
}

void *av1_s8rn_0028d828(u8 *arg) {
#if !defined(__mips__)
    (void)arg; return NULL;
#else
    typedef struct {
        void *f0;
        void *f4;
    } ArgD828;
    ArgD828 *a = (ArgD828 *)arg;
    void *it = av1_s8rn_c_0028ba78_pi(0x0c);
    while (it != NULL) {
        if (a->f4 != NULL) {
            void *t = av1_s8rn_c_0028d5c0_p4(0x62U, "1000", it, 0);
            if (t != NULL && av1_s8rn_0028e020((Av1S8RnRelocTbl *)t, 0U) == a->f4) {
                return it;
            }
        } else {
            if (a->f0 == av1_s8rn_c_0028d5c0_p4(0x21U, "1000", it, 0) ||
                a->f0 == av1_s8rn_c_0028d5c0_p4(0x20U, "1000", it, 0) ||
                a->f0 == av1_s8rn_c_0028d5c0_p4(0x27U, "1000", it, 0)) {
                return it;
            }
        }
        it = av1_s8rn_c_0028baa0_pv();
    }
    return NULL;
#endif
}

s32 av1_s8rn_0022d1b0(const char *s) {
    s32 lim = (s32)av1_s8rn_c_00381438_up(s) - 1;
    s32 i;
    if (lim <= 0) {
        return 0;
    }
    for (i = 0; i < lim; i++) {
        if (s[i] == '\\') {
            return 1;
        }
    }
    return 0;
}

s32 av1_s8rn_00299d18(u8 *obj, u8 *a1, void *a2) {
#if !defined(__mips__)
    (void)obj;
    (void)a1;
    (void)a2;
    return 1;
#else
    typedef struct Node9D18 {
        u32 pad0;
        void *f4;
        struct Node9D18 *f8;
    } Node9D18;
    typedef struct {
        void *p;
        u32 pad;
    } Pair9D18;
    typedef struct {
        u8 pad0[0x38];
        void *f38;
        u8 f3c[0x18];
        u8 f54[0x24];
        u8 f78[0x10];
        u32 f88;
        u32 pad8c;
        u32 f90;
        Pair9D18 f94[1];
    } Obj9D18;
    Obj9D18 *o = (Obj9D18 *)obj;
    Node9D18 *cur = ((Node9D18 *)a1)->f4;
    u32 i;
    for (i = 0U; i < o->f88; i++) {
        cur = cur->f8;
    }
    o->f88 = (u32)cur;
    for (i = 0U; i < o->f90; i++) {
        o->f94[i].p = av1_s8rn_0028e020((Av1S8RnRelocTbl *)a2, (u32)o->f94[i].p);
    }
    o->f38 = av1_s8rn_c_0023e8c8_v4(av1_s8rn_c_0021d158_pu(0x28U), o->f54, o->f78, o->f3c);
    return 1;
#endif
}

u8 av1_s8rn_00270cb8(u8 *obj, u32 val) {
#if !defined(__mips__)
    (void)obj;
    (void)val;
    return 0U;
#else
    typedef struct {
        u8 pad0[0xb0];
    } ElemCB8;
    typedef struct {
        u8 pad0[0x38];
        ElemCB8 *f38;
        u32 f3c;
        u8 f40;
        u8 pad41[3];
        void *f44;
    } ObjCB8;
    ObjCB8 *o = (ObjCB8 *)obj;
    if (o->f40 != val) {
        if (val != 0U) {
            av1_s8rn_c_002b2d18_vi(0x44);
        } else {
            u32 i;
            for (i = 0U; i < o->f3c; i++) {
                av1_s8rn_c_0026fd00_vp(&o->f38[i]);
            }
            av1_s8rn_c_002b2d60_vi(0x44);
        }
        o->f40 = (u8)val;
    }
    if (o->f40 == 0U) {
        av1_s8rn_c_002b2cd8_vp(o->f44);
    }
    return o->f40;
#endif
}

f32 av1_s8rn_0027b958(u8 *obj, s32 x, s32 y, f32 *out) {
#if !defined(__mips__)
    (void)obj;
    (void)x;
    (void)y;
    (void)out;
    return 0.0f;
#else
    typedef struct {
        u8 pad0[0x174];
        s32 f174;
        u8 pad178[0x10];
        f32 *f188;
    } ObjB958;
    ObjB958 *o = (ObjB958 *)obj;
    if (x < 0 || x >= o->f174 || y < 0 || y >= o->f174) {
        return 0.0f;
    }
    *out += 1.0f;
    {
        f32 *p = o->f188;
        p += y * o->f174 + x;
        return *p;
    }
#endif
}

void av1_s8rn_002531c8(void) {
#if defined(__mips__)
    typedef struct {
        u32 f0;
        u32 pad4;
        u32 pad8;
        u32 fc;
        u8 pad10[0x14];
    } Item531C8;
    typedef struct Node531C8 {
        struct Node531C8 *f0;
        u8 pad4[0x30];
        u8 f34;
        u8 pad35[0xf];
        u32 f44;
        Item531C8 *f48;
    } Node531C8;
    typedef struct {
        u8 pad0[0x70];
        u32 f70;
    } G5700_31C8;
    typedef struct {
        u8 pad0[0xc4];
        Node531C8 *fc4;
    } G4374B0_31C8;
    Node531C8 *n;
    av1_s8rn_c_0025ab20_vv();
    av1_s8rn_c_002548c0_vv();
    av1_s8rn_c_0025beb8_vp(av1_s8rn_g_004374b0);
    av1_s8rn_c_0025bcf8_vp(av1_s8rn_g_004374b0);
    n = ((G4374B0_31C8 *)av1_s8rn_g_004374b0)->fc4;
    while (n != NULL) {
        if (n->f34 != 0U) {
            u32 i;
            for (i = 0U; i < n->f44; i++) {
                Item531C8 *it = (Item531C8 *)((i * 0x24U) + (u32)n->f48);
                if (it->fc != 0U) {
                    u32 val = it->f0;
                    G5700_31C8 *g = (G5700_31C8 *)av1_s8rn_g_003e5700;
                    if (val < g->f70) {
                        g->f70 = val;
                    }
                }
            }
        }
        n = n->f0;
    }
#endif
}

s32 av1_s8rn_0024bba0(u8 *obj) {
#if !defined(__mips__)
    (void)obj;
    return 0;
#else
    typedef struct {
        u8 pad0[0x50];
        u32 f50;
        u32 f54;
        u32 f58;
        u32 f5c;
        u32 f60;
        u32 f64;
        u8 pad68[8];
    } ElemBBA0;
    typedef struct {
        u8 pad0[0x24];
        s32 f24;
        u32 pad28;
        ElemBBA0 *f2c;
    } SubBBA0;
    typedef struct {
        u8 pad0[0x0c];
        SubBBA0 *fc;
        u32 pad10;
        SubBBA0 *f14;
    } ObjBBA0;
    ObjBBA0 *o = (ObjBBA0 *)obj;
    s32 cnt;
    s32 i;
    if (o->f14 == NULL) {
        return 0;
    }
    if (o->f14->f24 > 0) {
        return 1;
    }
    cnt = o->fc->f24;
    for (i = 0; i < cnt; i++) {
        ElemBBA0 *e = &o->fc->f2c[i];
        e->f5c = av1_s8rn_c_0024bc68_uuu(o, e->f50, e->f54);
        e->f60 = av1_s8rn_c_0024bc68_uuu(o, e->f54, e->f58);
        e->f64 = av1_s8rn_c_0024bc68_uuu(o, e->f58, e->f50);
    }
    return 1;
#endif
}

void av1_s8rn_00258488(u8 *obj, u32 target) {
#if !defined(__mips__)
    (void)obj;
    (void)target;
#else
    typedef struct {
        u32 f0;
        u8 pad4[0x14];
    } Elem8488;
    typedef struct {
        u8 pad0[0x18];
        u32 f18;
        u32 f1c;
        u8 pad20[0x0c];
        Elem8488 *f2c;
    } Sub8488;
    typedef struct {
        u8 pad0[0x14];
        Sub8488 *f14;
    } Obj8488;
    Obj8488 *o = (Obj8488 *)obj;
    u32 i;
    for (i = 0U; i < o->f14->f18; i++) {
        Elem8488 *arr = o->f14->f2c;
        if (arr[i].f0 == target) {
            av1_s8rn_c_00380d34_vppi(&arr[i], &arr[i + 1], (s32)((o->f14->f1c - i) * 0x18U));
            o->f14->f18--;
        }
    }
#endif
}

void av1_s8rn_002467b0(u8 *node) {
#if !defined(__mips__)
    (void)node;
#else
    typedef struct {
        u8 pad0[0x10];
        u32 f10;
        u32 f14;
        u32 f18;
        u32 f1c;
        u32 f20;
        u32 f24;
    } Node67B0;
    Node67B0 *n = (Node67B0 *)node;
    if (n->f20 != 0U) {
        u32 i;
        n->f20 = (u32)n + n->f20;
        for (i = 0U; i < n->f24; i++) {
            av1_s8rn_c_00246880_vp((u8 *)n->f20 + i * 0x5cU);
        }
    }
    if (n->f10 != 0U) {
        n->f10 = (u32)n + n->f10;
        av1_s8rn_002467b0((u8 *)n->f10);
    }
    if (n->f14 != 0U) {
        n->f14 = (u32)n + n->f14;
        av1_s8rn_002467b0((u8 *)n->f14);
    }
    if (n->f18 != 0U) {
        n->f18 = (u32)n + n->f18;
        av1_s8rn_002467b0((u8 *)n->f18);
    }
    if (n->f1c != 0U) {
        u32 p = (u32)n + n->f1c;
        n->f1c = p;
        av1_s8rn_002467b0((u8 *)p);
    }
#endif
}

void *av1_s8rn_00245ee8(void *dst, u32 a1, u32 *counts, u8 *base) {
#if !defined(__mips__)
    (void)dst;
    (void)a1;
    (void)counts;
    (void)base;
    return dst;
#else
    typedef struct {
        u32 f0;
        u8 *f4;
    } Entry5EE8;
    typedef struct {
        u32 f0;
        Entry5EE8 f4[32];
        s32 f104;
    } Out5EE8;
    Out5EE8 *o = (Out5EE8 *)dst;
    s32 i = 0;
    u32 *p = counts + 1;
    o->f0 = a1;
    o->f104 = 0;
    for (; i < 0x20; i++, p++) {
        if (*p != 0U) {
            o->f4[o->f104].f4 = base;
            o->f4[o->f104].f0 = 1U << i;
            av1_s8rn_002467b0(o->f4[o->f104].f4);
            base += *p;
            o->f104++;
        }
    }
    return o;
#endif
}

void av1_s8rn_00272a70(u8 *obj, s32 flags) {
#if !defined(__mips__)
    (void)obj;
    (void)flags;
#else
    typedef struct Node2A70 {
        struct Node2A70 *f0;
        struct Node2A70 *f4;
        struct {
            u8 pad0[8];
            s16 d8;
            u16 pada;
            void (*fn)(void *, s32);
        } *vt;
    } Node2A70;
    typedef struct {
        Node2A70 *f0;
        Node2A70 *f4;
        u8 f8;
        u8 pad9[3];
        s32 fc;
    } List2A70;
    List2A70 *list = (List2A70 *)obj;
    if (list->f8 != 0U) {
        while (list->f0 != NULL) {
            Node2A70 *n = list->f0;
            list->f0 = n->f4;
            if (list->f4 == n) {
                list->f4 = n->f0;
            } else {
                n->f4->f0 = n->f0;
            }
            if (list->f8 != 0U) {
                if (n != NULL) {
                    n->vt->fn((u8 *)n + n->vt->d8, 3);
                }
            } else {
                n->f0 = NULL;
                n->f4 = NULL;
            }
            list->fc--;
        }
    }
    if ((flags & 1) != 0) {
        av1_s8rn_c_0021d2b8_vp(list);
    }
#endif
}

void av1_s8rn_00273840(u8 *obj, s32 flags) {
#if !defined(__mips__)
    (void)obj;
    (void)flags;
#else
    typedef struct Node3840 {
        struct {
            u8 pad0[8];
            s16 d8;
            u16 pada;
            void (*fn)(void *, s32);
        } *vt;
        u8 pad4[0x78];
        struct Node3840 *f7c;
        struct Node3840 *f80;
    } Node3840;
    typedef struct {
        Node3840 *f0;
        Node3840 *f4;
        u8 f8;
        u8 pad9[3];
        s32 fc;
    } List3840;
    typedef struct {
        u32 pad0;
        void *f4;
        u8 pad8[0x38];
        List3840 f40;
    } Obj3840;
    Obj3840 *o = (Obj3840 *)obj;
    List3840 *list;
    if (o->f4 != NULL) {
        av1_s8rn_c_0021d348_vp(o->f4);
    }
    list = &o->f40;
    if (list->f8 != 0U && o->f40.f0 != NULL) {
        do {
            Node3840 *n = list->f0;
            list->f0 = n->f7c;
            if (list->f4 == n) {
                list->f4 = n->f80;
            } else {
                n->f7c->f80 = n->f80;
            }
            if (list->f8 != 0U) {
                if (n != NULL) {
                    n->vt->fn((u8 *)n + n->vt->d8, 3);
                }
            } else {
                n->f80 = NULL;
                n->f7c = NULL;
            }
            list->fc--;
        } while (list->f0 != NULL);
    }
    if ((flags & 1) != 0) {
        av1_s8rn_c_0021d2b8_vp(o);
    }
#endif
}

s16 av1_s8rn_00253a88(s32 a0, f32 scale) {
#if !defined(__mips__)
    (void)a0;
    (void)scale;
    return 0;
#else
    typedef struct {
        u8 pad0[0x54];
        u32 f54;
        u32 pad58;
        u32 f5c;
    } G5700_3A88;
    typedef struct {
        u8 pad0[0x0a];
        s16 fa;
        s16 fc;
    } G4374B0_3A88;
    G5700_3A88 *g = (G5700_3A88 *)av1_s8rn_g_003e5700;
    u32 diff = g->f5c - g->f54;
    s32 n = av1_s8rn_c_002126d0_if((f32)diff * scale);
    s32 rem = n & 0x1f;
    if (rem != 0) {
        n += 0x20;
        n -= rem;
    }
    if (a0 == 0) {
        av1_s8rn_c_00253a48_vu((u32)n);
        return ((G4374B0_3A88 *)av1_s8rn_g_004374b0)->fc;
    }
    return ((G4374B0_3A88 *)av1_s8rn_g_004374b0)->fa;
#endif
}

void av1_s8rn_0024f7b0(void) {
#if defined(__mips__)
    if ((*(volatile u32 *)0x10009000U & 0x100U) != 0U) {
        while ((*(volatile u32 *)0x10009000U & 0x100U) != 0U) {
        }
    }
    while ((*(volatile u32 *)0x1000a000U & 0x100U) != 0U) {
    }
    *(volatile u32 *)0x1000a010U = (u32)av1_s8rn_g_004373e0;
    *(volatile u32 *)0x1000a020U = 0xdU;
    *(volatile u32 *)0x1000a000U = 0x101U;
    if ((*(volatile u32 *)0x1000a000U & 0x100U) != 0U) {
        while ((*(volatile u32 *)0x1000a000U & 0x100U) != 0U) {
        }
    }
#endif
}

void av1_s8rn_00229c58(u8 *obj, void *a1) {
#if !defined(__mips__)
    (void)obj;
    (void)a1;
#else
    typedef Av1S8RnU128 Vec9C58;
    typedef struct {
        u8 pad0[0x30];
        struct {
            u8 pad0[0x58];
            s16 d58;
            u16 pad5a;
            Vec9C58 *(*fn)(void *);
        } *vt;
    } Sub9C58;
    typedef struct {
        u8 pad0[0x10];
        Sub9C58 *f10;
        u8 pad14[0x0c];
        u8 f20[1];
    } Obj9C58;
    Obj9C58 *o = (Obj9C58 *)obj;
    Sub9C58 *s = o->f10;
    Vec9C58 v = *s->vt->fn((u8 *)s + s->vt->d58);
    av1_s8rn_c_002269d0_v4(o->f20, &v, av1_s8rn_g_700023d0, a1);
#endif
}

s32 av1_s8rn_00267820(void **obj, const char *name) {
#if !defined(__mips__)
    (void)obj;
    (void)name;
    return 1;
#else
    typedef struct {
        u64 q;
    } Str8_7820;
    char buf[0x70];
    s32 i;
    *(Str8_7820 *)buf = *(const Str8_7820 *)av1_s8rn_g_00429020;
    av1_s8rn_c_00380ef8_vpp(buf, name);
    for (i = 0; buf[i] != '\0'; i++) {
        if (buf[i] == '.') {
            buf[i] = '\0';
            break;
        }
    }
    av1_s8rn_c_00380ef8_vpp(buf, av1_s8rn_g_00429028);
    av1_s8rn_c_002c6828_ip(*obj, buf);
    return 1;
#endif
}

const char *av1_s8rn_0022cd78(u32 a0, void *tbl, char *dst, s32 max_len, char *out_delim) {
#if !defined(__mips__)
    (void)a0;
    (void)tbl;
    (void)dst;
    (void)max_len;
    (void)out_delim;
    return NULL;
#else
    const char *p = av1_s8rn_c_0022ce70_pp((const char *)a0);
    s32 d;
    while (*p != '\0' && av1_s8rn_c_0022ce28_ii((s32)*p, tbl) == 0 && max_len > 0) {
        max_len--;
        *dst++ = *p++;
    }
    *dst = '\0';
    d = av1_s8rn_c_0022ce28_ii((s32)*p, tbl);
    if (out_delim != NULL) {
        *out_delim = (char)d;
    }
    if (d != 0) {
        p++;
    }
    return av1_s8rn_c_0022ce70_pp(p);
#endif
}

void av1_s8rn_00253358(void) {
#if defined(__mips__)
    typedef struct Node3358 {
        struct Node3358 *f0;
    } Node3358;
    typedef struct {
        u8 pad0[0xd0];
        Node3358 *fd0;
    } G4374B0_3358;
    Node3358 *n;
    s16 val;
    av1_s8rn_c_00222528_vv();
    av1_s8rn_c_0025ae58_vp(av1_s8rn_g_004374b0);
    val = (s16)(s32)(av1_s8rn_g_0043f9bc * 1000.0f);
    n = ((G4374B0_3358 *)av1_s8rn_g_004374b0)->fd0;
    while (n != NULL) {
        av1_s8rn_c_00252c58_vpi(n, (s32)val);
        n = n->f0;
    }
#endif
}

void *av1_s8rn_00277af0(u8 *obj) {
#if !defined(__mips__)
    (void)obj;
    return obj;
#else
    typedef struct {
        u32 f0;
        u32 f4;
        f32 f8;
        f32 fc;
    } Vec7AF0;
    typedef struct {
        u32 f0;
        u32 f4;
        u32 f8;
        u32 fc;
        u8 f10;
        u8 f11;
    } Tail7AF0;
    typedef struct {
        void *f0;
        u8 pad4[0x138];
        u8 f13c;
        u8 pad13d[3];
        u32 f140;
        Vec7AF0 f144;
        u8 pad154[0x20];
        u8 f174[0x18];
        u32 f18c;
        u32 f190;
        u32 f194;
        u32 f198;
        u8 pad19c[4];
        u8 f1a0;
        u8 pad1a1[3];
        u8 f1a4[0x18];
        u8 f1bc[0x1c];
        u8 f1d8[4];
        s16 f1dc;
        u16 pad1de;
        u8 f1e0[0x18];
        Tail7AF0 f1f8;
    } Obj7AF0;
    Obj7AF0 *o = (Obj7AF0 *)obj;
    f32 one = 1.0f;
    Vec7AF0 *v;
    Tail7AF0 *t;
    o->f0 = av1_s8rn_g_004102f0;
    v = &o->f144;
    o->f13c = 0U;
    o->f140 = 0U;
    v->f0 = 0U;
    v->f8 = one;
    v->fc = one;
    v->f4 = 0U;
    av1_s8rn_c_00282908_vp(o->f174);
    o->f18c = 0U;
    o->f190 = 0U;
    o->f194 = 0U;
    o->f198 = 0U;
    o->f1a0 = 0U;
    av1_s8rn_c_00282968_vp(o->f1a4);
    av1_s8rn_c_00258298_vp(o->f1bc);
    av1_s8rn_c_0025d278_vp(o->f1d8);
    av1_s8rn_c_00282908_vp(o->f1e0);
    t = &o->f1f8;
    t->f0 = 0U;
    t->f4 = 0U;
    t->f8 = 0U;
    t->fc = 4U;
    t->f10 = 0U;
    t->f11 = 0U;
    o->f1dc = 0;
    return o;
#endif
}

void av1_s8rn_00277ba8(u8 *obj, s32 flags) {
#if !defined(__mips__)
    (void)obj;
    (void)flags;
#else
    typedef struct {
        void *f0;
        u8 pad4[0x150];
        void *f154;
        u8 pad158[0x1c];
        u8 f174[0x30];
        u8 f1a4[0x18];
        u8 f1bc[0x1c];
        u8 f1d8[4];
        s16 f1dc;
        u16 pad1de;
        u8 f1e0[0x18];
        void *f1f8;
    } Obj7BA8;
    Obj7BA8 *o = (Obj7BA8 *)obj;
    o->f0 = av1_s8rn_g_004102f0;
    av1_s8rn_c_0027b940_vp(o);
    av1_s8rn_c_00277c88_vp(o);
    if (o->f154 != NULL) {
        av1_s8rn_c_0021d348_vp(o->f154);
    }
    if (o->f1dc != 0) {
        av1_s8rn_c_0025abc8_vui((u32)(u16)o->f1dc, 0);
    }
    if (o->f1f8 != NULL) {
        av1_s8rn_c_0021d2b8_vp(o->f1f8);
    }
    av1_s8rn_c_00282918_vpi(o->f1e0, 2);
    av1_s8rn_c_0025d288_vpi(o->f1d8, 2);
    av1_s8rn_c_002582c0_vpi(o->f1bc, 2);
    av1_s8rn_c_00282978_vpi(o->f1a4, 2);
    av1_s8rn_c_00282918_vpi(o->f174, 2);
    o->f0 = av1_s8rn_g_00410420;
    if ((flags & 1) != 0) {
        av1_s8rn_c_0021d2b8_vp(o);
    }
#endif
}

void av1_s8rn_0025beb8(u8 *obj) {
#if !defined(__mips__)
    (void)obj;
#else
    typedef struct {
        u8 pad0[0x64];
        u32 f64;
        u32 f68;
    } G5700_BEB8;
    typedef struct {
        u32 pad0;
        u16 f4;
    } ObjBEB8;
    s8 buf[0x100];
    s32 i;
    u32 id;
    av1_s8rn_c_002174f0_vpi(av1_s8rn_g_0040f678, ((G5700_BEB8 *)av1_s8rn_g_003e5700)->f68);
    av1_s8rn_c_00380e38_vpii(buf, 0xff, 0x100);
    for (i = 0xfc; i >= 0; i -= 4) {
        buf[i + 3] = -0x80;
    }
    av1_s8rn_c_0038b6e0_vi(0);
    id = av1_s8rn_c_0025ab70_uv();
    ((ObjBEB8 *)obj)->f4 = (u16)id;
    av1_s8rn_c_0025c428_v7((u32)((ObjBEB8 *)obj)->f4, 0, ((G5700_BEB8 *)av1_s8rn_g_003e5700)->f68, 8, 8, buf, 0);
    ((G5700_BEB8 *)av1_s8rn_g_003e5700)->f64 = ((G5700_BEB8 *)av1_s8rn_g_003e5700)->f68 =
        ((G5700_BEB8 *)av1_s8rn_g_003e5700)->f68 + 1U;
#endif
}

void av1_s8rn_00253f48(u8 *obj) {
#if !defined(__mips__)
    (void)obj;
#else
    typedef struct {
        u8 pad0[0xc];
        s32 fc;
    } Obj3F48;
    s32 n = ((Obj3F48 *)obj)->fc;
    if (n > 0) {
        do {
            n--;
        } while (n != 0);
    }
#endif
}

u64 av1_s8rn_0025c348(u32 tbp, u32 tbw, u32 psm, u32 tw_in, u32 th_in, u32 tcc, u32 tfx) {
    u64 tw = 0ULL;
    u64 th = 0ULL;
    while (tw_in >= 2U) {
        tw_in >>= 1;
        tw++;
    }
    while (th_in >= 2U) {
        th_in >>= 1;
        th++;
    }
    return (u64)tbp | ((u64)(tbw >> 6) << 14) | ((u64)psm << 20) | (tw << 26) | (th << 30) |
           ((u64)(tcc & 0xffU) << 34) | ((u64)tfx << 35);
}

u32 av1_s8rn_002235a0(s32 (*fn)(void)) {
#if !defined(__mips__)
    (void)fn;
    return 0U;
#else
    u32 start;
    __asm__ volatile("mfc0 %0, $9" : "=r"(start));
    while (1) {
        u32 now;
        __asm__ volatile("mfc0 %0, $9" : "=r"(now));
        if (now - start > 0x08ca0000U) {
            av1_s8rn_c_0036c8b8_vi(1);
            av1_s8rn_c_0036ccb0_vv();
            av1_s8rn_c_0036cbb0_vv();
            av1_s8rn_c_0036cc80_vv();
            av1_s8rn_c_0036a7d0_vv();
            av1_s8rn_c_00222388_vv();
            break;
        }
        if (fn() == 0) {
            break;
        }
    }
    {
        u32 end;
        __asm__ volatile("mfc0 %0, $9" : "=r"(end));
        return end - start;
    }
#endif
}

void av1_s8rn_00253438(s32 a0) {
#if !defined(__mips__)
    (void)a0;
#else
    typedef struct {
        u8 pad0[0x68];
        u32 f68;
        u32 pad6c;
        u32 f70;
    } G5700_3438;
    G5700_3438 *g = (G5700_3438 *)av1_s8rn_g_003e5700;
    if (g->f68 >= g->f70) {
        av1_s8rn_c_002174f0_vp4(av1_s8rn_g_0040f308);
        av1_s8rn_c_002174f0_vp4(av1_s8rn_g_0040f358, g->f68, g->f70, (g->f68 - g->f70) << 8);
        av1_s8rn_c_002174f0_vp4(av1_s8rn_g_0040f308);
    } else if (a0 != 0) {
        av1_s8rn_c_002174f0_vp4(av1_s8rn_g_0040f3a0);
        av1_s8rn_c_002174f0_vp4(av1_s8rn_g_0040f3f0, g->f68, g->f70, (g->f70 - g->f68) << 8);
        av1_s8rn_c_002174f0_vp4(av1_s8rn_g_0040f438);
    }
#endif
}

char *av1_s8rn_00287708(char *dst, const char *dir, const char *fname, const char *ext) {
    if (dir == NULL) {
        dst[0] = '\0';
    } else {
        av1_s8rn_c_0038131c_vpp(dst, dir);
        if (dst[av1_s8rn_c_00381438_up(dst) - 1U] != '\\') {
            av1_s8rn_c_00380ef8_vpp(dst, av1_s8rn_g_00429678);
        }
    }
    av1_s8rn_c_00380ef8_vpp(dst, fname);
    if (ext != NULL) {
        if (av1_s8rn_c_00287628_ip(dst) != 0) {
            av1_s8rn_c_002876a8_vp(dst);
        }
        if (ext[0] != '.') {
            av1_s8rn_c_00380ef8_vpp(dst, av1_s8rn_g_00429680);
        }
        av1_s8rn_c_00380ef8_vpp(dst, ext);
    }
    return dst;
}

void av1_s8rn_0022d0d0(u8 *obj, const char *src, char *dst) {
#if !defined(__mips__)
    (void)obj;
    (void)src;
    (void)dst;
#else
    typedef struct {
        u8 pad0[0x24];
        const char *f24;
    } ObjD0D0;
    ObjD0D0 *o = (ObjD0D0 *)obj;
    s32 len;
    const char *p;
    {
        const char *pfx;
        if (av1_s8rn_c_0022d1b0_ip(src) != 0 || (pfx = o->f24) == NULL) {
            av1_s8rn_c_0038131c_vpp(dst, src);
        } else {
            av1_s8rn_c_0038131c_vpp(dst, pfx);
            av1_s8rn_c_00380ef8_vpp(dst, src);
        }
    }
    av1_s8rn_c_0022ceb0_vp(dst);
    len = (s32)av1_s8rn_c_00381438_up(dst) - 5;
    for (p = dst + ((len > -1) * len); *p != '\0'; p++) {
        if (*p == '.') {
            return;
        }
    }
    av1_s8rn_c_00380ef8_vpp(dst, av1_s8rn_g_00428570);
#endif
}

void *av1_s8rn_0025dc70(void *a0, void *a1, void *a2) {
#if !defined(__mips__)
    (void)a0;
    (void)a1;
    (void)a2;
    return NULL;
#else
    typedef struct {
        u8 pad0[0x90];
        void *f90;
        u8 pad94[0x94];
        u8 f128[0x18];
    } ItemDC70;
    OPENTAK_ALIGNED(16) u8 buf[0x790];
    s32 i;
    for (i = 5; i != -1; i--) {
    }
    av1_s8rn_c_0025e300_vpp(a0, buf);
    if (av1_s8rn_c_0025e460_i4(a0, a1, a2, buf) != 0) {
        ItemDC70 *it = (ItemDC70 *)av1_s8rn_c_0025e540_ppp(a0, buf);
        if (it != NULL) {
            av1_s8rn_g_00440f30[0x2e] = 1U;
            av1_s8rn_c_002ae3e8_vpii(it->f90, 0, 0);
            av1_s8rn_g_00440f30[0x2e] = 0U;
            av1_s8rn_c_00381908_vppi(it->f128, a2, 0x20);
            return av1_s8rn_c_0025dbb0_ppp(a0, it);
        }
    }
    return NULL;
#endif
}

void av1_s8rn_00271318(u8 *obj) {
#if !defined(__mips__)
    (void)obj;
#else
    typedef struct {
        s32 key;
        u8 pad4[0x10];
    } Elem71318;
    typedef struct {
        Elem71318 arr[4];
        s32 f50;
    } Obj71318;
    Obj71318 *o = (Obj71318 *)obj;
    s32 i;
    for (i = 0; i < o->f50; i++) {
        Elem71318 *pi = &o->arr[i];
        s32 j;
        for (j = i; j < o->f50; j++) {
            Elem71318 *pj = &o->arr[j];
            if (pj->key < pi->key) {
                Elem71318 tmp = *pi;
                *pi = *pj;
                *pj = tmp;
            }
        }
    }
#endif
}
