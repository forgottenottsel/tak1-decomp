#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

struct Node {
    s32 next; /* struct Node * */
    u8 pad[6];
    u16 flags;
    s32 child; /* struct Node * */
};

extern void *av1_g_00441188[];
extern u8 av1_g_0042cdb0[8];
extern void av1_fn_002b80e0(u8 *p0);

void func_0028B588(void) {
    struct Node *n = (struct Node *)av1_g_00441188[0];
    while (n != 0) {
        struct Node *c;
        n->flags |= 4;
        c = (struct Node *)PS2_PTR(n->child);
        while (c != 0) {
            c->flags |= 2;
            c = (struct Node *)PS2_PTR(c->next);
        }
        n = (struct Node *)PS2_PTR(n->next);
    }
    av1_fn_002b80e0(av1_g_0042cdb0);
}
