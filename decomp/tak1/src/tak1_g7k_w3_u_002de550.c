#include "ps2_types.h"

extern u8 g_00444350[];
extern void func_002874b0(u8 *a0, s32 a1);
extern u8 *func_002874f8(s32 a0);
extern u8 *func_002c4608(u8 *a0, s32 a1, s32 a2, s32 a3);

typedef struct {
    s32 a;
    s32 b;
} Slot;

typedef struct {
    u8 pad[0x1a8];
    Slot slots[3];
    s32 flags[1];
} Obj;

void func_002DE550(s32 a0, Obj *a1, s32 a2, s32 a3) {
    Slot *p;
    (void)a0;

    p = (Slot *)func_002874f8(a3);
    if (p == 0) {
        p = (Slot *)func_002c4608(g_00444350, a3, 0, 0);
        if (p == 0) {
            return;
        }
        func_002874b0((u8 *)p, a3);
    }
    if ((p->a == 0 || p->a != a1->slots[a2].a) &&
        (p->b == 0 || p->b != a1->slots[a2].b)) {
        *(Slot *)((u8 *)a1 + (a2 * 8) + 0x1a8) = *p;
        a1->flags[a2] = 0;
    }
}
