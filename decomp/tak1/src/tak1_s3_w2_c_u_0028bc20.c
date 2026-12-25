#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

struct Node {
    s32 next; /* struct Node * */
    s32 id;
    u32 pad8;
    s32 data;
};

struct State {
    u8 pad0[0x10];
    s32 head; /* struct Node * */
    u8 pad14[0x2c];
    u16 a1;
    u16 pad42;
    s32 a2;
    s32 a3;
    s32 t0;
    s32 t1;
    s32 t2;
    s32 t3;
};

extern u8 av1_g_00441178[];
extern s32 av1_fn_0028bac8(s32 a0);

s32 func_0028BC20(s32 a0, u16 a1, s32 a2, s32 a3, s32 t0, s32 t1, s32 t2, s32 t3) {
    struct Node *n = (struct Node *)PS2_PTR(((struct State *)av1_g_00441178)->head);
    while (n != 0) {
        if (a0 == n->id) {
            break;
        }
        n = (struct Node *)PS2_PTR(n->next);
    }
    if (n == 0) {
        return 0;
    }
    ((struct State *)av1_g_00441178)->a1 = a1;
    ((struct State *)av1_g_00441178)->a2 = a2;
    ((struct State *)av1_g_00441178)->a3 = a3;
    ((struct State *)av1_g_00441178)->t0 = t0;
    ((struct State *)av1_g_00441178)->t1 = t1;
    ((struct State *)av1_g_00441178)->t2 = t2;
    ((struct State *)av1_g_00441178)->t3 = t3;
    return av1_fn_0028bac8(n->data);
}
