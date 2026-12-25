#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/*
 * Tak 1 (SLUS-20519) Sprint 8 GameCore functions in 0x00100000..0x0015ffff
 * compiled with ee-gcc 2.95.3-136 (-O2 -G0 -fno-common).
 */

#if defined(__mips__)
#define AV1_S8G0B_RD_PTR(base, off) (*(u8 *const *)((const u8 *)(base) + (off)))
#else
#include <stddef.h>

u8 *av1_s8gc_ptr32_read(const void *base, s32 off);

#define AV1_S8G0B_RD_PTR(base, off) av1_s8gc_ptr32_read((base), (off))
#endif

typedef struct {
    s16 d;
    u16 pad;
    s32 fn;
} Av1S8GcG0BVtSlot;

extern const char av1_s8gc_ro_003f0560[];
extern const char av1_s8gc_ro_003f0978[];
extern const char av1_s8gc_ro_004210a0[];
extern const char av1_s8gc_ro_004210b0[];

extern void *av1_s8gc_c_0021d158_pu(u32);
extern void av1_s8gc_c_0033b310_vpp(void *, const void *);
extern void av1_s8gc_c_0033bc00_vppi(void *, const void *, s32);
extern void av1_s8gc_c_0033bd40_vp(void *);
extern void av1_s8gc_c_0033bfb8_vpp(void *, const void *);
extern void av1_s8gc_c_0033c328_vpi(void *, s32);
extern void av1_s8gc_c_0033c630_vpi(void *, s32);
extern void av1_s8gc_c_00340270_vpff(void *, f32, f32);
extern void av1_s8gc_c_003402e0_vpff(void *, f32, f32);
extern void av1_s8gc_c_00340618_vpffff(void *, f32, f32, f32, f32);
extern void av1_s8gc_c_00340fc8_vpi(void *, s32);
extern void av1_s8gc_c_003450c0_vpp(void *, void *);
extern void av1_s8gc_c_00345770_vpf(void *, f32);
extern void av1_s8gc_c_003457c8_vpf(void *, f32);
extern void *av1_s8gc_c_00345850_vpifffff(void *, s32, f32, f32, f32, f32, f32);

void av1_s8gc_00119438(u8 *a0, s32 a1) {
    const u8 *vt = AV1_S8G0B_RD_PTR(a0, 0x1a0);
    const Av1S8GcG0BVtSlot *slot = (const Av1S8GcG0BVtSlot *)(vt + 0x368);
    ((void (*)(void *))PS2_CALLFN(void, (void), slot->fn))(a0 + (s32)slot->d);
    if (a1 == 0xe) {
        u8 *sub = a0 + 0xd2b0;
        av1_s8gc_c_0033bd40_vp(sub);
        av1_s8gc_c_0033c630_vpi(sub, 1);
        av1_s8gc_c_0033b310_vpp(sub, av1_s8gc_ro_004210a0);
        av1_s8gc_c_0033bfb8_vpp(sub, av1_s8gc_ro_003f0978);
        av1_s8gc_c_0033bc00_vppi(sub, av1_s8gc_ro_003f0560, 0x100);
        av1_s8gc_c_0033bc00_vppi(sub, av1_s8gc_ro_004210b0, 0x201);
        av1_s8gc_c_0033c328_vpi(sub, 0x201);
    }
}

void av1_s8gc_0012f108(u8 *a0) {
    u8 *sub = a0 + 0x13d0;
    av1_s8gc_c_00340fc8_vpi(sub, -1);
    av1_s8gc_c_003450c0_vpp(sub, av1_s8gc_c_00345850_vpifffff(av1_s8gc_c_0021d158_pu(0x4cU), 1, 0.5f, 1.0f, 0.5f, 60.0f, 0.0f));
    av1_s8gc_c_00345770_vpf(sub, 80.0f);
    av1_s8gc_c_003457c8_vpf(sub, -4.0f);
    av1_s8gc_c_003402e0_vpff(sub, 0.5f, 0.5f);
    av1_s8gc_c_00340270_vpff(sub, 0.5f, 0.35f);
    av1_s8gc_c_00340618_vpffff(sub, 1.0f, 1.0f, 1.0f, 0.0f);
}
