#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7.3 Renderer / Scene / Scripts (-O2 -G0 -fno-common). */

#if !defined(__mips__)
#include <string.h>
typedef void (*Av1S73RnAnyFn)(void);
extern void av1_s73rn_ptr32_write(void *base, s32 off, const void *val);
extern void *av1_s73rn_ptr32_read(const void *base, s32 off);
extern Av1S73RnAnyFn av1_s73rn_fn32_read(const void *base, s32 off);

static inline u8 *av1_s73rn_off(void *base, s32 off) {
    return (base != NULL) ? ((u8 *)base + (s64)off) : NULL;
}
static inline s16 av1_s73rn_rd_s16(const void *base, s32 off) {
    s16 v = 0;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static inline u16 av1_s73rn_rd_u16(const void *base, s32 off) {
    u16 v = 0U;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static inline s8 av1_s73rn_rd_s8(const void *base, s32 off) {
    s8 v = 0;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static inline u8 av1_s73rn_rd_u8(const void *base, s32 off) {
    u8 v = 0U;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static inline f32 av1_s73rn_rd_f32(const void *base, s32 off) {
    f32 v = 0.0f;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static inline void av1_s73rn_wr_f32(void *base, s32 off, f32 v) {
    if (base != NULL) { memcpy((u8 *)base + (s64)off, &v, sizeof(v)); }
}
#define AV1_S73RN_OFF(b, o)         av1_s73rn_off((b), (o))
#define AV1_S73RN_RD_PTR32(b, o)    ((u8 *)av1_s73rn_ptr32_read((b), (o)))
#define AV1_S73RN_WR_PTR32(b, o, v) av1_s73rn_ptr32_write((b), (o), (v))
#define AV1_S73RN_RD_FN32(b, o)     av1_s73rn_fn32_read((b), (o))
#define AV1_S73RN_RD_S16(b, o)      av1_s73rn_rd_s16((b), (o))
#define AV1_S73RN_RD_U16(b, o)      av1_s73rn_rd_u16((b), (o))
#define AV1_S73RN_RD_S8(b, o)       av1_s73rn_rd_s8((b), (o))
#define AV1_S73RN_RD_U8(b, o)       av1_s73rn_rd_u8((b), (o))
#define AV1_S73RN_RD_F32(b, o)      av1_s73rn_rd_f32((b), (o))
#define AV1_S73RN_WR_F32(b, o, v)   av1_s73rn_wr_f32((b), (o), (v))
#endif

/* Extern globals */
extern u8 av1_s73rn_g_00440c80[];
extern u8 av1_s73rn_g_00441178[];
extern u8 av1_s73rn_g_00441200[];
extern u8 av1_s73rn_g_00441360[];
extern u8 av1_s73rn_g_00441380[];
extern u8 av1_s73rn_g_004413a0[];
extern u8 av1_s73rn_g_004413d8[];
extern u8 av1_s73rn_g_00441420[];

/* Cross-unit Sprint 7.3 declarations */
extern void av1_s73rn_0028bfc0(void *arg);
extern void av1_s73rn_0029b720(void);
extern void av1_s73rn_002ac0c0(void);

/* Extern functions */
extern void av1_s73rn_c_0021d098_vp(void *p);
extern void *av1_s73rn_c_0021d208_pu(u32 n);
extern void av1_s73rn_c_0021d2b8_vp(void *p);
extern void av1_s73rn_c_0028dd98_vp(void *p);
extern void av1_s73rn_c_0028de58_vp(void *p);
extern void av1_s73rn_c_0028f870_vpi(void *p, s32 v);
extern void av1_s73rn_c_002b2da0_vp(void *p);
extern f32 av1_s73rn_c_002c5f68_ff(f32 x);
extern void av1_s73rn_c_00380e38_vpui(void *dst, u32 c, u32 n);
extern void av1_s73rn_c_0038131c_vpp(char *dst, const char *src);
extern u32 av1_s73rn_c_00381438_up(const char *s);

typedef void (*Av1S73RnVt3B10Fn)(void *, void *);

void av1_s73rn_00283b10(u8 *self, u8 *dst, f32 scale) {
#if !defined(__mips__)
    if (self != NULL) {
        f32 v = AV1_S73RN_RD_F32(self, 0x10) * scale;
        u8 *vt;
        AV1_S73RN_WR_F32(dst, 0x5c, v);
        vt = AV1_S73RN_RD_PTR32(self, 0);
        if (vt != NULL) {
            s16 delta = AV1_S73RN_RD_S16(vt, 0x20);
            Av1S73RnVt3B10Fn fn = (Av1S73RnVt3B10Fn)AV1_S73RN_RD_FN32(vt, 0x24);
            if (fn != NULL) {
                fn(AV1_S73RN_OFF(self, (s32)delta), dst);
            }
        }
    }
#else
    typedef struct {
        u8 pad0[0x20];
        s16 delta;
        u16 pad22;
        Av1S73RnVt3B10Fn fn;
    } Vt3B10;
    typedef struct {
        Vt3B10 *vt;
        u8 pad4[0x0c];
        f32 f10;
    } Obj3B10;
    typedef struct {
        u8 pad0[0x5c];
        f32 f5c;
    } Dst3B10;
    Obj3B10 *o = (Obj3B10 *)self;
    Dst3B10 *d = (Dst3B10 *)dst;
    Vt3B10 *vt;
    d->f5c = o->f10 * scale;
    vt = o->vt;
    vt->fn((u8 *)o + vt->delta, d);
#endif
}

void av1_s73rn_0028b530(void) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00441178;
    u8 *p0 = AV1_S73RN_RD_PTR32(g, 0);
    u8 *p20;
    if (p0 != NULL) {
        av1_s73rn_c_0021d098_vp(p0);
    }
    p20 = AV1_S73RN_RD_PTR32(g, 0x20);
    if (p20 != NULL) {
        av1_s73rn_c_0021d098_vp(p20);
    }
    av1_s73rn_c_00380e38_vpui(g, 0U, 0x88U);
#else
    typedef struct {
        void *f0;
        u8 pad4[0x1c];
        void *f20;
    } G441178;
    G441178 *g = (G441178 *)av1_s73rn_g_00441178;
    if (g->f0 != NULL) {
        av1_s73rn_c_0021d098_vp(g->f0);
    }
    if (g->f20 != NULL) {
        av1_s73rn_c_0021d098_vp(g->f20);
    }
    av1_s73rn_c_00380e38_vpui(g, 0U, 0x88U);
#endif
}

void av1_s73rn_0028c018(void) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00441200;
    u8 *p8c;
    av1_s73rn_0028bfc0((void *)(uintptr_t)1U);
    p8c = AV1_S73RN_RD_PTR32(g, 0x8c);
    if (p8c != NULL) {
        av1_s73rn_c_0021d098_vp(p8c);
    }
    av1_s73rn_c_00380e38_vpui(g, 0U, 0xa4U);
#else
    typedef struct {
        u8 pad0[0x8c];
        void *f8c;
    } G441200;
    G441200 *g;
    av1_s73rn_0028bfc0((void *)1);
    g = (G441200 *)av1_s73rn_g_00441200;
    if (g->f8c != NULL) {
        av1_s73rn_c_0021d098_vp(g->f8c);
    }
    av1_s73rn_c_00380e38_vpui(g, 0U, 0xa4U);
#endif
}

u8 *av1_s73rn_0028c0d0(u8 *obj) {
#if !defined(__mips__)
    if (obj != NULL) {
        u16 flags = (u16)(((u16)AV1_S73RN_RD_U8(obj, 3) << 8) | (u16)AV1_S73RN_RD_U8(obj, 2));
        if ((flags & 2U) != 0U && AV1_S73RN_RD_S8(obj, 0x0a) != 0) {
            return AV1_S73RN_OFF(obj, 0x0a);
        }
    }
    return NULL;
#else
    typedef struct OPENTAK_PACKED {
        u8 pad0[2];
        u16 flags;
        u8 pad4[6];
        s8 f0a;
    } ObjC0D0;
    ObjC0D0 *o = (ObjC0D0 *)obj;
    if ((o->flags & 2U) != 0U && o->f0a != 0) {
        return (u8 *)&o->f0a;
    }
    return NULL;
#endif
}

void av1_s73rn_0028dd50(void) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00441200;
    u16 flags = AV1_S73RN_RD_U16(g, 0x4e);
    u8 *p50 = AV1_S73RN_RD_PTR32(g, 0x50);
    if ((flags & 1U) != 0U) {
        av1_s73rn_c_0028dd98_vp(p50);
    } else {
        av1_s73rn_c_0028de58_vp(p50);
    }
#else
    typedef struct {
        u8 pad0[0x4e];
        u16 f4e;
        void *f50;
    } G441200_DD;
    G441200_DD *g = (G441200_DD *)av1_s73rn_g_00441200;
    if ((g->f4e & 1U) != 0U) {
        av1_s73rn_c_0028dd98_vp(g->f50);
    } else {
        av1_s73rn_c_0028de58_vp(g->f50);
    }
#endif
}

void av1_s73rn_0028f818(u8 *obj, s32 flags) {
#if !defined(__mips__)
    av1_s73rn_c_0028f870_vpi(obj, flags);
    if (obj != NULL) {
        u8 *p18 = AV1_S73RN_RD_PTR32(obj, 0x18);
        if (p18 != NULL) {
            av1_s73rn_c_0021d2b8_vp(p18);
        }
        if ((flags & 1) != 0) {
            av1_s73rn_c_0021d2b8_vp(obj);
        }
    }
#else
    typedef struct {
        u8 pad0[0x18];
        void *f18;
    } ObjF818;
    ObjF818 *o = (ObjF818 *)obj;
    av1_s73rn_c_0028f870_vpi(o, flags);
    if (o->f18 != NULL) {
        av1_s73rn_c_0021d2b8_vp(o->f18);
    }
    if ((flags & 1) != 0) {
        av1_s73rn_c_0021d2b8_vp(o);
    }
#endif
}

void av1_s73rn_0029b520(void) {
#if !defined(__mips__)
    u8 *p;
    av1_s73rn_0029b720();
    p = AV1_S73RN_RD_PTR32(av1_s73rn_g_00440c80, 0);
    while (p != NULL) {
        u8 *next = AV1_S73RN_RD_PTR32(p, 4);
        AV1_S73RN_WR_PTR32(p, 0, NULL);
        p = next;
    }
#else
    typedef struct NodeB5 {
        u32 f0;
        struct NodeB5 *f4;
    } NodeB5;
    NodeB5 *p;
    av1_s73rn_0029b720();
    p = *(NodeB5 **)av1_s73rn_g_00440c80;
    while (p != NULL) {
        p->f0 = 0U;
        p = p->f4;
    }
#endif
}

void av1_s73rn_0029b570(void) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00440c80;
    u8 *p18;
    av1_s73rn_0029b720();
    p18 = AV1_S73RN_RD_PTR32(g, 0x18);
    if (p18 != NULL) {
        av1_s73rn_c_0021d098_vp(p18);
    }
    av1_s73rn_c_00380e38_vpui(g, 0U, 0x50U);
#else
    typedef struct {
        u8 pad0[0x18];
        void *f18;
    } G440C80_B5;
    G440C80_B5 *g;
    av1_s73rn_0029b720();
    g = (G440C80_B5 *)av1_s73rn_g_00440c80;
    if (g->f18 != NULL) {
        av1_s73rn_c_0021d098_vp(g->f18);
    }
    av1_s73rn_c_00380e38_vpui(g, 0U, 0x50U);
#endif
}

void av1_s73rn_002a0e70(void) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00441360;
    if (AV1_S73RN_RD_PTR32(g, 0) != NULL) {
        u8 *p4 = AV1_S73RN_RD_PTR32(g, 4);
        if (p4 != NULL) {
            av1_s73rn_c_0021d098_vp(p4);
        }
        av1_s73rn_c_00380e38_vpui(g, 0U, 0x20U);
    }
#else
    typedef struct {
        void *f0;
        void *f4;
    } G441360;
    G441360 *g = (G441360 *)av1_s73rn_g_00441360;
    if (g->f0 != NULL) {
        if (g->f4 != NULL) {
            av1_s73rn_c_0021d098_vp(g->f4);
        }
        av1_s73rn_c_00380e38_vpui(g, 0U, 0x20U);
    }
#endif
}

void av1_s73rn_002a1060(void) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_00441380;
    if (AV1_S73RN_RD_PTR32(g, 0) != NULL) {
        u8 *p4 = AV1_S73RN_RD_PTR32(g, 4);
        if (p4 != NULL) {
            av1_s73rn_c_0021d098_vp(p4);
        }
        av1_s73rn_c_00380e38_vpui(g, 0U, 0x20U);
    }
#else
    typedef struct {
        void *f0;
        void *f4;
    } G441380;
    G441380 *g = (G441380 *)av1_s73rn_g_00441380;
    if (g->f0 != NULL) {
        if (g->f4 != NULL) {
            av1_s73rn_c_0021d098_vp(g->f4);
        }
        av1_s73rn_c_00380e38_vpui(g, 0U, 0x20U);
    }
#endif
}

void av1_s73rn_002a1368(void) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_004413a0;
    if (AV1_S73RN_RD_PTR32(g, 0) != NULL) {
        u8 *p4 = AV1_S73RN_RD_PTR32(g, 4);
        if (p4 != NULL) {
            av1_s73rn_c_0021d098_vp(p4);
        }
        av1_s73rn_c_00380e38_vpui(g, 0U, 0x20U);
    }
#else
    typedef struct {
        void *f0;
        void *f4;
    } G4413A0;
    G4413A0 *g = (G4413A0 *)av1_s73rn_g_004413a0;
    if (g->f0 != NULL) {
        if (g->f4 != NULL) {
            av1_s73rn_c_0021d098_vp(g->f4);
        }
        av1_s73rn_c_00380e38_vpui(g, 0U, 0x20U);
    }
#endif
}

void av1_s73rn_002abd68(void) {
#if !defined(__mips__)
    u8 *g = av1_s73rn_g_004413d8;
    u8 *p0;
    av1_s73rn_002ac0c0();
    p0 = AV1_S73RN_RD_PTR32(g, 0);
    if (p0 != NULL) {
        av1_s73rn_c_0021d098_vp(p0);
    }
    av1_s73rn_c_00380e38_vpui(g, 0U, 0x2cU);
#else
    typedef struct {
        void *f0;
    } G4413D8_BD;
    G4413D8_BD *g = (G4413D8_BD *)av1_s73rn_g_004413d8;
    av1_s73rn_002ac0c0();
    if (g->f0 != NULL) {
        av1_s73rn_c_0021d098_vp(g->f0);
    }
    av1_s73rn_c_00380e38_vpui(g, 0U, 0x2cU);
#endif
}

void av1_s73rn_002b2e10(u16 id) {
#if !defined(__mips__)
    u8 *p = AV1_S73RN_RD_PTR32(av1_s73rn_g_00441420, 0);
    while (p != NULL) {
        u8 *cur = p;
        u16 f12 = AV1_S73RN_RD_U16(cur, 0x12);
        p = AV1_S73RN_RD_PTR32(p, 0);
        if (f12 == id) {
            av1_s73rn_c_002b2da0_vp(AV1_S73RN_RD_PTR32(cur, 0x18));
        }
    }
#else
    typedef struct Node2E10 {
        struct Node2E10 *next;
        u8 pad4[0x0e];
        u16 f12;
        u8 pad14[4];
        void *f18;
    } Node2E10;
    Node2E10 *p = *(Node2E10 **)av1_s73rn_g_00441420;
    while (p != NULL) {
        Node2E10 *cur = p;
        p = p->next;
        if (cur->f12 == id) {
            av1_s73rn_c_002b2da0_vp(cur->f18);
        }
    }
#endif
}

void av1_s73rn_002c4578(u8 *src_ptr, u8 *dst_ptr) {
#if !defined(__mips__)
    const char *s = (const char *)AV1_S73RN_RD_PTR32(src_ptr, 0);
    if (s != NULL) {
        u32 len = av1_s73rn_c_00381438_up(s);
        char *buf = (char *)av1_s73rn_c_0021d208_pu(len + 1U);
        AV1_S73RN_WR_PTR32(dst_ptr, 0, buf);
        av1_s73rn_c_0038131c_vpp(buf, (const char *)AV1_S73RN_RD_PTR32(src_ptr, 0));
    } else {
        AV1_S73RN_WR_PTR32(dst_ptr, 0, NULL);
    }
#else
    char **src = (char **)src_ptr;
    char **dst = (char **)dst_ptr;
    if (*src != NULL) {
        u32 len = av1_s73rn_c_00381438_up(*src);
        char *buf = (char *)av1_s73rn_c_0021d208_pu(len + 1U);
        *dst = buf;
        av1_s73rn_c_0038131c_vpp(buf, *src);
    } else {
        *dst = NULL;
    }
#endif
}

f32 av1_s73rn_002c5f90(f32 a, f32 b) {
    if (a <= b) {
        return a + av1_s73rn_c_002c5f68_ff(b - a);
    }
    return b + av1_s73rn_c_002c5f68_ff(a - b);
}
