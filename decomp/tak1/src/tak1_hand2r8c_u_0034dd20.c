#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00419e78[];
extern void av1_fn_0034de18(void *a0);
extern u8 av1_g_00419ef0[];
extern void av1_fn_0021d2b8(void *a0);

typedef struct Node_0034dd20 {
    u8 pad0[0x6c];
    s32 prev; /* struct Node_0034dd20 * */
    s32 next; /* struct Node_0034dd20 * */
} Node_0034dd20;

typedef struct {
    s32 f0; /* Node_0034dd20 * */
    s32 f4; /* Node_0034dd20 * */
    u8 f8;
    u8 pad9[3];
    s32 fc;
} List_0034dd20;

void func_0034DD20(void *obj, s32 flags) {
    u8 *o = (u8 *)obj;
    List_0034dd20 *list;
    *(void **)(o + 0xb0) = av1_g_00419e78;
    av1_fn_0034de18(o);
    list = (List_0034dd20 *)(o + 0xa0);
    if (list->f8 != 0U && ((List_0034dd20 *)(o + 0xa0))->f0 != 0) {
        do {
            Node_0034dd20 *n = (Node_0034dd20 *)PS2_PTR(list->f0);
            list->f0 = n->next;
            if (((Node_0034dd20 *)PS2_PTR(list->f4)) == n) {
                list->f4 = n->prev;
            } else {
                ((struct Node_0034dd20 *)PS2_PTR(n->next))->prev = n->prev;
            }
            if (list->f8 != 0U) {
                av1_fn_0021d2b8(n);
            } else {
                n->prev = 0;
                n->next = 0;
            }
            list->fc--;
        } while (list->f0 != 0);
    }
    *(void **)(o + 0x70) = av1_g_00419ef0;
    *(void **)(o + 0x5c) = av1_g_00419ef0;
    if ((flags & 1) != 0) {
        av1_fn_0021d2b8(o);
    }
}
