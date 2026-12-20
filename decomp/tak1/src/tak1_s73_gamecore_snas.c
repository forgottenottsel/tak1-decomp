#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7.3 GameCore/Cutscene (-G0 -snas -fno-common). */

#if !defined(__mips__)
#include <string.h>

extern u8 *av1_s73gc_ptr32_read(const void *base, s32 off);
extern void av1_s73gc_ptr32_write(void *base, s32 off, const void *p);

static inline f32 av1_s73gc_sn_rd_f32(const void *b, s32 o) { f32 v = 0.0f; if (b == NULL) return 0.0f; memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline void av1_s73gc_sn_wr_u32(void *b, s32 o, u32 v) { if (b != NULL) memcpy((u8 *)b + o, &v, sizeof(v)); }
static inline void av1_s73gc_sn_wr_f32(void *b, s32 o, f32 v) { if (b != NULL) memcpy((u8 *)b + o, &v, sizeof(v)); }

#define AV1_S73SN_OFF(b, o)          ((b) != NULL ? (u8 *)(b) + (s32)(o) : (u8 *)NULL)
#define AV1_S73SN_RD_F32(b, o)       av1_s73gc_sn_rd_f32((b), (o))
#define AV1_S73SN_WR_U32(b, o, v)    av1_s73gc_sn_wr_u32((b), (o), (v))
#define AV1_S73SN_WR_F32(b, o, v)    av1_s73gc_sn_wr_f32((b), (o), (v))
static inline void av1_s73gc_sn_wr_u8(void *b, s32 o, u8 v) { if (b != NULL) memcpy((u8 *)b + o, &v, sizeof(v)); }
#define AV1_S73SN_WR_U8(b, o, v)     av1_s73gc_sn_wr_u8((b), (o), (v))
#else
#define AV1_S73SN_OFF(b, o)          ((u8 *)(b) + (o))
#define AV1_S73SN_RD_F32(b, o)       (*(f32 *)((const u8 *)(b) + (o)))
#define AV1_S73SN_WR_U32(b, o, v)    (*(u32 *)((u8 *)(b) + (o)) = (v))
#define AV1_S73SN_WR_F32(b, o, v)    (*(f32 *)((u8 *)(b) + (o)) = (v))
#define AV1_S73SN_WR_U8(b, o, v)     (*(u8 *)((u8 *)(b) + (o)) = (v))
#endif

extern void av1_s73gc_c_0010ed88_vp(void *);
extern void av1_s73gc_c_00250340_vf(f32);
extern void *av1_s73gc_c_002ae140_pp(void *);
extern void *av1_s73gc_c_002ae188_ppu(void *, u32);
extern void av1_s73gc_c_002bdfe0_vppf(void *, void *, f32);
extern void *av1_s73gc_c_002be098_ppp(void *, void *);
extern void av1_s73gc_c_00343d40_vp(void *);

void av1_s73gc_0015f698(void *a0, void *a1) {
    u8 *p = (u8 *)av1_s73gc_c_002be098_ppp(a0, a1);
    av1_s73gc_c_002bdfe0_vppf(a0, a1, AV1_S73SN_RD_F32(p, 0x298) / AV1_S73SN_RD_F32(p, 0x29c));
}

s32 av1_s73gc_0010f110(u8 *a0, f32 f12) {
    f32 v = AV1_S73SN_RD_F32(a0, 0xfa4);
    if (v > 0.0f) {
        v -= f12;
        AV1_S73SN_WR_F32(a0, 0xfa4, v);
    }
    if (AV1_S73SN_RD_F32(a0, 0xfa4) <= 0.0f) {
        AV1_S73SN_WR_U32(a0, 0xfa0, 0U);
        av1_s73gc_c_00343d40_vp(AV1_S73SN_OFF(a0, 0x20));
        av1_s73gc_c_0010ed88_vp(a0);
    }
    return 1;
}

void av1_s73gc_00137fd8(u8 *a0) {
    u8 *it;
#if !defined(__mips__)
    u32 steps = 0U;
#endif
    av1_s73gc_c_00250340_vf(AV1_S73SN_RD_F32(a0, 0x1adc));
    it = (u8 *)av1_s73gc_c_002ae140_pp(NULL);
    while (it != NULL) {
        u8 *sub = AV1_S73SN_OFF(it, 16);
        f32 v = AV1_S73SN_RD_F32(a0, 0x1adc);
        if (AV1_S73SN_RD_F32(sub, 0x8) != v) {
            AV1_S73SN_WR_F32(sub, 0x8, v);
            AV1_S73SN_WR_U8(sub, 0x90, 1U);
            AV1_S73SN_WR_U8(sub, 0x70, 1U);
        }
        it = (u8 *)av1_s73gc_c_002ae188_ppu(it, 0U);
#if !defined(__mips__)
        if (++steps >= 4096U) {
            break;
        }
#endif
    }
}
