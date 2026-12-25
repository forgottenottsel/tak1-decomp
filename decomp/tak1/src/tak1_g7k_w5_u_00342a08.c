#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002b2448(u8 *a0);
extern s32 av1_fn_002b2aa8(u32 id, u32 *out_flags, u32 *out1, u32 *out2, u8 **out3);
extern u32 av1_fn_002b2b50(u32 handle);
extern u32 **av1_fn_0021d208(s32 a0);
extern u32 av1_fn_002b2640(u32 a0, s32 a1, s32 a2, s32 a3, u32 a4, u32 a5, u8 *a6, u32 a7);
extern void av1_fn_0033f578(u8 *self);

typedef struct {
    u8 pad0[0x2e0];
    s16 adj;
    u16 pad1;
    s32 fn;
} Vtbl_00342A08;

s32 func_00342A08(u8 *a0) {
    Vtbl_00342A08 *vtbl = *((Vtbl_00342A08 **)(a0 + 0x1a0));
    s32 i;
    u32 o1, o2;
    u8 *o3;

    PS2_CALLFN(void, (u8 *), vtbl->fn)(a0 + vtbl->adj);
    if (*((u32 **)(a0 + 0x174)) == 0) {
        return 0;
    }
    *((u32 **)(a0 + 0x17c)) = (u32 *)av1_fn_0021d208(*((s32 *)(a0 + 0x178)) * 4);
    if (*((u32 **)(a0 + 0x17c)) == 0) {
        return 0;
    }
    *((s32 *)(a0 + 0x180)) = *((s32 *)(a0 + 0x178));
    av1_fn_002b2448(*((u8 **)(a0 + 0x14)));
    for (i = 0; i < *((s32 *)(a0 + 0x180)); i++) {
        u32 handle;
        av1_fn_002b2aa8((*((u32 **)(a0 + 0x174)))[i], 0, &o1, &o2, &o3);
        handle = av1_fn_002b2b50((*((u32 **)(a0 + 0x174)))[i]);
        (*((u32 **)(a0 + 0x17c)))[i] = av1_fn_002b2640(handle, 0, 0, 0x200, o1, o2, o3, 0xffffffffU);
        if ((*((u32 **)(a0 + 0x17c)))[i] != 0) {
            s32 j;
            av1_fn_002b2aa8((*((u32 **)(a0 + 0x17c)))[i], 0, 0, 0, &o3);
            for (j = 0; j < 4; j++) {
                o3[j * 4 + 0] = 0;
                o3[j * 4 + 1] = 0;
                o3[j * 4 + 2] = 0;
                o3[j * 4 + 3] = 0;
            }
        }
    }
    av1_fn_0033f578(a0);
    return 1;
}
