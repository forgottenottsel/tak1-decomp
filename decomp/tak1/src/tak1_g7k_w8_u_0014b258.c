#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 g_004442A8[];
extern void func_0014B388(void *a0);
extern void func_0014F6A8(void *a0, s32 a1, f32 f12);
extern void func_002A2F48(u8 *a0, void *a1, f32 f0, f32 f1, s32 a2, s32 a3,
                          s32 a4, s32 a5, f32 f2, f32 f3, s32 a6, s32 a7, s32 a8);
extern void func_002C3920(u8 *a0, s32 a1, s32 a2, void *a3, u8 *a4);
extern void func_002C3A80(u8 *obj, s32 a1, s32 a2, u8 *a3, u8 *t0);
extern void func_002DCA58(void *a0, ps2_u128 a1, void *a2);

void func_0014B258(void *a0, ps2_u128 a1, ps2_u128 a2, void *a3) {
    u8 *self = (u8 *)a0;
    void (*fn)(void *, ps2_u128, ps2_u128, void *);

    func_002DCA58(self, PS2_LQ(self + 0x40), self + 0x50);
    func_0014F6A8(self, *(s32 *)(*(u8 **)(self + 0x43c) + 0x38), 1.0f);

    if (**(s8 **)(*(u8 **)(self + 0x43c) + 0x28) != 0) {
        func_002A2F48(*(u8 **)(*(u8 **)(self + 0x43c) + 0x28), self + 0x40,
                      0.0f, 1.0f, 0, 0, 0, 0, 1.0f, 1.0f, 0, -1, 0);
    }

    if (*(u8 **)(self + 0x4c0) != (u8 *)0) {
        func_002C3920(g_004442A8, 0x60, 0, self, *(u8 **)(self + 0x4c0) + 0x200);
        if (*(u8 **)(*(u8 **)(self + 0x4c0) + 0x650) != (u8 *)0) {
            func_002C3A80(g_004442A8, 0x60, 0, *(u8 **)(self + 0x4c0),
                          *(u8 **)(*(u8 **)(self + 0x4c0) + 0x650));
        }
    }

    fn = *(void (**)(void *, ps2_u128, ps2_u128, void *))(*(u8 **)(self + 0x43c) + 0x40);
    if (fn != (void (*)(void *, ps2_u128, ps2_u128, void *))0) {
        fn(self, a1, a2, a3);
    }

    func_0014B388(self);
}
