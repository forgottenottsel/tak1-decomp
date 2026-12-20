#include "ps2_types.h"

/* Tak 1 (SLUS-20519) Sprint 7.3 GameCore/Cutscene (-G0 -mno-split-addresses -fno-common). */

typedef void *(*Av1S73MnoPPuFn)(void *self, u32 a1);

typedef struct {
    s16 d;
    s16 pad;
    Av1S73MnoPPuFn fn;
} Av1S73MnoVSlotPPU;

#if !defined(__mips__)
#include <string.h>

extern u8 *av1_s73gc_ptr32_read(const void *base, s32 off);
extern void av1_s73gc_ptr32_write(void *base, s32 off, const void *p);

static inline s16 av1_s73gc_mno_rd_s16(const void *b, s32 o) { s16 v = 0; if (b == NULL) return 0; memcpy(&v, (const u8 *)b + o, sizeof(v)); return v; }
static inline Av1S73MnoPPuFn av1_s73gc_mno_fn_ppu(const void *vt, s32 o) { Av1S73MnoPPuFn fn = NULL; if (vt == NULL) return NULL; memcpy(&fn, (const u8 *)vt + o, sizeof(fn)); return fn; }

#define AV1_S73M_OFF(b, o)          ((b) != NULL ? (u8 *)(b) + (s32)(o) : (u8 *)NULL)
#define AV1_S73M_RD_PTR(b, o)       av1_s73gc_ptr32_read((b), (o))
#define AV1_S73M_WR_PTR(b, o, v)    av1_s73gc_ptr32_write((b), (o), (v))

static inline void *av1_s73gc_mno_inv_ppu(u8 *obj, const void *vt, s32 so, u32 a1) {
    if (vt != NULL) {
        Av1S73MnoPPuFn fn = av1_s73gc_mno_fn_ppu(vt, so + 4);
        if (fn != NULL) return fn(AV1_S73M_OFF(obj, av1_s73gc_mno_rd_s16(vt, so)), a1);
    }
    return NULL;
}
#define AV1_S73M_INV_PPU(obj, vt_expr, so, a1)   av1_s73gc_mno_inv_ppu((obj), (vt_expr), (so), (a1))
#else
#define AV1_S73M_OFF(b, o)          ((u8 *)(b) + (o))
#define AV1_S73M_RD_PTR(b, o)       (*(u8 **)((u8 *)(b) + (o)))
#define AV1_S73M_WR_PTR(b, o, v)    (*(const void **)((u8 *)(b) + (o)) = (const void *)(v))
#define AV1_S73M_INV_PPU(obj, vt_expr, so, a1) \
    (((const Av1S73MnoVSlotPPU *)(vt_expr))[(so) / 8].fn( \
        AV1_S73M_OFF((obj), ((const Av1S73MnoVSlotPPU *)(vt_expr))[(so) / 8].d), (a1)))
#endif

extern u8 *av1_s73gc_g_0042a8f8;

void av1_s73gc_001404b8(u8 *a0) {
    u8 *r = (u8 *)AV1_S73M_INV_PPU(av1_s73gc_g_0042a8f8, AV1_S73M_RD_PTR(av1_s73gc_g_0042a8f8, 0x8), 0x98, 0x5b140U);
    AV1_S73M_WR_PTR(a0, 0x3c, r);
    AV1_S73M_WR_PTR(a0, 0x30, AV1_S73M_OFF(r, 0x1140));
    AV1_S73M_WR_PTR(a0, 0x2c, AV1_S73M_OFF(r, 0x10));
}
