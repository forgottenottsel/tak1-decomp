#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7.2 World / Stage / Mover (-G0 -fno-common). */

#if defined(__mips__)
#define AV1_RD_PTR(b, o)      (*(u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_CPTR(b, o)     (*(const u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_S16(b, o)      (*(const s16 *)((const u8 *)(b) + (o)))
#define AV1_RD_S32(b, o)      (*(const s32 *)((const u8 *)(b) + (o)))
#define AV1_RD_F32(b, o)      (*(const f32 *)((const u8 *)(b) + (o)))
#define AV1_RD_U8(b, o)       (*(const u8 *)((const u8 *)(b) + (o)))
#define AV1_WR_U8(b, o, v)    (*(u8 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_S32(b, o, v)   (*(s32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_F32(b, o, v)   (*(f32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_PTR32(b, o, v) (*(const void **)((u8 *)(b) + (o)) = (v))
#define AV1_PTR_ADD(b, o)     ((u8 *)(b) + (o))
#define AV1_VCALL(vt, o, T)   (*(const T *)((const u8 *)(vt) + (o)))
typedef unsigned int av1_s72wh_u128 __attribute__((mode(TI)));
#else
#include <stdint.h>
#include <string.h>
extern void av1_s72wh_ptr32_write(void *base, s32 off, const void *val);
extern u8 *av1_s72wh_ptr32_read(const void *base, s32 off);
extern const u8 *av1_s72wh_cptr_read(const void *base, s32 off);
static inline u8 *av1_s72wh_w_ptr_add(u8 *b, s32 o) { return (b != NULL) ? (b + o) : NULL; }
static inline s16 av1_s72wh_w_rd_s16(const void *b, s32 o) { s16 v; if (b == NULL) { return 0; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline s32 av1_s72wh_w_rd_s32(const void *b, s32 o) { s32 v; if (b == NULL) { return 0; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline f32 av1_s72wh_w_rd_f32(const void *b, s32 o) { f32 v; if (b == NULL) { return 0.0f; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline u8 av1_s72wh_w_rd_u8(const void *b, s32 o) { if (b == NULL) { return 0U; } return *((const u8 *)b + o); }
static inline void av1_s72wh_w_wr_u8(void *b, s32 o, u8 v) { if (b == NULL) { return; } *((u8 *)b + o) = v; }
static inline void av1_s72wh_w_wr_s32(void *b, s32 o, s32 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static inline void av1_s72wh_w_wr_f32(void *b, s32 o, f32 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
#define AV1_RD_PTR(b, o)      av1_s72wh_ptr32_read((b), (o))
#define AV1_RD_CPTR(b, o)     av1_s72wh_cptr_read((b), (o))
#define AV1_RD_S16(b, o)      av1_s72wh_w_rd_s16((b), (o))
#define AV1_RD_S32(b, o)      av1_s72wh_w_rd_s32((b), (o))
#define AV1_RD_F32(b, o)      av1_s72wh_w_rd_f32((b), (o))
#define AV1_RD_U8(b, o)       av1_s72wh_w_rd_u8((b), (o))
#define AV1_WR_U8(b, o, v)    av1_s72wh_w_wr_u8((b), (o), (v))
#define AV1_WR_S32(b, o, v)   av1_s72wh_w_wr_s32((b), (o), (v))
#define AV1_WR_F32(b, o, v)   av1_s72wh_w_wr_f32((b), (o), (v))
#define AV1_WR_PTR32(b, o, v) av1_s72wh_ptr32_write((b), (o), (v))
#define AV1_PTR_ADD(b, o)     av1_s72wh_w_ptr_add((b), (o))
typedef struct { u64 lo; u64 hi; } av1_s72wh_u128;
#endif

typedef struct {
    f32 x;
    f32 y;
    f32 z;
} Av1S72whVec3;

typedef struct {
    f32 x;
    f32 y;
    f32 z;
    f32 w;
} Av1S72whVec4;

typedef struct {
    Av1S72whVec3 r0;
    Av1S72whVec3 r1;
    Av1S72whVec3 r2;
} Av1S72whMat33;

typedef struct {
    Av1S72whVec4 r0;
    Av1S72whVec4 r1;
    Av1S72whVec4 r2;
    Av1S72whVec4 r3;
} Av1S72whMat44;

typedef void (*Av1S72whWVtV0)(void *self);
typedef void (*Av1S72whWVtV1)(void *self, s32 a1);

#if !defined(__mips__)
static void av1_s72wh_w_noop_v0(void *self) { (void)self; }
static void av1_s72wh_w_noop_v1(void *self, s32 a1) { (void)self; (void)a1; }
static inline Av1S72whWVtV0 av1_s72wh_w_rdfn_v0(const void *vt, s32 o) { Av1S72whWVtV0 fn; if (vt == NULL) { return av1_s72wh_w_noop_v0; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s72wh_w_noop_v0; }
static inline Av1S72whWVtV1 av1_s72wh_w_rdfn_v1(const void *vt, s32 o) { Av1S72whWVtV1 fn; if (vt == NULL) { return av1_s72wh_w_noop_v1; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s72wh_w_noop_v1; }
#define AV1_VCALL_V0(vt, o)   (av1_s72wh_w_rdfn_v0((vt), (o)))
#define AV1_VCALL_V1(vt, o)   (av1_s72wh_w_rdfn_v1((vt), (o)))
#define AV1_TV0(obj, vo, so)  AV1_VCALL_V0(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_PTR_ADD((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))))
#else
#define AV1_VCALL_V0(vt, o)   AV1_VCALL((vt), (o), Av1S72whWVtV0)
#define AV1_VCALL_V1(vt, o)   AV1_VCALL((vt), (o), Av1S72whWVtV1)
#define AV1_TV0(obj, vo, so)  AV1_VCALL(AV1_RD_CPTR((obj), (vo)), (so) + 4, Av1S72whWVtV0)((obj) + AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so)))
#endif

extern u32 av1_s72wh_g_0043ad48;
extern u32 av1_s72wh_g_0043ad4c;

extern void av1_s72wh_c_0021d2b8(void *p);
extern void av1_s72wh_c_0021d348(void *p);
extern void *av1_s72wh_c_00252ed8(void *p);
extern void *av1_s72wh_c_00254738(void *p);
extern void av1_s72wh_c_002889f0(void *p, void *a1, void *a2, s32 a3, s32 a4, s32 a5, s32 a6);
extern void av1_s72wh_c_0028b240(void *p);
extern void *av1_s72wh_c_0028e648(void);
extern void av1_s72wh_c_00297538(void *p, s32 flags);
extern void av1_s72wh_c_00297738(void *p, s32 a1);
extern void av1_s72wh_c_002977b0(void *p, s32 a1);
extern void *av1_s72wh_c_00298c70(void *p);
extern s32 av1_s72wh_c_0029c5e0(const char *s, void *p, s32 id, f32 f);
extern s32 av1_s72wh_c_0029c7e8(void *p, s32 id, f32 f0, f32 f1);
extern s32 av1_s72wh_c_0029d110(void *p);
extern s32 av1_s72wh_c_002a8610(const char *s, void *p1, void *p2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8);
extern void av1_s72wh_c_002a8b38(void *p);
extern void av1_s72wh_c_002a8ba0(void *p);
extern void av1_s72wh_c_002aa140(void *q, f32 f, void *p);
extern void av1_s72wh_c_002aa248(void *p, const f32 *vec, s32 flag);
extern void av1_s72wh_c_002ae3e8(void *p, s32 a1, s32 a2);
extern void av1_s72wh_c_002ae788(void *p, s32 a1, s32 a2);
extern void av1_s72wh_c_002ae948(void *p, s32 a1);
extern void av1_s72wh_c_002aeb28(void *p, s32 a1);
extern void av1_s72wh_c_002b0450(void *a, void *b);
extern void av1_s72wh_c_002b63a8(void *p);
extern void av1_s72wh_c_002b63b8(void *p);
extern s32 av1_s72wh_c_002b8758(void *p, s32 a1, u16 a2, s32 a3);
extern void av1_s72wh_c_002b88a8(void *p, s32 a1, s32 a2);
extern s32 av1_s72wh_c_002b8ad0(void *p, s32 a1);
extern void av1_s72wh_c_002bdf98(void *self, void *ctx, s32 val);
extern s32 av1_s72wh_c_002be098_i(void *self, void *ctx);
extern void *av1_s72wh_c_002be098_p(void *self, void *ctx);
extern f32 av1_s72wh_c_002be0f8(void *self, void *ctx);
extern char *av1_s72wh_c_002be150(void *self, void *ctx, u8 *flag);
extern void av1_s72wh_c_002bf9a0(s32 id, f32 f);
extern void av1_s72wh_c_002c0900(void *p, s32 *out, const char *s);
extern void av1_s72wh_c_002c0a78(void *p, s32 a1, void *out);
extern void av1_s72wh_c_002c0b30(void *p, s32 a1, void *out);
extern void av1_s72wh_c_002c0bf8(void *p, s32 a1, void *out);
extern void av1_s72wh_c_002c0d98(void *p, s32 a1, void *out);
extern void av1_s72wh_c_002c15b8(void *p);
extern void av1_s72wh_c_002c2860(void *a, void *b, s32 sz);
extern s32 av1_s72wh_c_002c6370(void *p, s32 a1, s32 a2);
extern void av1_s72wh_c_002dc8b8(f32 f);
extern void av1_s72wh_c_002dcd88(void *p, const char *s, u8 *out);
extern u8 *av1_s72wh_c_002dcdb8(void *p, u8 idx);
extern void av1_s72wh_c_002dd0b8(void *p, u8 b, s32 flag);
extern s32 av1_s72wh_c_002ddef0(void *p);
extern void av1_s72wh_c_002de550(void *p, void *sub, s32 a, const char *s);
extern void av1_s72wh_c_002de628(void *p, void *sub);
extern s32 av1_s72wh_c_002e5020(void *p, s32 a1);
extern void av1_s72wh_c_002e7c98(void *p);
extern void av1_s72wh_c_002ef418(void *p, const char *s);
extern void av1_s72wh_c_002eff58(void *p);
extern void av1_s72wh_c_002eff90(void *p);
extern char *av1_s72wh_c_0031d3e0(void *p);
extern void av1_s72wh_c_003284a0(void *p, f32 f);
extern void av1_s72wh_c_00328578(void *p, f32 f);
extern void av1_s72wh_c_00328650(void *p, f32 f);
extern void av1_s72wh_c_00328af8(void *p, f32 x, f32 y, f32 z);
extern void av1_s72wh_c_00328db0(void *p, f32 x, f32 y, f32 z, f32 w);
extern void av1_s72wh_c_003290d8(void *p, f32 x, f32 y, f32 z);
extern void av1_s72wh_c_003293c0(void *p, f32 x, f32 y, f32 z, f32 w);
extern void av1_s72wh_c_003296f8(void *p, f32 x, f32 y, f32 z);
extern void av1_s72wh_c_003299c0(void *p, f32 x, f32 y, f32 z, f32 w);
extern void av1_s72wh_c_00329d08(void *p, f32 x, f32 y, f32 z);
extern void av1_s72wh_c_0032cd78(void *p, f32 f, s32 a1, s32 a2);
extern void av1_s72wh_c_0032efd0(void *p, f32 a, f32 b);
extern void av1_s72wh_c_0032f068(void *p, s32 flag);
extern s32 av1_s72wh_c_003811d0(const char *a, const char *b);

/* 0x002d1ac8 (60 B) */
void av1_s72wh_002d1ac8(u8 *self, f32 dt) {
    if (AV1_RD_U8(self, 1) == 0) {
        AV1_WR_F32(self, 0x34, AV1_RD_F32(self, 0x34) + dt);
        if (AV1_RD_U8(self, 2) != 0) {
            if (AV1_RD_F32(self, 0x38) <= AV1_RD_F32(self, 0x34)) {
                AV1_WR_U8(self, 0, 0);
            }
        }
    }
}

/* 0x002d1b80 (76 B) */
s32 av1_s72wh_002d1b80(f32 a, f32 b, f32 c, f32 d) {
    if (b <= a) {
        return 1;
    }
    {
        f32 neg_d = -d;
        return 0.0f <= (c * c - (neg_d + neg_d) * (b - a));
    }
}

/* 0x002d6900 (44 B) */
void av1_s72wh_002d6900(u8 *self) {
    s32 i;
#if !defined(__mips__)
    if (self == NULL) {
        return;
    }
#endif
    for (i = 0x12; i >= 0; i--) {
        AV1_WR_U8(self, 0, AV1_RD_U8(self, 1));
        self += 2;
    }
}

/* 0x002d69a0 (44 B) */
void av1_s72wh_002d69a0(u8 *self) {
    u32 i;
#if !defined(__mips__)
    if (self == NULL) {
        return;
    }
#endif
    for (i = 0; i < 19U; i++) {
        AV1_WR_U8(self, 0, AV1_RD_U8(self, 1));
        self += 2;
    }
}

/* 0x002d7fb8 (32 B) */
void av1_s72wh_002d7fb8(u8 *self, s32 idx) {
    u8 *base;
    s32 off;
    u8 *p;
#if !defined(__mips__)
    if (self == NULL) {
        return;
    }
#endif
    base = self + 1;
    off = idx << 1;
    p = base + off;
    self[off] = *p;
    *p = 0U;
}

/* 0x002daac8 (32 B) */
void av1_s72wh_002daac8(u8 *self, s32 flag) {
    AV1_WR_S32(self, 0x4490, 0);
    if (flag != 0) {
        AV1_WR_S32(self, 0x4484, -1);
    } else {
        AV1_WR_S32(self, 0x4484, -2);
    }
    AV1_WR_S32(self, 0x4488, AV1_RD_S32(self, 0x4484));
}

/* 0x002db908 (52 B) */
void av1_s72wh_002db908(u8 *self) {
    u8 *p = AV1_RD_PTR(self, 0);
    while (p != NULL) {
        AV1_WR_U8(p, 0x19c, 1);
        if (AV1_RD_PTR(p, 0) != NULL) {
            p = AV1_RD_PTR(p, 0);
        } else {
            p = AV1_RD_PTR(p, 0x190);
        }
    }
}

/* 0x002db9c0 (52 B) */
void av1_s72wh_002db9c0(u8 *self, f32 val) {
    u8 *p = AV1_RD_PTR(self, 0);
    while (p != NULL) {
        AV1_WR_F32(p, 0x194, val);
        if (AV1_RD_PTR(p, 0) != NULL) {
            p = AV1_RD_PTR(p, 0);
        } else {
            p = AV1_RD_PTR(p, 0x190);
        }
    }
}

/* 0x002db9f8 (52 B) */
void av1_s72wh_002db9f8(u8 *self, s32 val) {
    u8 *p = AV1_RD_PTR(self, 0);
    while (p != NULL) {
        AV1_WR_S32(p, 0x198, val);
        if (AV1_RD_PTR(p, 0) != NULL) {
            p = AV1_RD_PTR(p, 0);
        } else {
            p = AV1_RD_PTR(p, 0x190);
        }
    }
}

/* 0x002dba30 (52 B) */
void av1_s72wh_002dba30(u8 *self, f32 val) {
    u8 *p = AV1_RD_PTR(self, 0);
    while (p != NULL) {
        AV1_WR_F32(p, 0x180, val);
        if (AV1_RD_PTR(p, 0) != NULL) {
            p = AV1_RD_PTR(p, 0);
        } else {
            p = AV1_RD_PTR(p, 0x190);
        }
    }
}

/* 0x002df358 (52 B) */
s32 av1_s72wh_002df358(const u8 *self) {
    const u8 *p = AV1_RD_CPTR(self, 0);
    s32 n = 0;
    while (p != NULL) {
        p = AV1_RD_CPTR(p, 0x14);
        n++;
    }
    return n;
}

/* 0x002eea88 (48 B) */
s32 av1_s72wh_002eea88(const u8 *self, s32 a1) {
    u8 *p = AV1_RD_PTR(self, 0x1dc);
    if (p == NULL) {
        return 2;
    }
    return av1_s72wh_c_002e5020(p, a1);
}

/* 0x002f4758 (48 B) */
s32 av1_s72wh_002f4758(const u8 *self, s32 a1) {
    u8 *p = AV1_RD_PTR(self, 0x14);
    if (p == NULL) {
        return -1;
    }
    return av1_s72wh_c_002c6370(p, a1, -1);
}

/* 0x002f4788 (48 B) */
s32 av1_s72wh_002f4788(const u8 *self, s32 a1) {
    u8 *p = AV1_RD_PTR(self, 0x14);
    if (p == NULL) {
        return -1;
    }
    return av1_s72wh_c_002c6370(p, a1, -1);
}

/* 0x002db260 (12 B) */
u32 av1_s72wh_002db260(void *unused, u32 sz) {
    (void)unused;
    return (sz + 1023U) >> 10;
}

/* 0x002db418 (128 B) */
void av1_s72wh_002db418(u8 *self, s32 flags) {
    u8 *p = AV1_RD_PTR(self, 0);
    if (p != NULL) {
        const u8 *vt = AV1_RD_CPTR(p, 0x40);
        AV1_VCALL_V1(vt, 0x0c)(AV1_PTR_ADD(p, AV1_RD_S16(vt, 8)), 3);
    }
    if (AV1_RD_PTR(self, 4) != NULL && AV1_RD_PTR(self, 8) != NULL) {
        av1_s72wh_c_002c2860(AV1_RD_PTR(self, 4), AV1_PTR_ADD(self, 8), 0x14);
    }
    if ((flags & 1) != 0) {
        av1_s72wh_c_0021d2b8(self);
    }
}

/* 0x002db750 (72 B) */
void av1_s72wh_002db750(u8 *self) {
    u8 *p = AV1_RD_PTR(self, 0);
    while (p != NULL) {
        av1_s72wh_c_002e7c98(p);
        if (AV1_RD_PTR(p, 0) != NULL) {
            p = AV1_RD_PTR(p, 0);
        } else {
            p = AV1_RD_PTR(p, 0x190);
        }
    }
}

/* 0x002dc720 (104 B) */
void av1_s72wh_002dc720(u8 *self) {
    av1_s72wh_c_002de628(self, AV1_RD_PTR(self, 0xa4));
    if (AV1_RD_PTR(self, 0xa4) != NULL && AV1_RD_PTR(self, 0xc0) == NULL) {
        av1_s72wh_c_002ae948(AV1_RD_PTR(self, 0xa4), 0);
        av1_s72wh_c_0028b240(AV1_RD_PTR(self, 0xa4));
    }
    if (AV1_RD_PTR(self, 0xc0) != NULL) {
        av1_s72wh_c_00297538(AV1_RD_PTR(self, 0xc0), 3);
    }
    AV1_WR_PTR32(self, 0xc0, NULL);
}

/* 0x002dc788 (100 B) */
void av1_s72wh_002dc788(u8 *self, s32 a1) {
    if (AV1_RD_PTR(self, 0xa4) != NULL && AV1_RD_PTR(self, 0xc0) == NULL) {
        av1_s72wh_c_002ae3e8(AV1_RD_PTR(self, 0xa4), 0, a1);
    }
    if (AV1_RD_PTR(self, 0xc0) != NULL) {
        av1_s72wh_c_00297738(AV1_RD_PTR(self, 0xc0), a1);
    }
}

/* 0x002dc7f0 (96 B) */
void av1_s72wh_002dc7f0(u8 *self, s32 a1) {
    if (AV1_RD_PTR(self, 0xa4) != NULL && AV1_RD_PTR(self, 0xc0) == NULL) {
        av1_s72wh_c_002ae788(AV1_RD_PTR(self, 0xa4), a1, 0);
    }
    if (AV1_RD_PTR(self, 0xc0) != NULL) {
        av1_s72wh_c_002977b0(AV1_RD_PTR(self, 0xc0), a1);
    }
}

/* 0x002dc850 (104 B) */
u8 *av1_s72wh_002dc850(u8 *self, u8 *new_p) {
    u8 *old_p;
    av1_s72wh_c_002ae948(AV1_RD_PTR(self, 0xa4), 0);
    old_p = AV1_RD_PTR(self, 0xa4);
    AV1_WR_PTR32(self, 0xa4, new_p);
    av1_s72wh_c_002ae3e8(new_p, 0, 0);
    av1_s72wh_c_002b0450(old_p, new_p);
    return old_p;
}

/* 0x002dcc10 (132 B) */
void av1_s72wh_002dcc10(u8 *self, s32 unused, s32 a2, s32 a3, s32 a4, s32 a5) {
    u8 *sub = AV1_RD_PTR(self, 0xa4);
    void *obj;
    (void)unused;
    obj = av1_s72wh_c_00298c70(AV1_RD_PTR(sub, 0x168));
    av1_s72wh_c_002889f0(self, sub, obj, a2, a3, a4, a5);
}

/* 0x002dce70 (44 B) */
av1_s72wh_u128 av1_s72wh_002dce70(u8 *self, u8 idx) {
    av1_s72wh_u128 out;
#if !defined(__mips__)
    memset(&out, 0, sizeof(out));
#endif
    av1_s72wh_c_002c0d98(AV1_RD_PTR(AV1_RD_PTR(self, 0xa4), 0x0c), idx, &out);
    return out;
}

/* 0x002dcf20 (124 B) */
void av1_s72wh_002dcf20(u8 *self, u8 idx, Av1S72whMat33 *dst) {
    Av1S72whMat44 m;
#if !defined(__mips__)
    memset(&m, 0, sizeof(m));
    if (dst == NULL) {
        return;
    }
#endif
    av1_s72wh_c_002c0a78(AV1_RD_PTR(AV1_RD_PTR(self, 0xa4), 0x0c), idx, &m);
    dst->r0.x = m.r0.x;
    dst->r0.y = m.r0.y;
    dst->r0.z = m.r0.z;
    dst->r1.x = m.r1.x;
    dst->r1.y = m.r1.y;
    dst->r1.z = m.r1.z;
    dst->r2.x = m.r2.x;
    dst->r2.y = m.r2.y;
    dst->r2.z = m.r2.z;
}

/* 0x002dcfa8 (124 B) */
void av1_s72wh_002dcfa8(u8 *self, u8 idx, Av1S72whMat33 *dst) {
    Av1S72whMat44 m;
#if !defined(__mips__)
    memset(&m, 0, sizeof(m));
    if (dst == NULL) {
        return;
    }
#endif
    av1_s72wh_c_002c0b30(AV1_RD_PTR(AV1_RD_PTR(self, 0xa4), 0x0c), idx, &m);
    dst->r0.x = m.r0.x;
    dst->r0.y = m.r0.y;
    dst->r0.z = m.r0.z;
    dst->r1.x = m.r1.x;
    dst->r1.y = m.r1.y;
    dst->r1.z = m.r1.z;
    dst->r2.x = m.r2.x;
    dst->r2.y = m.r2.y;
    dst->r2.z = m.r2.z;
}

/* 0x002dd030 (124 B) */
void av1_s72wh_002dd030(u8 *self, u8 idx, Av1S72whMat33 *dst) {
    Av1S72whMat44 m;
#if !defined(__mips__)
    memset(&m, 0, sizeof(m));
    if (dst == NULL) {
        return;
    }
#endif
    av1_s72wh_c_002c0bf8(AV1_RD_PTR(AV1_RD_PTR(self, 0xa4), 0x0c), idx, &m);
    dst->r0.x = m.r0.x;
    dst->r0.y = m.r0.y;
    dst->r0.z = m.r0.z;
    dst->r1.x = m.r1.x;
    dst->r1.y = m.r1.y;
    dst->r1.z = m.r1.z;
    dst->r2.x = m.r2.x;
    dst->r2.y = m.r2.y;
    dst->r2.z = m.r2.z;
}

/* 0x002dd140 (44 B) */
void av1_s72wh_002dd140(u8 *self, s32 idx) {
    s32 off = idx * 20 + 0x108;
    av1_s72wh_c_002c15b8(AV1_PTR_ADD(AV1_RD_PTR(self, 0xa4), off));
}

/* 0x002dd8f8 (36 B) */
void av1_s72wh_002dd8f8(u8 *self) {
#if !defined(__mips__)
    if (self == NULL) {
        return;
    }
#endif
    *(Av1S72whVec3 *)(self + 0x140) = *(const Av1S72whVec3 *)(self + 0x14c);
    AV1_WR_U8(self, 0x158, 1);
}

/* 0x002ddef8 (116 B) */
s32 av1_s72wh_002ddef8(u8 *self) {
    s32 sum = 0;
    s32 i;
    u8 *sub = AV1_RD_PTR(self, 0xa4);
    for (i = 0; i < 4; i++) {
        sum += av1_s72wh_c_002b8ad0(sub, i);
    }
    return av1_s72wh_c_002ddef0(self) + sum;
}

/* 0x003011a8 (148 B) */
void av1_s72wh_003011a8(void *self, void *ctx) {
    void *p = av1_s72wh_c_002be098_p(self, ctx);
    f32 x = av1_s72wh_c_002be0f8(self, ctx);
    f32 y = av1_s72wh_c_002be0f8(self, ctx);
    f32 z = av1_s72wh_c_002be0f8(self, ctx);
    f32 vec[3];
    vec[0] = x;
    vec[1] = y;
    vec[2] = z;
    av1_s72wh_c_002aa248(p, vec, 1);
}

/* 0x00301240 (156 B) */
void av1_s72wh_00301240(u8 *self, void *ctx) {
    u8 flag;
    char *s = av1_s72wh_c_002be150(self, ctx, &flag);
    u8 *sub = AV1_RD_PTR(self, 0xc8);
    s32 res = av1_s72wh_c_002a8610(s, AV1_PTR_ADD(sub, 0x40), AV1_PTR_ADD(sub, 0x80), 0, 0, 0, 0, 0, -1);
    av1_s72wh_c_002bdf98(self, ctx, res);
    if (flag != 0 && s != NULL) {
        av1_s72wh_c_0021d348(s);
    }
}

/* 0x003012e0 (112 B) */
void av1_s72wh_003012e0(void *self, void *ctx) {
    s32 cond = (av1_s72wh_c_002be098_i(self, ctx) != 0);
    void *p = av1_s72wh_c_002be098_p(self, ctx);
    if (p != NULL) {
        if (cond != 0) {
            av1_s72wh_c_002a8b38(p);
        } else {
            av1_s72wh_c_002a8ba0(p);
        }
    }
}

/* 0x00301548 (112 B) */
void av1_s72wh_00301548(void *self, void *ctx) {
    void *p = av1_s72wh_c_002be098_p(self, ctx);
    f32 f = av1_s72wh_c_002be0f8(self, ctx);
    av1_s72wh_c_002aa140(av1_s72wh_c_002be098_p(self, ctx), f, p);
}

/* 0x003015b8 (112 B) */
void av1_s72wh_003015b8(void *self, void *ctx) {
    s32 cond = (av1_s72wh_c_002be098_i(self, ctx) != 0);
    void *p = av1_s72wh_c_002be098_p(self, ctx);
    if (p != NULL) {
        if (cond != 0) {
            av1_s72wh_c_002b63a8(p);
        } else {
            av1_s72wh_c_002b63b8(p);
        }
    }
}

/* 0x00301658 (132 B) */
void av1_s72wh_00301658(u8 *self, void *ctx) {
    u8 flag;
    s32 id;
    char *s = av1_s72wh_c_002be150(self, ctx, &flag);
    u8 *sub = AV1_RD_PTR(self, 0xc8);
    av1_s72wh_c_002c0900(AV1_RD_PTR(AV1_RD_PTR(sub, 0xa4), 0x0c), &id, s);
    av1_s72wh_c_002bdf98(self, ctx, id);
    if (flag != 0 && s != NULL) {
        av1_s72wh_c_0021d348(s);
    }
}

/* 0x003016e0 (152 B) */
void av1_s72wh_003016e0(u8 *self, void *ctx) {
    u8 flag;
    s32 id;
    char *s = av1_s72wh_c_002be150(self, ctx, &flag);
    f32 f = av1_s72wh_c_002be0f8(self, ctx);
    u8 *sub = AV1_RD_PTR(self, 0xc8);
    av1_s72wh_c_002c0900(AV1_RD_PTR(AV1_RD_PTR(sub, 0xa4), 0x0c), &id, s);
    av1_s72wh_c_002bf9a0(id, f);
    if (flag != 0 && s != NULL) {
        av1_s72wh_c_0021d348(s);
    }
}

/* 0x00301778 (168 B) */
void av1_s72wh_00301778(void *self, void *ctx) {
    u8 flag;
    s32 id;
    f32 f = av1_s72wh_c_002be0f8(self, ctx);
    char *s = av1_s72wh_c_002be150(self, ctx, &flag);
    u8 *obj = (u8 *)av1_s72wh_c_002be098_p(self, ctx);
    u8 *sub = AV1_RD_PTR(AV1_RD_PTR(obj, 0xa4), 0xc8);
    av1_s72wh_c_002c0900(AV1_RD_PTR(AV1_RD_PTR(sub, 0xa4), 0x0c), &id, s);
    av1_s72wh_c_002bf9a0(id, f);
    if (flag != 0 && s != NULL) {
        av1_s72wh_c_0021d348(s);
    }
}

/* 0x00301ea0 (140 B) */
void av1_s72wh_00301ea0(u8 *self, void *ctx) {
    u8 flag;
    s32 eq = 0;
    char *s = av1_s72wh_c_002be150(self, ctx, &flag);
    char *name = av1_s72wh_c_0031d3e0(AV1_RD_PTR(self, 0xc8));
    if (name != NULL) {
        eq = (av1_s72wh_c_003811d0(name, s) == 0);
    }
    av1_s72wh_c_002bdf98(self, ctx, eq);
    if (flag != 0) {
        av1_s72wh_c_0021d2b8(s);
    }
}

/* 0x003022a8 (140 B) */
void av1_s72wh_003022a8(u8 *self, void *ctx) {
    u8 flag;
    u8 *sub = AV1_RD_PTR(self, 0xc8);
    s32 a = av1_s72wh_c_002be098_i(self, ctx);
    char *s = av1_s72wh_c_002be150(self, ctx, &flag);
    av1_s72wh_c_002de550(sub, AV1_RD_PTR(sub, 0xa4), a, s);
    if (flag != 0 && s != NULL) {
        av1_s72wh_c_0021d348(s);
    }
}

/* 0x003029a0 (216 B) */
void av1_s72wh_003029a0(u8 *self, void *ctx) {
    u8 f1;
    u8 f2;
    s32 id;
    char *s1 = av1_s72wh_c_002be150(self, ctx, &f1);
    char *s2 = av1_s72wh_c_002be150(self, ctx, &f2);
    u8 *sub = AV1_RD_PTR(self, 0xc8);
    s32 res;
    av1_s72wh_c_002c0900(AV1_RD_PTR(AV1_RD_PTR(sub, 0xa4), 0x0c), &id, s2);
    res = av1_s72wh_c_0029c5e0(s1, sub, id, 0.0f);
    av1_s72wh_c_002bdf98(self, ctx, res);
    if (f1 != 0 && s1 != NULL) {
        av1_s72wh_c_0021d348(s1);
    }
    if (f2 != 0 && s2 != NULL) {
        av1_s72wh_c_0021d348(s2);
    }
}

/* 0x00302a78 (196 B) */
void av1_s72wh_00302a78(void *self, void *ctx) {
    u8 flag;
    s32 id;
    f32 f = av1_s72wh_c_002be0f8(self, ctx);
    char *s = av1_s72wh_c_002be150(self, ctx, &flag);
    u8 *obj = (u8 *)av1_s72wh_c_002be098_p(self, ctx);
    s32 res;
    av1_s72wh_c_002c0900(AV1_RD_PTR(AV1_RD_PTR(obj, 0xa4), 0x0c), &id, s);
    res = av1_s72wh_c_0029c7e8(obj, id, f, 0.0f);
    av1_s72wh_c_002bdf98(self, ctx, res);
    if (flag != 0 && s != NULL) {
        av1_s72wh_c_0021d348(s);
    }
}

/* 0x00302cb8 (120 B) */
void av1_s72wh_00302cb8(u8 *self, void *ctx) {
    s32 flag = (av1_s72wh_c_002be098_i(self, ctx) != 0);
    u8 *sub = AV1_RD_PTR(self, 0xc8);
    const u8 *vt = AV1_RD_CPTR(sub, 0x30);
    AV1_VCALL_V1(vt, 0x64)(AV1_PTR_ADD(sub, AV1_RD_S16(vt, 0x60)), flag);
    av1_s72wh_c_0032f068(sub, flag);
    if (flag != 0) {
        av1_s72wh_c_002eff90(sub);
    } else {
        av1_s72wh_c_002eff58(sub);
    }
}

/* 0x00302f50 (172 B) */
void av1_s72wh_00302f50(void *self, void *ctx) {
    u8 *p = (u8 *)av1_s72wh_c_002be098_p(self, ctx);
    av1_s72wh_c_00328650(p, av1_s72wh_c_002be0f8(self, ctx));
    av1_s72wh_c_00328578(p, av1_s72wh_c_002be0f8(self, ctx));
    av1_s72wh_c_003284a0(p, av1_s72wh_c_002be0f8(self, ctx));
    AV1_TV0(p, 0x30, 0xa8);
    AV1_TV0(p, 0x30, 0x90);
}

/* 0x00303d40 (116 B) */
void av1_s72wh_00303d40(u8 *self, void *ctx) {
    f32 z = av1_s72wh_c_002be0f8(self, ctx);
    f32 y = av1_s72wh_c_002be0f8(self, ctx);
    f32 x = av1_s72wh_c_002be0f8(self, ctx);
    av1_s72wh_c_00328af8(AV1_RD_PTR(self, 0xc8), x, y, z);
}

/* 0x00303db8 (140 B) */
void av1_s72wh_00303db8(void *self, void *ctx) {
    f32 z = av1_s72wh_c_002be0f8(self, ctx);
    f32 y = av1_s72wh_c_002be0f8(self, ctx);
    f32 x = av1_s72wh_c_002be0f8(self, ctx);
    void *p = av1_s72wh_c_002be098_p(self, ctx);
    av1_s72wh_c_00328af8(p, x, y, z);
}

/* 0x00303e48 (120 B) */
void av1_s72wh_00303e48(u8 *self, void *ctx) {
    f32 z = av1_s72wh_c_002be0f8(self, ctx);
    f32 y = av1_s72wh_c_002be0f8(self, ctx);
    f32 x = av1_s72wh_c_002be0f8(self, ctx);
    av1_s72wh_c_00328db0(AV1_RD_PTR(self, 0xc8), x, y, z, 0.0f);
}

/* 0x00303ec0 (116 B) */
void av1_s72wh_00303ec0(u8 *self, void *ctx) {
    f32 z = av1_s72wh_c_002be0f8(self, ctx);
    f32 y = av1_s72wh_c_002be0f8(self, ctx);
    f32 x = av1_s72wh_c_002be0f8(self, ctx);
    av1_s72wh_c_003290d8(AV1_RD_PTR(self, 0xc8), x, y, z);
}

/* 0x00303f38 (140 B) */
void av1_s72wh_00303f38(void *self, void *ctx) {
    f32 z = av1_s72wh_c_002be0f8(self, ctx);
    f32 y = av1_s72wh_c_002be0f8(self, ctx);
    f32 x = av1_s72wh_c_002be0f8(self, ctx);
    void *p = av1_s72wh_c_002be098_p(self, ctx);
    av1_s72wh_c_003290d8(p, x, y, z);
}

/* 0x00303fc8 (116 B) */
void av1_s72wh_00303fc8(u8 *self, void *ctx) {
    f32 z = av1_s72wh_c_002be0f8(self, ctx);
    f32 y = av1_s72wh_c_002be0f8(self, ctx);
    f32 x = av1_s72wh_c_002be0f8(self, ctx);
    av1_s72wh_c_00329d08(AV1_RD_PTR(self, 0xc8), x, y, z);
}

/* 0x00304040 (120 B) */
void av1_s72wh_00304040(u8 *self, void *ctx) {
    f32 z = av1_s72wh_c_002be0f8(self, ctx);
    f32 y = av1_s72wh_c_002be0f8(self, ctx);
    f32 x = av1_s72wh_c_002be0f8(self, ctx);
    av1_s72wh_c_003293c0(AV1_RD_PTR(self, 0xc8), x, y, z, 0.0f);
}

/* 0x003040b8 (116 B) */
void av1_s72wh_003040b8(u8 *self, void *ctx) {
    f32 z = av1_s72wh_c_002be0f8(self, ctx);
    f32 y = av1_s72wh_c_002be0f8(self, ctx);
    f32 x = av1_s72wh_c_002be0f8(self, ctx);
    av1_s72wh_c_003296f8(AV1_RD_PTR(self, 0xc8), x, y, z);
}

/* 0x00304130 (140 B) */
void av1_s72wh_00304130(void *self, void *ctx) {
    f32 z = av1_s72wh_c_002be0f8(self, ctx);
    f32 y = av1_s72wh_c_002be0f8(self, ctx);
    f32 x = av1_s72wh_c_002be0f8(self, ctx);
    void *p = av1_s72wh_c_002be098_p(self, ctx);
    av1_s72wh_c_003296f8(p, x, y, z);
}

/* 0x003041c0 (120 B) */
void av1_s72wh_003041c0(u8 *self, void *ctx) {
    f32 z = av1_s72wh_c_002be0f8(self, ctx);
    f32 y = av1_s72wh_c_002be0f8(self, ctx);
    f32 x = av1_s72wh_c_002be0f8(self, ctx);
    av1_s72wh_c_003299c0(AV1_RD_PTR(self, 0xc8), x, y, z, 0.0f);
}

/* 0x00304450 (44 B) */
void av1_s72wh_00304450(u8 *self) {
    av1_s72wh_c_0032cd78(AV1_RD_PTR(self, 0xc8), 1.0f, 0, 0xff);
}

/* 0x003047f0 (88 B) */
void av1_s72wh_003047f0(u8 *self, void *ctx) {
    f32 a = av1_s72wh_c_002be0f8(self, ctx);
    f32 b = av1_s72wh_c_002be0f8(self, ctx);
    av1_s72wh_c_0032efd0(AV1_RD_PTR(self, 0xc8), a, b);
}
