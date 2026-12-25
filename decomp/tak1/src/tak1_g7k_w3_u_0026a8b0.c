#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00444350[];
extern void av1_fn_00269388(void *a0, s32 a1);
extern void av1_fn_002c4888(u8 *a0, u8 *a1);
extern void av1_fn_00380e38(void *dst, s32 val, u32 len);

typedef struct Node26A8B0 {
    u8 pad0[0x54];
    s32 prev; /* struct Node26A8B0 * */
    s32 next; /* struct Node26A8B0 * */
} Node26A8B0;

typedef struct List26A8B0 {
    s32 head; /* Node26A8B0 * */
    s32 tail; /* Node26A8B0 * */
    s32 pad8;
    s32 count;
} List26A8B0;

typedef struct Obj26A8B0 {
    s32 arr; /* u8 * */
    s32 count;
    s32 cap;
    s32 pad0c;
    u8 flag;
    u8 pad11[3];
    List26A8B0 list;
} Obj26A8B0;

void func_0026A8B0(void *a0)
{
    Obj26A8B0 *self = (Obj26A8B0 *)a0;
    Node26A8B0 *node = (Node26A8B0 *)PS2_PTR(self->list.head);
    s32 i;

    if (node != 0) {
        List26A8B0 *list = &self->list;
        do {
            Node26A8B0 *cur = node;
            node = (struct Node26A8B0 *)PS2_PTR(node->next);
            if (((Node26A8B0 *)PS2_PTR(self->list.head)) == cur) {
                self->list.head = cur->next;
            } else {
                ((struct Node26A8B0 *)PS2_PTR(cur->prev))->next = cur->next;
            }
            if (((Node26A8B0 *)PS2_PTR(list->tail)) == cur) {
                list->tail = cur->prev;
            } else {
                ((struct Node26A8B0 *)PS2_PTR(cur->next))->prev = cur->prev;
            }
            cur->prev = 0;
            cur->next = 0;
            list->count--;
            if (cur != 0) {
                av1_fn_00269388(cur, 3);
            }
        } while (node != 0);
    }

    for (i = 0; i < self->count; i++) {
        av1_fn_002c4888(av1_g_00444350, ((u8 *)PS2_PTR(self->arr)) + i * 8);
    }

    if (self->flag != 0) {
        if (self->arr != 0) {
            av1_fn_00380e38((u8 *)PS2_PTR(self->arr), 0, (u32)(self->cap << 3));
        }
    }
    self->count = 0;
}
