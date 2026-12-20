#include "ps2_types.h"

/*
 * Tak 1 (SLUS-20519) Sprint 8 GameCore functions in 0x00100000..0x0015ffff
 * compiled with ee-gcc-2.96 (-O2 -G0 -fno-common -mips3 -mcpu=r5900 -mabi=eabi).
 */

#if defined(__mips__)
typedef unsigned int Av1S8Gc296Ti __attribute__((mode(TI)));
#define AV1_S8296_WR_PTR(base, off, val) (*(const void **)((u8 *)(base) + (off)) = (const void *)(val))
#define AV1_S8296_WR_U32(base, off, val) (*(u32 *)((u8 *)(base) + (off)) = (val))
#else
#include <string.h>
typedef struct {
    u64 lo;
    u64 hi;
} OPENTAK_ALIGNED(16) Av1S8Gc296Ti;
extern void av1_s8gc_ptr32_write(void *base, s32 off, const void *p);
#define AV1_S8296_WR_PTR(base, off, val) av1_s8gc_ptr32_write((base), (off), (val))
#define AV1_S8296_WR_U32(base, off, val) do { u32 v_ = (val); memcpy((u8 *)(base) + (off), &v_, sizeof(v_)); } while (0)
#endif

extern u8 av1_s8gc_ro_003ed650[];

u8 *av1_s8gc_00105dd0(u8 *a0) {
#if defined(__mips__)
    *(Av1S8Gc296Ti *)(a0 + 0x10) = 0;
#else
    memset(a0 + 0x10, 0, 16);
#endif
    AV1_S8296_WR_PTR(a0, 0x0, av1_s8gc_ro_003ed650);
    AV1_S8296_WR_U32(a0, 0x4, 0U);
    AV1_S8296_WR_U32(a0, 0x8, 0U);
    AV1_S8296_WR_U32(a0, 0x20, 0U);
    AV1_S8296_WR_U32(a0, 0x24, 0U);
    return a0;
}
