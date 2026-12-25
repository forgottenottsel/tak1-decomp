#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_fn_00214640(u64 arg_a);
extern s32 av1_fn_00337228(u8 *a0);
extern u64 av1_fn_00212798(f32 arg_a);
extern u8 av1_g_0042b8f0[];
extern void *av1_fn_00343040(const char *fmt, ...);
extern void av1_fn_00337408(u8 *self);
extern u64 av1_fn_00383178(s32 arg0);

typedef struct VtableSlot {
    s16 adj;
    s16 pad;
    s32 fn;
} VtableSlot;

void func_00338CF0(void *a0) {
    u8 *self = (u8 *)a0;
    u8 *vt = *(u8 **)(self + 0x10);
    u8 *target = (*(u8 *(**)(u8 *))(vt + 0x1bc))(self + *(s16 *)(vt + 0x1b8));

    if (target == (u8 *)0 || *(u8 *)(self + 0xc0) == 0) {
        av1_fn_00337408(self);
    } else {
        f32 step = *(f32 *)(target + 0x488);
        s32 raw;
        f32 val;
        u8 *tvt;
        VtableSlot *slot;
        u8 *this_p;
        void *str;

        if (step == 0.0f) {
            step = (*(f32 *)(target + 0x484) - *(f32 *)(target + 0x480)) * 0.05f;
        }
        {
            u8 *vt_get = *(u8 **)(target + 0x10);
            raw = (*(s32 (**)(u8 *, s32))(vt_get + 0x13c))(target + *(s16 *)(vt_get + 0x138), 1);
        }
        val = av1_fn_00214640(av1_fn_00383178(raw)) + step;
        if (val > *(f32 *)(target + 0x484)) {
            val = *(f32 *)(target + 0x484);
        }
        tvt = *(u8 **)(target + 0x10);
        slot = (VtableSlot *)(tvt + 0x130);
        this_p = target + slot->adj;
        str = av1_fn_00343040((const char *)av1_g_0042b8f0, av1_fn_00212798(val));
        PS2_CALLFN(void, (u8 *, s32, void *), slot->fn)(this_p, 1, str);
        av1_fn_00337228(self);
    }
}
