#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7.2 HUD / UI / EzNode (-G0 -fno-common -snas). */

#if defined(__mips__)
typedef unsigned int av1_s72wh_u128 __attribute__((mode(TI)));
#define AV1_RD_PTR(b, o)      (*(u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_CPTR(b, o)     (*(const u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_S16(b, o)      (*(const s16 *)((const u8 *)(b) + (o)))
#define AV1_RD_U16(b, o)      (*(const u16 *)((const u8 *)(b) + (o)))
#define AV1_RD_S32(b, o)      (*(const s32 *)((const u8 *)(b) + (o)))
#define AV1_RD_U32(b, o)      (*(const u32 *)((const u8 *)(b) + (o)))
#define AV1_RD_F32(b, o)      (*(const f32 *)((const u8 *)(b) + (o)))
#define AV1_RD_U8(b, o)       (*(const u8 *)((const u8 *)(b) + (o)))
#define AV1_WR_S16(b, o, v)   (*(s16 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U16(b, o, v)   (*(u16 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_S32(b, o, v)   (*(s32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U32(b, o, v)   (*(u32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_F32(b, o, v)   (*(f32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U8(b, o, v)    (*(u8 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_PTR32(b, o, v) (*(const void **)((u8 *)(b) + (o)) = (v))
#define AV1_PTR_ADD(b, o)     ((u8 *)(b) + (o))
#define AV1_CPTR_ADD(b, o)    ((const u8 *)(b) + (o))
#define AV1_VCALL(vt, o, T)   (*(const T *)((const u8 *)(vt) + (o)))
#else
#include <stdint.h>
#include <string.h>
typedef struct { u64 lo, hi; } av1_s72wh_u128;
extern void av1_s72wh_ptr32_write(void *base, s32 off, const void *val);
extern u8 *av1_s72wh_ptr32_read(const void *base, s32 off);
extern const u8 *av1_s72wh_cptr_read(const void *base, s32 off);
static inline u8 *av1_s72wh_ptr_add(u8 *b, s32 o) { return (b != NULL) ? (b + o) : NULL; }
static inline const u8 *av1_s72wh_cptr_add(const u8 *b, s32 o) { return (b != NULL) ? (b + o) : NULL; }
static inline s16 av1_s72wh_rd_s16(const void *b, s32 o) { s16 v; if (b == NULL) { return 0; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline s32 av1_s72wh_rd_s32(const void *b, s32 o) { s32 v; if (b == NULL) { return 0; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline u32 av1_s72wh_rd_u32(const void *b, s32 o) { u32 v; if (b == NULL) { return 0U; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline f32 av1_s72wh_rd_f32(const void *b, s32 o) { f32 v; if (b == NULL) { return 0.0f; } memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline u8 av1_s72wh_rd_u8(const void *b, s32 o) { if (b == NULL) { return 0U; } return *((const u8 *)b + o); }
static inline void av1_s72wh_wr_u32(void *b, s32 o, u32 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static inline void av1_s72wh_wr_f32(void *b, s32 o, f32 v) { if (b == NULL) { return; } memcpy((u8 *)b + o, &v, sizeof(v)); }
static inline void av1_s72wh_wr_u8(void *b, s32 o, u8 v) { if (b == NULL) { return; } *((u8 *)b + o) = v; }
#define AV1_RD_PTR(b, o)      av1_s72wh_ptr32_read((b), (o))
#define AV1_RD_CPTR(b, o)     av1_s72wh_cptr_read((b), (o))
#define AV1_RD_S16(b, o)      av1_s72wh_rd_s16((b), (o))
#define AV1_RD_S32(b, o)      av1_s72wh_rd_s32((b), (o))
#define AV1_RD_U32(b, o)      av1_s72wh_rd_u32((b), (o))
#define AV1_RD_F32(b, o)      av1_s72wh_rd_f32((b), (o))
#define AV1_RD_U8(b, o)       av1_s72wh_rd_u8((b), (o))
#define AV1_WR_U32(b, o, v)   av1_s72wh_wr_u32((b), (o), (v))
#define AV1_WR_F32(b, o, v)   av1_s72wh_wr_f32((b), (o), (v))
#define AV1_WR_U8(b, o, v)    av1_s72wh_wr_u8((b), (o), (v))
#define AV1_WR_PTR32(b, o, v) av1_s72wh_ptr32_write((b), (o), (v))
#define AV1_PTR_ADD(b, o)     av1_s72wh_ptr_add((b), (o))
#define AV1_CPTR_ADD(b, o)    av1_s72wh_cptr_add((b), (o))
#endif

typedef struct {
    av1_s72wh_u128 q[4];
} Av1S72whBox64;

typedef void (*Av1S72whVtV0)(void *self);
typedef void (*Av1S72whVtV1)(void *self, s32 a1);
typedef void (*Av1S72whVtV1P)(void *self, void *p1);
typedef void (*Av1S72whVtV5)(void *self, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
typedef void (*Av1S72whVtF1)(void *self, f32 a1);
typedef void (*Av1S72whVtF2)(void *self, f32 a1, f32 a2);
typedef void (*Av1S72whVtF4)(void *self, f32 a1, f32 a2, f32 a3, f32 a4);
typedef void (*Av1S72whVtF8)(void *self, f32 a1, f32 a2, f32 a3, f32 a4, f32 a5, f32 a6, f32 a7, f32 a8);

#if !defined(__mips__)
static void av1_s72wh_noop_v0(void *self) { (void)self; }
static void av1_s72wh_noop_v1(void *self, s32 a1) { (void)self; (void)a1; }
static void av1_s72wh_noop_v1p(void *self, void *p1) { (void)self; (void)p1; }
static void av1_s72wh_noop_v5(void *self, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5) { (void)self; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; }
static void av1_s72wh_noop_f1(void *self, f32 a1) { (void)self; (void)a1; }
static void av1_s72wh_noop_f2(void *self, f32 a1, f32 a2) { (void)self; (void)a1; (void)a2; }
static void av1_s72wh_noop_f4(void *self, f32 a1, f32 a2, f32 a3, f32 a4) { (void)self; (void)a1; (void)a2; (void)a3; (void)a4; }
static void av1_s72wh_noop_f8(void *self, f32 a1, f32 a2, f32 a3, f32 a4, f32 a5, f32 a6, f32 a7, f32 a8) { (void)self; (void)a1; (void)a2; (void)a3; (void)a4; (void)a5; (void)a6; (void)a7; (void)a8; }
static inline Av1S72whVtV0 av1_s72wh_rdfn_v0(const void *vt, s32 o) { Av1S72whVtV0 fn; if (vt == NULL) { return av1_s72wh_noop_v0; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s72wh_noop_v0; }
static inline Av1S72whVtV1 av1_s72wh_rdfn_v1(const void *vt, s32 o) { Av1S72whVtV1 fn; if (vt == NULL) { return av1_s72wh_noop_v1; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s72wh_noop_v1; }
static inline Av1S72whVtV1P av1_s72wh_rdfn_v1p(const void *vt, s32 o) { Av1S72whVtV1P fn; if (vt == NULL) { return av1_s72wh_noop_v1p; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s72wh_noop_v1p; }
static inline Av1S72whVtV5 av1_s72wh_rdfn_v5(const void *vt, s32 o) { Av1S72whVtV5 fn; if (vt == NULL) { return av1_s72wh_noop_v5; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s72wh_noop_v5; }
static inline Av1S72whVtF1 av1_s72wh_rdfn_f1(const void *vt, s32 o) { Av1S72whVtF1 fn; if (vt == NULL) { return av1_s72wh_noop_f1; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s72wh_noop_f1; }
static inline Av1S72whVtF2 av1_s72wh_rdfn_f2(const void *vt, s32 o) { Av1S72whVtF2 fn; if (vt == NULL) { return av1_s72wh_noop_f2; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s72wh_noop_f2; }
static inline Av1S72whVtF4 av1_s72wh_rdfn_f4(const void *vt, s32 o) { Av1S72whVtF4 fn; if (vt == NULL) { return av1_s72wh_noop_f4; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s72wh_noop_f4; }
static inline Av1S72whVtF8 av1_s72wh_rdfn_f8(const void *vt, s32 o) { Av1S72whVtF8 fn; if (vt == NULL) { return av1_s72wh_noop_f8; } memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return (fn != NULL) ? fn : av1_s72wh_noop_f8; }
#define AV1_VCALL_V0(vt, o)   (av1_s72wh_rdfn_v0((vt), (o)))
#define AV1_VCALL_V1(vt, o)   (av1_s72wh_rdfn_v1((vt), (o)))
#define AV1_VCALL_V1P(vt, o)  (av1_s72wh_rdfn_v1p((vt), (o)))
#define AV1_VCALL_V5(vt, o)   (av1_s72wh_rdfn_v5((vt), (o)))
#define AV1_VCALL_F1(vt, o)   (av1_s72wh_rdfn_f1((vt), (o)))
#define AV1_VCALL_F2(vt, o)   (av1_s72wh_rdfn_f2((vt), (o)))
#define AV1_VCALL_F4(vt, o)   (av1_s72wh_rdfn_f4((vt), (o)))
#define AV1_VCALL_F8(vt, o)   (av1_s72wh_rdfn_f8((vt), (o)))
#define AV1_TV0(obj, vo, so)   AV1_VCALL_V0(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_PTR_ADD((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))))
#define AV1_TV5(obj, vo, so, a1, a2, a3, a4, a5) AV1_VCALL_V5(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_PTR_ADD((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))), (a1), (a2), (a3), (a4), (a5))
#define AV1_TF1(obj, vo, so, f1) AV1_VCALL_F1(AV1_RD_CPTR((obj), (vo)), (so) + 4)(AV1_PTR_ADD((obj), AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so))), (f1))
#else
#define AV1_VCALL_V0(vt, o)   AV1_VCALL((vt), (o), Av1S72whVtV0)
#define AV1_VCALL_V1(vt, o)   AV1_VCALL((vt), (o), Av1S72whVtV1)
#define AV1_VCALL_V1P(vt, o)  AV1_VCALL((vt), (o), Av1S72whVtV1P)
#define AV1_VCALL_V5(vt, o)   AV1_VCALL((vt), (o), Av1S72whVtV5)
#define AV1_VCALL_F1(vt, o)   AV1_VCALL((vt), (o), Av1S72whVtF1)
#define AV1_VCALL_F2(vt, o)   AV1_VCALL((vt), (o), Av1S72whVtF2)
#define AV1_VCALL_F4(vt, o)   AV1_VCALL((vt), (o), Av1S72whVtF4)
#define AV1_VCALL_F8(vt, o)   AV1_VCALL((vt), (o), Av1S72whVtF8)
#define AV1_TV0(obj, vo, so)   AV1_VCALL(AV1_RD_CPTR((obj), (vo)), (so) + 4, Av1S72whVtV0)((obj) + AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so)))
#define AV1_TV5(obj, vo, so, a1, a2, a3, a4, a5) AV1_VCALL(AV1_RD_CPTR((obj), (vo)), (so) + 4, Av1S72whVtV5)((obj) + AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so)), (a1), (a2), (a3), (a4), (a5))
#define AV1_TF1(obj, vo, so, f1) AV1_VCALL(AV1_RD_CPTR((obj), (vo)), (so) + 4, Av1S72whVtF1)((obj) + AV1_RD_S16(AV1_RD_CPTR((obj), (vo)), (so)), (f1))
#endif

typedef struct {
    f32 x;
    f32 y;
    f32 r;
    f32 g;
    f32 b;
    f32 a;
    f32 u;
    f32 v;
} Av1S72whEzVert;

typedef struct {
    u8 pad0[0x70];
    Av1S72whEzVert verts[4];
} Av1S72whEzVertObj;

typedef struct {
    u8 data[0x580];
} Av1S72whHudItem;

extern const u8 av1_s72wh_vt_00428150[];
extern void av1_s72wh_c_0021d2b8(void *p);
extern void av1_s72wh_c_00334980(void *p);
extern void av1_s72wh_c_00334750(void *p, f32 a, f32 b);
extern void av1_s72wh_c_00334b58(void *p, s32 v);
extern void av1_s72wh_c_00334bb8(void *p, s32 v);
extern void av1_s72wh_c_003355d8(void *p);
extern void av1_s72wh_c_0033f410(void *p);
extern void av1_s72wh_c_0033f5a8(void *p, void *c);
extern f32 av1_s72wh_c_0033f728(void);
extern f32 av1_s72wh_c_0033f760(void);
extern s32 av1_s72wh_c_003436f0(void *p);
extern f32 av1_s72wh_c_00345190(void *p);
extern void av1_s72wh_c_00345770(void *p, f32 a);
extern void av1_s72wh_c_003457c8(void *p, f32 a);
extern void av1_s72wh_c_00345810(void *p, f32 a);
extern void av1_s72wh_c_003404c8(void *p, f32 a, f32 b, f32 c, f32 d);
extern void *av1_s72wh_c_00331358(void);
extern s32 av1_s72wh_c_00331578(void);
extern void *av1_s72wh_c_00383178(void *p);
extern f32 av1_s72wh_c_00214640(void *p);

void av1_s72wh_0033fda0(u8 *self);
void av1_s72wh_00340200(u8 *self, s32 a1, s32 a2, s32 a3, s32 a4);

/* 0x00334238 (76 B) */
void av1_s72wh_00334238(u8 *self, s32 flags) {
    u8 *prev = AV1_RD_PTR(self, 0);
    u8 *next;
    if (prev != NULL) {
        AV1_WR_PTR32(prev, 4, AV1_RD_PTR(self, 4));
    }
    next = AV1_RD_PTR(self, 4);
    if (next != NULL) {
        AV1_WR_PTR32(next, 0, AV1_RD_PTR(self, 0));
    }
    if ((flags & 1) != 0) {
        av1_s72wh_c_0021d2b8(self);
    }
}



/* 0x003356d8 (72 B) */
void av1_s72wh_003356d8(u8 *self) {
    s32 p1;
    av1_s72wh_0033fda0(self);
    p1 = AV1_RD_S32(self, 0x1b8);
    if (AV1_RD_U8(self, 0x1b0) == 0) {
        p1 = AV1_RD_S32(self, 0x1bc);
    }
    av1_s72wh_00340200(AV1_PTR_ADD(self, 0x1c0), p1, 0, 1, 1);
}

/* 0x00335750 (88 B) */
f32 av1_s72wh_00335750(u8 *self) {
    f32 w = 0.0f;
    if (AV1_RD_U32(self, 0x1d4) != 0U) {
        w = AV1_RD_F32(self, 0x1ec);
    }
    if (av1_s72wh_c_003436f0(AV1_PTR_ADD(self, 0x524)) > 0) {
        w += av1_s72wh_c_00345190(AV1_PTR_ADD(self, 0x370));
    }
    return w;
}



/* 0x00336040 (132 B) */
void av1_s72wh_00336040(u8 *self, f32 a, f32 b, f32 c) {
    u32 i;
    u8 *p = AV1_PTR_ADD(self, 0x520);
    for (i = 0U; i < 12U; i++) {
        av1_s72wh_c_00345770(p, a);
        av1_s72wh_c_003457c8(p, b);
        av1_s72wh_c_00345810(p, c);
        p = AV1_PTR_ADD(p, 0x580);
    }
}

/* 0x00336130 (132 B) */
void av1_s72wh_00336130(u8 *self, f32 a, f32 b, f32 c, f32 d) {
    u32 i;
    u8 *p = AV1_PTR_ADD(self, 0x520);
    for (i = 0U; i < 12U; i++) {
        av1_s72wh_c_003404c8(p, a, b, c, d);
        p = AV1_PTR_ADD(p, 0x580);
    }
}

/* 0x0033f578 (44 B) */
void av1_s72wh_0033f578(u8 *self) {
    u8 *p = AV1_RD_PTR(self, 0);
    if (p != NULL) {
        AV1_WR_U8(p, 0x19d, 0);
        av1_s72wh_0033f578(AV1_RD_PTR(self, 0));
    }
}

/* 0x0033f680 (88 B) */
void av1_s72wh_0033f680(u8 *self) {
    u8 *p = AV1_RD_PTR(self, 0);
    u8 *next;
    u8 *prev;
    if (p != NULL && AV1_RD_PTR(p, 4) == self) {
        AV1_WR_PTR32(p, 4, AV1_RD_PTR(self, 8));
    }
    next = AV1_RD_PTR(self, 8);
    if (next != NULL) {
        AV1_WR_PTR32(next, 0x0c, AV1_RD_PTR(self, 0x0c));
    }
    prev = AV1_RD_PTR(self, 0x0c);
    if (prev != NULL) {
        AV1_WR_PTR32(prev, 8, AV1_RD_PTR(self, 8));
    }
    AV1_WR_PTR32(self, 0, NULL);
    AV1_WR_PTR32(self, 8, NULL);
    AV1_WR_PTR32(self, 0x0c, NULL);
}

/* 0x0033f6d8 (52 B) */
s32 av1_s72wh_0033f6d8(const u8 *self) {
    s32 cnt = 0;
    const u8 *cur = AV1_RD_PTR(self, 4);
    while (cur != NULL) {
        cur = AV1_RD_PTR(cur, 8);
        cnt++;
    }
    return cnt;
}

/* 0x0033f838 (72 B) */
void av1_s72wh_0033f838(u8 *self) {
    AV1_TV0(self, 0x1a0, 0x60);
    AV1_TV0(self, 0x1a0, 0x2e8);
}

/* 0x0033f8b8 (112 B) */
void av1_s72wh_0033f8b8(u8 *self) {
    AV1_TV5(self, 0x1a0, 0x60, 0, 0, 0, 1, 1);
    AV1_TV0(self, 0x1a0, 0x50);
    AV1_TV0(self, 0x1a0, 0x1c8);
}

/* 0x0033fda0 (164 B) */
void av1_s72wh_0033fda0(u8 *self) {
    if ((AV1_RD_U8(self, 0x114) == 0 || AV1_RD_F32(self, 0x50) == 0.0f) && AV1_RD_PTR(self, 4) == NULL) {
        AV1_TV0(self, 0x1a0, 0x50);
        return;
    }
    AV1_TV0(self, 0x1a0, 0x308);
    AV1_TV0(self, 0x1a0, 0x2a8);
    AV1_TV0(self, 0x1a0, 0x2b8);
}

/* 0x0033ff18 (72 B) */
void av1_s72wh_0033ff18(u8 *self) {
    AV1_TV0(self, 0x1a0, 0x2d0);
    AV1_TV0(self, 0x1a0, 0x2e0);
}

/* 0x0033ffe8 (60 B) */
void av1_s72wh_0033ffe8(u8 *self) {
    const u8 *vt = AV1_RD_CPTR(self, 0x1a0);
    AV1_VCALL_V5(vt, 0x64)(AV1_PTR_ADD(self, AV1_RD_S16(vt, 0x60)), 0, 0, 0, 1, 1);
}

/* 0x00340200 (68 B) */
void av1_s72wh_00340200(u8 *self, s32 a1, s32 a2, s32 a3, s32 a4) {
    const u8 *vt = AV1_RD_CPTR(self, 0x1a0);
    AV1_VCALL_V5(vt, 0x64)(AV1_PTR_ADD(self, AV1_RD_S16(vt, 0x60)), AV1_RD_S32(self, 0x14), a1, a2, a3, a4);
}

/* 0x00340270 (112 B) */
void av1_s72wh_00340270(u8 *self, f32 x, f32 y) {
    const u8 *vt = AV1_RD_CPTR(self, 0x1a0);
    u8 *adj = AV1_PTR_ADD(self, AV1_RD_S16(vt, 0xa0));
    const u8 *slot = AV1_CPTR_ADD(vt, 0xa0);
    x *= av1_s72wh_c_0033f728();
    y *= av1_s72wh_c_0033f760();
    AV1_VCALL_F2(slot, 4)(adj, x, y);
}

/* 0x00340328 (28 B) */
void av1_s72wh_00340328(u8 *self) {
    AV1_WR_F32(self, 0x2c, (f32)AV1_RD_S32(self, 0x1c));
    AV1_WR_F32(self, 0x30, (f32)AV1_RD_S32(self, 0x20));
}

/* 0x00340348 (88 B) */
void av1_s72wh_00340348(u8 *self, f32 a, f32 b) {
    (void)a;
    AV1_TV0(self, 0x1a0, 0x88);
    AV1_TF1(self, 0x1a0, 0x90, b);
}

/* 0x003404e0 (116 B) */
void av1_s72wh_003404e0(u8 *self, s32 r, s32 g, s32 b, s32 a) {
    const u8 *vt = AV1_RD_CPTR(self, 0x1a0);
    f32 s = 1.0f / 255.0f;
    AV1_VCALL_F4(vt, 0x104)(AV1_PTR_ADD(self, AV1_RD_S16(vt, 0x100)), (f32)r * s, (f32)g * s, (f32)b * s, (f32)a * s);
}

/* 0x00340558 (180 B) */
void av1_s72wh_00340558(u8 *self, s32 rgba) {
    AV1_WR_F32(self, 0x50, (f32)(rgba & 0xff) * (1.0f / 255.0f));
    AV1_WR_F32(self, 0x54, (f32)((u32)(rgba & (s32)0xff000000U) >> 24) * (1.0f / 255.0f));
    AV1_WR_F32(self, 0x58, (f32)(s32)(((u32)rgba >> 16) & 0xffU) * (1.0f / 255.0f));
    AV1_WR_F32(self, 0x5c, (f32)((rgba & 0xff00) >> 8) * (1.0f / 255.0f));
}

/* 0x00340630 (116 B) */
void av1_s72wh_00340630(u8 *self, s32 r, s32 g, s32 b, s32 a) {
    const u8 *vt = AV1_RD_CPTR(self, 0x1a0);
    f32 s = 1.0f / 255.0f;
    AV1_VCALL_F4(vt, 0x124)(AV1_PTR_ADD(self, AV1_RD_S16(vt, 0x120)), (f32)r * s, (f32)g * s, (f32)b * s, (f32)a * s);
}

/* 0x00340810 (116 B) */
void av1_s72wh_00340810(u8 *self, f32 r, f32 g, f32 b, f32 a, f32 t) {
    f32 inv = 1.0f - t;
    const u8 *vt = AV1_RD_CPTR(self, 0x1a0);
    AV1_VCALL_F4(vt, 0x104)(
        AV1_PTR_ADD(self, AV1_RD_S16(vt, 0x100)),
        AV1_RD_F32(self, 0x54) * inv + t * r,
        AV1_RD_F32(self, 0x58) * inv + t * g,
        AV1_RD_F32(self, 0x5c) * inv + t * b,
        AV1_RD_F32(self, 0x50) * inv + t * a);
}

/* 0x00340888 (44 B) */
void av1_s72wh_00340888(u8 *self, u32 idx, f32 r, f32 g, f32 b, f32 a) {
#if defined(__mips__)
    Av1S72whEzVertObj *obj = (Av1S72whEzVertObj *)self;
    obj->verts[idx & 3U].r = r;
    obj->verts[idx & 3U].g = g;
    obj->verts[idx & 3U].b = b;
    obj->verts[idx & 3U].a = a;
#else
    u8 *p = AV1_PTR_ADD(self, (s32)((idx & 3U) << 5));
    AV1_WR_F32(p, 0x78, r);
    AV1_WR_F32(p, 0x7c, g);
    AV1_WR_F32(p, 0x80, b);
    AV1_WR_F32(p, 0x84, a);
#endif
}

/* 0x003408b8 (116 B) */
void av1_s72wh_003408b8(u8 *self, u32 idx, s32 r, s32 g, s32 b, s32 a) {
#if defined(__mips__)
    Av1S72whEzVertObj *obj = (Av1S72whEzVertObj *)self;
    f32 s = 1.0f / 255.0f;
    obj->verts[idx & 3U].r = (f32)r * s;
    obj->verts[idx & 3U].g = (f32)g * s;
    obj->verts[idx & 3U].b = (f32)b * s;
    obj->verts[idx & 3U].a = (f32)a * s;
#else
    f32 s = 1.0f / 255.0f;
    u8 *p = AV1_PTR_ADD(self, (s32)((idx & 3U) << 5));
    AV1_WR_F32(p, 0x78, (f32)r * s);
    AV1_WR_F32(p, 0x7c, (f32)g * s);
    AV1_WR_F32(p, 0x80, (f32)b * s);
    AV1_WR_F32(p, 0x84, (f32)a * s);
#endif
}

/* 0x00340930 (28 B) */
void av1_s72wh_00340930(u8 *self, u32 idx, f32 x, f32 y) {
#if defined(__mips__)
    Av1S72whEzVertObj *obj = (Av1S72whEzVertObj *)self;
    obj->verts[idx & 3U].x = x;
    obj->verts[idx & 3U].y = y;
#else
    u8 *p = AV1_PTR_ADD(self, (s32)((idx & 3U) << 5));
    AV1_WR_F32(p, 0x70, x);
    AV1_WR_F32(p, 0x74, y);
#endif
}

/* 0x00340950 (28 B) */
void av1_s72wh_00340950(u8 *self, u32 idx, f32 u, f32 v) {
#if defined(__mips__)
    Av1S72whEzVertObj *obj = (Av1S72whEzVertObj *)self;
    obj->verts[idx & 3U].u = u;
    obj->verts[idx & 3U].v = v;
#else
    u8 *p = AV1_PTR_ADD(self, (s32)((idx & 3U) << 5));
    AV1_WR_F32(p, 0x88, u);
    AV1_WR_F32(p, 0x8c, v);
#endif
}

/* 0x00340d98 (172 B) */
void av1_s72wh_00340d98(u8 *self, f32 x, f32 y) {
    if (AV1_RD_PTR(self, 0x170) == NULL) {
        const u8 *vt = AV1_RD_CPTR(self, 0x1a0);
        AV1_VCALL_V1(vt, 0x1c4)(AV1_PTR_ADD(self, AV1_RD_S16(vt, 0x1c0)), 0);
    }
    av1_s72wh_c_00334980(AV1_PTR_ADD(AV1_RD_PTR(self, 0x170), 0x244));
    av1_s72wh_c_00334750(AV1_PTR_ADD(AV1_RD_PTR(self, 0x170), 0x244), 0.0f, AV1_RD_F32(self, 0x50));
    av1_s72wh_c_00334750(AV1_PTR_ADD(AV1_RD_PTR(self, 0x170), 0x244), x, y);
    av1_s72wh_c_00334b58(AV1_PTR_ADD(AV1_RD_PTR(self, 0x170), 0x244), 1);
    av1_s72wh_c_00334bb8(AV1_PTR_ADD(AV1_RD_PTR(self, 0x170), 0x244), 0);
}

/* 0x00340e48 (76 B) */
void av1_s72wh_00340e48(u8 *self) {
    if (AV1_RD_U8(self, 0x114) != 0) {
        const u8 *vt = AV1_RD_CPTR(self, 0x1a0);
        AV1_VCALL_V0(vt, 0x1b4)(AV1_PTR_ADD(self, AV1_RD_S16(vt, 0x1b0)));
        return;
    }
    {
        const u8 *vt = AV1_RD_CPTR(self, 0x1a0);
        AV1_VCALL_V0(vt, 0x1a4)(AV1_PTR_ADD(self, AV1_RD_S16(vt, 0x1a0)));
    }
}

/* 0x00341048 (68 B) */
void av1_s72wh_00341048(u8 *self) {
    u8 *sub = AV1_RD_PTR(self, 0x170);
    if (sub != NULL) {
        const u8 *vt = AV1_RD_CPTR(sub, 0xb44);
        AV1_VCALL_V1(vt, 0x0c)(AV1_PTR_ADD(sub, AV1_RD_S16(vt, 8)), 3);
    }
    AV1_WR_U32(self, 0x170, 0);
}

/* 0x00341090 (64 B) */
s32 av1_s72wh_00341090(const u8 *self) {
    if (AV1_RD_U8(self, 0x114) == 0) {
        return 0;
    }
    if (AV1_RD_F32(self, 0x50) == 0.0f) {
        return 0;
    }
    return (AV1_RD_U32(self, 0x14) != 0U);
}

/* 0x003414b0 (96 B) */
Av1S72whBox64 av1_s72wh_003414b0(u8 *obj) {
    Av1S72whBox64 ret;
    const u8 *vt = AV1_RD_CPTR(obj, 0x1a0);
#if !defined(__mips__)
    memset(&ret, 0, sizeof(ret));
#endif
    AV1_VCALL_V1P(vt, 0x214)(AV1_PTR_ADD(obj, AV1_RD_S16(vt, 0x210)), &ret);
    return ret;
}

/* 0x00341938 (60 B) */
void av1_s72wh_00341938(u8 *self, f32 a, f32 b, f32 c, f32 d) {
    const u8 *vt = AV1_RD_CPTR(self, 0x1a0);
    AV1_VCALL_F8(vt, 0x28c)(AV1_PTR_ADD(self, AV1_RD_S16(vt, 0x288)), a, b, c, b, c, d, a, d);
}

/* 0x00331418 (64 B) */
f32 av1_s72wh_00331418(void) {
    u8 *p = (u8 *)av1_s72wh_c_00331358();
    if (p != NULL) {
        return av1_s72wh_c_00214640(av1_s72wh_c_00383178(AV1_RD_PTR(p, 8)));
    }
    return 0.0f;
}

/* 0x00331598 (52 B) */
f32 av1_s72wh_00331598(void) {
    return (f32)av1_s72wh_c_00331578() * 4.6566128730773926e-10f;
}

/* 0x003315d0 (48 B) */
f32 av1_s72wh_003315d0(void) {
    f32 r = av1_s72wh_00331598();
    return 1.0f - (r + r);
}

/* 0x00335ee0 (72 B) */
void av1_s72wh_00335ee0(u8 *self, u32 idx) {
    if (idx < 12U) {
#if defined(__mips__)
        u32 off = idx * 0x580U;
        const u8 *vt = *(const u8 *const *)(off + (u32)self + 0x350U);
        AV1_VCALL_V0(vt, 0x24)(self + (off + 0x1b0U) + AV1_RD_S16(vt, 0x20));
#else
        u32 off = idx * 0x580U;
        const u8 *vt = AV1_RD_CPTR(AV1_PTR_ADD(self, (s32)off), 0x350);
        AV1_VCALL_V0(vt, 0x24)(AV1_PTR_ADD(AV1_PTR_ADD(self, (s32)(off + 0x1b0U)), AV1_RD_S16(vt, 0x20)));
#endif
    }
}

/* 0x00336fd8 (64 B) */
void av1_s72wh_00336fd8(u8 *self, s32 idx, s32 a1) {
#if defined(__mips__)
    s32 off = idx * 12;
    const u8 *vt = *(const u8 *const *)((u32)off + (u32)self + 0x20U);
    AV1_VCALL_V1(vt, 0x34)(self + (off + 0x18) + AV1_RD_S16(vt, 0x30), a1);
#else
    s32 off = idx * 12;
    const u8 *vt = AV1_RD_CPTR(AV1_PTR_ADD(self, off), 0x20);
    AV1_VCALL_V1(vt, 0x34)(AV1_PTR_ADD(AV1_PTR_ADD(self, off + 0x18), AV1_RD_S16(vt, 0x30)), a1);
#endif
}

/* 0x00337058 (60 B) */
void av1_s72wh_00337058(u8 *self, s32 idx) {
#if defined(__mips__)
    s32 off = idx * 12;
    const u8 *vt = *(const u8 *const *)((u32)off + (u32)self + 0x20U);
    AV1_VCALL_V0(vt, 0x2c)(self + (off + 0x18) + AV1_RD_S16(vt, 0x28));
#else
    s32 off = idx * 12;
    const u8 *vt = AV1_RD_CPTR(AV1_PTR_ADD(self, off), 0x20);
    AV1_VCALL_V0(vt, 0x2c)(AV1_PTR_ADD(AV1_PTR_ADD(self, off + 0x18), AV1_RD_S16(vt, 0x28)));
#endif
}

/* 0x00337540 (32 B) */
void av1_s72wh_00337540(u8 *self, u8 *p) {
    u8 *old = AV1_RD_PTR(self, 0x90);
    AV1_WR_PTR32(self, 0x90, p);
    AV1_WR_PTR32(self, 0x94, old);
    if (p != NULL) {
        AV1_WR_PTR32(self, 0x8c, AV1_RD_PTR(p, 0));
    }
}
