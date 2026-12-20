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
static inline s16 av1_s7wh_rd_s16(const void *b, s32 o) { s16 v; memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline u8 av1_s7wh_rd_u8(const void *b, s32 o) { return *((const u8 *)b + o); }
static inline void av1_s7wh_wr_s32(void *b, s32 o, s32 v) { memcpy((u8 *)b + o, &v, sizeof(v)); }
static inline void av1_s7wh_wr_u32(void *b, s32 o, u32 v) { memcpy((u8 *)b + o, &v, sizeof(v)); }
static inline void av1_s7wh_wr_u8(void *b, s32 o, u8 v) { *((u8 *)b + o) = v; }
static inline void av1_s7wh_wr_vec2(void *b, s32 o, OpenTakVec2 v) { memcpy((u8 *)b + o, &v, sizeof(v)); }
#define AV1_RD_PTR(b, o)      av1_s7wh_ptr32_read((b), (o))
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
static inline Av1S7whVtV1P av1_s7wh_rdfn_v1p(const void *vt, s32 o) { Av1S7whVtV1P fn; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
static inline Av1S7whVtV2 av1_s7wh_rdfn_v2(const void *vt, s32 o) { Av1S7whVtV2 fn; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
static inline Av1S7whVtV2_64 av1_s7wh_rdfn_v2_64(const void *vt, s32 o) { Av1S7whVtV2_64 fn; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
static inline Av1S7whVtV3 av1_s7wh_rdfn_v3(const void *vt, s32 o) { Av1S7whVtV3 fn; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
static inline Av1S7whVtV3_P64 av1_s7wh_rdfn_v3_p64(const void *vt, s32 o) { Av1S7whVtV3_P64 fn; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
static inline Av1S7whVtR0 av1_s7wh_rdfn_r0(const void *vt, s32 o) { Av1S7whVtR0 fn; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
static inline Av1S7whVtP0 av1_s7wh_rdfn_p0(const void *vt, s32 o) { Av1S7whVtP0 fn; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
static inline Av1S7whVtP1 av1_s7wh_rdfn_p1(const void *vt, s32 o) { Av1S7whVtP1 fn; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }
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

extern void *av1_s7wh_c_0021d158(s32 sz);
extern void av1_s7wh_c_0021d2b8(void *p);
extern s32 av1_s7wh_c_00331230(const u8 *s, u32 len);
extern void av1_s7wh_c_003355d8(void *p);
extern void av1_s7wh_c_00336958(void *p);
extern void av1_s7wh_c_00339598(void *p);
extern void av1_s7wh_c_003395c0(void *p, s32 flags);
extern u8 *av1_s7wh_c_003398b0(void *p);
extern void av1_s7wh_c_0033a858(void *p);
extern void av1_s7wh_c_0033a8e8(void *p, s32 flags);
extern u8 *av1_s7wh_c_0033b540(void *p, s32 a1);
extern void av1_s7wh_c_0033b5c0(void *p, s32 a1);
extern u8 *av1_s7wh_c_0033e228(void *p);
extern void av1_s7wh_c_0033e658(void *p, void *q);
extern void av1_s7wh_c_0033e960(void *p, s8 a1);
extern void av1_s7wh_c_0033f238(void *p);
extern void *av1_s7wh_c_0033f410(void *p);
extern void av1_s7wh_c_0033f4a0(void *p, s32 flags);
extern void av1_s7wh_c_0033f518(void *p, void *c);
extern void av1_s7wh_c_0033f5a8(void *p, void *c);
extern void av1_s7wh_c_0033f680(void *p);
extern void av1_s7wh_c_0033f838(void *p, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern void av1_s7wh_c_0033f8b8(void *self);
extern void av1_s7wh_c_0033f990(void *p);
extern void av1_s7wh_c_0033fe88(void *p);
extern void av1_s7wh_c_00340fb0(void *p, s32 a1, u8 a2, s8 a3, s8 a4);
extern void av1_s7wh_c_00340fc8(void *p, s32 a1);
extern void av1_s7wh_c_00342d28(void *p, s32 flags);
extern s32 av1_s7wh_c_003430c8(const char *s);
extern void av1_s7wh_c_003433b8(void *p, s32 flags);
extern void av1_s7wh_c_00343a58(void *p);
extern void av1_s7wh_c_00343ab0(void *p, s32 flags);
extern void av1_s7wh_c_00343d20(void *p, s32 a1);
extern void av1_s7wh_c_00345ef0(void *p);
extern void av1_s7wh_c_00380c84(void *dst, const void *src, s32 n);
extern const u8 av1_s7wh_ctype_0041e8a9[];
extern const u8 av1_s7wh_ro_0042b908[];
extern const u8 av1_s7wh_vt_00416128[];
extern const u8 av1_s7wh_vt_004168e0[];
extern const u8 av1_s7wh_vt_00416c78[];
extern const u8 av1_s7wh_vt_00417180[];
extern const u8 av1_s7wh_vt_00417230[];
extern const u8 av1_s7wh_vt_00417598[];
extern const u8 av1_s7wh_vt_00417ed8[];
extern const u8 av1_s7wh_vt_00418508[];
extern const u8 av1_s7wh_vt_00418868[];
extern const u8 av1_s7wh_vt_00419358[];

b32 av1_s7wh_00330378(s32 c);
void av1_s7wh_0033bd40(u8 *self);
void av1_s7wh_00342ec8(u8 *self);

b32 av1_s7wh_00330378(s32 c) {
#if defined(__mips__)
    if ((av1_s7wh_ctype_0041e8a9[c] & 7) != 0 || c == '_') {
        return 1;
    }
#else
    if (((u32)c < 256U && (av1_s7wh_ctype_0041e8a9[c] & 7) != 0) || c == '_') {
        return 1;
    }
#endif
    return 0;
}

u32 av1_s7wh_003303b0(const u8 *s, u32 len) {
#if !defined(__mips__)
    u32 av1_s7wh_guard = 0;
#endif
    const u8 *p;
    for (p = s; (u32)(p - s) < len && *p != '<'; p++) {
#if !defined(__mips__)
        if (av1_s7wh_guard++ >= 4096U) { break; }
#endif
    }
    return (u32)(p - s);
}

u32 av1_s7wh_003303f8(const u8 *s, u32 len) {
#if !defined(__mips__)
    u32 av1_s7wh_guard = 0;
#endif
    const u8 *p = s;
    while ((u32)(p - s) < len) {
#if !defined(__mips__)
        if (av1_s7wh_guard++ >= 4096U) { break; }
#endif
        if (!av1_s7wh_00330378(*p)) {
            break;
        }
        p++;
    }
    return (u32)(p - s);
}

u32 av1_s7wh_00330460(const u8 *s, u32 len) {
#if !defined(__mips__)
    u32 av1_s7wh_guard = 0;
#endif
    const u8 *p = s + 1;
    while ((u32)(p - s) < len) {
#if !defined(__mips__)
        if (av1_s7wh_guard++ >= 4096U) { break; }
#endif
        if (*p == *s) {
            return (u32)(p - s) - 1;
        }
        p++;
    }
    return 0;
}

u32 av1_s7wh_003304a8(const u8 *s, u32 len, s32 *out) {
#if !defined(__mips__)
    u32 av1_s7wh_guard = 0;
#endif
    const u8 *p = s;
    u32 n;
    while ((n = (u32)(p - s)) < len) {
#if !defined(__mips__)
        if (av1_s7wh_guard++ >= 4096U) { break; }
#endif
        if (!av1_s7wh_00330378(*p)) {
            break;
        }
        p++;
    }
    *out = av1_s7wh_c_00331230(s, n);
    return n;
}

u8 *av1_s7wh_003355d8(u8 *self) {
    av1_s7wh_c_0033f410(self);
    AV1_WR_PTR32(self, 0x1a0, av1_s7wh_vt_00418868);
    av1_s7wh_c_0033f410(self + 0x1c0);
    av1_s7wh_c_00343a58(self + 0x370);
    av1_s7wh_c_0033f5a8(self, self + 0x1c0);
    av1_s7wh_c_0033f5a8(self, self + 0x370);
    AV1_WR_U32(self, 0x1b8, 0);
    AV1_WR_U32(self, 0x1bc, 0);
    AV1_WR_U32(self, 0x570, 0);
    AV1_WR_U32(self, 0x574, 0);
    AV1_WR_U32(self, 0x578, 0);
    return self;
}

void av1_s7wh_00335660(u8 *self, s32 a1, s32 a2, s32 a3, u32 a4) {
    av1_s7wh_c_0033f838(self + 0x1c0, a2, a3, 0, 1, 1);
    av1_s7wh_c_00343d20(self + 0x370, a1);
    AV1_WR_S32(self, 0x1b8, a3);
    AV1_WR_U32(self, 0x1bc, a4);
}

u8 *av1_s7wh_00335988(u8 *self) {
    av1_s7wh_c_0033f410(self);
    AV1_WR_PTR32(self, 0x1a0, av1_s7wh_vt_00418508);
    av1_s7wh_c_0033f410(self + 0x1b0);
    av1_s7wh_c_0033f410(self + 0x360);
    av1_s7wh_c_0033f410(self + 0x510);
    av1_s7wh_c_0033f410(self + 0x6c0);
    av1_s7wh_c_0033f5a8(self, self + 0x1b0);
    av1_s7wh_c_0033f5a8(self, self + 0x360);
    av1_s7wh_c_0033f5a8(self, self + 0x510);
    av1_s7wh_c_0033f5a8(self + 0x1b0, self + 0x6c0);
    AV1_WR_U32(self, 0x87c, 1);
    AV1_WR_U32(self, 0x870, 0);
    AV1_WR_U32(self, 0x874, 0);
    AV1_WR_U32(self, 0x878, 0);
    return self;
}

void av1_s7wh_00335f28(u8 *self) {
    u8 *p = self + 0x1b0;
    u8 *vp = self + 0x350;
    u32 u = 0;
    do {
        const u8 *vt = AV1_RD_CPTR(vp, 0);
        u++;
        vp += 0x580;
        AV1_VCALL_V0(vt, 0x24)(p + AV1_RD_S16(vt, 0x20));
        p += 0x580;
    } while (u < 0xcU);
}

void av1_s7wh_003362d8(u8 *self, s32 a1, u8 a2, s8 a3, s8 a4) {
#if !defined(__mips__)
    u32 av1_s7wh_guard = 0;
#endif
    u32 i;
    u8 *p = self + 0x520;
    for (i = 0; i < 12; i++) {
#if !defined(__mips__)
        if (av1_s7wh_guard++ >= 4096U) { break; }
#endif
        av1_s7wh_c_00340fb0(p, a1, a2, a3, a4);
        p += 0x580;
    }
}

void av1_s7wh_003368b8(u8 *self, s32 flags) {
#if !defined(__mips__)
    u32 av1_s7wh_guard = 0;
#endif
    u8 *p;
    AV1_WR_PTR32(self, 0x10, av1_s7wh_vt_00417ed8);
    av1_s7wh_c_00336958(self);
    av1_s7wh_c_003433b8(self + 0x78, 2);
#if defined(__mips__)
    if (self + 0x18 != NULL) {
#else
    if (self != NULL) {
#endif
        p = self + 0x78;
        while (self + 0x18 != p) {
#if !defined(__mips__)
        if (av1_s7wh_guard++ >= 4096U) { break; }
#endif
            const u8 *vt;
            p -= 0x0c;
            vt = AV1_RD_CPTR(p, 8);
            AV1_VCALL_V1(vt, 0x0c)(p + AV1_RD_S16(vt, 8), 0);
        }
    }
    av1_s7wh_c_003395c0(self, flags);
}

void av1_s7wh_00336958(u8 *self) {
#if !defined(__mips__)
    u32 av1_s7wh_guard = 0;
#endif
    while (AV1_RD_PTR32(self, 4) != NULL) {
#if !defined(__mips__)
        if (av1_s7wh_guard++ >= 4096U) { break; }
#endif
        u8 *cur = AV1_RD_PTR32(self, 4);
        const u8 *vt = AV1_RD_CPTR(cur, 0x10);
        AV1_VCALL_V1(vt, 0x1c)(cur + AV1_RD_S16(vt, 0x18), 3);
    }
}

u8 *av1_s7wh_003369b0(u8 *self, s32 a1) {
    u8 *res = AV1_VCALL_P0(AV1_RD_CPTR(self, 0x10), 0x14)(self + AV1_RD_S16(AV1_RD_CPTR(self, 0x10), 0x10));
    if (res != NULL) {
        const u8 *rvt = AV1_RD_CPTR(res, 0x10);
        AV1_VCALL_V1(rvt, 0x12c)(res + AV1_RD_S16(rvt, 0x128), a1);
    }
    {
        u8 *obj = AV1_RD_PTR32(self, 0x84);
        const u8 *vt = AV1_RD_CPTR(obj, 0x10);
        AV1_VCALL_V1P(vt, 0x2c)(obj + AV1_RD_S16(vt, 0x28), res);
    }
    if (res != NULL) {
        AV1_WR_PTR32(self, 0x88, res);
    }
    return res;
}

u8 *av1_s7wh_00336a40(u8 *self, s32 a1, s32 a2, s32 a3, s32 a4) {
    const u8 *vt = AV1_RD_CPTR(self, 0x10);
    u8 *res = AV1_VCALL_P1(vt, 0xa4)(self + AV1_RD_S16(vt, 0xa0), a1);
    if (res != NULL) {
        const u8 *rvt = AV1_RD_CPTR(res, 0x10);
        AV1_VCALL_V3(rvt, 0xe4)(res + AV1_RD_S16(rvt, 0xe0), a2, a3, a4);
    }
    return res;
}

u8 *av1_s7wh_00336ac0(u8 *self, s32 a0, s32 a1) {
    const u8 *vt = AV1_RD_CPTR(self, 0x10);
    u8 *node = AV1_VCALL_P1(vt, 0xa4)(self + AV1_RD_S16(vt, 0xa0), a0);
    if (node != NULL) {
        const u8 *nvt = AV1_RD_CPTR(node, 0x10);
        AV1_VCALL_V1(nvt, 0xdc)(node + AV1_RD_S16(nvt, 0xd8), a1);
    }
    return node;
}

u8 *av1_s7wh_00336b20(u8 *self, s32 a0, s32 a1) {
    const u8 *vt = AV1_RD_CPTR(self, 0x10);
    u8 *node = AV1_VCALL_P1(vt, 0xa4)(self + AV1_RD_S16(vt, 0xa0), a0);
    if (node != NULL) {
        const u8 *nvt = AV1_RD_CPTR(node, 0x10);
        AV1_VCALL_V1(nvt, 0xec)(node + AV1_RD_S16(nvt, 0xe8), a1);
    }
    return node;
}

u8 *av1_s7wh_00336b80(u8 *self, s32 a1, s32 a2, s32 a3) {
    const u8 *vt = AV1_RD_CPTR(self, 0x10);
    u8 *res = AV1_VCALL_P1(vt, 0xa4)(self + AV1_RD_S16(vt, 0xa0), a1);
    if (res != NULL) {
        const u8 *rvt = AV1_RD_CPTR(res, 0x10);
        AV1_VCALL_V2(rvt, 0xf4)(res + AV1_RD_S16(rvt, 0xf0), a2, a3);
    }
    return res;
}

u8 *av1_s7wh_00336bf0(u8 *self, s32 a1, s32 a2, OpenTakVec2 a3) {
    const u8 *vt = AV1_RD_CPTR(self, 0x10);
    u8 *res = AV1_VCALL_P1(vt, 0xa4)(self + AV1_RD_S16(vt, 0xa0), a1);
    if (res != NULL) {
        const u8 *rvt = AV1_RD_CPTR(res, 0x10);
        AV1_VCALL_V2_64(rvt, 0xfc)(res + AV1_RD_S16(rvt, 0xf8), a2, a3);
    }
    return res;
}

u8 *av1_s7wh_00336c58(u8 *self, s32 a1, s32 a2, OpenTakVec2 a3, s32 a4) {
    const u8 *vt = AV1_RD_CPTR(self, 0x10);
    u8 *res = AV1_VCALL_P1(vt, 0xa4)(self + AV1_RD_S16(vt, 0xa0), a1);
    if (res != NULL) {
        const u8 *rvt = AV1_RD_CPTR(res, 0x10);
        AV1_VCALL_V3_P64(rvt, 0x104)(res + AV1_RD_S16(rvt, 0x100), a2, a3, a4);
    }
    return res;
}

void av1_s7wh_00336d08(u8 *self, s32 a1) {
    const u8 *vt = AV1_RD_CPTR(self, 0x10);
    AV1_VCALL_V0(vt, 0x10c)(self + AV1_RD_S16(vt, 0x108));
    AV1_WR_S32(self, 0xa4, a1);
}

void av1_s7wh_00336d50(u8 *self, s32 a1, s32 a2) {
    const u8 *vt = AV1_RD_CPTR(self, 0x10);
    AV1_VCALL_V0(vt, 0x10c)(self + AV1_RD_S16(vt, 0x108));
    AV1_WR_S32(self, 0xa0, a1);
    AV1_WR_S32(self, 0x9c, a2);
}

void av1_s7wh_00336da8(u8 *self, s32 a1, OpenTakVec2 v) {
    const u8 *vt = AV1_RD_CPTR(self, 0x10);
    AV1_VCALL_V0(vt, 0x10c)(self + AV1_RD_S16(vt, 0x108));
    AV1_WR_S32(self, 0x98, a1);
    AV1_WR_VEC2(self, 0xb0, v);
}

void av1_s7wh_00336e00(u8 *self, s32 a1, OpenTakVec2 v) {
    const u8 *vt = AV1_RD_CPTR(self, 0x10);
    AV1_VCALL_V0(vt, 0x10c)(self + AV1_RD_S16(vt, 0x108));
    AV1_WR_S32(self, 0x98, a1);
    AV1_WR_VEC2(self, 0xa8, v);
}

void av1_s7wh_00337098(u8 *self) {
    s32 i = 0;
    do {
        const u8 *vt = AV1_RD_CPTR(self, 0x10);
        AV1_VCALL_V1(vt, 0x144)(self + AV1_RD_S16(vt, 0x140), i);
        i++;
    } while (i < 8);
}

void av1_s7wh_00339670(u8 *self, u8 *child) {
#if !defined(__mips__)
    u32 av1_s7wh_guard = 0;
#endif
    if (child != NULL && child != self) {
        const u8 *cvt = AV1_RD_CPTR(child, 0x10);
        u8 *cur;
        AV1_VCALL_V0(cvt, 0x44)(child + AV1_RD_S16(cvt, 0x40));
        cur = AV1_RD_PTR32(self, 4);
        if (cur == NULL) {
            AV1_WR_PTR32(self, 4, child);
        } else {
            u8 *p = cur;
            while (AV1_RD_PTR32(p, 8) != NULL) {
#if !defined(__mips__)
        if (av1_s7wh_guard++ >= 4096U) { break; }
#endif
                p = AV1_RD_PTR32(p, 8);
            }
            {
                const u8 *nvt = AV1_RD_CPTR(p, 0x10);
                AV1_VCALL_V1P(nvt, 0x3c)(p + AV1_RD_S16(nvt, 0x38), child);
            }
        }
        AV1_WR_PTR32(child, 0, self);
    }
}

void av1_s7wh_00339720(u8 *self, u8 *other) {
#if !defined(__mips__)
    u32 av1_s7wh_guard = 0;
#endif
    if (other != NULL && other != self) {
        const u8 *ovt = AV1_RD_CPTR(other, 0x10);
        u8 *prev;
        AV1_VCALL_V0(ovt, 0x44)(other + AV1_RD_S16(ovt, 0x40));
        AV1_WR_PTR32(other, 0, AV1_RD_PTR32(self, 0));
        prev = AV1_RD_PTR32(self, 0x0c);
        AV1_WR_PTR32(other, 0x08, self);
        AV1_WR_PTR32(other, 0x0c, prev);
        if (AV1_RD_PTR32(self, 0x0c) != NULL) {
            AV1_WR_PTR32(AV1_RD_PTR32(self, 0x0c), 0x08, other);
        }
        AV1_WR_PTR32(self, 0x0c, other);
        if (AV1_RD_PTR32(self, 0) != NULL) {
            while (AV1_RD_PTR32(AV1_RD_PTR32(AV1_RD_PTR32(self, 0), 4), 0x0c) != NULL) {
#if !defined(__mips__)
        if (av1_s7wh_guard++ >= 4096U) { break; }
#endif
                AV1_WR_PTR32(AV1_RD_PTR32(self, 0), 4, AV1_RD_PTR32(AV1_RD_PTR32(AV1_RD_PTR32(self, 0), 4), 0x0c));
            }
        }
    }
}

void av1_s7wh_003397d0(u8 *self, u8 *other) {
    if (other != NULL && other != self) {
        const u8 *ovt = AV1_RD_CPTR(other, 0x10);
        u8 *next;
        AV1_VCALL_V0(ovt, 0x44)(other + AV1_RD_S16(ovt, 0x40));
        AV1_WR_PTR32(other, 0, AV1_RD_PTR32(self, 0));
        next = AV1_RD_PTR32(self, 0x08);
        AV1_WR_PTR32(other, 0x0c, self);
        AV1_WR_PTR32(other, 0x08, next);
        if (AV1_RD_PTR32(self, 0x08) != NULL) {
            AV1_WR_PTR32(AV1_RD_PTR32(self, 0x08), 0x0c, other);
        }
        AV1_WR_PTR32(self, 0x08, other);
    }
}

u8 *av1_s7wh_00339a40(u8 *self) {
    u8 *p20 = self + 0x20;
    u8 *p3170 = self + 0x3170;
    u8 *p6110 = self + 0x6110;
    av1_s7wh_c_00339598(self);
    AV1_WR_PTR32(self, 0x10, av1_s7wh_vt_00417598);
    av1_s7wh_c_0033f410(p20);
    av1_s7wh_c_00345ef0(self + 0x1d0);
    av1_s7wh_c_00345ef0(p3170);
    av1_s7wh_c_0033f410(p6110);
    av1_s7wh_c_003355d8(self + 0x62c0);
    av1_s7wh_c_003355d8(self + 0x6840);
    av1_s7wh_c_0033f410(self + 0x6dc0);
    av1_s7wh_c_0033f518(p3170, p20);
    av1_s7wh_c_0033f5a8(p3170, self + 0x1d0);
    av1_s7wh_c_0033f5a8(p3170, p6110);
    av1_s7wh_c_0033f5a8(p3170, self + 0x6840);
    av1_s7wh_c_0033f5a8(p6110, self + 0x62c0);
    av1_s7wh_c_00340fc8(p20, 0);
    AV1_WR_U32(self, 0x6f70, 0);
    AV1_WR_U8(self, 0x6f74, 0);
    AV1_WR_U32(self, 0x6f80, 0);
    return self;
}

b32 av1_s7wh_00339c28(u8 *self, u32 val, s32 a2, s32 a3) {
    av1_s7wh_c_0033f838(self + 0x1d0, a2, a3, 0, 1, 1);
    av1_s7wh_c_0033f838(self + 0x3170, a2, a3 + 9, 0, 1, 1);
    AV1_WR_U32(self, 0x6f70, val);
    return 1;
}

void av1_s7wh_00339cb0(u8 *self, s32 unused, s32 a2, s32 a3) {
    (void)unused;
    av1_s7wh_c_0033f838(self + 0x1d0, a2, a3, 0, 1, 1);
    av1_s7wh_c_0033f838(self + 0x3170, a2, a3 + 9, 0, 1, 1);
}

u8 *av1_s7wh_0033a858(u8 *self) {
    u8 *p1c0 = self + 0x1c0;
    av1_s7wh_c_0033f410(self);
    AV1_WR_PTR32(self, 0x1a0, av1_s7wh_vt_00417230);
    av1_s7wh_c_00345ef0(p1c0);
    av1_s7wh_c_00345ef0(self + 0x3160);
    av1_s7wh_c_0033f5a8(self, p1c0);
    av1_s7wh_c_0033f5a8(p1c0, self + 0x3160);
    av1_s7wh_c_00340fc8(self, 0);
    av1_s7wh_c_00340fc8(p1c0, 0);
    AV1_WR_U8(self, 0x1b0, 0);
    return self;
}

u8 *av1_s7wh_0033b540(u8 *self, s32 a1) {
    av1_s7wh_c_00339598(self);
    AV1_WR_PTR32(self, 0x10, av1_s7wh_vt_00417180);
    av1_s7wh_c_00343a58(self + 0x20);
    av1_s7wh_c_0033f410(self + 0x220);
    av1_s7wh_c_0033b5c0(self, a1);
    av1_s7wh_c_0033f5a8(self + 0x20, self + 0x220);
    return self;
}

void av1_s7wh_0033b730(u8 *self, s32 flags) {
#if !defined(__mips__)
    u32 av1_s7wh_guard = 0;
#endif
    u8 *p;
    u8 *sub63 = self + 0x6300;
    u8 *arr5;
    AV1_WR_PTR32(self, 0x1a0, av1_s7wh_vt_00416c78);
    av1_s7wh_0033bd40(self);
    av1_s7wh_c_003395c0(self + 0xb2b0, 2);
    av1_s7wh_c_0033f4a0(self + 0xb0f0, 2);
    av1_s7wh_c_0033f4a0(self + 0xaf40, 2);
    arr5 = self + 0xa6c0;
    av1_s7wh_c_0033f4a0(arr5 + 0x6c0, 2);
    av1_s7wh_c_0033f4a0(arr5 + 0x510, 2);
    av1_s7wh_c_0033f4a0(arr5 + 0x360, 2);
    av1_s7wh_c_0033f4a0(arr5 + 0x1b0, 2);
    av1_s7wh_c_0033f4a0(arr5, 2);
#if defined(__mips__)
    if (self + 0x64b0 != NULL) {
#else
    if (self != NULL) {
#endif
        p = sub63 + 0x43b0;
        while (self + 0x64b0 != p) {
#if !defined(__mips__)
        if (av1_s7wh_guard++ >= 4096U) { break; }
#endif
            const u8 *vt;
            p -= 0x580;
            vt = AV1_RD_CPTR(p, 0x1a0);
            AV1_VCALL_V1(vt, 0x0c)(p + AV1_RD_S16(vt, 8), 0);
        }
    }
    av1_s7wh_c_0033f4a0(sub63, 2);
    av1_s7wh_c_00343ab0(self + 0x6100, 2);
    av1_s7wh_c_0033a8e8(self, flags);
}

void av1_s7wh_0033bca8(void *self, s32 key) {
#if !defined(__mips__)
    u32 av1_s7wh_guard = 0;
#endif
    u8 *node;
    (void)self;
    node = av1_s7wh_c_0033b540(av1_s7wh_c_0021d158(0x3d0), key);
    while (node != NULL) {
#if !defined(__mips__)
        if (av1_s7wh_guard++ >= 4096U) { break; }
#endif
        const u8 *vt = AV1_RD_CPTR(node, 0x10);
        if (AV1_VCALL_R0(vt, 0xa4)(node + AV1_RD_S16(vt, 0xa0)) == key) {
            const u8 *dvt = AV1_RD_CPTR(node, 0x10);
            AV1_VCALL_V1(dvt, 0x1c)(node + AV1_RD_S16(dvt, 0x18), 3);
            break;
        }
        {
            const u8 *nvt = AV1_RD_CPTR(node, 0x10);
            node = AV1_VCALL_P0(nvt, 0x54)(node + AV1_RD_S16(nvt, 0x50));
        }
    }
}

void av1_s7wh_0033bd40(u8 *self) {
#if !defined(__mips__)
    u32 av1_s7wh_guard = 0;
#endif
    const u8 *vt = AV1_RD_CPTR(self, 0x1a0);
    AV1_VCALL_V1P(vt, 0x33c)(self + AV1_RD_S16(vt, 0x338), av1_s7wh_ro_0042b908);
    av1_s7wh_c_0033f680(self + 0xaf40);
    av1_s7wh_c_0033f680(self + 0xb0f0);
    while (av1_s7wh_c_003398b0(self + 0xb2b0) != NULL) {
#if !defined(__mips__)
        if (av1_s7wh_guard++ >= 4096U) { break; }
#endif
        u8 *node = av1_s7wh_c_003398b0(self + 0xb2b0);
        if (node != NULL) {
            const u8 *nvt = AV1_RD_CPTR(node, 0x10);
            AV1_VCALL_V1(nvt, 0x1c)(node + AV1_RD_S16(nvt, 0x18), 3);
        }
    }
    AV1_WR_U32(self, 0xb2c4, 0);
    AV1_WR_U32(self, 0xb2c8, 0);
}

void av1_s7wh_0033c0a0(u8 *self) {
    if (av1_s7wh_c_003398b0(self + 0xb2b0) != NULL) {
        const u8 *vt;
        AV1_WR_PTR32(self, 0xb2c8, AV1_RD_PTR32(self, 0xb2c4));
        AV1_WR_PTR32(self, 0xb2c4, av1_s7wh_c_003398b0(self + 0xb2b0));
        vt = AV1_RD_CPTR(self, 0x1a0);
        AV1_VCALL_V0(vt, 0x4dc)(self + AV1_RD_S16(vt, 0x4d8));
    }
}

void av1_s7wh_0033c118(u8 *self) {
    u8 *cur = AV1_RD_PTR32(self, 0xb2c4);
    const u8 *vt;
    AV1_WR_PTR32(self, 0xb2c8, cur);
    if (cur != NULL) {
        const u8 *cvt = AV1_RD_CPTR(cur, 0x10);
        u8 *next = AV1_VCALL_P0(cvt, 0x54)(cur + AV1_RD_S16(cvt, 0x50));
        AV1_WR_PTR32(self, 0xb2c4, next);
        if (next != NULL) {
            goto done;
        }
    }
    AV1_WR_PTR32(self, 0xb2c4, av1_s7wh_c_003398b0(self + 0xb2b0));
done:
    vt = AV1_RD_CPTR(self, 0x1a0);
    AV1_VCALL_V0(vt, 0x4dc)(self + AV1_RD_S16(vt, 0x4d8));
}

void av1_s7wh_0033c198(u8 *self) {
#if !defined(__mips__)
    u32 av1_s7wh_guard = 0;
#endif
    u8 *cur = AV1_RD_PTR32(self, 0xb2c4);
    const u8 *vt;
    AV1_WR_PTR32(self, 0xb2c8, cur);
    if (cur != NULL) {
        const u8 *cvt = AV1_RD_CPTR(cur, 0x10);
        u8 *prev = AV1_VCALL_P0(cvt, 0x5c)(cur + AV1_RD_S16(cvt, 0x58));
        AV1_WR_PTR32(self, 0xb2c4, prev);
        if (prev != NULL) {
            goto done;
        }
    }
    AV1_WR_PTR32(self, 0xb2c4, av1_s7wh_c_003398b0(self + 0xb2b0));
    while (AV1_RD_PTR32(self, 0xb2c4) != NULL) {
#if !defined(__mips__)
        if (av1_s7wh_guard++ >= 4096U) { break; }
#endif
        u8 *p = AV1_RD_PTR32(self, 0xb2c4);
        const u8 *pvt = AV1_RD_CPTR(p, 0x10);
        if (AV1_VCALL_P0(pvt, 0x54)(p + AV1_RD_S16(pvt, 0x50)) == NULL) {
            break;
        }
        {
            u8 *p2 = AV1_RD_PTR32(self, 0xb2c4);
            const u8 *p2vt = AV1_RD_CPTR(p2, 0x10);
            AV1_WR_PTR32(self, 0xb2c4, AV1_VCALL_P0(p2vt, 0x54)(p2 + AV1_RD_S16(p2vt, 0x50)));
        }
    }
done:
    vt = AV1_RD_CPTR(self, 0x1a0);
    AV1_VCALL_V0(vt, 0x4dc)(self + AV1_RD_S16(vt, 0x4d8));
}

void av1_s7wh_0033c268(u8 *self) {
#if !defined(__mips__)
    u32 av1_s7wh_guard = 0;
#endif
    const u8 *vt;
    AV1_WR_PTR32(self, 0xb2c8, AV1_RD_PTR32(self, 0xb2c4));
    if (AV1_RD_PTR32(self, 0xb2c4) == NULL) {
        AV1_WR_PTR32(self, 0xb2c4, av1_s7wh_c_003398b0(self + 0xb2b0));
    }
    while (AV1_RD_PTR32(self, 0xb2c4) != NULL) {
#if !defined(__mips__)
        if (av1_s7wh_guard++ >= 4096U) { break; }
#endif
        u8 *p = AV1_RD_PTR32(self, 0xb2c4);
        const u8 *pvt = AV1_RD_CPTR(p, 0x10);
        if (AV1_VCALL_P0(pvt, 0x54)(p + AV1_RD_S16(pvt, 0x50)) == NULL) {
            break;
        }
        {
            u8 *p2 = AV1_RD_PTR32(self, 0xb2c4);
            const u8 *p2vt = AV1_RD_CPTR(p2, 0x10);
            AV1_WR_PTR32(self, 0xb2c4, AV1_VCALL_P0(p2vt, 0x54)(p2 + AV1_RD_S16(p2vt, 0x50)));
        }
    }
    vt = AV1_RD_CPTR(self, 0x1a0);
    AV1_VCALL_V0(vt, 0x4dc)(self + AV1_RD_S16(vt, 0x4d8));
}

void av1_s7wh_0033c328(u8 *self, s32 key) {
#if !defined(__mips__)
    u32 av1_s7wh_guard = 0;
#endif
    const u8 *vt;
    AV1_WR_PTR32(self, 0xb2c8, AV1_RD_PTR32(self, 0xb2c4));
    AV1_WR_PTR32(self, 0xb2c4, av1_s7wh_c_003398b0(self + 0xb2b0));
    while (AV1_RD_PTR32(self, 0xb2c4) != NULL) {
#if !defined(__mips__)
        if (av1_s7wh_guard++ >= 4096U) { break; }
#endif
        u8 *p = AV1_RD_PTR32(self, 0xb2c4);
        const u8 *pvt = AV1_RD_CPTR(p, 0x10);
        if (AV1_VCALL_R0(pvt, 0xa4)(p + AV1_RD_S16(pvt, 0xa0)) == key) {
            break;
        }
        {
            u8 *p2 = AV1_RD_PTR32(self, 0xb2c4);
            const u8 *p2vt = AV1_RD_CPTR(p2, 0x10);
            AV1_WR_PTR32(self, 0xb2c4, AV1_VCALL_P0(p2vt, 0x54)(p2 + AV1_RD_S16(p2vt, 0x50)));
        }
    }
    vt = AV1_RD_CPTR(self, 0x1a0);
    AV1_VCALL_V0(vt, 0x4dc)(self + AV1_RD_S16(vt, 0x4d8));
}

u8 *av1_s7wh_0033d468(u8 *self) {
    u8 *p61 = self + 0x6100;
    u8 *p63 = self + 0x6300;
    u8 *p1c0 = self + 0x1c0;
    av1_s7wh_c_0033a858(self);
    AV1_WR_PTR32(self, 0x1a0, av1_s7wh_vt_004168e0);
    av1_s7wh_c_00343a58(p61);
    av1_s7wh_c_003355d8(p63);
    av1_s7wh_c_0033f5a8(p1c0, p61);
    av1_s7wh_c_0033f5a8(p1c0, p63);
    return self;
}

void av1_s7wh_0033d750(u8 *self, s32 a1, u8 a2, s8 a3, s8 a4) {
    av1_s7wh_c_00340fb0(self + 0x6100, a1, a2, a3, a4);
    av1_s7wh_c_00340fb0(self + 0x64c0, a1, a2, a3, a4);
    av1_s7wh_c_00340fb0(self + 0x6670, a1, a2, a3, a4);
}

u8 *av1_s7wh_0033f410(u8 *self) {
    AV1_WR_U32(self, 0x00, 0);
    AV1_WR_U32(self, 0x04, 0);
    AV1_WR_U32(self, 0x08, 0);
    AV1_WR_U32(self, 0x0c, 0);
    AV1_WR_U32(self, 0x10, 0);
    AV1_WR_U32(self, 0x14, 0);
    AV1_WR_U32(self, 0x18, 0);
    AV1_WR_U32(self, 0x1c, 0);
    AV1_WR_U32(self, 0x20, 0);
    AV1_WR_U32(self, 0x160, 0);
    AV1_WR_U32(self, 0x170, 0);
    AV1_WR_U32(self, 0x184, 0);
    AV1_WR_U32(self, 0x188, 0);
    AV1_WR_U32(self, 0x18c, 0);
    AV1_WR_U32(self, 0x174, 0);
    AV1_WR_U32(self, 0x178, 0);
    AV1_WR_U32(self, 0x17c, 0);
    AV1_WR_U32(self, 0x180, 0);
    AV1_WR_U32(self, 0x194, 0);
    AV1_WR_U8(self, 0x19c, 0);
    AV1_WR_PTR32(self, 0x1a0, av1_s7wh_vt_00419358);
    AV1_WR_U8(self, 0x19d, 1);
    av1_s7wh_c_0033f990(self);
    return self;
}

void av1_s7wh_0033f4a0(u8 *self, s32 flags) {
    u8 *p;
    AV1_WR_PTR32(self, 0x1a0, av1_s7wh_vt_00419358);
    av1_s7wh_c_0033fe88(self);
    av1_s7wh_c_0033f8b8(self);
    av1_s7wh_c_0033f680(self);
    p = AV1_RD_PTR32(self, 4);
    if (p != NULL) {
        av1_s7wh_c_0033f680(p);
    }
    if ((flags & 1) != 0) {
        av1_s7wh_c_0021d2b8(self);
    }
}

void av1_s7wh_0033f928(u8 *self) {
#if !defined(__mips__)
    u32 av1_s7wh_guard = 0;
#endif
    const u8 *vt = AV1_RD_CPTR(self, 0x1a0);
    u8 *p;
    AV1_VCALL_V0(vt, 0x24)(self + AV1_RD_S16(vt, 0x20));
    p = AV1_RD_PTR32(self, 4);
    while (p != NULL) {
#if !defined(__mips__)
        if (av1_s7wh_guard++ >= 4096U) { break; }
#endif
        const u8 *pvt = AV1_RD_CPTR(p, 0x1a0);
        AV1_VCALL_V0(pvt, 0x2c)(p + AV1_RD_S16(pvt, 0x28));
        p = AV1_RD_PTR32(p, 8);
    }
}

void av1_s7wh_0033ff60(u8 *self) {
#if !defined(__mips__)
    u32 av1_s7wh_guard = 0;
#endif
    const u8 *vt = AV1_RD_CPTR(self, 0x1a0);
    AV1_VCALL_V0(vt, 0x54)(self + AV1_RD_S16(vt, 0x50));
    if (AV1_RD_U8(self, 0x19d) == 0) {
        u8 *p = AV1_RD_PTR32(self, 4);
        while (p != NULL) {
#if !defined(__mips__)
        if (av1_s7wh_guard++ >= 4096U) { break; }
#endif
            const u8 *pvt = AV1_RD_CPTR(p, 0x1a0);
            AV1_VCALL_V0(pvt, 0x4c)(p + AV1_RD_S16(pvt, 0x48));
            p = AV1_RD_PTR32(p, 8);
        }
        AV1_WR_U8(self, 0x19d, 1);
    }
}

void av1_s7wh_00340ea8(u8 *self) {
#if !defined(__mips__)
    u32 av1_s7wh_guard = 0;
#endif
    const u8 *vt = AV1_RD_CPTR(self, 0x1a0);
    u8 *p;
    AV1_VCALL_V0(vt, 0x1a4)(self + AV1_RD_S16(vt, 0x1a0));
    p = AV1_RD_PTR32(self, 4);
    while (p != NULL) {
#if !defined(__mips__)
        if (av1_s7wh_guard++ >= 4096U) { break; }
#endif
        const u8 *pvt = AV1_RD_CPTR(p, 0x1a0);
        AV1_VCALL_V0(pvt, 0x1ac)(p + AV1_RD_S16(pvt, 0x1a8));
        p = AV1_RD_PTR32(p, 8);
    }
}

void av1_s7wh_00340f18(u8 *self) {
#if !defined(__mips__)
    u32 av1_s7wh_guard = 0;
#endif
    const u8 *vt = AV1_RD_CPTR(self, 0x1a0);
    u8 *p;
    AV1_VCALL_V0(vt, 0x1b4)(self + AV1_RD_S16(vt, 0x1b0));
    p = AV1_RD_PTR32(self, 4);
    while (p != NULL) {
#if !defined(__mips__)
        if (av1_s7wh_guard++ >= 4096U) { break; }
#endif
        const u8 *pvt = AV1_RD_CPTR(p, 0x1a0);
        AV1_VCALL_V0(pvt, 0x1bc)(p + AV1_RD_S16(pvt, 0x1b8));
        p = AV1_RD_PTR32(p, 8);
    }
}

void av1_s7wh_00340fc8(u8 *self, s8 a1) {
    if (AV1_RD_PTR32(self, 0x170) == NULL) {
        u8 *obj = av1_s7wh_c_0033e228(av1_s7wh_c_0021d158(0xb48));
        AV1_WR_PTR32(self, 0x170, obj);
        if (obj == NULL) {
            return;
        }
        av1_s7wh_c_0033e658(obj, self);
        av1_s7wh_c_0033e960(AV1_RD_PTR32(self, 0x170), a1);
        if (AV1_RD_PTR32(self, 0x170) == NULL) {
            return;
        }
    }
    av1_s7wh_c_0033f238(AV1_RD_PTR32(self, 0x170));
}

void av1_s7wh_00342e58(u8 *self, s32 flags) {
    AV1_WR_PTR32(self, 0x1a0, av1_s7wh_vt_00416128);
    av1_s7wh_00342ec8(self);
    av1_s7wh_c_00342d28(self + 0x510, 2);
    av1_s7wh_c_0033f4a0(self + 0x360, 2);
    av1_s7wh_c_0033f4a0(self + 0x1b0, 2);
    av1_s7wh_c_0033f4a0(self, flags);
}

void av1_s7wh_00342ec8(u8 *self) {
#if !defined(__mips__)
    u32 av1_s7wh_guard = 0;
#endif
    while (AV1_RD_PTR32(self, 0x518) != NULL) {
#if !defined(__mips__)
        if (av1_s7wh_guard++ >= 4096U) { break; }
#endif
        u8 *cur = AV1_RD_PTR32(self, 0x518);
        const u8 *vt = AV1_RD_CPTR(cur, 0x10);
        AV1_VCALL_V1(vt, 0x1c)(cur + AV1_RD_S16(vt, 0x18), 3);
    }
    while (AV1_RD_PTR32(self, 0x514) != NULL) {
#if !defined(__mips__)
        if (av1_s7wh_guard++ >= 4096U) { break; }
#endif
        u8 *cur = AV1_RD_PTR32(self, 0x514);
        const u8 *vt = AV1_RD_CPTR(cur, 0x10);
        AV1_VCALL_V1(vt, 0x1c)(cur + AV1_RD_S16(vt, 0x18), 3);
    }
}

s32 av1_s7wh_00343160(char *dst, const char *src, s32 max_len) {
    if (dst != NULL) {
        *dst = '\0';
        if (src != NULL) {
            s32 len = av1_s7wh_c_003430c8(src) + 1;
            av1_s7wh_c_00380c84(dst, src, (max_len < len) ? max_len : len);
        }
    }
    return av1_s7wh_c_003430c8(dst);
}
