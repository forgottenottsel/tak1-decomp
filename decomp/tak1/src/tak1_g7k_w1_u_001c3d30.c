#include "ps2_types.h"

struct arr_1c3d30 {
    s32 a;
    s32 b;
    s32 c;
};

struct obj_1c3d30 {
    u8 pad0[0x21c];
    struct arr_1c3d30 items[10];
    u8 pad1[0xb4];
    u8 flag;
};

extern u8 *g_00421628;
extern u8 g_003e3450[];
extern void func_00123948(u8 *a0, s32 a1, s32 a2);
extern void func_001c3a78(void *a0, s32 a1);
extern void func_001c3ad8(void *a0, s32 a1);

void func_001C3D30(void *a0, s32 a1) {
    struct obj_1c3d30 *obj = (struct obj_1c3d30 *)a0;
    obj->items[a1].a += 1;
    func_00123948(g_00421628 + 0x104, ((s32 *)g_003e3450)[a1], 1);
    func_001c3a78(obj, a1);
    func_001c3ad8(obj, a1);
    obj->flag = 1;
}
