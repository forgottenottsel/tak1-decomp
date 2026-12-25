#include "ps2_types.h"

#include "ps2_vu0_mmi.h"

extern u8 g_00427220[];
extern void func_001D6AC0(void *a0);
extern void func_001D5100(void *a0);

struct __attribute__((packed)) Unaligned64 {
    u64 v;
};

struct Vec3 {
    f32 x;
    f32 y;
    f32 z;
};

struct PairVec {
    struct Vec3 a;
    u32 pad;
    ps2_u128 b;
};

void func_00206CF8(u8 *a0) {
    struct Unaligned64 tmp;
    struct PairVec pv;
    ps2_u128 z;
    u8 *sub = a0 + 0x2e0;
    u8 *a2;
    u8 *vtbl;

    tmp = *(struct Unaligned64 *)g_00427220;
    PS2_MMI_ZERO_NV(z);
    *(u8 **)(sub + 0x08) = a0;
    *(struct Unaligned64 *)(a0 + 0x2ec) = tmp;
    *(u8 **)(*(u8 **)a0 + 0x420) = sub;
    pv.b = z;
    pv.a.x = -1.0f;
    pv.a.y = 0.0f;
    pv.a.z = 0.0f;
    a2 = *(u8 **)(*(u8 **)a0 + 0x420);
    vtbl = *(u8 **)(a2 + 0x04);
    (*(void (**)(void *, void *))(vtbl + 0x0c))(a2 + *(s16 *)(vtbl + 0x08), &pv);
    *(ps2_u128 *)(a0 + 0x2d0) = z;
    *(u32 *)(a0 + 0x2c0) = 0;
    func_001D6AC0(a0 + 0x128);
    func_001D5100(a0 + 0x10);
}
