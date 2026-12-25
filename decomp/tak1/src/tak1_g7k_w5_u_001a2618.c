#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct EntryA {
    s32 flag;
    s32 pad[4];
    f32 dst;
    f32 v0;
    f32 v1;
    s32 pad2;
} EntryA;

typedef struct EntryB {
    s32 flag;
    s32 pad[3];
    f32 dst;
    f32 v0;
    f32 v1;
    s32 pad2;
} EntryB;

typedef struct Obj1A2618 {
    u8 pad0[0x2c0];
    ps2_u128 vec;
    u8 pad1[0x320];
    EntryA a[2];
    EntryB b[2];
} Obj1A2618;

void func_001A2618(Obj1A2618 *a0) {
    f32 x;
    s32 i0;
    s32 i1;

    PS2_MMI_W0_F(x, a0->vec);
    i0 = (x <= 0.0f);
    i1 = (x > 0.0f);

    if (a0->a[i0].flag != 0) {
        a0->a[i0].dst = a0->a[i0].v0;
    }
    if (a0->a[i1].flag != 0) {
        a0->a[i1].dst = a0->a[i1].v1;
    }
    if (a0->b[i0].flag != 0) {
        a0->b[i0].dst = a0->b[i0].v0;
    }
    if (a0->b[i1].flag != 0) {
        a0->b[i1].dst = a0->b[i1].v1;
    }
}
