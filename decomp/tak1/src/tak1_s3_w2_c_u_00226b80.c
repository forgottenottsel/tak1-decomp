#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

struct VEntry {
    s16 delta;
    s16 idx;
    s32 fn;
};

struct Node {
    u32 pad0;
    s32 next; /* struct Node * */
    u32 pad8;
    s32 vt; /* u8 * */
};

struct List {
    u8 pad0[0x10];
    s32 head; /* struct Node * */
};

struct Node *func_00226B80(struct List *a0, s32 a1) {
    struct Node *n;
    if (a0->head == 0) {
        return 0;
    } else {
        n = (struct Node *)PS2_PTR(a0->head);
        while (n != 0) {
            struct VEntry *ve = (struct VEntry *)(((u8 *)PS2_PTR(n->vt)) + 0x28);
            if (PS2_CALLFN(s32, (u8 *self), ve->fn)((u8 *)n + ve->delta) == a1) {
                return n;
            }
            n = (struct Node *)PS2_PTR(n->next);
            if (n == ((struct Node *)PS2_PTR(a0->head))) {
                return 0;
            }
        }
    }
    return 0;
}
