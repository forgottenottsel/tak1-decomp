#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad[8];
    s16 adj;
    u16 pada;
    s32 fn;
} Vt_2e64f8;

typedef struct Node_2e64f8 {
    s32 free_next; /* struct Node_2e64f8 * */
    u32 pad4;
    s32 vt; /* Vt_2e64f8 * */
    s32 prev; /* struct Node_2e64f8 * */
    s32 next; /* struct Node_2e64f8 * */
} Node_2e64f8;

typedef struct {
    s32 head; /* Node_2e64f8 * */
    s32 tail; /* Node_2e64f8 * */
    u32 pad8;
    s32 count;
} List_2e64f8;

typedef struct {
    u8 pad[0x3c];
    List_2e64f8 list;
    s32 free; /* Node_2e64f8 * */
} Pool_2e64f8;

void func_002E64F8(Pool_2e64f8 *self, Node_2e64f8 *n) {
    List_2e64f8 *l;
    if (n == 0) {
        return;
    }
    l = &self->list;
    if (((Node_2e64f8 *)PS2_PTR(self->list.head)) == n) {
        self->list.head = n->next;
    } else {
        ((struct Node_2e64f8 *)PS2_PTR(n->prev))->next = n->next;
    }
    if (((Node_2e64f8 *)PS2_PTR(l->tail)) == n) {
        l->tail = n->prev;
    } else {
        ((struct Node_2e64f8 *)PS2_PTR(n->next))->prev = n->prev;
    }
    n->prev = 0;
    n->next = 0;
    l->count--;
    if (n != 0) {
        PS2_CALLFN(void, (void *self, s32 flags), ((Vt_2e64f8 *)PS2_PTR(n->vt))->fn)((u8 *)n + ((Vt_2e64f8 *)PS2_PTR(n->vt))->adj, 2);
        n->free_next = self->free;
        self->free = PS2_ADDR(n);
    }
}
