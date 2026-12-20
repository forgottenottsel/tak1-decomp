#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7.3 Renderer / Scene / Scripts (-O2 -G0 -mno-split-addresses -snas -fno-common). */

#if !defined(__mips__)
#include <string.h>
typedef void (*Av1S73RnAnyFn)(void);
extern void av1_s73rn_ptr32_write(void *base, s32 off, const void *val);
extern void *av1_s73rn_ptr32_read(const void *base, s32 off);
extern void *av1_s73rn_ptr_read(const void *base, s32 off);
extern void av1_s73rn_fn32_write(void *base, s32 off, Av1S73RnAnyFn fn);
extern Av1S73RnAnyFn av1_s73rn_fn32_read(const void *base, s32 off);

static inline u8 *av1_s73rn_mno_off(void *base, s32 off) {
    return (base != NULL) ? ((u8 *)base + (s64)off) : NULL;
}
static __attribute__((unused)) inline s32 av1_s73rn_mno_rd_s32(const void *base, s32 off) {
    s32 v = 0;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static inline u32 av1_s73rn_mno_rd_u32(const void *base, s32 off) {
    u32 v = 0U;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static __attribute__((unused)) inline f32 av1_s73rn_mno_rd_f32(const void *base, s32 off) {
    f32 v = 0.0f;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static inline s16 av1_s73rn_mno_rd_s16(const void *base, s32 off) {
    s16 v = 0;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static inline u8 av1_s73rn_mno_rd_u8(const void *base, s32 off) {
    u8 v = 0U;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static __attribute__((unused)) inline void av1_s73rn_mno_wr_u32(void *base, s32 off, u32 v) {
    if (base != NULL) { memcpy((u8 *)base + (s64)off, &v, sizeof(v)); }
}
static __attribute__((unused)) inline void av1_s73rn_mno_wr_f32(void *base, s32 off, f32 v) {
    if (base != NULL) { memcpy((u8 *)base + (s64)off, &v, sizeof(v)); }
}
static __attribute__((unused)) inline void av1_s73rn_mno_wr_u8(void *base, s32 off, u8 v) {
    if (base != NULL) { memcpy((u8 *)base + (s64)off, &v, sizeof(v)); }
}
#define AV1_OFF(b, o)         av1_s73rn_mno_off((b), (o))
#define AV1_RD_PTR32(b, o)    ((u8 *)av1_s73rn_ptr32_read((b), (o)))
#define AV1_WR_PTR32(b, o, v) av1_s73rn_ptr32_write((b), (o), (v))
#define AV1_RD_FN32(b, o)     av1_s73rn_fn32_read((b), (o))
#define AV1_RD_S32(b, o)      av1_s73rn_mno_rd_s32((b), (o))
#define AV1_RD_U32(b, o)      av1_s73rn_mno_rd_u32((b), (o))
#define AV1_RD_F32(b, o)      av1_s73rn_mno_rd_f32((b), (o))
#define AV1_RD_S16(b, o)      av1_s73rn_mno_rd_s16((b), (o))
#define AV1_RD_U8(b, o)       av1_s73rn_mno_rd_u8((b), (o))
#define AV1_WR_U32(b, o, v)   av1_s73rn_mno_wr_u32((b), (o), (v))
#define AV1_WR_F32(b, o, v)   av1_s73rn_mno_wr_f32((b), (o), (v))
#define AV1_WR_U8(b, o, v)    av1_s73rn_mno_wr_u8((b), (o), (v))
#endif

extern u8 av1_s73rn_g_0042b988[];
extern u8 av1_s73rn_g_004442a8[];
extern u8 av1_s73rn_g_002c33a8[];
extern u8 av1_s73rn_g_002c33f8[];
extern const u8 av1_s73rn_vt_004117f0[];
extern const u8 av1_s73rn_vt_00411840[];
extern u32 av1_s73rn_g_0042c820;
extern u32 av1_s73rn_g_0042c824;

extern void *av1_s73rn_c_002c32b0_pp(void *p);
extern void av1_s73rn_c_00288480_vp(void *p);
extern s32 av1_s73rn_c_00288340_ip(void *p);
extern s32 av1_s73rn_c_00287fe0_ipfp(void *a0, f32 f, void *a2);
extern s32 av1_s73rn_c_00288208_ipifffp(void *a0, s32 mode, f32 f12, f32 f13, void *a2);
extern void av1_s73rn_c_00288420_vpff(void *a0, f32 a1, f32 a2);
extern void av1_s73rn_c_0034df28_vpf(void *p, f32 f);
extern void av1_s73rn_c_0034e128_vp(void *p);
extern void av1_s73rn_c_0034ed70_v6(void *a0, f32 f, const void *a2, const void *a3, u32 a4, u32 a5);
extern void av1_s73rn_c_0021d098_vp(void *p);
extern void av1_s73rn_c_0021d2b8_vp(void *p);
extern void av1_s73rn_c_002c3848_vpp(void *a0, void *a1);
extern void av1_s73rn_c_002c38d8_vpp(void *a0, void *a1);
extern void av1_s73rn_c_002c3920_v5(void *a0, void *a1, void *a2, void *a3, void *a4);
extern f32 av1_s73rn_c_002c3378_ff(f32 x);

u32 av1_s73rn_002c32b0(u8 *obj) {
#if !defined(__mips__)
    u8 *p8 = AV1_RD_PTR32(obj, 8);
    if (p8 != NULL && av1_s73rn_c_00288340_ip(p8) == 0) {
        av1_s73rn_c_00288480_vp(AV1_OFF(obj, 8));
    }
    if (AV1_RD_PTR32(obj, 8) != NULL || (obj != NULL && AV1_RD_U8(obj, 0x0c) != 0U)) {
        return 1U;
    }
    return 0U;
#else
    typedef struct {
        u8 pad0[8];
        void *f8;
        u32 f0c;
    } Obj32B0;
    Obj32B0 *o = (Obj32B0 *)obj;
    b32 res = 0;
    if (o->f8 != NULL && av1_s73rn_c_00288340_ip(o->f8) == 0) {
        av1_s73rn_c_00288480_vp(&o->f8);
    }
    if (o->f8 != NULL || o->f0c != 0U) {
        res = 1;
    }
    return (u32)res;
#endif
}

void *av1_s73rn_002c3318(u8 *obj) {
#if !defined(__mips__)
    void *res = av1_s73rn_c_002c32b0_pp(obj);
    av1_s73rn_c_00288480_vp(AV1_OFF(obj, 8));
    if (obj != NULL && AV1_RD_U8(obj, 0x0c) != 0U) {
        u8 *g = AV1_RD_PTR32(av1_s73rn_g_0042b988, 0);
        av1_s73rn_c_0034df28_vpf(AV1_OFF(g, 0xc8), 0.0f);
    }
    return res;
#else
    typedef struct {
        u8 pad0[8];
        u8 f8[4];
        u8 f0c;
    } Obj3318;
    Obj3318 *o = (Obj3318 *)obj;
    void *res = av1_s73rn_c_002c32b0_pp(o);
    av1_s73rn_c_00288480_vp(o->f8);
    if (o->f0c != 0U) {
        u8 *g = *(u8 **)av1_s73rn_g_0042b988;
        av1_s73rn_c_0034df28_vpf(g + 0xc8, 0.0f);
    }
    return res;
#endif
}

void av1_s73rn_002c3490(u8 *obj, s32 mode) {
#if !defined(__mips__)
    if (mode == 2) {
        u8 *g = AV1_RD_PTR32(av1_s73rn_g_0042b988, 0);
        u8 *sub = AV1_OFF(g, 0xc8);
        if (sub != NULL && AV1_RD_PTR32(sub, 0x80) != NULL) {
            av1_s73rn_c_0034e128_vp(sub);
        }
    }
    (void)av1_s73rn_002c3318(obj);
#else
    if (mode == 2) {
        u8 *g = *(u8 **)av1_s73rn_g_0042b988;
        u8 *sub = g + 0xc8;
        if (*(void **)(sub + 0x80) != NULL) {
            av1_s73rn_c_0034e128_vp(sub);
        }
    }
    (void)av1_s73rn_002c3318(obj);
#endif
}

void *av1_s73rn_002c34e0(void *a0, void *a1, s32 mode, f32 f12, f32 f13) {
#if !defined(__mips__)
    void *tmp = NULL;
    s32 ok;
    (void)a1;
    if (mode == 0) {
        ok = av1_s73rn_c_00287fe0_ipfp(a0, 0.0f, &tmp);
    } else {
        ok = av1_s73rn_c_00288208_ipifffp(a0, mode, f12, 0.0f, &tmp);
    }
    if (ok != 0) {
        av1_s73rn_c_00288420_vpff(tmp, f13, 1.0f);
        return tmp;
    }
    return NULL;
#else
    void *tmp;
    s32 ok;
    (void)a1;
    if (mode == 0) {
        ok = av1_s73rn_c_00287fe0_ipfp(a0, 0.0f, &tmp);
    } else {
        ok = av1_s73rn_c_00288208_ipifffp(a0, mode, f12, 0.0f, &tmp);
    }
    if (ok != 0) {
        av1_s73rn_c_00288420_vpff(tmp, f13, 1.0f);
        return tmp;
    }
    return NULL;
#endif
}

typedef void (*Av1S73RnVt35B0Fn)(void *, s32);

void av1_s73rn_002c35b0(u8 *obj, s32 flags) {
#if !defined(__mips__)
    if (obj != NULL) {
        u8 *sub;
        u8 *p0;
        AV1_WR_PTR32(obj, 8, av1_s73rn_vt_004117f0);
        sub = AV1_RD_PTR32(obj, 4);
        if (sub != NULL) {
            u8 *vt = AV1_RD_PTR32(sub, 0x24);
            if (vt != NULL) {
                s16 delta = AV1_RD_S16(vt, 8);
                Av1S73RnVt35B0Fn fn = (Av1S73RnVt35B0Fn)AV1_RD_FN32(vt, 0x0c);
                if (fn != NULL) {
                    fn(AV1_OFF(sub, (s32)delta), 3);
                }
            }
        }
        p0 = AV1_RD_PTR32(obj, 0);
        if (p0 != NULL) {
            av1_s73rn_c_0021d098_vp(p0);
        }
        if ((flags & 1) != 0) {
            av1_s73rn_c_0021d2b8_vp(obj);
        }
    }
#else
    typedef struct {
        u8 pad0[8];
        s16 delta;
        u16 pad0a;
        Av1S73RnVt35B0Fn fn;
    } Vt35B0;
    typedef struct {
        u8 pad0[0x24];
        Vt35B0 *vt;
    } Sub35B0;
    typedef struct {
        void *f0;
        Sub35B0 *f4;
        const void *vt8;
    } Obj35B0;
    Obj35B0 *o = (Obj35B0 *)obj;
    o->vt8 = av1_s73rn_vt_004117f0;
    if (o->f4 != NULL) {
        Vt35B0 *vt = o->f4->vt;
        vt->fn((u8 *)o->f4 + vt->delta, 3);
    }
    if (o->f0 != NULL) {
        av1_s73rn_c_0021d098_vp(o->f0);
    }
    if ((flags & 1) != 0) {
        av1_s73rn_c_0021d2b8_vp(o);
    }
#endif
}

void av1_s73rn_002c3688(u8 *obj, s32 flags) {
#if !defined(__mips__)
    if (obj != NULL) {
        u8 *p10;
        AV1_WR_PTR32(obj, 0x18, av1_s73rn_vt_00411840);
        p10 = AV1_RD_PTR32(obj, 0x10);
        if (p10 != NULL) {
            av1_s73rn_c_002c3848_vpp(p10, obj);
            AV1_WR_PTR32(obj, 0x10, NULL);
        }
        av1_s73rn_c_002c38d8_vpp(av1_s73rn_g_004442a8, obj);
        if ((flags & 1) != 0) {
            av1_s73rn_c_0021d2b8_vp(obj);
        }
    }
#else
    typedef struct {
        u8 pad0[0x10];
        void *f10;
        u8 pad14[4];
        const void *f18;
    } Obj3688;
    Obj3688 *o = (Obj3688 *)obj;
    o->f18 = av1_s73rn_vt_00411840;
    if (o->f10 != NULL) {
        av1_s73rn_c_002c3848_vpp(o->f10, o);
        o->f10 = NULL;
    }
    av1_s73rn_c_002c38d8_vpp(av1_s73rn_g_004442a8, o);
    if ((flags & 1) != 0) {
        av1_s73rn_c_0021d2b8_vp(o);
    }
#endif
}

typedef void *(*Av1S73RnVt3A80Fn)(void *);

void av1_s73rn_002c3a80(u8 *obj, void *a1, void *a2, void *a3, u8 *t0) {
#if !defined(__mips__)
    if (t0 == NULL) {
        av1_s73rn_c_002c3920_v5(obj, a1, a2, a3, NULL);
    } else if ((AV1_RD_U32(t0, 0) & av1_s73rn_g_0042c824) == av1_s73rn_g_0042c820) {
        av1_s73rn_c_002c3920_v5(obj, a1, a2, a3, AV1_OFF(t0, 0x200));
    } else {
        Av1S73RnVt3A80Fn fn = (Av1S73RnVt3A80Fn)AV1_RD_FN32(obj, 0xa0);
        if (fn != NULL) {
            void *res = fn(t0);
            if (res != NULL) {
                av1_s73rn_c_002c3920_v5(obj, a1, a2, a3, res);
            }
        }
    }
#else
    typedef struct {
        u8 pad0[0xa0];
        Av1S73RnVt3A80Fn fn;
    } Obj3A80;
    if (t0 == NULL) {
        av1_s73rn_c_002c3920_v5(obj, a1, a2, a3, NULL);
    } else if ((*(u32 *)t0 & av1_s73rn_g_0042c824) == av1_s73rn_g_0042c820) {
        av1_s73rn_c_002c3920_v5(obj, a1, a2, a3, t0 + 0x200);
    } else {
        Av1S73RnVt3A80Fn fn = ((Obj3A80 *)obj)->fn;
        if (fn != NULL) {
            void *res = fn(t0);
            if (res != NULL) {
                av1_s73rn_c_002c3920_v5(obj, a1, a2, a3, res);
            }
        }
    }
#endif
}

typedef void (*Av1S73RnVt3B48Fn)(void *, void *, void *, void *);

void av1_s73rn_002c3b48(u8 *obj, void *a1, void *a2, void *a3) {
#if !defined(__mips__)
    u8 *p = AV1_RD_PTR32(obj, 4);
    while (p != NULL) {
        u8 *vt = AV1_RD_PTR32(p, 0x18);
        if (vt != NULL) {
            s16 delta = AV1_RD_S16(vt, 0x10);
            Av1S73RnVt3B48Fn fn = (Av1S73RnVt3B48Fn)AV1_RD_FN32(vt, 0x14);
            if (fn != NULL) {
                fn(AV1_OFF(p, (s32)delta), a1, a2, a3);
            }
        }
        p = AV1_RD_PTR32(p, 0x0c);
    }
#else
    typedef struct {
        u8 pad0[0x10];
        s16 delta;
        u16 pad12;
        Av1S73RnVt3B48Fn fn;
    } Vt3B48;
    typedef struct Node3B48 {
        u8 pad0[0x0c];
        struct Node3B48 *f0c;
        u8 pad10[8];
        Vt3B48 *vt;
    } Node3B48;
    Node3B48 *p = *(Node3B48 **)(obj + 4);
    while (p != NULL) {
        Vt3B48 *vt = p->vt;
        vt->fn((u8 *)p + vt->delta, a1, a2, a3);
        p = p->f0c;
    }
#endif
}
