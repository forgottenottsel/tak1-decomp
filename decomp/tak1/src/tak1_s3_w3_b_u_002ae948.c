#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

struct Data2ae {
    u8 pad00[0x14];
    s32 flags;
};

struct Node2ae {
    s32 next; /* struct Node2ae * */
    s32 id;
    u8 pad08[0x8c8];
    s32 data; /* struct Data2ae * */
    u8 pad8d4[0x3f];
    u8 flag913;
};

struct Mgr2ae {
    u8 pad00[0x10];
    s32 head; /* struct Node2ae * */
};

extern u8 av1_g_00440f30[];
extern void av1_fn_00298cf8(void *d);
extern void *av1_fn_002ae118(s32 id);
extern void *av1_fn_002ae318(s32 a0, s32 id);

void func_002AE948(s32 a0, s32 a1) {
    if (a1 != 0) {
        struct Node2ae *n = (struct Node2ae *)av1_fn_002ae118(a1);
        if (n != 0 && n->flag913 == 0 && n->data != 0) {
            struct Data2ae *d = (struct Data2ae *)av1_fn_002ae318(a0, a1);
            if (d != 0) {
                av1_fn_00298cf8(d);
                d->flags &= 0x7fffffff;
            }
        }
        return;
    }
    {
        struct Node2ae *n = (struct Node2ae *)PS2_PTR(((struct Mgr2ae *)av1_g_00440f30)->head);
        while (n != 0) {
            if (n->data != 0) {
                ((struct Data2ae *)PS2_PTR(n->data))->flags &= ~0x10000000;
            }
            n = (struct Node2ae *)PS2_PTR(n->next);
        }
        n = (struct Node2ae *)PS2_PTR(((struct Mgr2ae *)av1_g_00440f30)->head);
        while (n != 0) {
            if (n->data != 0 && !((((struct Data2ae *)PS2_PTR(n->data))->flags >> 28) & 1)) {
                func_002AE948(a0, n->id);
                ((struct Data2ae *)PS2_PTR(n->data))->flags |= 0x10000000;
            }
            n = (struct Node2ae *)PS2_PTR(n->next);
        }
    }
}
