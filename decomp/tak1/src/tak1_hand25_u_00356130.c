#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

static __inline__ f32 clamp01(f32 x) {
    PS2_FPU_MAX_S(x, x, 0.0f);
    PS2_FPU_MIN_S(x, x, 1.0f);
    return x;
}

static __inline__ f32 root(f32 x) {
    PS2_FPU_SQRT_S(x, x);
    return x;
}

static __inline__ s32 clamp_volume(s32 volume) {
    PS2_MMI_PMAXW_NV(volume, volume, 0);
    PS2_MMI_PMINW_NV(volume, volume, 0x3fff);
    return volume;
}

/* Left and right volume (0 to 0x3fff) of a sound with volume 0 to 1 and pan -1 to 1, at equal power. */
void func_00356130(s32 *left, s32 *right, f32 volume, f32 pan) {
    f32 left_volume, right_volume;
    pan *= 0.5f;
    volume = clamp01(volume);
    left_volume = root(0.5f - pan) * volume;
    right_volume = root(pan + 0.5f) * volume;
    *left = clamp_volume((s32)(left_volume * 16383.0f));
    *right = clamp_volume((s32)(right_volume * 16383.0f));
}
