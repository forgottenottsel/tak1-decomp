#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/*
 * Tak 1 (SLUS-20519) Sprint 8 GameCore functions in 0x00100000..0x0015ffff
 * compiled with ee-gcc 2.95.3-136 (-O2 -G0 -mno-split-addresses -fno-common).
 */

#if defined(__mips__)
#define AV1_S8MNO_RD_PTR(base, off) (*(u8 *const *)((const u8 *)(base) + (off)))
#define AV1_S8MNO_WR_PTR(base, off, val) (*(u8 **)((u8 *)(base) + (off)) = (u8 *)(val))
#else
#include <stddef.h>

u8 *av1_s8gc_ptr32_read(const void *base, s32 off);
void av1_s8gc_ptr32_write(void *base, s32 off, const void *p);

#define AV1_S8MNO_RD_PTR(base, off) av1_s8gc_ptr32_read((base), (off))
#define AV1_S8MNO_WR_PTR(base, off, val) av1_s8gc_ptr32_write((base), (off), (val))
#endif

typedef struct {
    s16 delta;
    u16 pad;
    s32 fn;
} Av1S8GcMnoVtSlot;

extern u8 *av1_s8gc_g_0042a8f8;

void av1_s8gc_001404b8(u8 *a0) {
    typedef u8 *(*FnAlloc)(void *, u32);
    u8 *mgr = av1_s8gc_g_0042a8f8;
    const u8 *vt = AV1_S8MNO_RD_PTR(mgr, 8);
    const Av1S8GcMnoVtSlot *slot = (const Av1S8GcMnoVtSlot *)(vt + 0x98);
    u8 *mem = ((FnAlloc)PS2_CALLFN(void, (void), slot->fn))(mgr + (s32)slot->delta, 0x5b140U);
    AV1_S8MNO_WR_PTR(a0, 0x3c, mem);
    AV1_S8MNO_WR_PTR(a0, 0x2c, mem + 0x10);
    AV1_S8MNO_WR_PTR(a0, 0x30, mem + 0x1140);
}
