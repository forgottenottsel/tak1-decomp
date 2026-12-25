#include "ps2_types.h"

extern s32 av1_fn_002a05c0(u32 a0);
extern u8 av1_g_00441308[];
extern void av1_fn_0021f1c8(u8 *arg0, u8 *arg1);
extern void av1_fn_0021f390(void *a0, void *a1);
extern void av1_fn_00257e10(void *a0);
extern void av1_fn_002a08b0(void);

struct S2A0780 {
    u8 pad0[0x14];
    u8 *list1;
    u8 pad1[0x8];
    u8 *list2;
};

void func_002A0780(void) {
    u8 *node;
    node = ((struct S2A0780 *)av1_g_00441308)->list1;
    while (node != (u8 *)0) {
        u8 *cur = node;
        node = *(u8 **)node;
        if ((*(u32 *)(cur + 0x10) & 4U) != 0) {
            av1_fn_002a05c0(*(u32 *)(cur + 0x50));
        }
    }
    while (((struct S2A0780 *)av1_g_00441308)->list2 != (u8 *)0) {
        u8 *item = ((struct S2A0780 *)av1_g_00441308)->list2;
        av1_fn_0021f1c8((u8 *)&((struct S2A0780 *)av1_g_00441308)->list2, item);
        av1_fn_0021f390((void *)&((struct S2A0780 *)av1_g_00441308)->list1, item);
        av1_fn_00257e10(item + 0x10);
    }
    av1_fn_002a08b0();
}
