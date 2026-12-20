#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7.3 Renderer / Scene / Scripts (-O2 -G8 -fno-common). */

#if !defined(__mips__)
#include <string.h>
typedef void (*Av1S73RnAnyFn)(void);
extern void *av1_s73rn_ptr32_read(const void *base, s32 off);
extern Av1S73RnAnyFn av1_s73rn_fn32_read(const void *base, s32 off);
static inline u8 *av1_s73rn_g8_off(void *base, s32 off) {
    return (base != NULL) ? ((u8 *)base + (s64)off) : NULL;
}
static inline s16 av1_s73rn_g8_rd_s16(const void *base, s32 off) {
    s16 v = 0;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static inline f32 av1_s73rn_g8_rd_f32(const void *base, s32 off) {
    f32 v = 0.0f;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static inline u8 av1_s73rn_g8_rd_u8(const void *base, s32 off) {
    u8 v = 0U;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
#define AV1_S73RN_OFF(b, o)      av1_s73rn_g8_off((b), (o))
#define AV1_RD_PTR32(b, o)       ((u8 *)av1_s73rn_ptr32_read((b), (o)))
#define AV1_RD_FN32(b, o)        av1_s73rn_fn32_read((b), (o))
#define AV1_RD_S16(b, o)         av1_s73rn_g8_rd_s16((b), (o))
#define AV1_RD_F32(b, o)         av1_s73rn_g8_rd_f32((b), (o))
#define AV1_RD_U8(b, o)          av1_s73rn_g8_rd_u8((b), (o))
#endif

extern u8 av1_s73rn_gp_00429828;
extern u8 av1_s73rn_g_0043f9f0[];
extern void *av1_s73rn_c_00350020_pv(void);
extern void av1_s73rn_c_0034fed0_vpp(void *a0, void *a1);

void av1_s73rn_00287dd0(void *p) {
    if (p != NULL) {
        if (av1_s73rn_gp_00429828 != 0U) {
            av1_s73rn_c_0034fed0_vpp(av1_s73rn_c_00350020_pv(), av1_s73rn_g_0043f9f0);
        } else {
            av1_s73rn_c_0034fed0_vpp(av1_s73rn_c_00350020_pv(), NULL);
        }
    }
}

extern u32 av1_s73rn_g_0042cdd4[];
extern u32 av1_s73rn_gp_0042cdd8;

void av1_s73rn_00298da0(u32 a0, u32 a1, u32 a2) {
    (void)a0;
    av1_s73rn_g_0042cdd4[0] = a1;
    av1_s73rn_gp_0042cdd8 = a2;
}

extern void *av1_s73rn_gp_004283ac;
extern void *av1_s73rn_gp_0042b988;
extern u32 av1_s73rn_002c32b0(u8 *obj);
extern s32 av1_s73rn_c_0034dea0_ipp(void *a0, void *a1);
extern f32 av1_s73rn_c_002c3378_ff(f32 x);
extern void av1_s73rn_c_0022b270_v7(void *a0, void *a1, u32 a2, void *a3, s32 a4, s32 a5, s32 a6);

#if defined(__mips__)
typedef struct {
    u8 pad0[0x1c];
    void *f1c;
} Av1S73RnObj5C88;

static __inline__ void av1_s73rn_set_u32_5c88(Av1S73RnObj5C88 *o, u32 *dst, u32 a2, u32 val) {
    *dst = val;
    if (o->f1c != NULL) {
        av1_s73rn_c_0022b270_v7(av1_s73rn_gp_004283ac, o->f1c, a2, dst, 0, 0, 0);
    }
}
#endif

void av1_s73rn_002c5c88(u8 *obj, u32 *dst, u32 a2, u32 val) {
#if !defined(__mips__)
    if (dst != NULL) {
        u32 v = val;
        memcpy(dst, &v, sizeof(v));
    }
    if (obj != NULL) {
        void *sub = av1_s73rn_ptr32_read(obj, 0x1c);
        if (sub != NULL) {
            av1_s73rn_c_0022b270_v7(av1_s73rn_gp_004283ac, sub, a2, dst, 0, 0, 0);
        }
    }
#else
    av1_s73rn_set_u32_5c88((Av1S73RnObj5C88 *)obj, dst, a2, val);
#endif
}

typedef s32 (*Av1S73RnVt31D8A)(void *, void *, u32);
typedef void (*Av1S73RnVt31D8B)(void *, void *);
typedef s32 (*Av1S73RnVt31D8C)(void *, void *, f32, f32);

s32 av1_s73rn_002c31d8(u8 *obj, void *a1, void *a2, f32 scale) {
#if !defined(__mips__)
    if (obj != NULL) {
        u8 *vt = AV1_RD_PTR32(obj, 0x18);
        if (vt != NULL) {
            Av1S73RnVt31D8A fn10 = (Av1S73RnVt31D8A)AV1_RD_FN32(vt, 0x14);
            s16 d10 = AV1_RD_S16(vt, 0x10);
            if (fn10 != NULL && fn10(AV1_S73RN_OFF(obj, (s32)d10), a2, 1U) != 0) {
                u8 *g = (u8 *)av1_s73rn_gp_0042b988;
                if (av1_s73rn_c_0034dea0_ipp(AV1_S73RN_OFF(g, 0xc8), a1) != 0) {
                    u8 *vt2 = AV1_RD_PTR32(obj, 0x18);
                    if (vt2 != NULL) {
                        s16 d18 = AV1_RD_S16(vt2, 0x18);
                        Av1S73RnVt31D8B fn18 = (Av1S73RnVt31D8B)AV1_RD_FN32(vt2, 0x1c);
                        if (fn18 != NULL) {
                            fn18(AV1_S73RN_OFF(obj, (s32)d18), a2);
                        }
                    }
                    vt2 = AV1_RD_PTR32(obj, 0x18);
                    if (vt2 != NULL) {
                        s16 d28 = AV1_RD_S16(vt2, 0x28);
                        Av1S73RnVt31D8C fn28 = (Av1S73RnVt31D8C)AV1_RD_FN32(vt2, 0x2c);
                        f32 s = av1_s73rn_c_002c3378_ff(scale);
                        if (fn28 != NULL) {
                            return fn28(AV1_S73RN_OFF(obj, (s32)d28), a1, s, AV1_RD_F32(obj, 4));
                        }
                    }
                }
            }
        }
    }
    return 0;
#else
    typedef struct {
        s16 d; u16 p; Av1S73RnVt31D8C fn;
    } Vt31D8C;
    typedef struct {
        u8 pad0[0x10];
        s16 d10; u16 p12; Av1S73RnVt31D8A fn10;
        s16 d18; u16 p1a; Av1S73RnVt31D8B fn18;
        u8 pad20[8];
        Vt31D8C e28;
    } Vt;
    typedef struct {
        u32 f0;
        f32 f4;
        u8 pad8[0x10];
        Vt *vt;
    } Obj;
    Obj *o = (Obj *)obj;
    Vt *vt = o->vt;
    if (vt->fn10((u8 *)o + vt->d10, a2, 1U) != 0 &&
        av1_s73rn_c_0034dea0_ipp((u8 *)av1_s73rn_gp_0042b988 + 0xc8, a1) != 0) {
        Vt *vt2 = o->vt;
        Vt31D8C *e;
        u8 *sub;
        f32 s;
        vt2->fn18((u8 *)o + vt2->d18, a2);
        e = &o->vt->e28;
        sub = (u8 *)o + e->d;
        s = av1_s73rn_c_002c3378_ff(scale);
        return e->fn(sub, a1, s, o->f4);
    }
    return 0;
#endif
}

u32 av1_s73rn_002c3428(u8 *obj, s32 mode, s32 a2) {
#if !defined(__mips__)
    if (mode == 0) {
        return (u32)(av1_s73rn_002c32b0(obj) == 0U);
    }
    if (mode == 1) {
        if (a2 != 0) {
            u8 *g = (u8 *)av1_s73rn_gp_0042b988;
            if (AV1_RD_PTR32(g, 0x148) != NULL && obj != NULL && AV1_RD_U8(obj, 0x0c) == 0U) {
                return 0U;
            }
        }
        return 1U;
    }
    return (mode == 2) ? 1U : 0U;
#else
    typedef struct {
        u8 pad0[0x0c];
        u8 f0c;
    } Obj;
    typedef struct {
        u8 pad0[0x148];
        void *f148;
    } G;
    if (mode == 0) {
        return (u8)(av1_s73rn_002c32b0(obj) == 0U);
    }
    if (mode == 1) {
        b32 res = 1;
        if (a2 != 0 && ((G *)av1_s73rn_gp_0042b988)->f148 != NULL && ((Obj *)obj)->f0c == 0U) {
            res = 0;
        }
        return (u32)res;
    }
    return (mode == 2) ? 1U : 0U;
#endif
}

extern u8 av1_s73rn_gp_0042cde0[8];
extern u8 av1_s73rn_gp_0042cdf0[8];
extern u8 av1_s73rn_g_00444290[];
extern u8 av1_s73rn_g_004442a8[];
extern u8 av1_s73rn_g_00444350[];
extern const char av1_s73rn_str_00429f68[];
extern char *av1_s73rn_c_002c4a70_pppp(void *buf, void *a0, void *a1, const char *ext);
extern void *av1_s73rn_c_0028c110_ppp(void *a0, void *a1, void *a2);
extern void av1_s73rn_c_0028d940_vpi(void *p, s32 v);
extern void av1_s73rn_c_0028d708_vppp(void *a0, void *a1, void *a2);
extern char *av1_s73rn_c_00381908_pppu(char *dst, const char *src, u32 n);
extern void av1_s73rn_c_0022bbe8_v8(void *a0, void *a1, void *a2, void *a3, u32 a4, void *a5, void *a6, void *a7);
extern void av1_s73rn_c_002a1468_vp(void *p);
extern void av1_s73rn_c_002c36f8_vp(void *p);
extern void av1_s73rn_c_002c3bc0_vp(void *p);
extern void av1_s73rn_c_002c5e30_vpi(void *p, s32 v);
extern void av1_s73rn_c_002c3c78_vpi(void *p, s32 v);
extern void av1_s73rn_c_002c3710_vpi(void *p, s32 v);

void *av1_s73rn_002c4808(void *a0, void *a1, void *a2_unused, s32 a3) {
    char buf[256];
    void *p;
    (void)a2_unused;
    p = av1_s73rn_c_0028c110_ppp(av1_s73rn_c_002c4a70_pppp(buf, a0, a1, av1_s73rn_str_00429f68), NULL, NULL);
    if (p != NULL) {
        if (a3 != 0) {
            av1_s73rn_c_0028d940_vpi(p, 1);
        }
        av1_s73rn_c_0028d708_vppp(av1_s73rn_gp_0042cde0, p, NULL);
        return av1_s73rn_gp_0042cde0;
    }
    return NULL;
}

void av1_s73rn_002c5d08(u8 *obj, char *dst, void *a2, const char *src, u32 len, void *a5) {
    av1_s73rn_c_00381908_pppu(dst, src, len);
#if !defined(__mips__)
    {
        void *f1c = AV1_RD_PTR32(obj, 0x1c);
        if (f1c != NULL) {
            av1_s73rn_c_0022bbe8_v8(av1_s73rn_gp_004283ac, f1c, a2, dst, len, NULL, a5, obj);
        }
    }
#else
    {
        typedef struct { u8 pad0[0x1c]; void *f1c; } Obj;
        void *f1c = ((Obj *)obj)->f1c;
        if (f1c != NULL) {
            av1_s73rn_c_0022bbe8_v8(av1_s73rn_gp_004283ac, f1c, a2, dst, len, NULL, a5, obj);
        }
    }
#endif
}

void av1_s73rn_002cdc58(s32 a0, s32 a1) {
    if (a1 == 0xffff) {
        if (a0 != 0) {
            av1_s73rn_c_002a1468_vp(av1_s73rn_g_00444290);
            av1_s73rn_c_002c36f8_vp(av1_s73rn_g_004442a8);
            av1_s73rn_c_002c3bc0_vp(av1_s73rn_g_00444350);
            av1_s73rn_c_002c5e30_vpi(av1_s73rn_gp_0042cdf0, -1);
        } else {
            av1_s73rn_c_002c3c78_vpi(av1_s73rn_g_00444350, 2);
            av1_s73rn_c_002c3710_vpi(av1_s73rn_g_004442a8, 2);
        }
    }
}
