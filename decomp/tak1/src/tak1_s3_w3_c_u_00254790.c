#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct Node254790 {
    s32 next; /* struct Node254790 * */
    u8 pad[0xc];
    u16 id;
} Node254790;

typedef struct {
    u8 pad[0x2c];
    s32 table; /* u16 * */
    u8 pad2[0x8];
    s32 head; /* Node254790 * */
} Obj254790;

extern s32 av1_fn_00254680(void *a0, void *a1, u16 a2, s16 a3);

s32 func_00254790(Obj254790 *a0, u16 a1, u16 a2, s16 a3) {
    Node254790 *node = (Node254790 *)PS2_PTR(a0->head);
    while (node != 0 && node->id != ((u16 *)PS2_PTR(a0->table))[a1]) {
        node = (struct Node254790 *)PS2_PTR(node->next);
    }
    if (node != 0) {
        return av1_fn_00254680(a0, node, a2, a3);
    }
    return 0;
}
