#include "ps2_types.h"

extern s32 func_0028d6f0(void *a0);
extern s32 func_002a8638(u8 *a0, u8 *a1, s32 a2, s32 a3, s32 a4, s32 a5, s32 a6, s32 a7, s32 a8);
extern u8 g_00420c40[];
extern u8 g_00444350[];
extern u8 *func_0028d5c0(s32 a0, u8 *a1, void *a2, s32 a3);
extern u8 *func_0028e020(u8 *a0, s32 a1);

struct hdr_0013aa38 {
    u16 count;
} __attribute__((packed));

void func_0013aa38(void) {
    u8 *g = g_00444350;
    s32 val = func_0028d6f0(*(void **)(g + 0x10));
    u8 *obj = func_0028d5c0(0x90, g_00420c40, *(void **)(g + 0x10), 0);
    if (obj != 0) {
        s32 i;
        for (i = 0; i < ((struct hdr_0013aa38 *)obj)->count; i++) {
            u8 *item = func_0028e020(obj, i);
            if (*(u16 *)(item + 0x18) == 0) {
                func_002a8638(item + 0x1c, item, 0, 0, 0, 0, 1, val, -1);
            }
        }
    }
}
