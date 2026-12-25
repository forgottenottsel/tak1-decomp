#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0033f880(void *a0, void *a1);
extern s32 av1_fn_003436a0(const s32 *p0);

#define S32AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define F32AT(p, o) (*(f32 *)PS2_PTR((p) + (o)))

/* Virtual calls: a vtable slot holds { s16 this_delta; s16 index; s32 fn; }. */
#define VTBL(obj) S32AT(obj, 0x1a0)
#define VDELTA(slot) (*(s16 *)PS2_PTR(slot))
#define VFN(slot) S32AT(slot, 4)

/* Copies the state of `src` into `dst` through the virtual setters. */
void func_00344FE8(s32 dst, s32 src) {
    s32 slot_328, self_328;
    s32 slot_3a8, self_3a8;

    av1_fn_0033f880(PS2_PTR(dst), PS2_PTR(src));
    PS2_CALLFN(void, (s32, s32, f32, f32), VFN(VTBL(dst) + 0x320))
        (dst + VDELTA(VTBL(dst) + 0x320), S32AT(src, 0x1b0), 0.0f, 0.0f);

    slot_328 = VTBL(dst) + 0x328;
    self_328 = dst + VDELTA(slot_328);
    PS2_CALLFN(void, (s32, s32), VFN(slot_328))
        (self_328, av1_fn_003436a0((const s32 *)PS2_PTR(src + 0x1b4)));

    slot_3a8 = VTBL(dst) + 0x3a8;
    self_3a8 = dst + VDELTA(slot_3a8);
    PS2_CALLFN(void, (s32, f32), VFN(slot_3a8))
        (self_3a8, PS2_CALLFN(f32, (s32), VFN(VTBL(src) + 0x3b0))(src + VDELTA(VTBL(src) + 0x3b0)));

    PS2_CALLFN(void, (s32, f32), VFN(VTBL(dst) + 0x3b8))(dst + VDELTA(VTBL(dst) + 0x3b8), F32AT(src, 0x1c4));
}
