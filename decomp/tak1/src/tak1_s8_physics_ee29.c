#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 8 C++ Runtime & RTTI Unit (ee-gcc -O2 -G0 -fno-common). */

#if defined(__mips__)
typedef s32 av1_s8ph_intptr_t;
#define AV1_S8PH_E29_RD_PTR32(b, o)      (*(void *const *)((const u8 *)(b) + (o)))
#define AV1_S8PH_E29_WR_PTR32(b, o, v)   (*(const void **)((u8 *)(b) + (o)) = (const void *)(v))
#define AV1_S8PH_E29_RD_S16(b, o)        (*(const s16 *)((const u8 *)(b) + (o)))
#define AV1_S8PH_E29_RD_U16(b, o)        (*(const u16 *)((const u8 *)(b) + (o)))
#define AV1_S8PH_E29_RD_S32(b, o)        (*(const s32 *)((const u8 *)(b) + (o)))
#define AV1_S8PH_E29_RD_U32(b, o)        (*(const u32 *)((const u8 *)(b) + (o)))
#define AV1_S8PH_E29_WR_U16(b, o, v)     (*(u16 *)((u8 *)(b) + (o)) = (v))
#define AV1_S8PH_E29_WR_S32(b, o, v)     (*(s32 *)((u8 *)(b) + (o)) = (v))
#define AV1_S8PH_E29_WR_U32(b, o, v)     (*(u32 *)((u8 *)(b) + (o)) = (v))
#define AV1_S8PH_E29_WR_U64_ZERO(b, o)   (*(u64 *)((u8 *)(b) + (o)) = 0ULL)
#define AV1_S8PH_E29_OFF(b, o)           ((u8 *)(b) + (o))
#else
#include <stdint.h>
#include <string.h>
extern void *av1_s8ph_00214db0(void);
typedef intptr_t av1_s8ph_intptr_t;
#if defined(__GNUC__) || defined(__clang__)
#define AV1_S8PH_E29_UNUSED __attribute__((unused))
#else
#define AV1_S8PH_E29_UNUSED
#endif
extern void av1_s8ph_ptr32_write(void *base, s32 off, const void *val);
extern void *av1_s8ph_ptr32_read(const void *base, s32 off);
static inline AV1_S8PH_E29_UNUSED s16 av1_s8ph_e29_rd_s16(const void *b, s32 o) {
    s16 v = 0;
    if (b == NULL) { return 0; }
    memcpy(&v, (const u8 *)b + (s64)o, sizeof(v));
    return v;
}
static inline AV1_S8PH_E29_UNUSED u16 av1_s8ph_e29_rd_u16(const void *b, s32 o) {
    u16 v = 0U;
    if (b == NULL) { return 0U; }
    memcpy(&v, (const u8 *)b + (s64)o, sizeof(v));
    return v;
}
static inline AV1_S8PH_E29_UNUSED s32 av1_s8ph_e29_rd_s32(const void *b, s32 o) {
    s32 v = 0;
    if (b == NULL) { return 0; }
    memcpy(&v, (const u8 *)b + (s64)o, sizeof(v));
    return v;
}
static inline AV1_S8PH_E29_UNUSED u32 av1_s8ph_e29_rd_u32(const void *b, s32 o) {
    u32 v = 0U;
    if (b == NULL) { return 0U; }
    memcpy(&v, (const u8 *)b + (s64)o, sizeof(v));
    return v;
}
static inline AV1_S8PH_E29_UNUSED void av1_s8ph_e29_wr_u16(void *b, s32 o, u16 v) {
    if (b == NULL) { return; }
    memcpy((u8 *)b + (s64)o, &v, sizeof(v));
}
static inline AV1_S8PH_E29_UNUSED void av1_s8ph_e29_wr_s32(void *b, s32 o, s32 v) {
    if (b == NULL) { return; }
    memcpy((u8 *)b + (s64)o, &v, sizeof(v));
}
static inline AV1_S8PH_E29_UNUSED void av1_s8ph_e29_wr_u64_zero(void *b, s32 o) {
    u64 v = 0ULL;
    if (b == NULL) { return; }
    memcpy((u8 *)b + (s64)o, &v, sizeof(v));
}
static inline AV1_S8PH_E29_UNUSED u8 *av1_s8ph_e29_off(void *b, s32 o) {
    return (b != NULL) ? ((u8 *)b + (s64)o) : NULL;
}
#define AV1_S8PH_E29_RD_PTR32(b, o)      av1_s8ph_ptr32_read((b), (o))
#define AV1_S8PH_E29_WR_PTR32(b, o, v)   av1_s8ph_ptr32_write((b), (o), (v))
#define AV1_S8PH_E29_RD_S16(b, o)        av1_s8ph_e29_rd_s16((b), (o))
#define AV1_S8PH_E29_RD_U16(b, o)        av1_s8ph_e29_rd_u16((b), (o))
#define AV1_S8PH_E29_RD_S32(b, o)        av1_s8ph_e29_rd_s32((b), (o))
#define AV1_S8PH_E29_RD_U32(b, o)        av1_s8ph_e29_rd_u32((b), (o))
#define AV1_S8PH_E29_WR_U16(b, o, v)     av1_s8ph_e29_wr_u16((b), (o), (v))
#define AV1_S8PH_E29_WR_S32(b, o, v)     av1_s8ph_e29_wr_s32((b), (o), (v))
#define AV1_S8PH_E29_WR_U64_ZERO(b, o)   av1_s8ph_e29_wr_u64_zero((b), (o))
#define AV1_S8PH_E29_OFF(b, o)           av1_s8ph_e29_off((b), (o))
#endif

typedef struct {
    const void *name;
    const void *vt;
} Av1S8PhTypeInfo;

typedef struct {
    const void *name;
    const void *vt;
    const void *base;
    u32 pad;
} Av1S8PhSiTypeInfo;

#if defined(__mips__)
typedef void (*Av1S8PhNoRetFn)(void) __attribute__((noreturn));
extern Av1S8PhNoRetFn av1_s8ph_g_003e410c;
extern Av1S8PhNoRetFn av1_s8ph_g_003e4704;
#else
extern void (*av1_s8ph_g_003e410c)(void);
extern void (*av1_s8ph_g_003e4704)(void);
#endif

#if defined(__mips__)
extern Av1S8PhTypeInfo av1_s8ph_g_0042d290;
extern Av1S8PhTypeInfo av1_s8ph_g_0042d298;
extern Av1S8PhSiTypeInfo av1_s8ph_g_0045ecb0;
extern Av1S8PhSiTypeInfo av1_s8ph_g_0045ecc0;
extern Av1S8PhSiTypeInfo av1_s8ph_g_0045ecd0;
extern Av1S8PhSiTypeInfo av1_s8ph_g_0045ece0;
extern Av1S8PhSiTypeInfo av1_s8ph_g_0045ecf0;
extern Av1S8PhSiTypeInfo av1_s8ph_g_0045ed00;
extern Av1S8PhSiTypeInfo av1_s8ph_g_0045ed10;
extern Av1S8PhSiTypeInfo av1_s8ph_g_0045ed20;
extern Av1S8PhSiTypeInfo av1_s8ph_g_0045ed30;
extern Av1S8PhSiTypeInfo av1_s8ph_g_0045ed40;
extern Av1S8PhSiTypeInfo av1_s8ph_g_0045ed50;
extern Av1S8PhSiTypeInfo av1_s8ph_g_0045ed60;
extern Av1S8PhSiTypeInfo av1_s8ph_g_0045ed70;
extern Av1S8PhSiTypeInfo av1_s8ph_g_0045ed80;
#else
extern OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0042d290[8];
extern OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0042d298[8];
extern OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0045ecb0[16];
extern OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0045ecc0[16];
extern OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0045ecd0[16];
extern OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0045ece0[16];
extern OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0045ecf0[16];
extern OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0045ed00[16];
extern OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0045ed10[16];
extern OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0045ed20[16];
extern OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0045ed30[16];
extern OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0045ed40[16];
extern OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0045ed50[16];
extern OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0045ed60[16];
extern OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0045ed70[16];
extern OPENTAK_ALIGNED(8) u8 av1_s8ph_g_0045ed80[16];
#endif

extern const u8 av1_s8ph_ro_0040d280[];
extern const u8 av1_s8ph_ro_0040d290[];
extern const u8 av1_s8ph_ro_0040d3a0[];
extern const u8 av1_s8ph_ro_0040d448[];
extern const u8 av1_s8ph_ro_0040d460[];
extern const u8 av1_s8ph_ro_0040d478[];
extern const u8 av1_s8ph_ro_0040d490[];
extern const u8 av1_s8ph_ro_0040d4a0[];
extern const u8 av1_s8ph_ro_0040d4b0[];
extern const u8 av1_s8ph_ro_0040d5c8[];
extern const u8 av1_s8ph_ro_0040d5e0[];
extern const u8 av1_s8ph_ro_0040d5f8[];
extern const u8 av1_s8ph_ro_0040d610[];
extern const u8 av1_s8ph_ro_0040d628[];
extern const u8 av1_s8ph_ro_0040d640[];
extern const u8 av1_s8ph_ro_0040d658[];

extern OPENTAK_ALIGNED(8) u8 av1_s8ph_g_00435290[16];
extern u32 av1_s8ph_g_004352a0;
extern OPENTAK_ALIGNED(8) u8 av1_s8ph_g_004352a8[16];
extern void *av1_s8ph_g_004352c8;

extern void *av1_s8ph_c_00212a78_p0(void);
extern void *av1_s8ph_c_00212b58_pp0(void);
extern s32   av1_s8ph_c_00213140_i3(s32 a0, s32 a1, s32 a2);
extern void  av1_s8ph_c_00213b08_vpp(void *a0, void *a1);
extern s32   av1_s8ph_c_002142b8_ipp(void *a0, void *a1);
extern s32   av1_s8ph_c_00213610_i0(void);
extern void  av1_s8ph_c_00214698_v0(void);
extern void *av1_s8ph_c_00214740_p0(void);
extern void *av1_s8ph_c_00214778_pi(s32 a0);
extern u8    av1_s8ph_g_002147c0[];
extern void  av1_s8ph_c_002148c0_vp(void *a0);
extern void  av1_s8ph_c_002149b8_vip(s32 a0, void *a1);
extern void *av1_s8ph_c_00215a28_pp(void *a0, void *a1);
extern void *av1_s8ph_c_00215da8_p0(void);
extern void  av1_s8ph_c_00215ec0_vppp(void *a0, const void *a1, void *a2);
extern void  av1_s8ph_c_00215ee0_vpp(void *a0, const void *a1);
extern void *av1_s8ph_c_00216520_p3(void *a0, void *a1, s32 a2);
extern s32   av1_s8ph_c_00216b00_i6(void *a0, void *(*a1)(void), s32 a2, void *a3, void *(*a4)(void), void *a5);
extern void  av1_s8ph_c_0021d158_v0(void);
extern void *av1_s8ph_c_00380c84_p3(void *dst, const void *src, u32 n);
extern void  av1_s8ph_c_00380e38_vpii(void *dst, s32 val, u32 n);
extern s32   av1_s8ph_c_003811d0_ipp(const char *a, const char *b);
extern void *av1_s8ph_c_003830d0_p0(void);
extern void  av1_s8ph_c_003830d0_v0(void);
extern void *av1_s8ph_c_00383240_pu(u32 sz);
extern void  av1_s8ph_c_00383290_vp(void *p);
extern void  av1_s8ph_c_00383290_v0(void);

void *av1_s8ph_00214db0(void);
void *av1_s8ph_002162d8(void);
void *av1_s8ph_002164b8(void);
s32   av1_s8ph_00215e58(const void *a, const void *b);
void *av1_s8ph_00217208(void);

#if defined(__mips__)
#define AV1_S8PH_SI_TI(gvar, base_tf, ro_name, base_ti) \
    { \
        Av1S8PhSiTypeInfo *p = &(gvar); \
        if (p->name == NULL) { \
            (base_tf)(); \
            av1_s8ph_c_00215ec0_vppp(p, (ro_name), &(base_ti)); \
        } \
        return p; \
    }
#else
#define AV1_S8PH_SI_TI(gvar, base_tf, ro_name, base_ti) \
    { \
        if (AV1_S8PH_E29_RD_PTR32((gvar), 0) == NULL) { \
            (base_tf)(); \
            av1_s8ph_c_00215ec0_vppp((gvar), (ro_name), (base_ti)); \
        } \
        return (gvar); \
    }
#endif

/* 0x00212aa0 (44B) */
void *av1_s8ph_00212aa0(const char *a0, const char *a1, void *a2) {
    if (av1_s8ph_c_003811d0_ipp(a0, a1) != 0) {
        return NULL;
    }
    return a2;
}

/* 0x00212ec8 (72B) */

/* 0x00214698 (24B) */
#if defined(__mips__)
__attribute__((noreturn))
#endif

/* 0x002146e0 (24B) */
#if defined(__mips__)
__attribute__((noreturn))
#endif

/* 0x002147c0 (108B) */

/* 0x00214c70 (52B) */

/* 0x00214d18 (80B) */

/* 0x00214db0 (64B) */

/* 0x00215da8 (80B) */
void *av1_s8ph_00215da8(void) {
    AV1_S8PH_SI_TI(av1_s8ph_g_0045ecc0, av1_s8ph_00214db0, av1_s8ph_ro_0040d3a0, av1_s8ph_g_0042d290);
}

/* 0x00215e58 (64B) */
s32 av1_s8ph_00215e58(const void *a, const void *b) {
    s32 res = 0;
    if (b == a || av1_s8ph_c_003811d0_ipp(
            (const char *)AV1_S8PH_E29_RD_PTR32(a, 0),
            (const char *)AV1_S8PH_E29_RD_PTR32(b, 0)) == 0) {
        res = 1;
    }
    return res;
}

/* 0x00215f00 (44B) */
s32 av1_s8ph_00215f00(const void *a, const void *b, s32 unused, s32 val) {
    (void)unused;
    if (av1_s8ph_00215e58(a, b) != 0) {
        return val;
    }
    return 0;
}

/* 0x002161c0 (80B) */
void *av1_s8ph_002161c0(void) {
    AV1_S8PH_SI_TI(av1_s8ph_g_0045ecd0, av1_s8ph_002162d8, av1_s8ph_ro_0040d448, av1_s8ph_g_0045ece0);
}

/* 0x00216250 (80B) */
void *av1_s8ph_00216250(void) {
    AV1_S8PH_SI_TI(av1_s8ph_g_0045ecf0, av1_s8ph_002162d8, av1_s8ph_ro_0040d460, av1_s8ph_g_0045ece0);
}

/* 0x002162d8 (80B) */
void *av1_s8ph_002162d8(void) {
    AV1_S8PH_SI_TI(av1_s8ph_g_0045ece0, av1_s8ph_002164b8, av1_s8ph_ro_0040d478, av1_s8ph_g_0042d298);
}

/* 0x00216390 (80B) */
void *av1_s8ph_00216390(void) {
    AV1_S8PH_SI_TI(av1_s8ph_g_0045ed00, av1_s8ph_00214db0, av1_s8ph_ro_0040d490, av1_s8ph_g_0042d290);
}

/* 0x00216428 (80B) */
void *av1_s8ph_00216428(void) {
    AV1_S8PH_SI_TI(av1_s8ph_g_0045ed10, av1_s8ph_00214db0, av1_s8ph_ro_0040d4a0, av1_s8ph_g_0042d290);
}

/* 0x002164b8 (64B) */
void *av1_s8ph_002164b8(void) {
#if defined(__mips__)
    Av1S8PhTypeInfo *p = &av1_s8ph_g_0042d298;
    if (p->name == NULL) {
        av1_s8ph_c_00215ee0_vpp(p, av1_s8ph_ro_0040d4b0);
    }
    return p;
#else
    if (AV1_S8PH_E29_RD_PTR32(av1_s8ph_g_0042d298, 0) == NULL) {
        av1_s8ph_c_00215ee0_vpp(av1_s8ph_g_0042d298, av1_s8ph_ro_0040d4b0);
    }
    return av1_s8ph_g_0042d298;
#endif
}

/* 0x002169e8 (80B) */
s32 av1_s8ph_002169e8(void *obj) {
    s32 r = 0;
    if (obj != NULL) {
        void *vt = AV1_S8PH_E29_RD_PTR32(obj, 4);
        void *rtti = AV1_S8PH_E29_RD_PTR32(vt, 4);
        s16 off = AV1_S8PH_E29_RD_S16(vt, 0);
        r = av1_s8ph_c_00216b00_i6(
            rtti,
            av1_s8ph_00217208,
            1,
            AV1_S8PH_E29_OFF(obj, off),
            av1_s8ph_002164b8,
            obj
        );
    }
    return r != 0;
}

/* 0x00216f68 (80B) */
void *av1_s8ph_00216f68(void) { AV1_S8PH_SI_TI(av1_s8ph_g_0045ed20, av1_s8ph_002164b8, av1_s8ph_ro_0040d5c8, av1_s8ph_g_0042d298); }
/* 0x00216fd8 (80B) */
void *av1_s8ph_00216fd8(void) { AV1_S8PH_SI_TI(av1_s8ph_g_0045ed30, av1_s8ph_002164b8, av1_s8ph_ro_0040d5e0, av1_s8ph_g_0042d298); }
/* 0x00217048 (80B) */
void *av1_s8ph_00217048(void) { AV1_S8PH_SI_TI(av1_s8ph_g_0045ed40, av1_s8ph_002164b8, av1_s8ph_ro_0040d5f8, av1_s8ph_g_0042d298); }
/* 0x002170b8 (80B) */
void *av1_s8ph_002170b8(void) { AV1_S8PH_SI_TI(av1_s8ph_g_0045ed50, av1_s8ph_002164b8, av1_s8ph_ro_0040d610, av1_s8ph_g_0042d298); }
/* 0x00217128 (80B) */
void *av1_s8ph_00217128(void) { AV1_S8PH_SI_TI(av1_s8ph_g_0045ed60, av1_s8ph_002164b8, av1_s8ph_ro_0040d628, av1_s8ph_g_0042d298); }
/* 0x00217198 (80B) */
void *av1_s8ph_00217198(void) { AV1_S8PH_SI_TI(av1_s8ph_g_0045ed70, av1_s8ph_002164b8, av1_s8ph_ro_0040d640, av1_s8ph_g_0042d298); }
/* 0x00217208 (80B) */
void *av1_s8ph_00217208(void) { AV1_S8PH_SI_TI(av1_s8ph_g_0045ed80, av1_s8ph_002164b8, av1_s8ph_ro_0040d658, av1_s8ph_g_0042d298); }

/* 0x00215f30 (148B) */
s32 av1_s8ph_00215f30(void *a0, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) {
    if (av1_s8ph_00215e58(a0, (const void *)(av1_s8ph_intptr_t)a1) != 0) {
        return a3;
    } else {
#if defined(__mips__)
        u8 *obj = (u8 *)AV1_S8PH_E29_RD_PTR32(a0, 8);
        void *vtbl = AV1_S8PH_E29_RD_PTR32(obj, 4);
        s32 off = AV1_S8PH_E29_RD_S16(vtbl, 0x10);
        typedef s32 (*Av1Fn)(void *, s32, s32, s32, s32, s32);
        Av1Fn fn = (Av1Fn)AV1_S8PH_E29_RD_PTR32(vtbl, 0x14);
        return fn(obj + off, a1, a2, a3, a4, a5);
#else
        (void)a2;
        (void)a4;
        (void)a5;
        return a3;
#endif
    }
}

/* 0x002143d0 (76B) */
typedef struct {
    u64 q[4];
} Av1S8PhUnpacked64;

s32 av1_s8ph_002143d0(u64 a0, u64 a1) {
    Av1S8PhUnpacked64 s0;
    Av1S8PhUnpacked64 s1;
    av1_s8ph_c_00213b08_vpp(&a0, &s0);
    av1_s8ph_c_00213b08_vpp(&a1, &s1);
    return av1_s8ph_c_002142b8_ipp(&s0, &s1);
}

/* 0x00216b00 (172B) */
void av1_s8ph_00216b00(void *(*f0)(void), void *(*f1)(void), s32 a2, s32 a3, void *(*f4)(void), s32 a5) {
    u8 *p = (u8 *)f0();
    u8 *vt = (u8 *)AV1_S8PH_E29_RD_PTR32(p, 4);
    s32 off = AV1_S8PH_E29_RD_S16(vt, 0x10);
    void *r1;
    void *r2;
    typedef void (*Av1Fn)(void *, void *, s32, s32, void *, s32);
    vt += 0x10;
    p += off;
    r1 = f1();
    r2 = f4();
#if defined(__mips__)
    ((Av1Fn)AV1_S8PH_E29_RD_PTR32(vt, 4))(p, r1, a2, a3, r2, a5);
#else
    {
        Av1Fn fn = NULL;
        (void)fn;
        (void)vt;
        (void)p;
        (void)r1;
        (void)a2;
        (void)a3;
        (void)r2;
        (void)a5;
    }
#endif
}
