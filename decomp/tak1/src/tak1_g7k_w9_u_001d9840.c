#include "ps2_types.h"

#include "ps2_vu0_mmi.h"

static __inline__ void call_v1dc(u8 *obj, void *arg) {
    u8 *vtbl = *(u8 **)(obj + 0x30);
    void (*fn)(void *, void *) = *(void (**)(void *, void *))(vtbl + 0x1dc);
    fn(obj + *(s16 *)(vtbl + 0x1d8), arg);
}

static __inline__ void call_v1e4(u8 *obj, void *arg) {
    u8 *vtbl = *(u8 **)(obj + 0x30);
    void (*fn)(void *, void *) = *(void (**)(void *, void *))(vtbl + 0x1e4);
    fn(obj + *(s16 *)(vtbl + 0x1e0), arg);
}

void func_001D9840(u8 *a0) {
    u8 *sub = *(u8 **)(*(u8 **)(a0 + 0x9c) + 0x380);
    if (sub != 0) {
        ps2_u128 q;
        f32 f;

        call_v1dc(sub, *(u8 **)a0 + 0x40);
        call_v1e4(*(u8 **)(*(u8 **)(a0 + 0x9c) + 0x380), *(u8 **)a0 + 0x50);
        q = PS2_LQ(*(u8 **)(*(u8 **)(a0 + 0x9c) + 0x380) + 0x2c0);
        PS2_MMI_PROT3W_W1_NV(f, q);
        *(f32 *)(*(u8 **)a0 + 0x384) = f;
        *(ps2_u128 *)(*(u8 **)a0 + 0x80) = *(ps2_u128 *)(*(u8 **)(*(u8 **)(a0 + 0x9c) + 0x380) + 0x80);
        *(ps2_u128 *)(*(u8 **)a0 + 0x90) = *(ps2_u128 *)(*(u8 **)(*(u8 **)(a0 + 0x9c) + 0x380) + 0x90);
    }
}
