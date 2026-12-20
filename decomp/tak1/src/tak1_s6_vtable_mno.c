#include "ps2_types.h"
#if !defined(__mips__)
#include <string.h>

static inline u8 *av1_s6vt_rd_ptr(const void *base, s32 off) {
    u8 *v;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
static inline const u8 *av1_s6vt_rd_cptr(const void *base, s32 off) {
    const u8 *v;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
static inline s16 av1_s6vt_rd_s16(const void *base, s32 off) {
    s16 v;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
static inline s32 av1_s6vt_rd_s32(const void *base, s32 off) {
    s32 v;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
static inline f32 av1_s6vt_rd_f32(const void *base, s32 off) {
    f32 v;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return v;
}
static inline u8 *av1_s6vt_rd_ptr32(const void *base, s32 off) {
    u32 v;
    memcpy(&v, (const u8 *)base + off, sizeof(v));
    return (u8 *)(uintptr_t)v;
}
static inline void av1_s6vt_wr_ptr(void *base, s32 off, void *v) {
    memcpy((u8 *)base + off, &v, sizeof(v));
}
static inline void av1_s6vt_wr_ptr32(void *base, s32 off, const void *p) {
    u32 v = (u32)(uintptr_t)p;
    memcpy((u8 *)base + off, &v, sizeof(v));
}
static inline void av1_s6vt_wr_s32(void *base, s32 off, s32 v) {
    memcpy((u8 *)base + off, &v, sizeof(v));
}
static inline void av1_s6vt_wr_f32(void *base, s32 off, f32 v) {
    memcpy((u8 *)base + off, &v, sizeof(v));
}

typedef void (*Av1S6VtVoid0Fn)(void *self);
typedef void (*Av1S6VtVoid1Fn)(void *self, s32 a1);
typedef void (*Av1S6VtVoid2Fn)(void *self, s32 a1, s32 a2);
typedef void (*Av1S6VtVoid3Fn)(void *self, s32 a1, s32 a2, s32 a3);
typedef void (*Av1S6VtVoid4Fn)(void *self, s32 a1, s32 a2, s32 a3, s32 a4);
typedef void (*Av1S6VtVoid1PtrFn)(void *self, void *p1);
typedef void (*Av1S6VtVoid1FltFn)(void *self, f32 f1);
typedef void (*Av1S6VtVoid2FltFn)(void *self, f32 f1, f32 f2);
typedef s32 (*Av1S6VtRet0Fn)(void *self);
typedef s32 (*Av1S6VtRet1Fn)(void *self, s32 a1);
typedef s32 (*Av1S6VtRet2Fn)(void *self, s32 a1, s32 a2);
typedef s32 (*Av1S6VtRet3Fn)(void *self, s32 a1, s32 a2, s32 a3);
typedef s32 (*Av1S6VtRet4Fn)(void *self, s32 a1, s32 a2, s32 a3, s32 a4);
typedef s32 (*Av1S6VtRet1PtrFn)(void *self, void *p1);
typedef s32 (*Av1S6VtRet1FltFn)(void *self, f32 f1);
typedef f32 (*Av1S6VtFlt0Fn)(void *self);
typedef f32 (*Av1S6VtFlt1FltFn)(void *self, f32 f1);
typedef u8 (*Av1S6VtU8Ret0Fn)(void *self);
typedef u8 *(*Av1S6VtPtrRet0Fn)(void *self);
typedef void (*Av1S6VtRaw0Fn)(void);
typedef s32 (*Av1S6VtRawRet0Fn)(void);
typedef void (*Av1S6VtRaw1Fn)(s32 a0);

#define AV1_S6VT_DEF_RDFN(T) \
    static inline T av1_s6vt_rdfn_##T(const void *vt, s32 off) { \
        T fn; \
        memcpy(&fn, (const u8 *)vt + off, sizeof(fn)); \
        return fn; \
    }
AV1_S6VT_DEF_RDFN(Av1S6VtVoid0Fn)
AV1_S6VT_DEF_RDFN(Av1S6VtVoid1Fn)
AV1_S6VT_DEF_RDFN(Av1S6VtVoid2Fn)
AV1_S6VT_DEF_RDFN(Av1S6VtVoid4Fn)
AV1_S6VT_DEF_RDFN(Av1S6VtVoid1PtrFn)
AV1_S6VT_DEF_RDFN(Av1S6VtVoid1FltFn)
AV1_S6VT_DEF_RDFN(Av1S6VtRet0Fn)
AV1_S6VT_DEF_RDFN(Av1S6VtRet1Fn)
AV1_S6VT_DEF_RDFN(Av1S6VtRet2Fn)
AV1_S6VT_DEF_RDFN(Av1S6VtRet3Fn)
AV1_S6VT_DEF_RDFN(Av1S6VtRet4Fn)
AV1_S6VT_DEF_RDFN(Av1S6VtRet1FltFn)
AV1_S6VT_DEF_RDFN(Av1S6VtU8Ret0Fn)
AV1_S6VT_DEF_RDFN(Av1S6VtPtrRet0Fn)

#define AV1_RD_PTR(b, o)      av1_s6vt_rd_ptr((b), (o))
#define AV1_RD_PTR32(b, o)    av1_s6vt_rd_ptr32((b), (o))
#define AV1_RD_CPTR(b, o)     av1_s6vt_rd_cptr((b), (o))
#define AV1_RD_S16(b, o)      av1_s6vt_rd_s16((b), (o))
#define AV1_RD_S32(b, o)      av1_s6vt_rd_s32((b), (o))
#define AV1_RD_F32(b, o)      av1_s6vt_rd_f32((b), (o))
#define AV1_WR_PTR(b, o, v)   av1_s6vt_wr_ptr((b), (o), (v))
#define AV1_WR_PTR32(b, o, v) av1_s6vt_wr_ptr32((b), (o), (v))
#define AV1_WR_S32(b, o, v)   av1_s6vt_wr_s32((b), (o), (v))
#define AV1_WR_F32(b, o, v)   av1_s6vt_wr_f32((b), (o), (v))
#define AV1_VCALL(vt, o, T)   (av1_s6vt_rdfn_##T((vt), (o)))
#else
typedef void (*Av1S6VtVoid0Fn)(void *self);
typedef void (*Av1S6VtVoid1Fn)(void *self, s32 a1);
typedef void (*Av1S6VtVoid2Fn)(void *self, s32 a1, s32 a2);
typedef void (*Av1S6VtVoid3Fn)(void *self, s32 a1, s32 a2, s32 a3);
typedef void (*Av1S6VtVoid4Fn)(void *self, s32 a1, s32 a2, s32 a3, s32 a4);
typedef void (*Av1S6VtVoid1PtrFn)(void *self, void *p1);
typedef void (*Av1S6VtVoid1FltFn)(void *self, f32 f1);
typedef void (*Av1S6VtVoid2FltFn)(void *self, f32 f1, f32 f2);
typedef s32 (*Av1S6VtRet0Fn)(void *self);
typedef s32 (*Av1S6VtRet1Fn)(void *self, s32 a1);
typedef s32 (*Av1S6VtRet2Fn)(void *self, s32 a1, s32 a2);
typedef s32 (*Av1S6VtRet3Fn)(void *self, s32 a1, s32 a2, s32 a3);
typedef s32 (*Av1S6VtRet4Fn)(void *self, s32 a1, s32 a2, s32 a3, s32 a4);
typedef s32 (*Av1S6VtRet1PtrFn)(void *self, void *p1);
typedef s32 (*Av1S6VtRet1FltFn)(void *self, f32 f1);
typedef f32 (*Av1S6VtFlt0Fn)(void *self);
typedef f32 (*Av1S6VtFlt1FltFn)(void *self, f32 f1);
typedef u8 (*Av1S6VtU8Ret0Fn)(void *self);
typedef u8 *(*Av1S6VtPtrRet0Fn)(void *self);
typedef void (*Av1S6VtRaw0Fn)(void);
typedef s32 (*Av1S6VtRawRet0Fn)(void);
typedef void (*Av1S6VtRaw1Fn)(s32 a0);

#define AV1_RD_PTR(b, o)      (*(u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_PTR32(b, o)    AV1_RD_PTR((b), (o))
#define AV1_RD_CPTR(b, o)     (*(const u8 *const *)((const u8 *)(b) + (o)))
#define AV1_RD_S16(b, o)      (*(const s16 *)((const u8 *)(b) + (o)))
#define AV1_RD_U16(b, o)      (*(const u16 *)((const u8 *)(b) + (o)))
#define AV1_RD_S32(b, o)      (*(const s32 *)((const u8 *)(b) + (o)))
#define AV1_RD_U32(b, o)      (*(const u32 *)((const u8 *)(b) + (o)))
#define AV1_RD_F32(b, o)      (*(const f32 *)((const u8 *)(b) + (o)))
#define AV1_WR_PTR(b, o, v)   (*(void **)((u8 *)(b) + (o)) = (v))
#define AV1_WR_PTR32(b, o, v) AV1_WR_PTR((b), (o), (v))
#define AV1_WR_S16(b, o, v)   (*(s16 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_S32(b, o, v)   (*(s32 *)((u8 *)(b) + (o)) = (v))
#define AV1_WR_F32(b, o, v)   (*(f32 *)((u8 *)(b) + (o)) = (v))
#define AV1_VCALL(vt, o, T)   (*(const T *)((const u8 *)(vt) + (o)))
#endif

#if !defined(__mips__)
typedef s32 (*Av1S6VtRet1Int1PtrFn)(void *self, s32 a1, void *p2);
typedef s32 (*Av1S6VtRet2FltFn)(void *self, f32 f1, f32 f2);
typedef void (*Av1S6VtVoid1Vec2Fn)(void *self, OpenTakVec2 v);
typedef s32 (*Av1S6VtRet1Vec2Fn)(void *self, OpenTakVec2 v);
typedef void (*Av1S6VtVoid1S32_1PtrFn)(void *self, s32 a1, void *p2);
typedef s32 (*Av1S6VtRet2PtrFn)(void *self, void *p1, void *p2);
typedef s32 (*Av1S6VtRet1PtrFn2)(void *self, void *p1);
AV1_S6VT_DEF_RDFN(Av1S6VtRet1Int1PtrFn)
AV1_S6VT_DEF_RDFN(Av1S6VtRet2FltFn)
AV1_S6VT_DEF_RDFN(Av1S6VtVoid1S32_1PtrFn)
#else
typedef s32 (*Av1S6VtRet1Int1PtrFn)(void *self, s32 a1, void *p2);
typedef s32 (*Av1S6VtRet2FltFn)(void *self, f32 f1, f32 f2);
typedef void (*Av1S6VtVoid1Vec2Fn)(void *self, OpenTakVec2 v);
typedef s32 (*Av1S6VtRet1Vec2Fn)(void *self, OpenTakVec2 v);
typedef void (*Av1S6VtVoid1S32_1PtrFn)(void *self, s32 a1, void *p2);
typedef s32 (*Av1S6VtRet2PtrFn)(void *self, void *p1, void *p2);
#endif

#if !defined(__mips__)
typedef f32 (*Av1S6VtFlt1IntFn)(void *self, s32 a1);
typedef void (*Av1S6VtVoid1S64Fn)(void *self, s64 v);
typedef s32 (*Av1S6VtRet1S64Fn)(void *self, s64 v);
typedef void (*Av1S6VtVoid2PtrFn)(void *self, void *p1, void *p2);
typedef void (*Av1S6VtRaw1PtrFn)(void *p0);
typedef void (*Av1S6VtRaw1Ptr1S32Fn)(void *p0, s32 a1);
typedef void (*Av1S6VtVoid3PtrFn)(void *self, void *p1, void *p2, void *p3);
#else
typedef f32 (*Av1S6VtFlt1IntFn)(void *self, s32 a1);
typedef void (*Av1S6VtVoid1S64Fn)(void *self, s64 v);
typedef s32 (*Av1S6VtRet1S64Fn)(void *self, s64 v);
typedef void (*Av1S6VtVoid2PtrFn)(void *self, void *p1, void *p2);
typedef void (*Av1S6VtRaw1PtrFn)(void *p0);
typedef void (*Av1S6VtRaw1Ptr1S32Fn)(void *p0, s32 a1);
typedef void (*Av1S6VtVoid3PtrFn)(void *self, void *p1, void *p2, void *p3);
#endif

typedef struct Av1S6VtOut32 {
    u32 w[8];
} Av1S6VtOut32;

typedef struct Av1S6VtMfp {
    s16 delta;
    u16 flag;
    Av1S6VtVoid0Fn fn;
} Av1S6VtMfp;

#if !defined(__mips__)
typedef void (*Av1S6VtVoid1Int1FltFn)(void *self, s32 a1, f32 f1);
typedef void (*Av1S6VtVoid4I8Fn)(void *self, s32 a1, u8 a2, s8 a3, s8 a4);
AV1_S6VT_DEF_RDFN(Av1S6VtVoid1Int1FltFn)
#else
typedef void (*Av1S6VtVoid1Int1FltFn)(void *self, s32 a1, f32 f1);
typedef void (*Av1S6VtVoid4I8Fn)(void *self, s32 a1, u8 a2, s8 a3, s8 a4);
#endif

typedef struct Av1S6VtItem512 {
    u8 pad[512];
} Av1S6VtItem512;

typedef struct Av1S6VtItem1408 {
    u8 pad[416];
    const u8 *vptr;
    u8 pad2[1408 - 420];
} Av1S6VtItem1408;

typedef struct Av1S6VtObj432_1408 {
    u8 pad[432];
    Av1S6VtItem1408 items[4];
} Av1S6VtObj432_1408;

typedef struct Av1S6VtItem512V {
    u8 pad[416];
    const u8 *vptr;
    u8 pad2[512 - 420];
} Av1S6VtItem512V;

/* Tak 1 (SLUS-20519) Sprint 6 Vtable & 3+-Call Methods (-G0 -mno-split-addresses). */

extern f32 av1_s6vt_001afe88_fp(u8* p0);
extern f32 av1_s6vt_001afee0_fp(u8* p0);
extern f32 av1_s6vt_001afef0_fp(u8* p0);
extern f32 av1_s6vt_0027b490_fpp(u8* p0, u8* p1);
extern f32 av1_s6vt_002be0f8_fpi(u8* p0, s32 p1);
extern f32 av1_s6vt_002be0f8_fv(void);
extern s32 av1_s6vt_00152438_iv(void);
extern s32 av1_s6vt_001578a0_iv(void);
extern s32 av1_s6vt_001c3670_ipi(u8* p0, s32 p1);
extern s32 av1_s6vt_0024d900_ipi(u8* p0, s32 p1);
extern s32 av1_s6vt_002be098_ipi(u8* p0, s32 p1);
extern s32 av1_s6vt_002d7dc8_ip(u8* p0);
extern s32 av1_s6vt_002d8500_ip(u8* p0);
extern s32 av1_s6vt_002effd8_iv(void);
extern u32 av1_s6vt_002be098_r0(void);
extern u8 * av1_s6vt_00151700_rp(u8* p0);
extern u8 * av1_s6vt_001c0c48_rpi(u8* p0, s32 p1);
extern u8 * av1_s6vt_001d8468_rv(void);
extern u8 * av1_s6vt_0021d158_ri(s32 p0);
extern u8 * av1_s6vt_00226b80_rpi(u8* p0, s32 p1);
extern u8 * av1_s6vt_0028c110_riii(s32 p0, s32 p1, s32 p2);
extern u8 * av1_s6vt_0029c5e0_rippf(s32 p0, u8* p1, u8* p2, f32 p3);
extern u8 * av1_s6vt_002ae140_ri(s32 p0);
extern u8 * av1_s6vt_002b17b0_rv(void);
extern u8 * av1_s6vt_002b2d18_ri(s32 p0);
extern u8 * av1_s6vt_002b2d60_ri(s32 p0);
extern u8 * av1_s6vt_002be098_rpi(u8* p0, s32 p1);
extern u8 * av1_s6vt_002be098_rv(void);
extern u8 * av1_s6vt_002be0f8_rv(void);
extern u8 * av1_s6vt_002c1660_rp(u8* p0);
extern u8 * av1_s6vt_002d5928_rpp(u8* p0, u8* p1);
extern u8 * av1_s6vt_002dcde0_rpi(u8* p0, s32 p1);
extern u8 *av1_s6vt_003369b0_p3(u8 *a0, s32 a1, s32 a2);
extern u8 *av1_s6vt_g_0042820c_gptr;
extern u8 *av1_s6vt_g_0042a8fc_gptr;
extern u8 *av1_s6vt_g_0042cca4_gptr;
extern u8 av1_s6vt_g_00440c20_gaddr[16];
extern void av1_s6vt_0010fd70_v1(u8 *a0);
extern void av1_s6vt_0010fd98_v1(u8 *a0);
extern void av1_s6vt_0010fdc0_v1(u8 *a0);
extern void av1_s6vt_0010fdc8_v1(u8 *a0);
extern void av1_s6vt_0011d750_vpiii(u8* p0, s32 p1, s32 p2, s32 p3);
extern void av1_s6vt_00123158_vp(u8* p0);
extern void av1_s6vt_00123188_vp(u8* p0);
extern void av1_s6vt_001515b0_vpp(u8* p0, u8* p1);
extern void av1_s6vt_00152440_vp(u8* p0);
extern void av1_s6vt_001578a8_vp(u8* p0);
extern void av1_s6vt_0018fa18_vp(u8* p0);
extern void av1_s6vt_0018fff0_vpf(u8* p0, f32 p1);
extern void av1_s6vt_001a3b20_vp(u8* p0);
extern void av1_s6vt_001ae258_vpi(u8* p0, u32 p1);
extern void av1_s6vt_001b9458_vpp(u8* p0, u8* p1);
extern void av1_s6vt_001b97d0_vp(u8* p0);
extern void av1_s6vt_001ba828_vpi(u8* p0, s32 p1);
extern void av1_s6vt_001be308_vpi(u8* p0, s32 p1);
extern void av1_s6vt_001c44f0_vppii(u8* p0, u8* p1, s32 p2, s32 p3);
extern void av1_s6vt_001c4f00_vpiii(u8* p0, s32 p1, s32 p2, s32 p3);
extern void av1_s6vt_001d8468_vp(u8* p0);
extern void av1_s6vt_001e41e8_vp(u8* p0);
extern void av1_s6vt_001e4218_vp(u8* p0);
extern void av1_s6vt_001e5fb0_vp(u8* p0);
extern void av1_s6vt_001e71c8_vp(u8* p0);
extern void av1_s6vt_001f4060_vpp(u8* p0, u8* p1);
extern void av1_s6vt_001f40b0_vpp(u8* p0, u8* p1);
extern void av1_s6vt_00206b30_vp(u8* p0);
extern void av1_s6vt_0021d098_vp(u8* p0);
extern void av1_s6vt_0021d2b8_vp(u8* p0);
extern void av1_s6vt_00220078_vv(void);
extern void av1_s6vt_0024d928_vpii(u8* p0, s32 p1, s32 p2);
extern void av1_s6vt_00252698_vp(u8* p0);
extern void av1_s6vt_00253358_vv(void);
extern void av1_s6vt_0025cc00_vii(s32 p0, s32 p1);
extern void av1_s6vt_0025cc40_vii(s32 p0, s32 p1);
extern void av1_s6vt_0025cc80_vii(s32 p0, s32 p1);
extern void av1_s6vt_00285580_vi(s32 p0);
extern void av1_s6vt_00288380_vif(s32 p0, f32 p1);
extern void av1_s6vt_002883d0_vif(s32 p0, f32 p1);
extern void av1_s6vt_002889b0_vi(s32 p0);
extern void av1_s6vt_00288bb0_vpi(u8* p0, s32 p1);
extern void av1_s6vt_0028d940_vpi(u8* p0, s32 p1);
extern void av1_s6vt_0028fe30_vpp(u8* p0, u8* p1);
extern void av1_s6vt_00298b58_viii(s32 p0, s32 p1, s32 p2);
extern void av1_s6vt_0029b6b8_vpi(u8* p0, s32 p1);
extern void av1_s6vt_0029b770_vv(void);
extern void av1_s6vt_0029d270_vv(void);
extern void av1_s6vt_0029e928_vv(void);
extern void av1_s6vt_002a33a8_vv(void);
extern void av1_s6vt_002ae948_vii(s32 p0, s32 p1);
extern void av1_s6vt_002b4f50_vv(void);
extern void av1_s6vt_002bdf98_vpii(u8* p0, s32 p1, s32 p2);
extern void av1_s6vt_002bdf98_vpip(u8* p0, s32 p1, u8* p2);
extern void av1_s6vt_002bdfe0_vf(f32 p0);
extern void av1_s6vt_002bdfe0_vpif(u8* p0, s32 p1, f32 p2);
extern void av1_s6vt_002bfd60_vp(u8* p0);
extern void av1_s6vt_002c10e0_vp(u8* p0);
extern void av1_s6vt_002d5f10_vp(u8* p0);
extern void av1_s6vt_002d7de8_vp(u8* p0);
extern void av1_s6vt_002dc8b8_vpf(u8* p0, f32 p1);
extern void av1_s6vt_002dccf0_vpiiip(u8* p0, s32 p1, s32 p2, s32 p3, u8* p4);
extern void av1_s6vt_002ddf70_vpii(u8* p0, s32 p1, s32 p2);
extern void av1_s6vt_002de4f8_vppi(u8* p0, u8* p1, s32 p2);
extern void av1_s6vt_002de840_vpp(u8* p0, u8* p1);
extern void av1_s6vt_002df018_vp(u8* p0);
extern void av1_s6vt_002e5678_vp(u8* p0);
extern void av1_s6vt_002e65a8_vp(u8* p0);
extern void av1_s6vt_002effe0_vp(u8* p0);
extern void av1_s6vt_0030d438_vpii(u8* p0, s32 p1, s32 p2);
extern void av1_s6vt_00323fa8_vpp(u8* p0, u8* p1);
extern void av1_s6vt_00327f48_vv(void);
extern void av1_s6vt_00328098_vpf(u8* p0, f32 p1);
extern void av1_s6vt_003281e8_vpf(u8* p0, f32 p1);
extern void av1_s6vt_0032d7e0_vv(void);
extern void av1_s6vt_0032f1c0_vpii(u8* p0, s32 p1, s32 p2);
extern void av1_s6vt_003395c0_vpi(u8* p0, s32 p1);
extern void av1_s6vt_0033f4a0_vpi(u8* p0, s32 p1);
extern void av1_s6vt_0033fcd8_vp(u8* p0);
extern void av1_s6vt_0033fda0_vp(u8 *a0);
extern void av1_s6vt_00341d70_vp(u8 *p0);
extern void av1_s6vt_00343ab0_vpi(u8* p0, s32 p1);
extern void av1_s6vt_00345770_vp(u8* p0);
extern void av1_s6vt_003457c8_vpf(u8* p0, f32 p1);
extern void av1_s6vt_00345810_vpf(u8* p0, f32 p1);
extern void av1_s6vt_00345c80_vp(u8* p0);
extern void av1_s6vt_00352f00_vp(u8* p0);
extern void av1_s6vt_00353b70_vp(u8* p0);
extern void av1_s6vt_00353bc0_vp(u8* p0);
extern void av1_s6vt_00353bf0_vp(u8* p0);

s32 av1_vt_00105fb8(u8 *a0) { const u8 *vt = AV1_RD_CPTR(a0, 0); return AV1_VCALL(vt, 124, Av1S6VtRet0Fn)(a0 + AV1_RD_S16(vt, 120)); }
s32 av1_vt_0010f608(void) { u8 *g = av1_s6vt_g_0042a8fc_gptr; const u8 *vt = AV1_RD_CPTR(g, 0); return AV1_VCALL(vt, 44, Av1S6VtRet1Fn)(g + AV1_RD_S16(vt, 40), 0); }
void av1_vt_0010fd48(u8 *a0) { const u8 *vt = AV1_RD_CPTR(a0, 416); AV1_VCALL(vt, 812, Av1S6VtVoid0Fn)(a0 + AV1_RD_S16(vt, 808)); }
void av1_vt_0010fd70(u8 *a0) { const u8 *vt = AV1_RD_CPTR(a0, 416); AV1_VCALL(vt, 884, Av1S6VtVoid0Fn)(a0 + AV1_RD_S16(vt, 880)); }
void av1_vt_0010fd98(u8 *a0) { const u8 *vt = AV1_RD_CPTR(a0, 416); AV1_VCALL(vt, 876, Av1S6VtVoid0Fn)(a0 + AV1_RD_S16(vt, 872)); }
s32 av1_vt_0010ffc0(u8 *a0) { u8 *sub = AV1_RD_PTR(a0, 436); if (sub != NULL) { const u8 *vt = AV1_RD_CPTR(sub, 416); return AV1_VCALL(vt, 820, Av1S6VtRet0Fn)(sub + AV1_RD_S16(vt, 816)); } return 0; }
void av1_vt_00110050(u8 *a0) { av1_s6vt_00341d70_vp(a0); if (a0[432] != 0U) { const u8 *vt = AV1_RD_CPTR(a0, 416); AV1_VCALL(vt, 948, Av1S6VtVoid0Fn)(a0 + AV1_RD_S16(vt, 944)); } }
void av1_vt_00110478(u8 *a0) {
    av1_s6vt_00345c80_vp(a0);
    av1_s6vt_0033fcd8_vp((a0 + 16));
    av1_s6vt_0033fcd8_vp((a0 + 464));
}
void av1_vt_001104b0(u8 *a0) { const u8 *vt; av1_s6vt_0010fd70_v1(a0 + 16); vt = AV1_RD_CPTR(a0, 8); AV1_VCALL(vt, 276, Av1S6VtVoid0Fn)(a0 + AV1_RD_S16(vt, 272)); }
void av1_vt_001104f0(u8 *a0) { const u8 *vt; av1_s6vt_0010fd98_v1(a0 + 16); vt = AV1_RD_CPTR(a0, 8); AV1_VCALL(vt, 276, Av1S6VtVoid0Fn)(a0 + AV1_RD_S16(vt, 272)); }
void av1_vt_00110570(u8 *a0) { const u8 *vt; av1_s6vt_0010fdc8_v1(a0 + 16); vt = AV1_RD_CPTR(a0, 8); AV1_VCALL(vt, 276, Av1S6VtVoid0Fn)(a0 + AV1_RD_S16(vt, 272)); }
void av1_vt_001105b0(u8 *a0) { const u8 *vt; av1_s6vt_0010fdc0_v1(a0 + 16); vt = AV1_RD_CPTR(a0, 8); AV1_VCALL(vt, 276, Av1S6VtVoid0Fn)(a0 + AV1_RD_S16(vt, 272)); }
void av1_vt_001120b8(u8 *a0, s32 a1) { const u8 *vt = AV1_RD_CPTR(a0, 8); AV1_VCALL(vt, 340, Av1S6VtVoid1Fn)(a0 + AV1_RD_S16(vt, 336), a1); }
void av1_vt_00115478(u8 *a0) { const u8 *vt = AV1_RD_CPTR(a0, 416); AV1_VCALL(vt, 1116, Av1S6VtVoid0Fn)(a0 + AV1_RD_S16(vt, 1112)); }
void av1_vt_001156d0(u8 *a0) { const u8 *vt = AV1_RD_CPTR(a0, 416); AV1_VCALL(vt, 828, Av1S6VtVoid0Fn)(a0 + AV1_RD_S16(vt, 824)); }
void av1_vt_001226e8(u8 *a0, s32 a1) {
    u8 * r1;
    (void)a0;
    r1 = av1_s6vt_0028c110_riii(a1, 0, 0);
    av1_s6vt_0028d940_vpi(r1, 1);
    av1_s6vt_00298b58_viii(a1, 0, 0);
}
void av1_vt_001228b8(u8 *a0) {
    av1_s6vt_00123158_vp((a0 + 208));
    av1_s6vt_00123158_vp((a0 + 220));
    av1_s6vt_00123188_vp(a0);
}
s32 av1_vt_00125d88(void) {
    u8 * r1;
    u8 * r2;
    u8 * r3;
    u8 * r4;
    u8 * r5;
    u8 * r6;
    (void)r1;
    (void)r2;
    (void)r3;
    (void)r4;
    (void)r5;
    r1 = av1_s6vt_002b2d18_ri(1);
    r2 = av1_s6vt_002b2d60_ri(0);
    r3 = av1_s6vt_002b17b0_rv();
    r4 = av1_s6vt_002b2d60_ri(1);
    r5 = av1_s6vt_002b2d18_ri(0);
    r6 = av1_s6vt_002ae140_ri(0);
    av1_s6vt_00252698_vp((r6 + 16));
    return 1;
}
void av1_vt_001274e0(u8 *a0, s32 a1, s32 a2) { const u8 *vt = AV1_RD_CPTR(&a1[(Av1S6VtItem512 *)(a0 + 23232)], 416); AV1_VCALL(vt, 812, Av1S6VtVoid1Fn)((u8 *)&a1[(Av1S6VtItem512 *)(a0 + 23232)] + AV1_RD_S16(vt, 808), a2); }
void av1_vt_00127520(u8 *a0) { if (a0[27332] == 0U) { const u8 *vt = AV1_RD_CPTR(a0, 416); AV1_VCALL(vt, 828, Av1S6VtVoid1Fn)(a0 + AV1_RD_S16(vt, 824), 1); } else { const u8 *vt = AV1_RD_CPTR(a0, 416); AV1_VCALL(vt, 828, Av1S6VtVoid1Fn)(a0 + AV1_RD_S16(vt, 824), 0); } }
void av1_vt_001276e8(u8 *a0) { if (a0[27333] == 0U) { const u8 *vt = AV1_RD_CPTR(a0, 416); AV1_VCALL(vt, 844, Av1S6VtVoid1Fn)(a0 + AV1_RD_S16(vt, 840), 1); } else { const u8 *vt = AV1_RD_CPTR(a0, 416); AV1_VCALL(vt, 844, Av1S6VtVoid1Fn)(a0 + AV1_RD_S16(vt, 840), 0); } }
void av1_vt_00127778(u8 *a0) { if (a0[27334] == 0U) { const u8 *vt = AV1_RD_CPTR(a0, 416); AV1_VCALL(vt, 860, Av1S6VtVoid1Fn)(a0 + AV1_RD_S16(vt, 856), 1); } else { const u8 *vt = AV1_RD_CPTR(a0, 416); AV1_VCALL(vt, 860, Av1S6VtVoid1Fn)(a0 + AV1_RD_S16(vt, 856), 0); } }
void av1_vt_0012ac70(void *a0, u8 *a1) { if (a1 != NULL) { const u8 *vt = AV1_RD_CPTR(a1, 416); AV1_VCALL(vt, 996, Av1S6VtVoid1PtrFn)(a1 + AV1_RD_S16(vt, 992), a0); } }
void av1_vt_0012e5b8(u8 *a0) { const u8 *vt = AV1_RD_CPTR(a0, 416); AV1_VCALL(vt, 828, Av1S6VtVoid0Fn)(a0 + AV1_RD_S16(vt, 824)); }
void av1_vt_00130cf0(u8 *a0, s32 a1, s32 a2) { const u8 *vt = AV1_RD_CPTR(&a1[(Av1S6VtItem512 *)(a0 + 448)], 416); AV1_VCALL(vt, 812, Av1S6VtVoid1Fn)((u8 *)&a1[(Av1S6VtItem512 *)(a0 + 448)] + AV1_RD_S16(vt, 808), a2); }
s32 av1_vt_00130d30(u8 *a0, s32 a1) { const u8 *vt = AV1_RD_CPTR(&a1[(Av1S6VtItem512 *)(a0 + 448)], 416); return AV1_VCALL(vt, 260, Av1S6VtRet0Fn)((u8 *)&a1[(Av1S6VtItem512 *)(a0 + 448)] + AV1_RD_S16(vt, 256)); }
void av1_vt_0014f920(u8 *a0, u8 *a1) { (void)a0; if (a1 != NULL) { const u8 *vt = AV1_RD_CPTR(a1, 84); AV1_VCALL(vt, 12, Av1S6VtVoid1Fn)(a1 + AV1_RD_S16(vt, 8), 2); av1_s6vt_0021d098_vp(a1); } }
void av1_vt_00152480(u8 *a0, s32 a1, s32 a2) {
    s32 r1;
    r1 = av1_s6vt_00152438_iv();
    av1_s6vt_0030d438_vpii(a0, (a1 + r1), a2);
    av1_s6vt_00152440_vp(a0);
}
void av1_vt_001578e8(u8 *a0, s32 a1, s32 a2) {
    s32 r1;
    r1 = av1_s6vt_001578a0_iv();
    av1_s6vt_0032f1c0_vpii(a0, (a1 + r1), a2);
    av1_s6vt_001578a8_vp(a0);
}
void av1_vt_0015f490(u8 *a0, s32 a1) {
    u8 * r1;
    u8 * r2;
    (void)r1;
    r1 = av1_s6vt_002be098_rv();
    r2 = av1_s6vt_002be098_rpi(a0, a1);
    av1_s6vt_002bdf98_vpii(a0, a1, (s32)AV1_RD_S16(AV1_RD_PTR(AV1_RD_PTR(r2, 164), 240), 10));
}
void av1_vt_0015f7c8(u8 *a0, s32 a1) {
    u8 * r1;
    u8 * r2;
    r1 = av1_s6vt_002be098_rv();
    r2 = av1_s6vt_00151700_rp((r1 + 16016));
    av1_s6vt_002bdf98_vpip(a0, a1, r2);
}
void av1_vt_0015ffc0(u8 *a0, s32 a1) {
    u8 * r1;
    u8 * r2;
    r1 = av1_s6vt_002be098_rv();
    r2 = av1_s6vt_002be098_rpi(a0, a1);
    av1_s6vt_001515b0_vpp((r2 + 16016), r1);
}
void av1_vt_001679e0(u8 *a0) { u8 *sub = AV1_RD_PTR(a0, 200); if (AV1_RD_S32(sub, 484) == 1) { const u8 *vt = AV1_RD_CPTR(sub, 48); AV1_VCALL(vt, 396, Av1S6VtVoid1Fn)(sub + AV1_RD_S16(vt, 392), 0); } }
void av1_vt_0016b848(void) {
    u8 * r1;
    r1 = av1_s6vt_002be098_rv();
    if (r1 != NULL) {
        av1_s6vt_0018fa18_vp(r1);
        av1_s6vt_002dc8b8_vpf(r1, 0.0f);
    }
}
void av1_vt_0016b908(u8 *a0, s32 a1) {
    u8 * r1;
    f32 rf2;
    r1 = av1_s6vt_002be098_rv();
    rf2 = av1_s6vt_002be0f8_fpi(a0, a1);
    if (r1 != NULL) {
        av1_s6vt_0018fff0_vpf(r1, rf2);
    }
}
void av1_vt_0016c128(u8 *a0, s32 a1) {
    f32 rf1;
    s32 r2;
    rf1 = av1_s6vt_002be0f8_fv();
    r2 = av1_s6vt_002be098_ipi(a0, a1);
    if (r2 != 0) {
        av1_s6vt_002883d0_vif(r2, rf1);
    }
}
void av1_vt_0016c180(u8 *a0, s32 a1) {
    f32 rf1;
    s32 r2;
    rf1 = av1_s6vt_002be0f8_fv();
    r2 = av1_s6vt_002be098_ipi(a0, a1);
    if (r2 != 0) {
        av1_s6vt_00288380_vif(r2, rf1);
    }
}
void av1_vt_0016c9a0(u8 *a0, s32 a1) {
    u8 * r1;
    f32 rf2;
    r1 = av1_s6vt_00226b80_rpi((av1_s6vt_g_0042820c_gptr + 116), 10);
    rf2 = av1_s6vt_001afe88_fp(r1);
    av1_s6vt_002bdfe0_vpif(a0, a1, rf2);
}
void av1_vt_0016ca48(u8 *a0, s32 a1) {
    u8 * r1;
    f32 rf2;
    r1 = av1_s6vt_00226b80_rpi((av1_s6vt_g_0042820c_gptr + 116), 10);
    rf2 = av1_s6vt_001afee0_fp(r1);
    av1_s6vt_002bdfe0_vpif(a0, a1, rf2);
}
void av1_vt_0016cb00(u8 *a0, s32 a1) {
    u8 * r1;
    f32 rf2;
    r1 = av1_s6vt_00226b80_rpi((av1_s6vt_g_0042820c_gptr + 116), 10);
    rf2 = av1_s6vt_001afef0_fp(r1);
    av1_s6vt_002bdfe0_vpif(a0, a1, rf2);
}
void av1_vt_0016daa8(u8 *a0, s32 a1) {
    u8 * r1;
    u8 * r2;
    r1 = av1_s6vt_002be098_rv();
    r2 = av1_s6vt_002be098_rpi(a0, a1);
    av1_s6vt_001c44f0_vppii(AV1_RD_PTR(r2, 15944), r1, 0, 1);
}
void av1_vt_0016dd90(u8 *a0, s32 a1) {
    u8 * r1;
    s32 r2;
    r1 = av1_s6vt_002be098_rv();
    r2 = av1_s6vt_002be098_ipi(a0, a1);
    av1_s6vt_001ba828_vpi(r1, (r2 != 0));
}
void av1_vt_0016ea20(u8 *a0, s32 a1) {
    u8 * r1;
    f32 rf2;
    r1 = av1_s6vt_002be098_rv();
    rf2 = av1_s6vt_0027b490_fpp(av1_s6vt_g_0042cca4_gptr, r1);
    av1_s6vt_002bdfe0_vpif(a0, a1, rf2);
}
void av1_vt_0016ed60(void) {
    u8 * r1;
    r1 = av1_s6vt_002be098_rv();
    av1_s6vt_0028fe30_vpp(av1_s6vt_g_00440c20_gaddr, r1);
    if (r1 != NULL) {
        av1_s6vt_0021d2b8_vp(r1);
    }
}
void av1_vt_00170518(u8 *a0, s32 a1) {
    u8 * r1;
    u8 * r2;
    (void)r1;
    r1 = av1_s6vt_002be0f8_rv();
    r2 = av1_s6vt_002be098_rpi(a0, a1);
    av1_s6vt_002bdfe0_vpif(a0, a1, AV1_RD_F32(r2, 0));
}
void av1_vt_0017fdb8(u8 *a0, s32 a1) {
    u8 * r1;
    s32 r2;
    r1 = av1_s6vt_002be098_rv();
    r2 = av1_s6vt_002be098_ipi(a0, a1);
    av1_s6vt_0011d750_vpiii(r1, ((u32)r2 & 0xffffU), 3, 0);
}
void av1_vt_00180200(u8 *a0, s32 a1) {
    u8 * r1;
    s32 r2;
    r1 = av1_s6vt_002be098_rv();
    r2 = av1_s6vt_002be098_ipi(a0, a1);
    av1_s6vt_001be308_vpi(r1, (r2 != 0));
}
void av1_vt_0019b678(u8 *a0, s32 a1) { const u8 *vt = AV1_RD_CPTR(a0, 48); AV1_VCALL(vt, 388, Av1S6VtVoid1Int1FltFn)(a0 + AV1_RD_S16(vt, 384), a1, AV1_RD_F32(AV1_RD_PTR(a0, 1184), 4)); }
void av1_vt_001a4030(u8 *a0) {
    if (((u32)(u32)a0[1424] & 0x1U) != 0) {
        av1_s6vt_0032d7e0_vv();
        av1_s6vt_002bfd60_vp(AV1_RD_PTR(AV1_RD_PTR(a0, 164), 12));
        av1_s6vt_001a3b20_vp(a0);
    }
}
void av1_vt_001baf80(u8 *a0) { s32 idx = AV1_RD_S32(a0, 812); u8 *sub = AV1_RD_PTR(a0 + (idx << 2), 1068); const u8 *vt = AV1_RD_CPTR(sub, 4); AV1_VCALL(vt, 44, Av1S6VtVoid0Fn)(sub + AV1_RD_S16(vt, 40)); }
void av1_vt_001bafb8(u8 *a0) { s32 idx = AV1_RD_S32(a0, 812); u8 *sub = AV1_RD_PTR(a0 + (idx << 2), 1068); const u8 *vt = AV1_RD_CPTR(sub, 4); AV1_VCALL(vt, 52, Av1S6VtVoid0Fn)(sub + AV1_RD_S16(vt, 48)); }
void av1_vt_001bba98(u8 *a0) { u8 *sub = AV1_RD_PTR(a0, 1064); const u8 *vt = AV1_RD_CPTR(sub, 4); AV1_VCALL(vt, 92, Av1S6VtVoid0Fn)(sub + AV1_RD_S16(vt, 88)); }
void av1_vt_001bc638(u8 *a0) { u8 *sub = AV1_RD_PTR(a0, 1064); const u8 *vt = AV1_RD_CPTR(sub, 4); AV1_VCALL(vt, 108, Av1S6VtVoid0Fn)(sub + AV1_RD_S16(vt, 104)); }
s32 av1_vt_001bd1b8(u8 *a0, s32 a1, s32 a2, s32 a3, s32 a4) { u8 *sub = AV1_RD_PTR(a0, 1064); const u8 *vt = AV1_RD_CPTR(sub, 4); return AV1_VCALL(vt, 132, Av1S6VtRet4Fn)(sub + AV1_RD_S16(vt, 128), a1, a2, a3, a4); }
void av1_vt_001bdd60(u8 *a0, s32 a1) { u8 *sub = AV1_RD_PTR(a0, 1064); const u8 *vt = AV1_RD_CPTR(sub, 4); AV1_VCALL(vt, 172, Av1S6VtVoid1Fn)(sub + AV1_RD_S16(vt, 168), a1); }
s32 av1_vt_001be0d0(u8 *a0) { u8 *sub = AV1_RD_PTR(a0, 1064); const u8 *vt = AV1_RD_CPTR(sub, 4); return AV1_VCALL(vt, 164, Av1S6VtRet0Fn)(sub + AV1_RD_S16(vt, 160)); }
s32 av1_vt_001c61e0(u8 *a0, s32 a1) { u8 *sub = AV1_RD_PTR(a0, 24); const u8 *vt = AV1_RD_CPTR(sub, 4); return AV1_VCALL(vt, 12, Av1S6VtRet1Fn)(sub + AV1_RD_S16(vt, 8), a1); }
void av1_vt_001d3188(u8 *a0) { u8 *sub = AV1_RD_PTR(a0, 5000); const u8 *vt = AV1_RD_CPTR(sub, 4); AV1_VCALL(vt, 36, Av1S6VtVoid0Fn)(sub + AV1_RD_S16(vt, 32)); }
void av1_vt_001d31b8(u8 *a0) { u8 *sub = AV1_RD_PTR(a0, 5000); const u8 *vt = AV1_RD_CPTR(sub, 4); AV1_VCALL(vt, 44, Av1S6VtVoid0Fn)(sub + AV1_RD_S16(vt, 40)); }
void av1_vt_001d79a0(u8 *a0) {
    av1_s6vt_001b97d0_vp(AV1_RD_PTR(a0, 0));
    av1_s6vt_002de4f8_vppi(AV1_RD_PTR(a0, 0), AV1_RD_PTR(AV1_RD_PTR(a0, 0), 164), 0);
    av1_s6vt_001c4f00_vpiii(AV1_RD_PTR(AV1_RD_PTR(a0, 0), 15944), 0, 0, 0);
    av1_s6vt_001d8468_vp(a0);
}
void av1_vt_001d8408(u8 *a0, s32 a1, s32 a2) {
    u8 * r1;
    u8 * r2;
    u8 * r3;
    (void)r1;
    r1 = av1_s6vt_001d8468_rv();
    r2 = av1_s6vt_002dcde0_rpi(AV1_RD_PTR(a0, 0), a2);
    r3 = av1_s6vt_0029c5e0_rippf(a1, AV1_RD_PTR(a0, 0), r2, 0.0f);
    AV1_WR_PTR(a0, 252, r3);
}
void av1_vt_001d9630(u8 *a0) {
    u8 * r1;
    u8 * r2;
    (void)r1;
    r1 = av1_s6vt_001c0c48_rpi(AV1_RD_PTR(a0, 0), -1);
    r2 = av1_s6vt_00226b80_rpi((av1_s6vt_g_0042820c_gptr + 116), 10);
    av1_s6vt_001ae258_vpi(r2, 0x5000000);
}
s32 av1_vt_001dd7a8(u8 *a0) { s32 out; const u8 *vt0 = AV1_RD_CPTR(a0, 0); u8 *sub = AV1_RD_PTR(vt0, 1052); const u8 *vt = AV1_RD_CPTR(sub, 4); AV1_VCALL(vt, 20, Av1S6VtVoid1PtrFn)(sub + AV1_RD_S16(vt, 16), &out); return out; }
void av1_vt_001e1660(u8 *a0) { const u8 *vt0 = AV1_RD_CPTR(a0, 0); u8 *sub = AV1_RD_PTR(vt0, 1036); const u8 *vt = AV1_RD_CPTR(sub, 4); AV1_VCALL(vt, 12, Av1S6VtVoid1PtrFn)(sub + AV1_RD_S16(vt, 8), a0 + 896); }
void av1_vt_001e4258(u8 *a0) {
    s32 r1;
    r1 = av1_s6vt_001c3670_ipi(AV1_RD_PTR(AV1_RD_PTR(a0, 0), 15944), 1);
    if (r1 != 0) {
        av1_s6vt_001e41e8_vp(a0);
        av1_s6vt_001e4218_vp(a0);
    }
}
void av1_vt_001e42a0(u8 *a0) {
    s32 r1;
    r1 = av1_s6vt_001c3670_ipi(AV1_RD_PTR(AV1_RD_PTR(a0, 0), 15944), -1);
    if (r1 != 0) {
        av1_s6vt_001e41e8_vp(a0);
        av1_s6vt_001e4218_vp(a0);
    }
}
s32 av1_vt_001f1be0(u8 *a0) { u8 *sub = AV1_RD_PTR(a0, 788); const u8 *vt = AV1_RD_CPTR(sub, 4); return AV1_VCALL(vt, 204, Av1S6VtRet0Fn)(sub + AV1_RD_S16(vt, 200)); }
s32 av1_vt_001f1c10(u8 *a0, s32 a1, s32 a2) { u8 *sub = AV1_RD_PTR(a0, 788); const u8 *vt = AV1_RD_CPTR(sub, 4); return AV1_VCALL(vt, 212, Av1S6VtRet2Fn)(sub + AV1_RD_S16(vt, 208), a1, a2); }
void av1_vt_001f2120(u8 *a0) {
    av1_s6vt_001b9458_vpp(AV1_RD_PTR(a0, 0), (a0 + 8));
    av1_s6vt_001f4060_vpp((AV1_RD_PTR(a0, 156) + 232), (AV1_RD_PTR(a0, 156) + 240));
    av1_s6vt_001f40b0_vpp((AV1_RD_PTR(a0, 156) + 232), (AV1_RD_PTR(a0, 156) + 672));
}
s32 av1_vt_001f2270(u8 *a0) { s32 out; const u8 *vt0 = AV1_RD_CPTR(a0, 0); u8 *sub = AV1_RD_PTR(vt0, 1052); const u8 *vt = AV1_RD_CPTR(sub, 4); AV1_VCALL(vt, 20, Av1S6VtVoid1PtrFn)(sub + AV1_RD_S16(vt, 16), &out); return out; }
void av1_vt_002069c0(u8 *a0) {
    av1_s6vt_001e5fb0_vp(AV1_RD_PTR(a0, 156));
    av1_s6vt_001e71c8_vp(AV1_RD_PTR(a0, 156));
    av1_s6vt_00206b30_vp(a0);
}
s32 av1_vt_0020e4e0(u8 *a0) { const u8 *vt = AV1_RD_CPTR(a0, 496); u8 *sub = a0 + 496; return AV1_VCALL(vt, 124, Av1S6VtRet0Fn)(sub + AV1_RD_S16(vt, 120)); }
void av1_vt_002104b0(u8 *a0, s32 a1) { u8 *obj = AV1_RD_PTR(a0, 4); if (obj != NULL && AV1_RD_S16(a0, 10) != 0) { AV1_VCALL(a0, 12, Av1S6VtVoid1Fn)(obj + AV1_RD_S16(a0, 8), a1); } }
void av1_vt_00212450(u8 *a0, s32 a1) { u8 *obj = AV1_RD_PTR(a0, 4); if (obj != NULL && AV1_RD_S16(a0, 10) != 0) { AV1_VCALL(a0, 12, Av1S6VtVoid1Fn)(obj + AV1_RD_S16(a0, 8), a1); } }
s32 av1_vt_00214ca8(u8 *a0) { const u8 *vt = AV1_RD_CPTR(a0, 0); u8 *res = AV1_VCALL(vt, 4, Av1S6VtPtrRet0Fn)(a0); return AV1_RD_S32(res, 0); }
void av1_vt_0022a158(u8 *a0, s32 a1) { u8 *sub = AV1_RD_PTR(a0, 16); if (sub != NULL) { const u8 *vt = AV1_RD_CPTR(sub, 12); AV1_VCALL(vt, 20, Av1S6VtVoid1Fn)(sub + AV1_RD_S16(vt, 16), a1); } }
s32 av1_vt_0022a190(u8 *a0) { u8 *sub = AV1_RD_PTR(a0, 16); if (sub == NULL) { return 0; } else { const u8 *vt = AV1_RD_CPTR(sub, 12); return AV1_VCALL(vt, 44, Av1S6VtRet0Fn)(sub + AV1_RD_S16(vt, 40)); } }
void av1_vt_0022bf78(u8 *a0, s32 a1) { u8 *sub = AV1_RD_PTR(a0, 0); if (sub != NULL) { const u8 *vt = AV1_RD_CPTR(sub, 4); (void)AV1_VCALL(vt, 20, Av1S6VtRet1Fn)(sub + AV1_RD_S16(vt, 16), a1); } }
void av1_vt_0025d168(u8 *a0, s32 a1, s32 a2) {
    s32 r1;
    (void)a2;
    r1 = av1_s6vt_0024d900_ipi(a0, 1);
    av1_s6vt_0025cc00_vii(((u32)r1 & 0xffffU), a1);
    av1_s6vt_0024d928_vpii(a0, 3, a1);
}
void av1_vt_0025d1b8(u8 *a0, s32 a1, s32 a2) {
    s32 r1;
    (void)a2;
    r1 = av1_s6vt_0024d900_ipi(a0, 1);
    av1_s6vt_0025cc40_vii(((u32)r1 & 0xffffU), a1);
    av1_s6vt_0024d928_vpii(a0, 4, a1);
}
void av1_vt_0025d208(u8 *a0, s32 a1, s32 a2) {
    s32 r1;
    (void)a2;
    r1 = av1_s6vt_0024d900_ipi(a0, 1);
    av1_s6vt_0025cc80_vii(((u32)r1 & 0xffffU), a1);
    av1_s6vt_0024d928_vpii(a0, 5, a1);
}
void av1_vt_00272c00(u8 *a0, s32 a1) { u8 *node = AV1_RD_PTR(a0, 0); while (node != NULL) { const u8 *vt = AV1_RD_CPTR(node, 8); AV1_VCALL(vt, 20, Av1S6VtVoid1Fn)(node + AV1_RD_S16(vt, 16), a1); node = AV1_RD_PTR(node, 4); } }
void av1_vt_00288b60(u8 *a0) {
    av1_s6vt_00288bb0_vpi(a0, 0);
    av1_s6vt_00288bb0_vpi(a0, 1);
    av1_s6vt_00288bb0_vpi(a0, 2);
    av1_s6vt_00288bb0_vpi(a0, 3);
}
void av1_vt_0028af08(void) {
    av1_s6vt_00220078_vv();
    av1_s6vt_0029b770_vv();
    av1_s6vt_0029e928_vv();
    av1_s6vt_002b4f50_vv();
    av1_s6vt_002a33a8_vv();
    av1_s6vt_0029d270_vv();
    av1_s6vt_00253358_vv();
}
void av1_vt_00292c98(u8 *a0, s32 a1) { const u8 *vt = AV1_RD_CPTR(a0, 0); AV1_VCALL(vt, 36, Av1S6VtVoid1Fn)(a0 + AV1_RD_S16(vt, 32), a1); }
void av1_vt_00292cc0(u8 *a0, s32 a1) { const u8 *vt = AV1_RD_CPTR(a0, 0); AV1_VCALL(vt, 36, Av1S6VtVoid1Fn)(a0 + AV1_RD_S16(vt, 32), a1); }
void av1_vt_002c23d0(u8 *a0) {
    if (a0 != NULL) {
        av1_s6vt_002c10e0_vp(AV1_RD_PTR(a0, 4));
        av1_s6vt_0021d098_vp(AV1_RD_PTR(a0, 12));
        av1_s6vt_0021d098_vp(a0);
    }
}
void av1_vt_002c4d70(u8 *a0, s32 a1) {
    (void)a0;
    if (a1 != 0) {
        av1_s6vt_002ae948_vii(a1, 0);
        av1_s6vt_00285580_vi(a1);
        av1_s6vt_002889b0_vi(a1);
    }
}
void av1_vt_002c6650(u8 *a0) { u8 *node = AV1_RD_PTR(a0, 4); while (node != NULL) { const u8 *vt = AV1_RD_CPTR(node, 8); AV1_VCALL(vt, 20, Av1S6VtVoid1Fn)(node + AV1_RD_S16(vt, 16), AV1_RD_S32(a0, 0)); node = AV1_RD_PTR(node, 4); } }
void av1_vt_002c6aa8(u8 *a0) { u8 *node = AV1_RD_PTR(a0, 4); while (node != NULL) { const u8 *vt = AV1_RD_CPTR(node, 8); AV1_VCALL(vt, 44, Av1S6VtVoid0Fn)(node + AV1_RD_S16(vt, 40)); node = AV1_RD_PTR(node, 4); } }
void av1_vt_002ca3e0(void *a0, u8 *a1) { AV1_VCALL(a1, 36, Av1S6VtVoid1PtrFn)(AV1_RD_PTR(a1, 40), a0); }
s32 av1_vt_002cdd08(u8 *a0, s32 a1) { const u8 *vt = AV1_RD_CPTR(a0, 4); return AV1_VCALL(vt, 12, Av1S6VtRet1Fn)(a0 + AV1_RD_S16(vt, 8), a1); }
s32 av1_vt_002d7848(u8 *a0) {
    s32 r1;
    s32 r2;
    (void)r1;
    r1 = av1_s6vt_002d8500_ip(a0);
    r2 = av1_s6vt_002d7dc8_ip(a0);
    if (r2 != 0) {
        av1_s6vt_002d7de8_vp(a0);
        return 1;
    }
    return 0;
}
s32 av1_vt_002d91a0(u8 *a0, s32 a1, s32 a2) { const u8 *vt = AV1_RD_CPTR(a0, 8); return AV1_VCALL(vt, 36, Av1S6VtRet3Fn)(a0 + AV1_RD_S16(vt, 32), AV1_RD_S32(a0, 12), a1, a2); }
s32 av1_vt_002d92a8(u8 *a0) { const u8 *vt = AV1_RD_CPTR(a0, 8); return AV1_VCALL(vt, 60, Av1S6VtRet1Fn)(a0 + AV1_RD_S16(vt, 56), AV1_RD_S32(a0, 12)); }
s32 av1_vt_002d9398(u8 *a0) { const u8 *vt = AV1_RD_CPTR(a0, 8); return AV1_VCALL(vt, 76, Av1S6VtRet1Fn)(a0 + AV1_RD_S16(vt, 72), AV1_RD_S32(a0, 12)); }
s32 av1_vt_002d9660(u8 *a0, s32 a1, s32 a2) { const u8 *vt = AV1_RD_CPTR(a0, 8); return AV1_VCALL(vt, 92, Av1S6VtRet3Fn)(a0 + AV1_RD_S16(vt, 88), AV1_RD_S32(a0, 12), a1, a2); }
s32 av1_vt_002d99d8(u8 *a0, s32 a1, s32 a2) { const u8 *vt = AV1_RD_CPTR(a0, 8); return AV1_VCALL(vt, 108, Av1S6VtRet3Fn)(a0 + AV1_RD_S16(vt, 104), AV1_RD_S32(a0, 12), a1, a2); }
s32 av1_vt_002d9a18(u8 *a0) { const u8 *vt = AV1_RD_CPTR(a0, 8); return AV1_VCALL(vt, 124, Av1S6VtRet1Fn)(a0 + AV1_RD_S16(vt, 120), AV1_RD_S32(a0, 12)); }
void av1_vt_002db8b8(u8 *a0) { u8 *node = AV1_RD_PTR(a0, 0); while (node != NULL) { const u8 *vt = AV1_RD_CPTR(node, 64); AV1_VCALL(vt, 60, Av1S6VtVoid0Fn)(node + AV1_RD_S16(vt, 56)); node = AV1_RD_PTR(node, 400); } }
s32 av1_vt_002dee40(u8 *a0, s32 a1) { u8 *sub = AV1_RD_PTR(a0, 4); const u8 *vt = AV1_RD_CPTR(sub, 0); return AV1_VCALL(vt, 12, Av1S6VtRet1Int1PtrFn)(sub + AV1_RD_S16(vt, 8), a1, a0); }
void av1_vt_002e5678(u8 *a0) {
    av1_s6vt_002e65a8_vp(a0);
    av1_s6vt_002df018_vp((a0 + 36));
    av1_s6vt_002df018_vp((a0 + 48));
}
void av1_vt_002f0020(u8 *a0, s32 a1, s32 a2) {
    s32 r1;
    r1 = av1_s6vt_002effd8_iv();
    av1_s6vt_002ddf70_vpii(a0, (a1 + r1), a2);
    av1_s6vt_002effe0_vp(a0);
}
void av1_vt_002f18d8(u8 *a0) {
    av1_s6vt_002e5678_vp((a0 + 128));
    av1_s6vt_002df018_vp((a0 + 92));
    av1_s6vt_002df018_vp((a0 + 80));
    av1_s6vt_002df018_vp((a0 + 68));
    av1_s6vt_002df018_vp((a0 + 56));
    av1_s6vt_002df018_vp((a0 + 44));
    av1_s6vt_002df018_vp((a0 + 32));
    av1_s6vt_002df018_vp((a0 + 20));
}
s32 av1_vt_002f4958(u8 *a0, s32 a1) { u8 *sub = AV1_RD_PTR(a0, 20); u8 *arr = AV1_RD_PTR(a0, 36); const u8 *vt = AV1_RD_CPTR(sub, 4); return AV1_VCALL(vt, 12, Av1S6VtRet1Fn)(sub + AV1_RD_S16(vt, 8), AV1_RD_S32(arr, a1 * 4)); }
s32 av1_vt_002f4998(u8 *a0, s32 a1) { u8 *sub = AV1_RD_PTR(a0, 20); u8 *arr = AV1_RD_PTR(a0, 36); const u8 *vt = AV1_RD_CPTR(sub, 4); return AV1_VCALL(vt, 12, Av1S6VtRet1Fn)(sub + AV1_RD_S16(vt, 8), AV1_RD_S32(arr, a1 * 4)); }
void av1_vt_002f7ee0(u8 *a0, u8 *a1) { if (a1 != NULL) { const u8 *vt = AV1_RD_CPTR(a1, 24); AV1_VCALL(vt, 12, Av1S6VtVoid1Fn)(a1 + AV1_RD_S16(vt, 8), 2); AV1_WR_PTR(a1, 0, AV1_RD_PTR(a0, 4)); AV1_WR_PTR(a0, 4, a1); } }
void av1_vt_002f83c8(u8 *a0, u8 *a1) { if (a1 != NULL) { const u8 *vt = AV1_RD_CPTR(a1, 24); AV1_VCALL(vt, 12, Av1S6VtVoid1Fn)(a1 + AV1_RD_S16(vt, 8), 2); AV1_WR_PTR(a1, 0, AV1_RD_PTR(a0, 4)); AV1_WR_PTR(a0, 4, a1); } }
void av1_vt_002ff608(u8 *a0, s32 a1) {
    u8 * r1;
    s32 r2;
    r1 = av1_s6vt_002be098_rv();
    r2 = av1_s6vt_002be098_ipi(a0, a1);
    av1_s6vt_002dccf0_vpiiip(AV1_RD_PTR(a0, 200), ((u32)r2 & 0xffffU), 0, 0, r1);
}
void av1_vt_002ff6a8(u8 *a0, s32 a1) {
    u8 * r1;
    s32 r2;
    r1 = av1_s6vt_002be098_rv();
    r2 = av1_s6vt_002be098_ipi(a0, a1);
    av1_s6vt_002dccf0_vpiiip(AV1_RD_PTR(a0, 200), ((u32)r2 & 0xffffU), 1, 0, r1);
}
void av1_vt_002ff870(u8 *a0) { s32 r = (av1_s6vt_002be098_r0() != 0U); u8 *sub = AV1_RD_PTR(a0, 200); const u8 *vt = AV1_RD_CPTR(sub, 48); AV1_VCALL(vt, 100, Av1S6VtVoid1Fn)(sub + AV1_RD_S16(vt, 96), r); }
void av1_vt_003027a0(u8 *a0) { s32 r = (av1_s6vt_002be098_r0() != 0U); u8 *sub = AV1_RD_PTR(a0, 200); const u8 *vt = AV1_RD_CPTR(sub, 48); AV1_VCALL(vt, 300, Av1S6VtVoid1Fn)(sub + AV1_RD_S16(vt, 296), r); }
void av1_vt_00302b70(u8 *a0, s32 a1) {
    u8 * r1;
    s32 r2;
    r1 = av1_s6vt_002be098_rv();
    r2 = av1_s6vt_002be098_ipi(a0, a1);
    av1_s6vt_0029b6b8_vpi(r1, (r2 != 0));
}
void av1_vt_00308768(u8 *a0, s32 a1) {
    u8 * r1;
    r1 = av1_s6vt_002be098_rv();
    av1_s6vt_00323fa8_vpp(r1, AV1_RD_PTR(a0, 200));
    av1_s6vt_002bdf98_vpip(a0, a1, AV1_RD_PTR(r1, 1728));
}
void av1_vt_003091f0(u8 *a0, s32 a1) {
    av1_s6vt_002bdfe0_vf(AV1_RD_F32(a0, 64));
    av1_s6vt_002bdfe0_vpif(a0, a1, AV1_RD_F32(a0, 68));
    av1_s6vt_002bdfe0_vpif(a0, a1, AV1_RD_F32(a0, 72));
}
void av1_vt_00309668(u8 *a0, s32 a1) {
    u8 * r1;
    u8 * r2;
    r1 = av1_s6vt_002be098_rv();
    r2 = av1_s6vt_002c1660_rp((AV1_RD_PTR(r1, 164) + 264));
    av1_s6vt_002bdf98_vpip(a0, a1, r2);
}
void av1_vt_0030b580(u8 *a0, s32 a1) {
    u8 * r1;
    u8 * r2;
    r1 = av1_s6vt_002be098_rv();
    r2 = av1_s6vt_002be098_rpi(a0, a1);
    av1_s6vt_002de840_vpp(r2, r1);
}
void av1_vt_00322910(u8 *a0) {
    u8 * r1;
    u8 * r2;
    if (AV1_RD_PTR32(a0, 8) == NULL) {
        r1 = av1_s6vt_0021d158_ri(144);
        r2 = av1_s6vt_002d5928_rpp(r1, AV1_RD_PTR32(a0, 4));
        AV1_WR_PTR32(a0, 8, r2);
        av1_s6vt_002d5f10_vp(r2);
        AV1_WR_PTR32(a0, 4, AV1_RD_PTR32(a0, 8));
    }
}
void av1_vt_00327ef0(u8 *a0, f32 f1, f32 f2, f32 f3) {
    (void)f1;
    av1_s6vt_00327f48_vv();
    av1_s6vt_00328098_vpf(a0, f2);
    av1_s6vt_003281e8_vpf(a0, f3);
}
void av1_vt_0032f880(u8 *a0, s32 a1) { const u8 *vt = AV1_RD_CPTR(a0, 48); AV1_VCALL(vt, 380, Av1S6VtVoid1Fn)(a0 + AV1_RD_S16(vt, 376), a1); }
s32 av1_vt_0032f9a8(u8 *a0) { const u8 *vt = AV1_RD_CPTR(a0, 48); return AV1_VCALL(vt, 292, Av1S6VtRet0Fn)(a0 + AV1_RD_S16(vt, 288)); }
void av1_vt_0032fdc0(u8 *a0) { u8 *sub = AV1_RD_PTR(a0, 4); const u8 *vt = AV1_RD_CPTR(sub, 20); AV1_VCALL(vt, 68, Av1S6VtVoid1FltFn)(sub + AV1_RD_S16(vt, 64), 0.25f); }
s32 av1_vt_00334838(u8 *a0, f32 f1) { const u8 *vt = AV1_RD_CPTR(a0, 44); return AV1_VCALL(vt, 92, Av1S6VtRet1FltFn)(a0 + AV1_RD_S16(vt, 88), AV1_RD_F32(a0, 12) + f1); }
void av1_vt_00334bb8(u8 *a0, s32 a1) { const u8 *vt1 = AV1_RD_CPTR(a0, 44); const u8 *vt2; AV1_VCALL(vt1, 228, Av1S6VtVoid0Fn)(a0 + AV1_RD_S16(vt1, 224)); vt2 = AV1_RD_CPTR(a0, 44); AV1_VCALL(vt2, 212, Av1S6VtVoid1Fn)(a0 + AV1_RD_S16(vt2, 208), a1); }
void av1_vt_00334d20(u8 *a0) { const u8 *vt; AV1_WR_S32(a0, 20, 0); vt = AV1_RD_CPTR(a0, 44); AV1_WR_S32(a0, 24, 0); AV1_VCALL(vt, 236, Av1S6VtVoid1FltFn)(a0 + AV1_RD_S16(vt, 232), 0.0f); }
u8 av1_vt_00334e70(u8 *a0) { const u8 *vt = AV1_RD_CPTR(a0, 44); return (u8)(AV1_VCALL(vt, 244, Av1S6VtU8Ret0Fn)(a0 + AV1_RD_S16(vt, 240)) ^ 1U); }
void av1_vt_00335038(u8 *a0, Av1S6VtMfp mfp) { if (a0 != NULL && mfp.flag != 0U) { mfp.fn(a0 + mfp.delta); } }
void av1_vt_00335070(Av1S6VtRaw1Fn fn, s32 a1) { if (fn != NULL) { fn(a1); } }
void av1_vt_00335098(Av1S6VtRaw0Fn fn) { if (fn != NULL) { fn(); } }
void av1_vt_00335c38(u8 *a0) { const u8 *vt; av1_s6vt_0033fda0_vp(a0); vt = AV1_RD_CPTR(a0, 416); AV1_VCALL(vt, 852, Av1S6VtVoid0Fn)(a0 + AV1_RD_S16(vt, 848)); }
void av1_vt_00336fa8(u8 *a0, s32 a1) { const u8 *vt = AV1_RD_CPTR(a0, 16); AV1_VCALL(vt, 308, Av1S6VtVoid2Fn)(a0 + AV1_RD_S16(vt, 304), 0, a1); }
s32 av1_vt_00337228(u8 *a0) { s32 c = AV1_RD_S32(a0, 20); const u8 *vt = AV1_RD_CPTR(a0, 16); AV1_WR_S32(a0, 20, c + 1); return AV1_VCALL(vt, 276, Av1S6VtRet0Fn)(a0 + AV1_RD_S16(vt, 272)); }
void av1_vt_003374b8(u8 *a0) { const u8 *vt = AV1_RD_CPTR(a0, 16); AV1_VCALL(vt, 364, Av1S6VtVoid0Fn)(a0 + AV1_RD_S16(vt, 360)); }
u8 *av1_vt_00338fe8(u8 *a0, s32 a1, s32 a2) { u8 *obj = av1_s6vt_003369b0_p3(a0, a1, a2); if (obj != NULL) { const u8 *vt = AV1_RD_CPTR(obj, 16); AV1_VCALL(vt, 604, Av1S6VtVoid2Fn)(obj + AV1_RD_S16(vt, 600), 1, a2); } return obj; }
u8 *av1_vt_00339040(u8 *a0, s32 a1, s32 a2) { u8 *obj = av1_s6vt_003369b0_p3(a0, a1, a2); if (obj != NULL) { const u8 *vt = AV1_RD_CPTR(obj, 16); AV1_VCALL(vt, 612, Av1S6VtVoid2Fn)(obj + AV1_RD_S16(vt, 608), 1, a2); } return obj; }
u8 *av1_vt_00339098(u8 *a0, s32 a1, s32 a2) { u8 *obj = av1_s6vt_003369b0_p3(a0, a1, a2); if (obj != NULL) { const u8 *vt = AV1_RD_CPTR(obj, 16); AV1_VCALL(vt, 620, Av1S6VtVoid2Fn)(obj + AV1_RD_S16(vt, 616), 1, a2); } return obj; }
u8 *av1_vt_003390f0(u8 *a0, s32 a1, s32 a2) { u8 *obj = av1_s6vt_003369b0_p3(a0, a1, a2); if (obj != NULL) { const u8 *vt = AV1_RD_CPTR(obj, 16); AV1_VCALL(vt, 628, Av1S6VtVoid2Fn)(obj + AV1_RD_S16(vt, 624), 1, a2); } return obj; }
u8 *av1_vt_00339148(u8 *a0, s32 a1, s32 a2) { u8 *obj = av1_s6vt_003369b0_p3(a0, a1, a2); if (obj != NULL) { const u8 *vt = AV1_RD_CPTR(obj, 16); AV1_VCALL(vt, 636, Av1S6VtVoid2Fn)(obj + AV1_RD_S16(vt, 632), 1, a2); } return obj; }
u8 *av1_vt_003391a0(u8 *a0, s32 a1, s32 a2) { u8 *obj = av1_s6vt_003369b0_p3(a0, a1, a2); if (obj != NULL) { const u8 *vt = AV1_RD_CPTR(obj, 16); AV1_VCALL(vt, 644, Av1S6VtVoid2Fn)(obj + AV1_RD_S16(vt, 640), 1, a2); } return obj; }
u8 *av1_vt_003391f8(u8 *a0, s32 a1, s32 a2) { u8 *obj = av1_s6vt_003369b0_p3(a0, a1, a2); if (obj != NULL) { const u8 *vt = AV1_RD_CPTR(obj, 16); AV1_VCALL(vt, 652, Av1S6VtVoid2Fn)(obj + AV1_RD_S16(vt, 648), 1, a2); } return obj; }
u8 *av1_vt_00339250(u8 *a0, s32 a1, s32 a2) { u8 *obj = av1_s6vt_003369b0_p3(a0, a1, a2); if (obj != NULL) { const u8 *vt = AV1_RD_CPTR(obj, 16); AV1_VCALL(vt, 660, Av1S6VtVoid2Fn)(obj + AV1_RD_S16(vt, 656), 1, a2); } return obj; }
void av1_vt_00339fc8(u8 *a0) { if (AV1_RD_S32(a0, 28528) == 0) { const u8 *vt = AV1_RD_CPTR(a0, 16); AV1_VCALL(vt, 316, Av1S6VtVoid0Fn)(a0 + AV1_RD_S16(vt, 312)); } }
void av1_vt_0033a000(u8 *a0) { if (AV1_RD_S32(a0, 28528) == 0) { const u8 *vt = AV1_RD_CPTR(a0, 16); AV1_VCALL(vt, 324, Av1S6VtVoid0Fn)(a0 + AV1_RD_S16(vt, 320)); } }
void av1_vt_0033a038(u8 *a0) { if (AV1_RD_S32(a0, 28528) == 1) { const u8 *vt = AV1_RD_CPTR(a0, 16); AV1_VCALL(vt, 316, Av1S6VtVoid0Fn)(a0 + AV1_RD_S16(vt, 312)); } }
void av1_vt_0033a078(u8 *a0) { if (AV1_RD_S32(a0, 28528) == 1) { const u8 *vt = AV1_RD_CPTR(a0, 16); AV1_VCALL(vt, 324, Av1S6VtVoid0Fn)(a0 + AV1_RD_S16(vt, 320)); } }
void av1_vt_0033a7a8(u8 *a0, s32 a1) { const u8 *vt; AV1_WR_S32(a0, 28540, a1); vt = AV1_RD_CPTR(a0, 16); AV1_VCALL(vt, 260, Av1S6VtVoid0Fn)(a0 + AV1_RD_S16(vt, 256)); }
void av1_vt_0033b358(u8 *a0, f32 f1, f32 f2, f32 f3) {
    (void)f1;
    av1_s6vt_00345770_vp((a0 + 12112));
    av1_s6vt_003457c8_vpf((a0 + 12112), f2);
    av1_s6vt_00345810_vpf((a0 + 12112), f3);
}
void av1_vt_0033be00(u8 *a0) { const u8 *vt = AV1_RD_CPTR(a0, 416); AV1_VCALL(vt, 1100, Av1S6VtVoid0Fn)(a0 + AV1_RD_S16(vt, 1096)); }
void av1_vt_0033be28(u8 *a0) { const u8 *vt = AV1_RD_CPTR(a0, 416); AV1_VCALL(vt, 1092, Av1S6VtVoid0Fn)(a0 + AV1_RD_S16(vt, 1088)); }
void av1_vt_0033bff8(u8 *a0, f32 f1, f32 f2, f32 f3) {
    (void)f1;
    av1_s6vt_00345770_vp((a0 + 24832));
    av1_s6vt_003457c8_vpf((a0 + 24832), f2);
    av1_s6vt_00345810_vpf((a0 + 24832), f3);
}
void av1_vt_0033d438(u8 *a0) { const u8 *vt = AV1_RD_CPTR(a0, 416); AV1_VCALL(vt, 1276, Av1S6VtVoid0Fn)(a0 + AV1_RD_S16(vt, 1272)); }
void av1_vt_0033dd88(u8 *a0, s32 a1, s32 a2) { const u8 *vt = AV1_RD_CPTR(&a1[(Av1S6VtItem512 *)(a0 + 24832)], 416); AV1_VCALL(vt, 812, Av1S6VtVoid1Fn)((u8 *)&a1[(Av1S6VtItem512 *)(a0 + 24832)] + AV1_RD_S16(vt, 808), a2); }
s32 av1_vt_0033de40(u8 *a0, s32 a1) { const u8 *vt = AV1_RD_CPTR(&a1[(Av1S6VtItem512 *)(a0 + 24832)], 416); return AV1_VCALL(vt, 260, Av1S6VtRet0Fn)((u8 *)&a1[(Av1S6VtItem512 *)(a0 + 24832)] + AV1_RD_S16(vt, 256)); }
s32 av1_vt_003403b0(u8 *a0, f32 f1, f32 f2) { const u8 *vt = AV1_RD_CPTR(a0, 416); return AV1_VCALL(vt, 132, Av1S6VtRet2FltFn)(a0 + AV1_RD_S16(vt, 128), AV1_RD_F32(a0, 44) + f1, AV1_RD_F32(a0, 48) + f2); }
s32 av1_vt_003403f8(u8 *a0, f32 f1, f32 f2) { const u8 *vt = AV1_RD_CPTR(a0, 416); return AV1_VCALL(vt, 164, Av1S6VtRet2FltFn)(a0 + AV1_RD_S16(vt, 160), AV1_RD_F32(a0, 36) + f1, AV1_RD_F32(a0, 40) + f2); }
s32 av1_vt_00340430(u8 *a0, f32 f1, f32 f2) { const u8 *vt = AV1_RD_CPTR(a0, 416); return AV1_VCALL(vt, 196, Av1S6VtRet2FltFn)(a0 + AV1_RD_S16(vt, 192), AV1_RD_F32(a0, 52) * f1, AV1_RD_F32(a0, 56) * f2); }
s32 av1_vt_00340468(u8 *a0, f32 f1) { const u8 *vt = AV1_RD_CPTR(a0, 416); return AV1_VCALL(vt, 212, Av1S6VtRet1FltFn)(a0 + AV1_RD_S16(vt, 208), AV1_RD_F32(a0, 76) + f1); }
void av1_vt_003409c0(u8 *a0, s32 a1, s32 a2, s32 a3, s32 a4) { const u8 *vt = AV1_RD_CPTR(a0, 416); AV1_VCALL(vt, 268, Av1S6VtVoid4Fn)(a0 + AV1_RD_S16(vt, 264), a1, a2, a3, a4); }
u8 av1_vt_003410d0(u8 *a0) { const u8 *vt = AV1_RD_CPTR(a0, 416); return (u8)(AV1_VCALL(vt, 588, Av1S6VtU8Ret0Fn)(a0 + AV1_RD_S16(vt, 584)) ^ 1U); }
void av1_vt_00342c30(u8 *a0) { const u8 *vt = AV1_RD_CPTR(a0, 416); AV1_VCALL(vt, 52, Av1S6VtVoid0Fn)(a0 + AV1_RD_S16(vt, 48)); }
void av1_vt_00342dc8(u8 *a0, s32 a1, s32 a2) { const u8 *vt = AV1_RD_CPTR(&a1[(Av1S6VtItem512 *)(a0 + 464)], 416); AV1_VCALL(vt, 812, Av1S6VtVoid1Fn)((u8 *)&a1[(Av1S6VtItem512 *)(a0 + 464)] + AV1_RD_S16(vt, 808), a2); }
s32 av1_vt_00342e08(u8 *a0, s32 a1) { const u8 *vt = AV1_RD_CPTR(&a1[(Av1S6VtItem512 *)(a0 + 464)], 416); return AV1_VCALL(vt, 876, Av1S6VtRet0Fn)((u8 *)&a1[(Av1S6VtItem512 *)(a0 + 464)] + AV1_RD_S16(vt, 872)); }
s32 av1_vt_003437e0(u8 *a0, s32 a1) { const u8 *vt = AV1_RD_CPTR(a0, 8); return AV1_VCALL(vt, 124, Av1S6VtRet1Fn)(a0 + AV1_RD_S16(vt, 120), a1); }
s32 av1_vt_00343808(u8 *a0, s32 a1) { const u8 *vt = AV1_RD_CPTR(a0, 8); return AV1_VCALL(vt, 116, Av1S6VtRet1Fn)(a0 + AV1_RD_S16(vt, 112), a1); }
s32 av1_vt_00343830(u8 *a0, s32 a1) { const u8 *vt = AV1_RD_CPTR(a0, 8); return AV1_VCALL(vt, 124, Av1S6VtRet1Fn)(a0 + AV1_RD_S16(vt, 120), a1) == 0; }
s32 av1_vt_00343860(u8 *a0, s32 a1) { const u8 *vt = AV1_RD_CPTR(a0, 8); return AV1_VCALL(vt, 116, Av1S6VtRet1Fn)(a0 + AV1_RD_S16(vt, 112), a1) == 0; }
void av1_vt_00343990(u8 *a0, s32 a1) { const u8 *vt = AV1_RD_CPTR(a0, 8); AV1_VCALL(vt, 52, Av1S6VtVoid1Fn)(a0 + AV1_RD_S16(vt, 48), a1); }
f32 av1_vt_00345190(u8 *a0) { Av1S6VtOut32 out; const u8 *vt = AV1_RD_CPTR(a0, 416); f32 res; AV1_VCALL(vt, 1060, Av1S6VtVoid1S32_1PtrFn)(a0 + AV1_RD_S16(vt, 1056), 1, &out); res = AV1_RD_F32(&out, 16); return res; }
f32 av1_vt_003451c8(u8 *a0) { Av1S6VtOut32 out; const u8 *vt = AV1_RD_CPTR(a0, 416); f32 res; AV1_VCALL(vt, 1060, Av1S6VtVoid1S32_1PtrFn)(a0 + AV1_RD_S16(vt, 1056), 1, &out); res = AV1_RD_F32(&out, 20); return res; }
void av1_vt_00345cf0(u8 *a0) { const u8 *vt; a0[0] = 1U; vt = AV1_RD_CPTR(a0, 8); AV1_VCALL(vt, 244, Av1S6VtVoid0Fn)(a0 + AV1_RD_S16(vt, 240)); }
void av1_vt_00345d20(u8 *a0) { const u8 *vt; a0[0] = 0U; vt = AV1_RD_CPTR(a0, 8); AV1_VCALL(vt, 252, Av1S6VtVoid0Fn)(a0 + AV1_RD_S16(vt, 248)); }
void av1_vt_00345d50(u8 *a0) { const u8 *vt = AV1_RD_CPTR(a0, 8); AV1_VCALL(vt, 180, Av1S6VtVoid0Fn)(a0 + AV1_RD_S16(vt, 176)); }
void av1_vt_00345d78(u8 *a0) { const u8 *vt = AV1_RD_CPTR(a0, 8); AV1_VCALL(vt, 188, Av1S6VtVoid0Fn)(a0 + AV1_RD_S16(vt, 184)); }
void av1_vt_00345da0(u8 *a0) { const u8 *vt = AV1_RD_CPTR(a0, 8); AV1_VCALL(vt, 196, Av1S6VtVoid0Fn)(a0 + AV1_RD_S16(vt, 192)); }
void av1_vt_00345dc8(u8 *a0) { const u8 *vt = AV1_RD_CPTR(a0, 8); AV1_VCALL(vt, 204, Av1S6VtVoid0Fn)(a0 + AV1_RD_S16(vt, 200)); }
void av1_vt_00345df0(u8 *a0) { const u8 *vt = AV1_RD_CPTR(a0, 8); AV1_VCALL(vt, 220, Av1S6VtVoid0Fn)(a0 + AV1_RD_S16(vt, 216)); }
void av1_vt_00345e28(u8 *a0) { const u8 *vt = AV1_RD_CPTR(a0, 8); AV1_VCALL(vt, 212, Av1S6VtVoid0Fn)(a0 + AV1_RD_S16(vt, 208)); }
void av1_vt_00345e50(u8 *a0) { const u8 *vt = AV1_RD_CPTR(a0, 8); AV1_VCALL(vt, 228, Av1S6VtVoid0Fn)(a0 + AV1_RD_S16(vt, 224)); }
void av1_vt_00345e78(u8 *a0) { const u8 *vt = AV1_RD_CPTR(a0, 8); AV1_VCALL(vt, 236, Av1S6VtVoid0Fn)(a0 + AV1_RD_S16(vt, 232)); }
void av1_vt_00348050(u8 *a0) { const u8 *vt = AV1_RD_CPTR(a0, 416); AV1_VCALL(vt, 956, Av1S6VtVoid0Fn)(a0 + AV1_RD_S16(vt, 952)); }
void av1_vt_00348078(u8 *a0) { const u8 *vt = AV1_RD_CPTR(a0, 416); AV1_VCALL(vt, 1004, Av1S6VtVoid0Fn)(a0 + AV1_RD_S16(vt, 1000)); }
void av1_vt_003480f8(u8 *a0, s32 a1) {
    av1_s6vt_00343ab0_vpi((a0 + 880), 2);
    av1_s6vt_0033f4a0_vpi((a0 + 448), 2);
    av1_s6vt_0033f4a0_vpi(a0, a1);
}
void av1_vt_00348318(u8 *a0, s32 a1) {
    av1_s6vt_0033f4a0_vpi((a0 + 544), 2);
    av1_s6vt_00343ab0_vpi((a0 + 32), 2);
    av1_s6vt_003395c0_vpi(a0, a1);
}
s32 av1_vt_00349a58(u8 *a0) { u8 *sub = AV1_RD_PTR(a0, 380); const u8 *vt = AV1_RD_CPTR(sub, 32); return AV1_VCALL(vt, 44, Av1S6VtRet0Fn)(sub + AV1_RD_S16(vt, 40)); }
s32 av1_vt_00349a88(u8 *a0, s32 a1) { u8 *sub = AV1_RD_PTR(a0, 380); const u8 *vt = AV1_RD_CPTR(sub, 32); return AV1_VCALL(vt, 52, Av1S6VtRet1Fn)(sub + AV1_RD_S16(vt, 48), a1); }
s32 av1_vt_00349ac0(u8 *a0, s32 a1) { u8 *sub = AV1_RD_PTR(a0, 380); if (sub == NULL) { return 0; } else { const u8 *vt = AV1_RD_CPTR(sub, 32); return AV1_VCALL(vt, 164, Av1S6VtRet1Fn)(sub + AV1_RD_S16(vt, 160), a1); } }
s32 av1_vt_00349b00(u8 *a0) { u8 *sub = AV1_RD_PTR(a0, 380); if (sub == NULL) { return 0; } else { const u8 *vt = AV1_RD_CPTR(sub, 32); return AV1_VCALL(vt, 172, Av1S6VtRet0Fn)(sub + AV1_RD_S16(vt, 168)); } }
s32 av1_vt_00349b70(u8 *a0, s32 a1) { u8 *sub = AV1_RD_PTR(a0, 380); if (sub == NULL) { return 0; } else { const u8 *vt = AV1_RD_CPTR(sub, 32); return AV1_VCALL(vt, 116, Av1S6VtRet1Fn)(sub + AV1_RD_S16(vt, 112), a1); } }
s32 av1_vt_0034ae50(u8 *a0) { u8 *sub = AV1_RD_PTR(a0, 380); if (sub == NULL) { return 0; } else { const u8 *vt = AV1_RD_CPTR(sub, 32); return AV1_VCALL(vt, 68, Av1S6VtRet0Fn)(sub + AV1_RD_S16(vt, 64)); } }
void av1_vt_0034b4c0(u8 *a0) { u8 *sub = AV1_RD_PTR(a0, 380); if (sub != NULL) { const u8 *vt = AV1_RD_CPTR(sub, 32); AV1_VCALL(vt, 308, Av1S6VtVoid0Fn)(sub + AV1_RD_S16(vt, 304)); } }
void av1_vt_0034b4f8(u8 *a0) { u8 *sub = AV1_RD_PTR(a0, 380); if (sub != NULL) { const u8 *vt = AV1_RD_CPTR(sub, 32); AV1_VCALL(vt, 316, Av1S6VtVoid0Fn)(sub + AV1_RD_S16(vt, 312)); } }
s32 av1_vt_0034ce18(u8 *a0) { const u8 *vt = AV1_RD_CPTR(a0, 32); (void)AV1_VCALL(vt, 140, Av1S6VtRet0Fn)(a0 + AV1_RD_S16(vt, 136)); return 1; }
void av1_vt_0034d4f0(u8 *a0, u8 *a1) { (void)a0; if (a1 != NULL) { const u8 *vt = AV1_RD_CPTR(a1, 68); AV1_VCALL(vt, 20, Av1S6VtVoid1Fn)(a1 + AV1_RD_S16(vt, 16), 3); } }
void av1_vt_0034db40(u8 *a0, u8 *a1) { (void)a0; if (a1 != NULL) { const u8 *vt = AV1_RD_CPTR(a1, 12); AV1_VCALL(vt, 28, Av1S6VtVoid1Fn)(a1 + AV1_RD_S16(vt, 24), 3); } }
void av1_vt_00352f30(u8 *a0) {
    av1_s6vt_00353b70_vp(a0);
    av1_s6vt_00353bc0_vp(a0);
    av1_s6vt_00352f00_vp(a0);
    av1_s6vt_00353bf0_vp(a0);
}
s32 av1_vt_00353740(u8 *a0) { const u8 *vt = AV1_RD_CPTR(a0, 80); AV1_VCALL(vt, 52, Av1S6VtVoid0Fn)(a0 + AV1_RD_S16(vt, 48)); return 1; }
void av1_vt_00353838(u8 *a0) { const u8 *vt = AV1_RD_CPTR(a0, 80); AV1_VCALL(vt, 60, Av1S6VtVoid0Fn)(a0 + AV1_RD_S16(vt, 56)); }
void av1_vt_003538b0(u8 *a0, f32 f1) { const u8 *vt; AV1_WR_F32(a0, 60, f1); vt = AV1_RD_CPTR(a0, 80); AV1_VCALL(vt, 92, Av1S6VtVoid0Fn)(a0 + AV1_RD_S16(vt, 88)); }
void av1_vt_00354c48(u8 *a0, u8 *a1) { if (a1 != NULL) { const u8 *vt = AV1_RD_CPTR(a1, 80); AV1_VCALL(vt, 12, Av1S6VtVoid1Fn)(a1 + AV1_RD_S16(vt, 8), 2); AV1_WR_PTR(a1, 0, AV1_RD_PTR(a0, 104)); AV1_WR_PTR(a0, 104, a1); } }
void av1_vt_00355370(u8 *a0, u8 *a1) { if (a1 != NULL) { const u8 *vt = AV1_RD_CPTR(a1, 80); AV1_VCALL(vt, 12, Av1S6VtVoid1Fn)(a1 + AV1_RD_S16(vt, 8), 2); AV1_WR_PTR(a1, 0, AV1_RD_PTR(a0, 104)); AV1_WR_PTR(a0, 104, a1); } }
