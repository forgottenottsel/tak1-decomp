#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/*
 * Tak 1 (SLUS-20519) Sprint 8 GameCore functions in 0x00100000..0x0015ffff
 * compiled with ee-gcc 2.95.3-136 (-O2 -G8 -mno-split-addresses -fno-common).
 */

#if defined(__mips__)
typedef struct {
    u8 *p;
    u8 pad[12];
} Av1S8GcG8MLuiPtr;

#define AV1_S8G8M_LUI_PTR(sym) (av1_s8gc_lui_##sym.p)
#define AV1_S8G8M_DECL_LUI_PTR(sym) extern Av1S8GcG8MLuiPtr av1_s8gc_lui_##sym
#define AV1_S8G8M_RD_PTR(base, off) (*(u8 *const *)((const u8 *)(base) + (off)))
#define AV1_S8G8M_INV_V1(fn_t, obj, vt, voff, a1) \
    ((fn_t)(*(void *const *)((const u8 *)(vt) + (voff) + 4)))((u8 *)(obj) + *(const s16 *)((const u8 *)(vt) + (voff)), (a1))
#else
#include <stddef.h>

extern u8 *av1_s8gc_g_00421f38;
extern u8 *av1_s8gc_ptr32_read(const void *base, s32 off);

static u8 av1_s8gc_g8m_pad_buf[0x20] = { 0U };
static inline u8 *av1_s8gc_g8m_zero_pad(void *obj, s32 a1) {
    (void)obj;
    (void)a1;
    return av1_s8gc_g8m_pad_buf;
}

#define AV1_S8G8M_LUI_PTR(sym) (av1_s8gc_g_##sym)
#define AV1_S8G8M_DECL_LUI_PTR(sym) extern u8 *av1_s8gc_g_##sym
#define AV1_S8G8M_RD_PTR(base, off) av1_s8gc_ptr32_read((base), (off))
#define AV1_S8G8M_INV_V1(fn_t, obj, vt, voff, a1) \
    ((void)(vt), (void)(voff), ((fn_t)av1_s8gc_g8m_zero_pad)((obj), (a1)))
#endif

typedef struct {
    s16 delta;
    u16 pad;
    s32 fn;
} Av1S8GcG8MVtSlot;

typedef u32 (*Av1S8GcG8MUtFn)(void *self, void *a1);

extern u8 *av1_s8gc_g_0042a8fc;
extern u32 av1_s8gc_g_0042c800[];
extern u32 av1_s8gc_g_0042c804[];
extern u8 av1_s8gc_g_0042ad4c[];
extern void *av1_s8gc_g_0042ad60;
AV1_S8G8M_DECL_LUI_PTR(00421f38);

extern s32 av1_s8gc_c_0010f648_i(void);
extern void *av1_s8gc_c_002fa808_pppp(void *, void *, void *, void *);

s32 av1_s8gc_0010f928(void) {
    typedef u8 *(*FnGetPad)(void *, s32);
    if (av1_s8gc_c_0010f648_i() != 0) {
        u8 *obj = av1_s8gc_g_0042a8fc;
        const u8 *vt = AV1_S8G8M_RD_PTR(obj, 0);
        const u8 *p = AV1_S8G8M_INV_V1(FnGetPad, obj, vt, 0x28, 0);
        if (AV1_S8G8M_LUI_PTR(00421f38) != NULL) {
            return p[0x11] != 0U;
        }
    }
    return 0;
}

void *av1_s8gc_00148560(u8 *a0, u8 *a1, void *a2, void *a3) {
    u8 *sub = AV1_S8G8M_RD_PTR(a0, 0x43c);
    if (*(const f32 *)(sub + 4) == 0.0f) {
        if ((*(const u32 *)a1 & av1_s8gc_g_0042c804[0]) != av1_s8gc_g_0042c800[0]) {
            return av1_s8gc_g_0042ad60;
        }
        {
            const u8 *vt = AV1_S8G8M_RD_PTR(a1, 0x30);
            const Av1S8GcG8MVtSlot *slot = (const Av1S8GcG8MVtSlot *)(vt + 0xe8);
            if ((((Av1S8GcG8MUtFn)PS2_CALLFN(void, (void), slot->fn))(a1 + (s32)slot->delta, a0) & *(const u32 *)av1_s8gc_g_0042ad4c) != 0U) {
                return av1_s8gc_g_0042ad60;
            }
        }
    }
    return av1_s8gc_c_002fa808_pppp(a0, a1, a2, a3);
}
