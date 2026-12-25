#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001c19a0(void *self, u16 ch, s32 a2, s32 a3, s32 t0, s32 useFilter);
extern u32 av1_fn_002a7360(u32 handle, s32 clear);
extern void av1_fn_001e5fb0(void *p0);
extern void av1_fn_00206008(void *a0);

struct Actor2058E8 {
    u8 pad0[0x4090];
    ps2_u128 f4090;
    f32 f40A0;
    u8 pad40A4[3];
    u8 f40A7;
    u8 pad40A8[8];
    ps2_u128 f40B0;
};

struct Obj2058E8 {
    s32 actor; /* struct Actor2058E8 * */
    u8 pad4[0x98];
    s32 f9C;
    u8 padA0[0xA4];
    f32 f144;
    u8 pad148[0x4C];
    u8 f194;
    u8 pad195[0xB];
    ps2_u128 f1A0;
    ps2_u128 f1B0;
    f32 f1C0;
    u8 pad1C4[1];
    u8 f1C5;
    u8 f1C6;
    u8 pad1C7[1];
    u32 handles[20];
};

void func_002058E8(struct Obj2058E8 *a0) {
    if (a0->f1C5 != 0) {
        return;
    }
    if (a0->f144 < 0.3f) {
        av1_fn_00206008(a0);
        av1_fn_001e5fb0(PS2_PTR(a0->f9C));
    } else {
        ((struct Actor2058E8 *)PS2_PTR(a0->actor))->f40A0 = a0->f1C0;
        {
            u8 v = a0->f194;
            ((struct Actor2058E8 *)PS2_PTR(a0->actor))->f40A7 = v;
        }
        ((struct Actor2058E8 *)PS2_PTR(a0->actor))->f4090 = a0->f1B0;
        ((struct Actor2058E8 *)PS2_PTR(a0->actor))->f40B0 = a0->f1A0;
        av1_fn_001c19a0((struct Actor2058E8 *)PS2_PTR(a0->actor), 0x402, 1, 1, 0, 1);
        a0->f1C5 = 1;
        a0->f1C6 = 1;
    }
    {
        s32 i = 0;
        if (a0->handles[0] != 0) {
            u32 *h = a0->handles;
            do {
                av1_fn_002a7360(*h, 0);
                *h = 0;
                h++;
                i++;
            } while (i < 20 && *h != 0);
        }
    }
}
