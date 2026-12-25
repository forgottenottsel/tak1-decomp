#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 func_00202e10(ps2_u128 a0, void *a1, void *a2, f32 f12, f32 f13);

typedef void (*Vfn)(void *self, void *arg);

static inline void vcall_14(u8 *obj, void *arg) {
    u8 *vtbl = *(u8 **)(obj + 4);
    (*(Vfn *)(vtbl + 0x14))(obj + *(s16 *)(vtbl + 0x10), arg);
}

static inline void vcall_0c(u8 *obj, void *arg) {
    u8 *vtbl = *(u8 **)(obj + 4);
    (*(Vfn *)(vtbl + 0xc))(obj + *(s16 *)(vtbl + 8), arg);
}

void func_00202D18(u8 **a0) {
    u8 out0;
    f32 f0;
    f32 f1;
    s32 out1;
    ps2_u128 out2;

    vcall_14(*(u8 **)(*a0 + 0x3f8), &f0);
    vcall_14(*(u8 **)(*a0 + 0x3fc), &f1);
    out0 = func_00202e10(*(ps2_u128 *)(*a0 + 0x350), &out1, &out2, f0, f1);
    vcall_0c(*(u8 **)(*a0 + 0x400), &out0);
    vcall_0c(*(u8 **)(*a0 + 0x404), &out1);
    vcall_0c(*(u8 **)(*a0 + 0x408), &out2);
}
