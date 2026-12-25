#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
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

#define AV1_RD_PTR(b, o)      av1_s6vt_rd_ptr((b), (o))
#define AV1_RD_CPTR(b, o)     av1_s6vt_rd_cptr((b), (o))
#define AV1_RD_S16(b, o)      av1_s6vt_rd_s16((b), (o))
#define AV1_RD_S32(b, o)      av1_s6vt_rd_s32((b), (o))
#define AV1_WR_PTR(b, o, v)   av1_s6vt_wr_ptr((b), (o), (v))
#define AV1_WR_PTR32(b, o, v) av1_s6vt_wr_ptr32((b), (o), (v))
#define AV1_WR_S32(b, o, v)   av1_s6vt_wr_s32((b), (o), (v))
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
AV1_S6VT_DEF_RDFN(Av1S6VtRet1Vec2Fn)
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
AV1_S6VT_DEF_RDFN(Av1S6VtRaw1Ptr1S32Fn)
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
    s32 fn;
} Av1S6VtMfp;

#if !defined(__mips__)
typedef void (*Av1S6VtVoid1Int1FltFn)(void *self, s32 a1, f32 f1);
typedef void (*Av1S6VtVoid4I8Fn)(void *self, s32 a1, u8 a2, s8 a3, s8 a4);
#else
typedef void (*Av1S6VtVoid1Int1FltFn)(void *self, s32 a1, f32 f1);
typedef void (*Av1S6VtVoid4I8Fn)(void *self, s32 a1, u8 a2, s8 a3, s8 a4);
#endif

typedef struct Av1S6VtItem512 {
    u8 pad[512];
} Av1S6VtItem512;

typedef struct Av1S6VtItem1408 {
    u8 pad[416];
    s32 vptr; /* const u8 * */
    u8 pad2[1408 - 420];
} Av1S6VtItem1408;

typedef struct Av1S6VtObj432_1408 {
    u8 pad[432];
    Av1S6VtItem1408 items[4];
} Av1S6VtObj432_1408;

typedef struct Av1S6VtItem512V {
    u8 pad[416];
    s32 vptr; /* const u8 * */
    u8 pad2[512 - 420];
} Av1S6VtItem512V;

/* Tak 1 (SLUS-20519) Sprint 6 Vtable & 3+-Call Methods (-G8). */

extern Av1S6VtRaw0Fn av1_s6vt_g8w_003e410c_grfn[4];
extern Av1S6VtRaw0Fn av1_s6vt_g8w_00441140_grfn[4];
extern Av1S6VtRawRet0Fn av1_s6vt_g8w_003e4110_grrfn[4];
extern OpenTakVec2 av1_s6vt_g8w_00420f08_gvec2[2];
extern OpenTakVec2 av1_s6vt_g8w_00420f30_gvec2[2];
extern OpenTakVec2 av1_s6vt_g8w_00420f90_gvec2[2];
extern OpenTakVec2 av1_s6vt_g8w_004210b8_gvec2[2];
extern s32 av1_s6vt_0013dd08_ippi(u8 *p0, u8 *p1, s32 p2);
extern s32 av1_s6vt_0025c840_ip(u8* p0);
extern s32 av1_s6vt_002be098_iv(void);
extern u8 * av1_s6vt_0021d158_ri(s32 p0);
extern u8 * av1_s6vt_00252bb0_rppiii(u8* p0, u8* p1, s32 p2, s32 p3, s32 p4);
extern u8 * av1_s6vt_00253cd0_rpp(u8* p0, u8* p1);
extern u8 * av1_s6vt_002ae118_rv(void);
extern u8 * av1_s6vt_002b36b0_rv(void);
extern u8 *av1_s6vt_002be098_rpi(u8 *p0, s32 p1);
extern u8 *av1_s6vt_002be098_rv(void);
extern u8 *av1_s6vt_002be150_rpp(u8 *p0, s32 p1, u8 *p2);
extern u8 *av1_s6vt_00345ba8_rp(u8 *p0);
extern u8 *av1_s6vt_0034fe50_rp(u8 *p0);
extern u8 *av1_s6vt_00350698_rp(u8 *p0);
extern u8 *av1_s6vt_g8w_00441430_gptr[4];
extern u8 *av1_s6vt_gp_00421628;
extern u8 *av1_s6vt_gp_00421f38;
extern u8 *av1_s6vt_gp_0042820c;
extern u8 av1_s6vt_g8w_00407a00_gaddr[16];
extern u8 av1_s6vt_g8w_0041a028_gaddr[16];
extern u8 av1_s6vt_g8w_00441117_gu8[16];
extern u8 av1_s6vt_g_0024e170_gaddr[16];
extern u8 av1_s6vt_g_004019c0_gaddr[16];
extern u8 av1_s6vt_g_00401a40_gaddr[16];
extern u8 av1_s6vt_g_00410150_gaddr[16];
extern u8 av1_s6vt_g_004101d0_gaddr[16];
extern u8 av1_s6vt_g_00411760_gaddr[16];
extern u8 av1_s6vt_g_00414628_gaddr[16];
extern u8 av1_s6vt_g_004146a8_gaddr[16];
extern u8 av1_s6vt_g_00417230_gaddr[16];
extern u8 av1_s6vt_g_00418f28_gaddr[16];
extern u8 av1_s6vt_g_0041cd08_gaddr[16];
extern u8 av1_s6vt_g_0041cd28_gaddr[16];
extern u8 av1_s6vt_g_0042a9f0_gaddr[16];
extern u8 av1_s6vt_g_0042aa00_gaddr[16];
extern u8 av1_s6vt_g_0042b7e0_gaddr[16];
extern u8 av1_s6vt_g_0042b7e8_gaddr[16];
extern u8 av1_s6vt_g_004371b0_gaddr[16];
extern u8 av1_s6vt_g_00437580_gaddr[16];
extern u8 av1_s6vt_g_00440f40_gaddr[16];
extern void av1_s6vt_0010fbd0_vp(u8 *p0);
extern void av1_s6vt_00114230_vpi(u8* p0, s32 p1);
extern void av1_s6vt_0011a348_vp(u8 *p0);
extern void av1_s6vt_0011c640_vp(u8 *p0);
extern void av1_s6vt_0012dab0_vp(u8* p0);
extern void av1_s6vt_0012dbe8_vp(u8 *p0);
extern void av1_s6vt_0012dc38_vp(u8 *p0);
extern void av1_s6vt_00140e80_vp(u8* p0);
extern void av1_s6vt_001ba590_vp(u8* p0);
extern void av1_s6vt_001beb80_vpf(u8* p0, f32 p1);
extern void av1_s6vt_001c7488_vp(u8* p0);
extern void av1_s6vt_001fe9d8_vv(void);
extern void av1_s6vt_00209d38_vpi(u8* p0, s32 p1);
extern void av1_s6vt_0021d2b8_vp(u8* p0);
extern void av1_s6vt_0021d348_vp(u8 *p0);
extern void av1_s6vt_0021f1c8_vpp(u8* p0, u8* p1);
extern void av1_s6vt_0021f390_vpp(u8* p0, u8* p1);
extern void av1_s6vt_00223558_vp(u8* p0);
extern void av1_s6vt_00227370_vpfff(u8* p0, f32 p1, f32 p2, f32 p3);
extern void av1_s6vt_0024ce68_vv(void);
extern void av1_s6vt_0024d548_vv(void);
extern void av1_s6vt_0024da40_vv(void);
extern void av1_s6vt_0024dd30_vv(void);
extern void av1_s6vt_0024e608_vi(s32 p0);
extern void av1_s6vt_00250290_vv(void);
extern void av1_s6vt_00257db8_vv(void);
extern void av1_s6vt_00257f38_vv(void);
extern void av1_s6vt_00267518_vv(void);
extern void av1_s6vt_00282768_vpi(u8* p0, s32 p1);
extern void av1_s6vt_00289fa8_vv(void);
extern void av1_s6vt_002b7c70_vpi(u8 *p0, s32 p1);
extern void av1_s6vt_002c6620_vv(void);
extern void av1_s6vt_002c6c20_vpi(u8* p0, s32 p1);
extern void av1_s6vt_002c6c90_vpi(u8* p0, s32 p1);
extern void av1_s6vt_002d8620_vi(s32 p0);
extern void av1_s6vt_002d8620_vp(u8* p0);
extern void av1_s6vt_002fd9d8_vv(void);
extern void av1_s6vt_002fde18_vpi(u8* p0, s32 p1);
extern void av1_s6vt_00335de0_vp(u8 *p0);
extern void av1_s6vt_0033a9f0_vpi(u8* p0, s32 p1);
extern void av1_s6vt_0033aaa8_vpif(u8* p0, s32 p1, f32 p2);
extern void av1_s6vt_0033b730_vpi(u8* p0, s32 p1);
extern void av1_s6vt_0033f4a0_vpi(u8* p0, s32 p1);
extern void av1_s6vt_003433b8_vpi(u8* p0, s32 p1);
extern void av1_s6vt_00343ab0_vpi(u8* p0, s32 p1);
extern void av1_s6vt_00343d68_vv(void);
extern void av1_s6vt_00346140_vpi(u8* p0, s32 p1);
extern void av1_s6vt_00350048_vp(u8 *p0);
extern void av1_s6vt_00350050_vpi(u8 *p0, s32 p1);
extern void av1_s6vt_003634e0_vv(void);
extern void av1_s6vt_003635c0_vv(void);
extern void av1_s6vt_00363c70_vpi(u8* p0, s32 p1);
extern void av1_s6vt_00363d78_vp(u8* p0);
extern void av1_s6vt_00376c98_vii(s32 p0, s32 p1);
extern void av1_s6vt_00380e38_vpii(u8* p0, s32 p1, s32 p2);
extern void av1_s6vt_00380ef8_vip(s32 p0, u8* p1);
extern void av1_s6vt_003941a0_vi(s32 p0);
extern void av1_s6vt_00394bf8_vv(void);
extern void av1_s6vt_00394cb8_vi(s32 p0);

u8 *av1_vt_001100a0(u8 *a0) {
    av1_s6vt_00345ba8_rp(a0);
    AV1_WR_PTR32(a0, 8, av1_s6vt_g8w_00407a00_gaddr);
    av1_s6vt_0010fbd0_vp(a0 + 16);
    av1_s6vt_00335de0_vp(a0 + 464);
    av1_s6vt_0011a348_vp(a0 + 17808);
    av1_s6vt_0011c640_vp(a0 + 0x1f820);
    AV1_WR_S32(a0, 12, 0);
    return a0;
}
s32 av1_vt_001145e8(u8 *a0) { const u8 *vt = AV1_RD_CPTR(a0, 416); return AV1_VCALL(vt, 964, Av1S6VtRet1Vec2Fn)(a0 + AV1_RD_S16(vt, 960), av1_s6vt_g8w_00420f08_gvec2[0]); }
s32 av1_vt_00114980(u8 *a0) { const u8 *vt = AV1_RD_CPTR(a0, 416); return AV1_VCALL(vt, 964, Av1S6VtRet1Vec2Fn)(a0 + AV1_RD_S16(vt, 960), av1_s6vt_g8w_00420f30_gvec2[0]); }
s32 av1_vt_00115e68(u8 *a0) { const u8 *vt = AV1_RD_CPTR(a0, 416); return AV1_VCALL(vt, 964, Av1S6VtRet1Vec2Fn)(a0 + AV1_RD_S16(vt, 960), av1_s6vt_g8w_00420f90_gvec2[0]); }
s32 av1_vt_00119b70(u8 *a0) { const u8 *vt = AV1_RD_CPTR(a0, 416); return AV1_VCALL(vt, 964, Av1S6VtRet1Vec2Fn)(a0 + AV1_RD_S16(vt, 960), av1_s6vt_g8w_004210b8_gvec2[0]); }
s32 av1_vt_00119ba8(u8 *a0) { const u8 *vt = AV1_RD_CPTR(a0, 416); return AV1_VCALL(vt, 964, Av1S6VtRet1Vec2Fn)(a0 + AV1_RD_S16(vt, 960), av1_s6vt_g8w_004210b8_gvec2[0]); }
void av1_vt_0012dbe8(u8 *a0) {
    av1_s6vt_0012dab0_vp(a0);
    av1_s6vt_0033a9f0_vpi((a0 + 0x8bb30), 0);
    av1_s6vt_0033aaa8_vpif((a0 + 0x8bb30), 0, 0.0f);
}
void av1_vt_001694f8(void) { if ((av1_s6vt_002be098_iv() ^ 1) == 0) { av1_s6vt_0012dbe8_vp(AV1_RD_PTR(av1_s6vt_gp_00421f38, 14552)); } else { av1_s6vt_0012dc38_vp(AV1_RD_PTR(av1_s6vt_gp_00421f38, 14552)); } }
void av1_vt_0016bf78(u8 *a0, s32 a1) { u8 flag; u8 *p = av1_s6vt_002be150_rpp(a0, a1, &flag); (void)av1_s6vt_0013dd08_ippi(av1_s6vt_gp_00421f38, p, 0); if (flag != 0U && p != NULL) { av1_s6vt_0021d348_vp(p); } }
void av1_vt_0016df98(void) {
    u8 * r1;
    r1 = av1_s6vt_002be098_rv();
    av1_s6vt_00227370_vpfff(av1_s6vt_gp_0042820c, 1.0f, 0.25f, 20.0f);
    av1_s6vt_001c7488_vp((r1 + 15952));
}
void av1_vt_001ba7e8(u8 *a0) {
    av1_s6vt_001beb80_vpf(a0, 0.0f);
    av1_s6vt_001ba590_vp(a0);
    av1_s6vt_00140e80_vp(AV1_RD_PTR(av1_s6vt_gp_00421628, 20960));
}
void av1_vt_001fe110(u8 *a0, s32 a1) {
    AV1_WR_PTR32(a0, 12, av1_s6vt_g_004019c0_gaddr);
    AV1_WR_PTR32(a0, 8, av1_s6vt_g_00401a40_gaddr);
    av1_s6vt_001fe9d8_vv();
    av1_s6vt_00209d38_vpi((a0 + 12), 0);
    av1_s6vt_002c6c20_vpi(a0, a1);
}
void av1_vt_0020d800(u8 *a0, s32 a1) {
    av1_s6vt_0033b730_vpi((a0 + 0x54fd0), 2);
    av1_s6vt_0033b730_vpi((a0 + 0x49c90), 2);
    av1_s6vt_00114230_vpi(a0, a1);
}
void av1_vt_0020d880(u8 *a0, s32 a1) {
    av1_s6vt_00343ab0_vpi((a0 + 0x49e40), 2);
    av1_s6vt_0033f4a0_vpi((a0 + 0x49c90), 2);
    av1_s6vt_00114230_vpi(a0, a1);
}
void av1_vt_00212a78(void) { av1_s6vt_g8w_003e410c_grfn[0](); }
s32 av1_vt_00212b30(void) { return av1_s6vt_g8w_003e4110_grrfn[0](); }
s32 av1_vt_00212b58(void) { return av1_s6vt_g8w_003e4110_grrfn[0]() + 8; }
s32 av1_vt_00212c10(void) { return av1_s6vt_g8w_003e4110_grrfn[0]() + 4; }
void av1_vt_0024cde8(void) {
    av1_s6vt_00257db8_vv();
    av1_s6vt_0024d548_vv();
    av1_s6vt_00380e38_vpii(av1_s6vt_g_004371b0_gaddr, 0, 384);
    av1_s6vt_00257f38_vv();
    av1_s6vt_0024ce68_vv();
}
s32 av1_vt_0024de50(void) {
    av1_s6vt_00289fa8_vv();
    av1_s6vt_00376c98_vii(0, 2048);
    av1_s6vt_0024da40_vv();
    av1_s6vt_00223558_vp(av1_s6vt_g_0024e170_gaddr);
    av1_s6vt_00250290_vv();
    av1_s6vt_0024dd30_vv();
    av1_s6vt_0024e608_vi(1);
    return 1;
}
u8 * av1_vt_00254738(u8 *a0, s32 a1) {
    u8 * r1;
    u8 * r2;
    (void)a1;
    r1 = av1_s6vt_0021d158_ri(48);
    r2 = av1_s6vt_00252bb0_rppiii(r1, a0, 0, 0, -1);
    av1_s6vt_0021f390_vpp(av1_s6vt_g_00437580_gaddr, r2);
    return r2;
}
void av1_vt_00267358(u8 *a0, s32 a1) {
    AV1_WR_PTR32(a0, 12, av1_s6vt_g_00410150_gaddr);
    AV1_WR_PTR32(a0, 8, av1_s6vt_g_004101d0_gaddr);
    av1_s6vt_00267518_vv();
    av1_s6vt_00282768_vpi((a0 + 12), 0);
    av1_s6vt_002c6c20_vpi(a0, a1);
}
void av1_vt_002ac9b0(void) {
    av1_s6vt_g8w_00441117_gu8[0] = (u8)0;
    av1_s6vt_003941a0_vi(0);
    av1_s6vt_00394cb8_vi(2);
    av1_s6vt_00394bf8_vv();
}
void av1_vt_002aceb0(void) { Av1S6VtRaw0Fn fn = av1_s6vt_g8w_00441140_grfn[0]; if (fn != NULL) { fn(); } }
void av1_vt_002add40(void) {
    u8 * r1;
    r1 = av1_s6vt_002ae118_rv();
    if (r1 != NULL) {
        AV1_WR_S32(r1, 4, (s32)0);
        av1_s6vt_0021f1c8_vpp(av1_s6vt_g_00440f40_gaddr, r1);
#if defined(__mips__)
        av1_s6vt_0021f390_vpp((av1_s6vt_g_00440f40_gaddr - 12), r1);
#else
        av1_s6vt_0021f390_vpp(av1_s6vt_g_00440f40_gaddr, r1);
#endif
    }
}
s32 av1_vt_002b36e8(void) {
    u8 * r1;
    u8 * r2;
    s32 r3;
    r1 = av1_s6vt_002b36b0_rv();
    r2 = av1_s6vt_00253cd0_rpp(av1_s6vt_g8w_00441430_gptr[0], r1);
    r3 = av1_s6vt_0025c840_ip(r2);
    return (s32)(s16)(r3);
}
void av1_vt_002c65c0(u8 *a0, s32 a1) {
    AV1_WR_PTR(a0, 16, av1_s6vt_g_00411760_gaddr);
    av1_s6vt_002c6620_vv();
    av1_s6vt_002c6c90_vpi((a0 + 8), 2);
    if (((u32)a1 & 0x1U) != 0) {
        av1_s6vt_0021d2b8_vp(a0);
    }
}
s32 av1_vt_002da0f0(u8 *a0, s32 a1) {
    (void)a0;
    av1_s6vt_002d8620_vp(av1_s6vt_g_0042a9f0_gaddr);
    av1_s6vt_002d8620_vi(a1);
    av1_s6vt_002d8620_vp(av1_s6vt_g_0042aa00_gaddr);
    return 1;
}
void av1_vt_002fd620(u8 *a0, s32 a1) {
    AV1_WR_PTR32(a0, 12, av1_s6vt_g_00414628_gaddr);
    AV1_WR_PTR32(a0, 8, av1_s6vt_g_004146a8_gaddr);
    av1_s6vt_002fd9d8_vv();
    av1_s6vt_002fde18_vpi((a0 + 12), 0);
    av1_s6vt_002c6c20_vpi(a0, a1);
}
void av1_vt_00301de8(u8 *a0, s32 a1) {
    s32 f = (av1_s6vt_002be098_rv() != NULL);
    av1_s6vt_002b7c70_vpi(av1_s6vt_002be098_rpi(a0, a1), f);
}
void av1_vt_0032f120(u8 *a0, s32 a1) {
    av1_s6vt_00380ef8_vip(a1, av1_s6vt_g_0042b7e0_gaddr);
    av1_s6vt_00380ef8_vip(a1, (a0 + 548));
    av1_s6vt_00380ef8_vip(a1, av1_s6vt_g_0042b7e8_gaddr);
}
void av1_vt_0033a8e8(u8 *a0, s32 a1) {
    AV1_WR_PTR(a0, 416, av1_s6vt_g_00417230_gaddr);
    av1_s6vt_00346140_vpi((a0 + 12640), 2);
    av1_s6vt_00346140_vpi((a0 + 448), 2);
    av1_s6vt_0033f4a0_vpi(a0, a1);
}
void av1_vt_0033bed0(u8 *a0) { u8 *p = a0 + 0x8000U; Av1S6VtRaw1Ptr1S32Fn fn = AV1_VCALL(p, 13104, Av1S6VtRaw1Ptr1S32Fn); if (fn != NULL) { fn(AV1_RD_PTR(p, 13048), AV1_RD_S32(p, 13108)); } }
void av1_vt_00343ab0(u8 *a0, s32 a1) {
    AV1_WR_PTR(a0, 416, av1_s6vt_g_00418f28_gaddr);
    av1_s6vt_00343d68_vv();
    av1_s6vt_003433b8_vpi((a0 + 436), 2);
    av1_s6vt_0033f4a0_vpi(a0, a1);
}
u8 *av1_vt_0034ffa0(u8 *a0) {
    av1_s6vt_00350698_rp(a0);
    AV1_WR_PTR(a0, 60, av1_s6vt_g8w_0041a028_gaddr);
    av1_s6vt_0034fe50_rp(a0 + 64);
    av1_s6vt_00350048_vp(a0);
    av1_s6vt_00350050_vpi(a0, 0);
    return a0;
}
void av1_vt_00363480(u8 *a0, s32 a1) {
    AV1_WR_PTR(a0, 20, av1_s6vt_g_0041cd28_gaddr);
    av1_s6vt_003634e0_vv();
    AV1_WR_S32(a0, 32, (s32)0);
    av1_s6vt_00363c70_vpi(a0, 0);
    if (((u32)a1 & 0x1U) != 0) {
        av1_s6vt_00363d78_vp(a0);
    }
}
void av1_vt_00363560(u8 *a0, s32 a1) {
    AV1_WR_PTR(a0, 20, av1_s6vt_g_0041cd08_gaddr);
    av1_s6vt_003635c0_vv();
    av1_s6vt_00363c70_vpi(a0, 0);
    if (((u32)a1 & 0x1U) != 0) {
        av1_s6vt_00363d78_vp(a0);
    }
}
