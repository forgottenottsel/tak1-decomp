#include "ps2_types.h"

#if defined(__mips__)
typedef unsigned int av1_s7wh_u128 __attribute__((mode(TI)));
#define AV1_RD_PTR(b, o)      (*(u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_PTR32(b, o)    (*(u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_CPTR(b, o)     (*(const u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_S16(b, o)      (*(const s16 *)((const u8 *)(b) + (o)))
#define AV1_RD_U16(b, o)      (*(const u16 *)((const u8 *)(b) + (o)))
#define AV1_RD_S32(b, o)      (*(const s32 *)((const u8 *)(b) + (o)))
#define AV1_RD_U32(b, o)      (*(const u32 *)((const u8 *)(b) + (o)))
#define AV1_RD_U8(b, o)       (*(const u8 *)((const u8 *)(b) + (o)))
#define AV1_WR_S16(b, o, v)   (*(s16 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U16(b, o, v)   (*(u16 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_S32(b, o, v)   (*(s32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U32(b, o, v)   (*(u32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_F32(b, o, v)   (*(f32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_U8(b, o, v)    (*(u8 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_PTR(b, o, v)   (*(const void **)((u8 *)(b) + (o)) = (v))
#define AV1_WR_PTR32(b, o, v) (*(const void **)((u8 *)(b) + (o)) = (v))
#define AV1_WR_VEC2(b, o, v)  (*(OpenTakVec2 *)((u8 *)(b) + (o)) = (v))
#define AV1_VCALL(vt, o, T)   (*(const T *)((const u8 *)(vt) + (o)))
#define AV1_INLINE            static __inline__
#else
#include <stdint.h>
#include <string.h>
typedef struct { u64 lo, hi; } av1_s7wh_u128;
extern void av1_s7wh_ptr32_write(void *base, s32 off, const void *val);
extern u8 *av1_s7wh_ptr32_read(const void *base, s32 off);
extern const u8 *av1_s7wh_cptr_read(const void *base, s32 off);
static inline u8 *av1_s7wh_rd_ptr(const void *b, s32 o) { u8 *v; memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline s16 av1_s7wh_rd_s16(const void *b, s32 o) { s16 v; memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline s32 av1_s7wh_rd_s32(const void *b, s32 o) { s32 v; memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline u32 av1_s7wh_rd_u32(const void *b, s32 o) { u32 v; memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline u8 av1_s7wh_rd_u8(const void *b, s32 o) { return *((const u8 *)b + o); }
static inline void av1_s7wh_wr_u32(void *b, s32 o, u32 v) { memcpy((u8 *)b + o, &v, sizeof(v)); }
static inline void av1_s7wh_wr_u8(void *b, s32 o, u8 v) { *((u8 *)b + o) = v; }
#define AV1_RD_PTR(b, o)      av1_s7wh_rd_ptr((b), (o))
#define AV1_RD_PTR32(b, o)    av1_s7wh_ptr32_read((b), (o))
#define AV1_RD_CPTR(b, o)     av1_s7wh_cptr_read((b), (o))
#define AV1_RD_S16(b, o)      av1_s7wh_rd_s16((b), (o))
#define AV1_RD_U16(b, o)      av1_s7wh_rd_u16((b), (o))
#define AV1_RD_S32(b, o)      av1_s7wh_rd_s32((b), (o))
#define AV1_RD_U32(b, o)      av1_s7wh_rd_u32((b), (o))
#define AV1_RD_U8(b, o)       av1_s7wh_rd_u8((b), (o))
#define AV1_WR_S16(b, o, v)   av1_s7wh_wr_s16((b), (o), (v))
#define AV1_WR_U16(b, o, v)   av1_s7wh_wr_u16((b), (o), (v))
#define AV1_WR_S32(b, o, v)   av1_s7wh_wr_s32((b), (o), (v))
#define AV1_WR_U32(b, o, v)   av1_s7wh_wr_u32((b), (o), (v))
#define AV1_WR_F32(b, o, v)   av1_s7wh_wr_f32((b), (o), (v))
#define AV1_WR_U8(b, o, v)    av1_s7wh_wr_u8((b), (o), (v))
#define AV1_WR_PTR(b, o, v)   av1_s7wh_wr_ptr((b), (o), (v))
#define AV1_WR_PTR32(b, o, v) av1_s7wh_ptr32_write((b), (o), (v))
#define AV1_WR_VEC2(b, o, v)  av1_s7wh_wr_vec2((b), (o), (v))
#define AV1_INLINE            static inline
#endif

typedef void (*Av1S7whVtV0)(void *self);
typedef void (*Av1S7whVtV1)(void *self, s32 a1);
typedef void (*Av1S7whVtV1P)(void *self, const void *p1);
typedef void (*Av1S7whVtV2)(void *self, s32 a1, s32 a2);
typedef void (*Av1S7whVtV2_64)(void *self, s32 a1, OpenTakVec2 a2);
typedef void (*Av1S7whVtV3)(void *self, s32 a1, s32 a2, s32 a3);
typedef void (*Av1S7whVtV3P)(void *self, s32 a1, s32 a2, void *p3);
typedef void (*Av1S7whVtV3_64)(void *self, s32 a1, s32 a2, OpenTakVec2 a3);
typedef void (*Av1S7whVtV3_P64)(void *self, s32 a1, OpenTakVec2 a2, s32 a3);
typedef s32  (*Av1S7whVtR0)(void *self);
typedef s32  (*Av1S7whVtR1)(void *self, s32 a1);
typedef s32  (*Av1S7whVtR2)(void *self, s32 a1, s32 a2);
typedef u8 * (*Av1S7whVtP0)(void *self);
typedef u8 * (*Av1S7whVtP1)(void *self, s32 a1);

#if !defined(__mips__)
static inline Av1S7whVtV0 av1_s7wh_rdfn_v0(const void *vt, s32 o) { Av1S7whVtV0 fn; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
static inline Av1S7whVtV1 av1_s7wh_rdfn_v1(const void *vt, s32 o) { Av1S7whVtV1 fn; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
static inline Av1S7whVtV3P av1_s7wh_rdfn_v3p(const void *vt, s32 o) { Av1S7whVtV3P fn; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
static inline Av1S7whVtR0 av1_s7wh_rdfn_r0(const void *vt, s32 o) { Av1S7whVtR0 fn; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
static inline Av1S7whVtR1 av1_s7wh_rdfn_r1(const void *vt, s32 o) { Av1S7whVtR1 fn; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
static inline Av1S7whVtR2 av1_s7wh_rdfn_r2(const void *vt, s32 o) { Av1S7whVtR2 fn; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
#define AV1_VCALL_V0(vt, o)    (av1_s7wh_rdfn_v0((vt), (o)))
#define AV1_VCALL_V1(vt, o)    (av1_s7wh_rdfn_v1((vt), (o)))
#define AV1_VCALL_V1P(vt, o)   (av1_s7wh_rdfn_v1p((vt), (o)))
#define AV1_VCALL_V2(vt, o)    (av1_s7wh_rdfn_v2((vt), (o)))
#define AV1_VCALL_V2_64(vt, o) (av1_s7wh_rdfn_v2_64((vt), (o)))
#define AV1_VCALL_V3(vt, o)     (av1_s7wh_rdfn_v3((vt), (o)))
#define AV1_VCALL_V3P(vt, o)    (av1_s7wh_rdfn_v3p((vt), (o)))
#define AV1_VCALL_V3_64(vt, o)  (av1_s7wh_rdfn_v3_64((vt), (o)))
#define AV1_VCALL_V3_P64(vt, o) (av1_s7wh_rdfn_v3_p64((vt), (o)))
#define AV1_VCALL_R0(vt, o)    (av1_s7wh_rdfn_r0((vt), (o)))
#define AV1_VCALL_R1(vt, o)    (av1_s7wh_rdfn_r1((vt), (o)))
#define AV1_VCALL_R2(vt, o)    (av1_s7wh_rdfn_r2((vt), (o)))
#define AV1_VCALL_P0(vt, o)    (av1_s7wh_rdfn_p0((vt), (o)))
#define AV1_VCALL_P1(vt, o)    (av1_s7wh_rdfn_p1((vt), (o)))
#else
#define AV1_VCALL_V0(vt, o)    AV1_VCALL((vt), (o), Av1S7whVtV0)
#define AV1_VCALL_V1(vt, o)    AV1_VCALL((vt), (o), Av1S7whVtV1)
#define AV1_VCALL_V1P(vt, o)   AV1_VCALL((vt), (o), Av1S7whVtV1P)
#define AV1_VCALL_V2(vt, o)    AV1_VCALL((vt), (o), Av1S7whVtV2)
#define AV1_VCALL_V2_64(vt, o) AV1_VCALL((vt), (o), Av1S7whVtV2_64)
#define AV1_VCALL_V3(vt, o)     AV1_VCALL((vt), (o), Av1S7whVtV3)
#define AV1_VCALL_V3P(vt, o)    AV1_VCALL((vt), (o), Av1S7whVtV3P)
#define AV1_VCALL_V3_64(vt, o)  AV1_VCALL((vt), (o), Av1S7whVtV3_64)
#define AV1_VCALL_V3_P64(vt, o) AV1_VCALL((vt), (o), Av1S7whVtV3_P64)
#define AV1_VCALL_R0(vt, o)    AV1_VCALL((vt), (o), Av1S7whVtR0)
#define AV1_VCALL_R1(vt, o)    AV1_VCALL((vt), (o), Av1S7whVtR1)
#define AV1_VCALL_R2(vt, o)    AV1_VCALL((vt), (o), Av1S7whVtR2)
#define AV1_VCALL_P0(vt, o)    AV1_VCALL((vt), (o), Av1S7whVtP0)
#define AV1_VCALL_P1(vt, o)    AV1_VCALL((vt), (o), Av1S7whVtP1)
#endif

extern void *av1_s7wh_c_0021ca78(s32 sz, s32 align, s32 flags);
extern void av1_s7wh_c_0021d098(void *p);
extern void *av1_s7wh_c_0021d158(s32 sz);
extern void av1_s7wh_c_0021d348(void *p);
extern void av1_s7wh_c_00288bb0(void *p, s32 a1);
extern void av1_s7wh_c_00288be0(void *p);
extern void av1_s7wh_c_00288c00(void *p);
extern void av1_s7wh_c_00288c20(void *p);
extern void av1_s7wh_c_0028e390(void *p);
extern void av1_s7wh_c_0028e3a0(void *p);
extern s32 av1_s7wh_c_002a1498(void *g, char *s);
extern void av1_s7wh_c_002b8610(void *p, s32 i);
extern void av1_s7wh_c_002bdf98(void *p, s32 a1, s32 a2);
extern void av1_s7wh_c_002bdf98_3(void *p, s32 a1, s32 a2);
extern void av1_s7wh_c_002bdf98_p(void *p, s32 a1, void *a2);
extern s32 av1_s7wh_c_002be098_i(void *self, s32 a1);
extern void *av1_s7wh_c_002be098_p(void *self, s32 a1);
extern u8 *av1_s7wh_c_002be098_p1(void *p);
extern u32 av1_s7wh_c_002be098_u32(void *self, s32 idx);
extern char *av1_s7wh_c_002be150(void *self, s32 a1, u8 *flag);
extern void av1_s7wh_c_002be390(void *p, s32 a1, char *s, s32 a3);
extern void av1_s7wh_c_002be430(void *p, s32 a1, char *s1, char *s2);
extern s32 av1_s7wh_c_002be530(void *p, s32 a1, char *s);
extern void av1_s7wh_c_002c0900(void *p, u32 *out, char *s);
extern void av1_s7wh_c_002c0cb0(void *obj, u8 idx, av1_s7wh_u128 *out);
extern void av1_s7wh_c_002c3848(void *dst, void *src);
extern void *av1_s7wh_c_002c4db0(void *g, char *s, s32 a2);
extern s32 av1_s7wh_c_002d6a90_p(f32 a, f32 b, f32 c, void *self, void *buf, s32 cnt, s32 mode);
extern u32 av1_s7wh_c_002dae10(void);
extern void av1_s7wh_c_002dccf0(void *p, u16 a1, s32 a2, s32 a3, s32 a4);
extern void av1_s7wh_c_002de9f0(void *p, char *s);
extern void av1_s7wh_c_002deac0(void *p, char *s0, char *s1);
extern void av1_s7wh_c_002deb50(void *p, char *s);
extern s32 av1_s7wh_c_002debb0(void *p, char *s, s32 a2);
extern void av1_s7wh_c_002debd0(void *p, char *s);
extern u32 av1_s7wh_c_002df358(void *p);
extern void av1_s7wh_c_002e5130(void *node);
extern void av1_s7wh_c_002e5b18(void *self, void *obj);
extern s32 av1_s7wh_c_002fec78(void *p, char *s, s32 a2);
extern void av1_s7wh_c_002fec78_v(void *p, char *s, s32 a2);
extern void av1_s7wh_c_002fece0(void *p);
extern s32 av1_s7wh_c_002fed30(char *s);
extern void av1_s7wh_c_0032f0d0(void *p);
extern void *av1_s7wh_c_00364310(void *p, void *q, s32 n);
extern void av1_s7wh_c_003643c0(void *p, s32 flags);
extern u8 *av1_s7wh_g_0042ce30;
extern u8 av1_s7wh_g_00444290[];
extern u8 av1_s7wh_g_004442a8[];
extern u8 av1_s7wh_g_00444350[];

void av1_s7wh_002d2be8(void) {
    u8 *obj = av1_s7wh_g_0042ce30;
    if (obj != NULL) {
        const u8 *vt = AV1_RD_CPTR(obj, 0x98);
        AV1_VCALL_V1(vt, 0x0c)(obj + AV1_RD_S16(vt, 0x08), 3);
    }
    av1_s7wh_g_0042ce30 = NULL;
}

#if defined(__mips__)
typedef struct Av1S7whList3080 {
    s32 key;
    struct Av1S7whList3080 *next;
} Av1S7whList3080;

typedef struct {
    u8 pad0[4];
    void *val;
    u8 pad8[4];
    Av1S7whList3080 *head;
} Av1S7whEntry3080;

typedef struct {
    u8 pad0[8];
    Av1S7whEntry3080 *entries[32];
} Av1S7whMgr3080;

void *av1_s7wh_002d3080(Av1S7whMgr3080 *self, s32 key) {
    s32 i;
    if (key != 0) {
        for (i = 0; i < 32; i++) {
            if (self->entries[i] != NULL) {
                Av1S7whList3080 *node = self->entries[i]->head;
                while (node != NULL) {
                    if (key == node->key) {
                        return self->entries[i]->val;
                    }
                    node = node->next;
                }
            }
        }
    }
    return NULL;
}
#else
void *av1_s7wh_002d3080(u8 *self, s32 key) {
    s32 i;
    if (key != 0) {
        for (i = 0; i < 32; i++) {
            u8 *e = AV1_RD_PTR32(self, 8 + i * 4);
            if (e != NULL) {
                u8 *node = AV1_RD_PTR32(e, 0x0c);
                u32 av1_s7wh_guard = 0;
                while (node != NULL && av1_s7wh_guard++ < 4096U) {
                    if (key == AV1_RD_S32(node, 0)) {
                        return AV1_RD_PTR32(e, 4);
                    }
                    node = AV1_RD_PTR32(node, 4);
                }
            }
        }
    }
    return NULL;
}
#endif

s32 av1_s7wh_002da3a0(f32 a, f32 b, f32 c, u8 *self, s32 idx, s32 mode) {
    av1_s7wh_c_002d6a90_p(a, b, c, self, self + ((idx << 10) + 0x74), 0x100, mode);
    return 1;
}

void av1_s7wh_002da530(u8 *self, s32 reset) {
    const u8 *vt;
    if (reset != 0) {
        AV1_WR_U32(self, 0x4480, 0);
    }
    vt = AV1_RD_CPTR(self, 0x70);
    AV1_VCALL_R2(vt, 0x34)(self + AV1_RD_S16(vt, 0x30), 0, 0);
}

void av1_s7wh_002da938(u8 *self) {
    if (AV1_RD_U32(self, 0x4480) != 0 && av1_s7wh_c_002dae10() >= AV1_RD_U32(self, 0x4480)) {
        const u8 *vt = AV1_RD_CPTR(self, 0x70);
        AV1_VCALL_R1(vt, 0x44)(self + AV1_RD_S16(vt, 0x40), 1);
        AV1_WR_U32(self, 0x4480, 0);
    }
}

av1_s7wh_u128 av1_s7wh_002dce40(u8 *self, u8 idx) {
#if defined(__mips__)
    av1_s7wh_u128 tmp;
#else
    av1_s7wh_u128 tmp = { 0, 0 };
#endif
    av1_s7wh_c_002c0cb0(AV1_RD_PTR(AV1_RD_PTR(self, 0xa4), 0x0c), idx, &tmp);
    return tmp;
}

void av1_s7wh_002df550(u8 *self, u8 *prev) {
    if (AV1_RD_PTR32(self, 0x10) != NULL) {
        AV1_WR_PTR32(AV1_RD_PTR32(self, 0x10), 0x14, AV1_RD_PTR32(self, 0x14));
    } else {
        AV1_WR_PTR32(AV1_RD_PTR32(self, 0x0c), 0, AV1_RD_PTR32(self, 0x14));
    }
    if (AV1_RD_PTR32(self, 0x14) != NULL) {
        AV1_WR_PTR32(AV1_RD_PTR32(self, 0x14), 0x10, AV1_RD_PTR32(self, 0x10));
    }
    AV1_WR_PTR32(self, 0x10, prev);
    if (prev == NULL) {
        AV1_WR_PTR32(self, 0x14, AV1_RD_PTR32(AV1_RD_PTR32(self, 0x0c), 0));
        AV1_WR_PTR32(AV1_RD_PTR32(self, 0x0c), 0, self);
    } else {
        AV1_WR_PTR32(self, 0x14, AV1_RD_PTR32(prev, 0x14));
        AV1_WR_PTR32(prev, 0x14, self);
    }
    if (AV1_RD_PTR32(self, 0x14) != NULL) {
        AV1_WR_PTR32(AV1_RD_PTR32(self, 0x14), 0x10, self);
    }
}

void av1_s7wh_002e5b70(u8 *self, u8 *obj) {
    u8 *node = AV1_RD_PTR32(obj, 0x1dc);
    if (AV1_RD_U32(node, 0x3c) != 0) {
        u8 *sub = AV1_RD_PTR(node, 0);
        const u8 *vt = AV1_RD_CPTR(sub, 0x30);
        AV1_VCALL_V0(vt, 0x13c)(sub + AV1_RD_S16(vt, 0x138));
        av1_s7wh_c_002e5130(node);
        av1_s7wh_c_002e5b18(self, AV1_RD_PTR(node, 0));
    }
    if (AV1_RD_PTR32(node, 0x24) != NULL) {
        av1_s7wh_002e5b70(self, AV1_RD_PTR32(node, 0x24));
    }
    if (AV1_RD_PTR32(node, 0x28) != NULL) {
        av1_s7wh_002e5b70(self, AV1_RD_PTR32(node, 0x28));
    }
}

u8 *av1_s7wh_002e6e30(u8 *self) {
#if !defined(__mips__)
    u32 av1_s7wh_guard = 0;
#endif
    u8 *best = AV1_RD_PTR32(self, 0x3c);
    if (best != NULL) {
        u32 best_v = av1_s7wh_c_002df358(best);
        u8 *node = AV1_RD_PTR(best, 0x10);
        while (node != NULL) {
#if !defined(__mips__)
        if (av1_s7wh_guard++ >= 4096U) { break; }
#endif
            u32 v = av1_s7wh_c_002df358(node);
            if (v < best_v) {
                best = node;
                best_v = v;
            }
            node = AV1_RD_PTR(node, 0x10);
        }
        return best;
    }
    return NULL;
}

void av1_s7wh_002ef368(u8 *self, s32 cnt) {
    void *p = AV1_RD_PTR32(self, 0x1b8);
    if (p != NULL) {
        av1_s7wh_c_003643c0(p, 3);
    }
    if (AV1_RD_PTR32(self, 0x1bc) != NULL) {
        av1_s7wh_c_0021d098(AV1_RD_PTR32(self, 0x1bc));
    }
    if (AV1_RD_PTR32(self, 0x1c0) != NULL) {
        av1_s7wh_c_0021d098(AV1_RD_PTR32(self, 0x1c0));
    }
    AV1_WR_PTR32(self, 0x1b8, av1_s7wh_c_00364310(av1_s7wh_c_0021d158(0x18), self + 0x190, cnt));
    AV1_WR_PTR32(self, 0x1bc, av1_s7wh_c_0021ca78(cnt << 2, 0x10, 0));
    AV1_WR_PTR32(self, 0x1c0, av1_s7wh_c_0021ca78(cnt << 4, 0x10, 0));
    AV1_WR_U32(self, 0x1c8, 0);
    AV1_WR_U8(self, 0x1c4, 0);
}

b32 av1_s7wh_002fe3d8(u8 *self, u8 *req) {
#if !defined(__mips__)
    u32 av1_s7wh_guard = 0;
#endif
    s32 i;
    if (AV1_RD_S32(req, 0x0c) != 0) {
        for (i = 0; i < AV1_RD_S32(self, 0x0c); i++) {
#if !defined(__mips__)
        if (av1_s7wh_guard++ >= 4096U) { break; }
#endif
            const u8 *vt = AV1_RD_CPTR(self, 0);
            AV1_VCALL_V3P(vt, 0x14)(self + AV1_RD_S16(vt, 0x10), AV1_RD_S32(req, 0x04), i, req + 0x10);
        }
    } else {
        for (i = 0; i < AV1_RD_S32(self, 0x08); i++) {
#if !defined(__mips__)
        if (av1_s7wh_guard++ >= 4096U) { break; }
#endif
            const u8 *vt = AV1_RD_CPTR(self, 0);
            AV1_VCALL_V3P(vt, 0x14)(self + AV1_RD_S16(vt, 0x10), i, AV1_RD_S32(req, 0x08), req + 0x10);
        }
    }
    return 1;
}

void av1_s7wh_00304238(u8 *self, s32 a1) {
    u8 *p = AV1_RD_PTR(self, 0xc8);
    av1_s7wh_c_002bdf98_3(self, a1,
        (AV1_RD_U8(p, 0x275) != 0 || AV1_RD_U8(p, 0x276) != 0 || AV1_RD_U8(p, 0x277) != 0) ? 1 : 0);
}

void av1_s7wh_00304ca8(void *self, s32 idx) {
#if defined(__mips__)
    u8 flag;
#else
    u8 flag = 0;
#endif
    char *s = av1_s7wh_c_002be150(self, idx, &flag);
    u8 *obj = (u8 *)av1_s7wh_c_002be098_p(self, idx);
    if (av1_s7wh_c_002fec78(AV1_RD_PTR(obj, 0xa4), s, 0) != 0) {
        
    }
    if (flag != 0 && s != NULL) {
        av1_s7wh_c_0021d348(s);
    }
}

void av1_s7wh_00304d68(void *self, s32 idx) {
#if defined(__mips__)
    u8 flag;
#else
    u8 flag = 0;
#endif
    u8 *obj = (u8 *)av1_s7wh_c_002be098_p(self, idx);
    char *s = av1_s7wh_c_002be150(self, idx, &flag);
    s32 a = av1_s7wh_c_002be098_i(self, idx);
    u8 *ctx = AV1_RD_PTR(AV1_RD_PTR(obj, 0xa4), 0xfc);
    u8 prev = AV1_RD_U8(ctx, 4);
    AV1_WR_U8(ctx, 4, (u8)(prev | 2));
    av1_s7wh_c_002be390(AV1_RD_PTR(obj, 0xa4), 3, s, a);
    AV1_WR_U8(AV1_RD_PTR(AV1_RD_PTR(obj, 0xa4), 0xfc), 4, prev);
    if (flag != 0 && s != NULL) {
        av1_s7wh_c_0021d348(s);
    }
}

void av1_s7wh_00304ed8(void *self, s32 idx) {
#if defined(__mips__)
    u8 flags[2];
#else
    u8 flags[2] = { 0, 0 };
#endif
    u8 *obj = (u8 *)av1_s7wh_c_002be098_p(self, idx);
    char *s0 = av1_s7wh_c_002be150(self, idx, &flags[0]);
    char *s1 = av1_s7wh_c_002be150(self, idx, &flags[1]);
    u8 *ctx = AV1_RD_PTR(AV1_RD_PTR(obj, 0xa4), 0xfc);
    AV1_WR_U8(ctx, 4, (u8)(AV1_RD_U8(ctx, 4) | 2));
    av1_s7wh_c_002be430(AV1_RD_PTR(obj, 0xa4), 3, s0, s1);
    {
        u8 *ctx2 = AV1_RD_PTR(AV1_RD_PTR(obj, 0xa4), 0xfc);
        AV1_WR_U8(ctx2, 4, (u8)(AV1_RD_U8(ctx2, 4) & 0xfd));
    }
    if (flags[0] != 0 && s0 != NULL) {
        av1_s7wh_c_0021d348(s0);
    }
    if (flags[1] != 0 && s1 != NULL) {
        av1_s7wh_c_0021d348(s1);
    }
}

void av1_s7wh_00304fb8(void *self, s32 idx) {
#if defined(__mips__)
    u8 flag;
#else
    u8 flag = 0;
#endif
    u8 *obj = (u8 *)av1_s7wh_c_002be098_p(self, idx);
    char *s = av1_s7wh_c_002be150(self, idx, &flag);
    s32 res = av1_s7wh_c_002be530(AV1_RD_PTR(obj, 0xa4), 3, s);
    if (flag != 0 && s != NULL) {
        av1_s7wh_c_0021d348(s);
    }
    av1_s7wh_c_002bdf98(self, idx, res);
}

void av1_s7wh_003050f0(u8 *self, char *a1) {
    s32 i;
    u8 *obj;
    av1_s7wh_c_00288bb0(self, 0);
    av1_s7wh_c_00288be0(self);
    av1_s7wh_c_00288c00(self);
    av1_s7wh_c_00288c20(self);
    for (i = 0; i < 4; i++) {
        if (AV1_RD_S32(self + 0xf0, i * 4) != 0) {
            av1_s7wh_c_002b8610(self, i);
        }
    }
    obj = AV1_RD_PTR(self, 0xc8);
    av1_s7wh_c_002c3848(av1_s7wh_g_004442a8, (obj != NULL) ? (obj + 0x200) : NULL);
    av1_s7wh_c_0032f0d0(obj);
    av1_s7wh_c_002fec78_v(self, a1, 0);
    av1_s7wh_c_002fece0(self);
}

void av1_s7wh_00305210(u8 *self) {
    u8 *p = AV1_RD_PTR(self, 0xc8);
    AV1_WR_PTR32(p, 0x270, av1_s7wh_c_002be098_p1(self));
}

void av1_s7wh_00305298(u8 *self) {
    u8 *p = av1_s7wh_c_002be098_p1(self);
    AV1_WR_U32(p, 0x160, (AV1_RD_U32(p, 0x160) & 0x00ffffffU) | 0x20000000U);
}

void av1_s7wh_003052d0(u8 *self) {
    u8 *p = av1_s7wh_c_002be098_p1(self);
    AV1_WR_U32(p, 0x160, (AV1_RD_U32(p, 0x160) & 0x00ffffffU) | 0x10000000U);
}

void av1_s7wh_00305308(u8 *self) {
    u8 *p = av1_s7wh_c_002be098_p1(self);
    u32 v = (AV1_RD_U32(p, 0x160) & 0x00ffffffU) | 0x20000000U;
    v |= 0x10000000U;
    AV1_WR_U32(p, 0x160, v);
}

void av1_s7wh_00305348(u8 *self) {
    u8 *p = av1_s7wh_c_002be098_p1(self);
    AV1_WR_U32(p, 0x160, (AV1_RD_U32(p, 0x160) & 0x00ffffffU) | 0x40000000U);
}

void av1_s7wh_00305380(u8 *self) {
    u8 *p = av1_s7wh_c_002be098_p1(self);
    AV1_WR_U32(p, 0x160, (AV1_RD_U32(p, 0x160) & 0xefffffffU) | 0x20000000U);
}

void av1_s7wh_003054a0(u8 *self, s32 idx) {
#if defined(__mips__)
    u8 flag;
#else
    u8 flag = 0;
#endif
    s32 a = av1_s7wh_c_002be098_i(self, idx);
    s32 b = av1_s7wh_c_002be098_i(self, idx);
    char *s = av1_s7wh_c_002be150(self, idx, &flag);
    av1_s7wh_c_002be390(AV1_RD_PTR(AV1_RD_PTR(self, 0xc8), 0xa4), a, s, b);
    if (flag != 0 && s != NULL) {
        av1_s7wh_c_0021d348(s);
    }
}

void av1_s7wh_00305540(void *self, s32 idx) {
#if defined(__mips__)
    u8 flag;
#else
    u8 flag = 0;
#endif
    s32 a = av1_s7wh_c_002be098_i(self, idx);
    s32 b = av1_s7wh_c_002be098_i(self, idx);
    char *s = av1_s7wh_c_002be150(self, idx, &flag);
    u8 *obj = (u8 *)av1_s7wh_c_002be098_p(self, idx);
    av1_s7wh_c_002be390(AV1_RD_PTR(obj, 0xa4), a, s, b);
    if (flag != 0 && s != NULL) {
        av1_s7wh_c_0021d348(s);
    }
}

void av1_s7wh_00308250(void *self, s32 idx) {
#if defined(__mips__)
    u8 flag;
#else
    u8 flag = 0;
#endif
    char *s = av1_s7wh_c_002be150(self, idx, &flag);
    void *obj = av1_s7wh_c_002c4db0(av1_s7wh_g_00444350, s, 0);
    if (obj != NULL) {
        av1_s7wh_c_0028e390(obj);
    }
    if (flag != 0 && s != NULL) {
        av1_s7wh_c_0021d348(s);
    }
}

void av1_s7wh_003082b8(void *self, s32 idx) {
#if defined(__mips__)
    u8 flag;
#else
    u8 flag = 0;
#endif
    char *s = av1_s7wh_c_002be150(self, idx, &flag);
    void *obj = av1_s7wh_c_002c4db0(av1_s7wh_g_00444350, s, 0);
    if (obj != NULL) {
        av1_s7wh_c_0028e3a0(obj);
    }
    if (flag != 0 && s != NULL) {
        av1_s7wh_c_0021d348(s);
    }
}

void av1_s7wh_00308658(void *self, s32 idx) {
#if defined(__mips__)
    u8 flag;
#else
    u8 flag = 0;
#endif
    char *s = av1_s7wh_c_002be150(self, idx, &flag);
    void *obj = av1_s7wh_c_002c4db0(av1_s7wh_g_00444350, s, 0);
    if (obj == NULL) {
        av1_s7wh_c_002bdf98(self, idx, 0);
    } else {
        av1_s7wh_c_002bdf98(self, idx, 1);
    }
    if (flag != 0 && s != NULL) {
        av1_s7wh_c_0021d348(s);
    }
}

void av1_s7wh_003088a0(u8 *self, s32 idx) {
#if defined(__mips__)
    u8 flag;
#else
    u8 flag = 0;
#endif
    u8 *obj = AV1_RD_PTR(self, 0xc8);
    char *s = av1_s7wh_c_002be150(self, idx, &flag);
#if defined(__mips__)
    if ((s32)s != -1) {
#else
    if (s != (char *)(intptr_t)-1) {
#endif
        av1_s7wh_c_002de9f0(obj + 0xc4, s);
    }
    if (flag != 0 && s != NULL) {
        av1_s7wh_c_0021d348(s);
    }
}

void av1_s7wh_003089e0(u8 *self, s32 idx) {
#if defined(__mips__)
    u8 flags[2];
#else
    u8 flags[2] = { 0, 0 };
#endif
    u8 *obj = AV1_RD_PTR(self, 0xc8);
    char *s0 = av1_s7wh_c_002be150(self, idx, &flags[0]);
    char *s1 = av1_s7wh_c_002be150(self, idx, &flags[1]);
#if defined(__mips__)
    if ((s32)s0 != -1) {
#else
    if (s0 != (char *)(intptr_t)-1) {
#endif
        av1_s7wh_c_002deac0(obj + 0xc4, s0, s1);
    }
    if (flags[0] != 0 && s0 != NULL) {
        av1_s7wh_c_0021d348(s0);
    }
    if (flags[1] != 0 && s1 != NULL) {
        av1_s7wh_c_0021d348(s1);
    }
}

void av1_s7wh_00308a90(u8 *self, s32 idx) {
#if defined(__mips__)
    u8 flag;
#else
    u8 flag = 0;
#endif
    u8 *obj = AV1_RD_PTR(self, 0xc8);
    char *s = av1_s7wh_c_002be150(self, idx, &flag);
#if defined(__mips__)
    if ((s32)s != -1) {
#else
    if (s != (char *)(intptr_t)-1) {
#endif
        av1_s7wh_c_002deb50(obj + 0xc4, s);
    }
    if (flag != 0 && s != NULL) {
        av1_s7wh_c_0021d348(s);
    }
}

void av1_s7wh_00308c18(u8 *self, s32 idx) {
#if defined(__mips__)
    u8 flag;
#else
    u8 flag = 0;
#endif
    u8 *obj = AV1_RD_PTR(self, 0xc8);
    char *s = av1_s7wh_c_002be150(self, idx, &flag);
    s32 res = 0;
#if defined(__mips__)
    if ((s32)s != -1) {
#else
    if (s != (char *)(intptr_t)-1) {
#endif
        res = av1_s7wh_c_002debb0(obj + 0xc4, s, 0);
    }
    av1_s7wh_c_002bdf98(self, idx, res);
    if (flag != 0 && s != NULL) {
        av1_s7wh_c_0021d348(s);
    }
}

void av1_s7wh_00308ca8(u8 *self, s32 idx) {
#if defined(__mips__)
    u8 flag;
#else
    u8 flag = 0;
#endif
    u8 *obj = AV1_RD_PTR(self, 0xc8);
    char *s = av1_s7wh_c_002be150(self, idx, &flag);
#if defined(__mips__)
    if ((s32)s != -1) {
#else
    if (s != (char *)(intptr_t)-1) {
#endif
        av1_s7wh_c_002debd0(obj + 0xc4, s);
    }
    if (flag != 0 && s != NULL) {
        av1_s7wh_c_0021d348(s);
    }
}

void av1_s7wh_00309848(void *self, s32 idx) {
    struct {
        u8 flag;
        u32 val;
    } tmp;
    u8 *obj;
    char *s;
#if !defined(__mips__)
    tmp.flag = 0;
    tmp.val = 0;
#endif
    obj = (u8 *)av1_s7wh_c_002be098_p(self, idx);
    s = av1_s7wh_c_002be150(self, idx, &tmp.flag);
    av1_s7wh_c_002c0900(AV1_RD_PTR(AV1_RD_PTR(obj, 0xa4), 0x0c), &tmp.val, s);
    av1_s7wh_c_002bdf98(self, idx, (s32)tmp.val);
    if (tmp.flag != 0 && s != NULL) {
        av1_s7wh_c_0021d348(s);
    }
}

void av1_s7wh_00309c00(void *self, s32 idx) {
#if defined(__mips__)
    u8 flag;
#else
    u8 flag = 0;
#endif
    char *s = av1_s7wh_c_002be150(self, idx, &flag);
    s32 res = av1_s7wh_c_002fed30(s);
    if (flag != 0 && s != NULL) {
        av1_s7wh_c_0021d348(s);
    }
    av1_s7wh_c_002bdf98(self, idx, res);
}

void av1_s7wh_00309c80(void *self, s32 idx) {
#if defined(__mips__)
    u8 flag;
#else
    u8 flag = 0;
#endif
    char *s = av1_s7wh_c_002be150(self, idx, &flag);
    void *obj = av1_s7wh_c_002c4db0(av1_s7wh_g_00444350, s, 0);
    if (flag != 0 && s != NULL) {
        av1_s7wh_c_0021d348(s);
    }
    av1_s7wh_c_002bdf98_p(self, idx, obj);
}

void av1_s7wh_00309d10(void *self, s32 idx) {
#if defined(__mips__)
    u8 flag;
#else
    u8 flag = 0;
#endif
    char *s = av1_s7wh_c_002be150(self, idx, &flag);
    s32 res = av1_s7wh_c_002a1498(av1_s7wh_g_00444290, s);
    av1_s7wh_c_002bdf98(self, idx, res);
    if (flag != 0 && s != NULL) {
        av1_s7wh_c_0021d348(s);
    }
}

void av1_s7wh_00309e40(void *self, s32 idx) {
    u32 a = av1_s7wh_c_002be098_u32(self, idx);
    void *p = av1_s7wh_c_002be098_p(self, idx);
    if (p != NULL) {
        av1_s7wh_c_002dccf0(p, (u16)a, 1, 0, 0);
    }
}

void av1_s7wh_0030b5d8(void *self, s32 idx) {
#if defined(__mips__)
    u8 flag;
#else
    u8 flag = 0;
#endif
    s32 res = 0;
    char *s = av1_s7wh_c_002be150(self, idx, &flag);
    if (s == NULL || *s == '\0') {
        res = 1;
    }
    if (flag != 0 && s != NULL) {
        av1_s7wh_c_0021d348(s);
    }
    av1_s7wh_c_002bdf98(self, idx, res);
}

s32 av1_s7wh_003111c0(u8 *self) {
    s32 v = AV1_RD_S32(self, 0x264);
    if (v != -1) {
        return v;
    }
    if (AV1_RD_U8(self, 0x286) == 0) {
        return 0;
    }
    if (AV1_RD_U8(self, 0x590) != 0) {
        return 2;
    }
    if (AV1_RD_S32(self, 0x444) != 0) {
        return 0;
    }
    {
        const u8 *vt = AV1_RD_CPTR(self, 0x30);
        if (AV1_VCALL_R0(vt, 0x1b4)(self + AV1_RD_S16(vt, 0x1b0)) != 0) {
            return 5;
        }
    }
    return 7;
}
