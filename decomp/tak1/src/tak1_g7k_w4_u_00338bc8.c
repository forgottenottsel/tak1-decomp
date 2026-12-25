#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void func_003373c0(u8 *self);
extern u64 func_00383178(s32 arg0);
extern f32 func_00214640(u64 arg0);
extern u64 func_00212798(f32 arg0);
extern void *func_00343040(const char *fmt, ...);
extern u8 g_0042b8f0[];

struct VSlot {
    s16 off;
    s16 pad;
    s32 fn;
};

void func_00338BC8(u8 *self) {
    u8 *vtable = *(u8 **)(self + 0x10);
    s16 off = *(s16 *)(vtable + 0x1b8);
    u8 *(*get_target)(u8 *) = *(u8 *(**)(u8 *))(vtable + 0x1bc);
    u8 *target = get_target(self + off);

    if (target == 0 || *(u8 *)(self + 0xc0) == 0) {
        func_003373c0(self);
    } else {
        f32 step = *(f32 *)(target + 0x488);
        u8 *tvtable;
        s16 off2;
        s32 (*get_str)(u8 *, s32);
        f32 val;
        struct VSlot *slot;
        u8 *adj;
        void *s;

        if (step == 0.0f) {
            step = (*(f32 *)(target + 0x484) - *(f32 *)(target + 0x480)) * 0.05f;
        }

        tvtable = *(u8 **)(target + 0x10);
        off2 = *(s16 *)(tvtable + 0x138);
        get_str = *(s32 (**)(u8 *, s32))(tvtable + 0x13c);
        val = func_00214640(func_00383178(get_str(target + off2, 1)));
        val -= step;
        if (val < *(f32 *)(target + 0x480)) {
            val = *(f32 *)(target + 0x480);
        }

        slot = (struct VSlot *)(*(u8 **)(target + 0x10) + 0x130);
        adj = target + slot->off;
        s = func_00343040((const char *)g_0042b8f0, func_00212798(val));
        PS2_CALLFN(void, (u8 *, s32, void *), slot->fn)(adj, 1, s);
    }
}
