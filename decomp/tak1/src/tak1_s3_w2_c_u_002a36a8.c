#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

struct Node {
    u32 pad0;
    volatile u32 flags;
    u8 pad8[0xb8];
    s32 next; /* struct Node * */
};

struct State {
    u8 pad0[0xcc];
    s32 head; /* struct Node * */
    u8 pad[0x65];
    u8 mode;
};

extern u8 av1_g_00440d10[];
extern void av1_fn_002a8da8(void *n);

void func_002A36A8(void) {
    struct Node *n = (struct Node *)PS2_PTR(((struct State *)av1_g_00440d10)->head);
    while (n != 0) {
        struct Node *cur = n;
        n = (struct Node *)PS2_PTR(n->next);
        if ((((struct State *)av1_g_00440d10)->mode == 0 || (cur->flags & 0x20000) != 0) && (cur->flags & 0x40) != 0) {
            av1_fn_002a8da8(cur);
        }
    }
}
