#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct Vt34B260 {
    u8 pad0[0x18];
    s16 off18;
    u16 pad1;
    s32 fn1c;
    u8 pad2[0x8];
    s16 off28;
    u16 pad3;
    s32 fn2c;
} Vt34B260;

typedef struct Node34B260 {
    u8 pad0[0x34];
    s32 prev; /* struct Node34B260 * */
    s32 next; /* struct Node34B260 * */
    s32 vt; /* Vt34B260 * */
} Node34B260;

typedef struct InnerList34B260 {
    s32 head; /* Node34B260 * */
    s32 tail; /* Node34B260 * */
    u8 flag;
    u8 pad1[3];
    s32 count;
} InnerList34B260;

typedef struct List34B260 {
    u8 pad0[0x1c4];
    InnerList34B260 inner;
} List34B260;

s32 func_0034B260(List34B260 *list, Node34B260 *node, s32 defer) {
    if (node == 0) {
        return 0;
    }
    if (defer == 0) {
        InnerList34B260 *l = &list->inner;
        if (((Node34B260 *)PS2_PTR(l->head)) == node) {
            l->head = node->next;
        } else {
            ((struct Node34B260 *)PS2_PTR(node->prev))->next = node->next;
        }
        if (((Node34B260 *)PS2_PTR(l->tail)) == node) {
            l->tail = node->prev;
        } else {
            ((struct Node34B260 *)PS2_PTR(node->next))->prev = node->prev;
        }
        if (l->flag != 0) {
            if (node != 0) {
                PS2_CALLFN(void, (void *, s32), ((Vt34B260 *)PS2_PTR(node->vt))->fn2c)((u8 *)node + ((Vt34B260 *)PS2_PTR(node->vt))->off28, 3);
            }
        } else {
            node->prev = 0;
            node->next = 0;
        }
        l->count--;
    } else {
        PS2_CALLFN(s32, (void *), ((Vt34B260 *)PS2_PTR(node->vt))->fn1c)((u8 *)node + ((Vt34B260 *)PS2_PTR(node->vt))->off18);
    }
    return 1;
}
