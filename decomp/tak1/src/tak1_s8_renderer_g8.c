#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 8 Renderer (-O2 -G8 -fno-common). */

#if defined(__mips__)
#define AV1_S8RN_U2VP(x) ((void *)(x))
#else
#include <stdint.h>
#include <string.h>
#define AV1_S8RN_U2VP(x) ((void *)(uintptr_t)(x))
static __attribute__((unused)) inline u8 av1_s8rn_g8_rd_u8(const void *base, s32 off) {
    u8 v = 0U;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static __attribute__((unused)) inline f32 av1_s8rn_g8_rd_f32(const void *base, s32 off) {
    f32 v = 0.0f;
    if (base != NULL) { memcpy(&v, (const u8 *)base + (s64)off, sizeof(v)); }
    return v;
}
static __attribute__((unused)) inline void av1_s8rn_g8_wr_f32(void *base, s32 off, f32 v) {
    if (base != NULL) { memcpy((u8 *)base + (s64)off, &v, sizeof(v)); }
}
#define AV1_S8RN_G8_RD_U8(b, o)     av1_s8rn_g8_rd_u8((b), (o))
#define AV1_S8RN_G8_RD_F32(b, o)    av1_s8rn_g8_rd_f32((b), (o))
#define AV1_S8RN_G8_WR_F32(b, o, v) av1_s8rn_g8_wr_f32((b), (o), (v))
#endif

extern f32 av1_s8rn_gp_00428218;
extern f32 av1_s8rn_gp_0042821c;
extern f32 av1_s8rn_gp_00428220;
extern f32 av1_s8rn_gp_00428224;
extern f32 av1_s8rn_gp_00428228;
extern f32 av1_s8rn_gp_0042822c;
extern f32 av1_s8rn_gp_0042818c;
extern f32 av1_s8rn_gp_00428190;

void av1_s8rn_00229f38(u8 *obj) {
#if !defined(__mips__)
    AV1_S8RN_G8_WR_F32(obj, 0x44, av1_s8rn_gp_00428220);
    AV1_S8RN_G8_WR_F32(obj, 0x58, av1_s8rn_gp_00428228);
    AV1_S8RN_G8_WR_F32(obj, 0x48, av1_s8rn_gp_0042821c);
    AV1_S8RN_G8_WR_F32(obj, 0x4c, av1_s8rn_gp_00428224);
    AV1_S8RN_G8_WR_F32(obj, 0x50, av1_s8rn_gp_00428218);
    AV1_S8RN_G8_WR_F32(obj, 0x54, av1_s8rn_gp_0042822c);
#else
    typedef struct {
        u8 pad0[0x44];
        f32 f44;
        f32 f48;
        f32 f4c;
        f32 f50;
        f32 f54;
        f32 f58;
    } Obj9F38;
    Obj9F38 *o = (Obj9F38 *)obj;
    o->f44 = av1_s8rn_gp_00428220;
    o->f48 = av1_s8rn_gp_0042821c;
    o->f4c = av1_s8rn_gp_00428224;
    o->f50 = av1_s8rn_gp_00428218;
    o->f54 = av1_s8rn_gp_0042822c;
    o->f58 = av1_s8rn_gp_00428228;
#endif
}

f32 av1_s8rn_002249f8(u8 *obj, f32 v) {
#if !defined(__mips__)
    if (AV1_S8RN_G8_RD_U8(obj, 0xa1) != 0U) {
        return AV1_S8RN_G8_RD_F32(obj, 0x14);
    }
    if (v < av1_s8rn_gp_00428190) {
        v = av1_s8rn_gp_00428190;
    }
    if (v > av1_s8rn_gp_0042818c) {
        v = av1_s8rn_gp_0042818c;
    }
    AV1_S8RN_G8_WR_F32(obj, 0x14, v);
    return AV1_S8RN_G8_RD_F32(obj, 0x14);
#else
    typedef struct {
        u8 pad0[0x14];
        f32 f14;
        u8 pad18[0x89];
        u8 fa1;
    } Obj49F8;
    Obj49F8 *o = (Obj49F8 *)obj;
    if (o->fa1 != 0U) {
        return o->f14;
    }
    if (av1_s8rn_gp_00428190 < v) {
        v = av1_s8rn_gp_00428190;
    }
    if (v < av1_s8rn_gp_0042818c) {
        v = av1_s8rn_gp_0042818c;
    }
    {
        f32 old = o->f14;
        o->f14 = v;
        return old;
    }
#endif
}
