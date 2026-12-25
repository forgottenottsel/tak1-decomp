#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00441550[];
extern void av1_fn_0021d098(void *a0);
extern void av1_fn_0021d2b8(void *a0);
extern void av1_fn_0021d348(void *a0);
extern void av1_fn_002b4460(void *a0);
extern void av1_fn_002b44f0(s32 a0);
extern void av1_fn_002b5280(void *a0, s32 a1);
extern void av1_fn_00380e38(void *dst, s32 val, u32 len);

struct Node_2b41a0 {
    s32 next; /* struct Node_2b41a0 * */
    s32 prev; /* struct Node_2b41a0 * */
};

struct Table_2b41a0 {
    s32 items;
    s32 count;
};

struct Pool_2b41a0 {
    s32 free_head; /* struct Node_2b41a0 * */
    s32 pad4;
    s32 table; /* struct Table_2b41a0 * */
};

struct List_2b41a0 {
    s32 head; /* struct Node_2b41a0 * */
    s32 tail; /* struct Node_2b41a0 * */
    u8 flag;
    u8 pad9[3];
    s32 count;
    struct Pool_2b41a0 pool;
};

struct Mgr_2b41a0 {
    u8 pad0[0x18];
    s32 p18;
    u8 pad1c[0xc];
    s32 list; /* struct List_2b41a0 * */
    u8 pad2c[0xa8 - 0x2c];
};

static inline void list_remove(struct List_2b41a0 *list, struct Node_2b41a0 *node) {
    list->head = node->prev;
    if (((struct Node_2b41a0 *)PS2_PTR(list->tail)) == node) {
        list->tail = node->next;
    } else {
        ((struct Node_2b41a0 *)PS2_PTR(node->prev))->next = node->next;
    }
}

static inline void pool_clear(struct Pool_2b41a0 *pool) {
    if (pool->table != 0) {
        s32 i;
        s32 n = ((struct Table_2b41a0 *)PS2_PTR(pool->table))->count;
        for (i = 0; i < n; i++) {
            u32 off = (u32)i * 4;
            void *p = *(void **)(off + (u8 *)PS2_PTR(((struct Table_2b41a0 *)PS2_PTR(pool->table))->items));
            if (p != 0) {
                av1_fn_0021d348(p);
            }
        }
        {
            struct Table_2b41a0 *t = (struct Table_2b41a0 *)PS2_PTR(pool->table);
            if (t != 0) {
                if (t->items != 0) {
                    av1_fn_0021d2b8((void **)PS2_PTR(t->items));
                }
                av1_fn_0021d2b8(t);
            }
            pool->table = 0;
        }
    }
}

#define M2B4 ((struct Mgr_2b41a0 *)av1_g_00441550)

void func_002B41A0(void) {
    struct List_2b41a0 *list;

    av1_fn_002b44f0(0);
    av1_fn_002b4460(0);
    list = (struct List_2b41a0 *)PS2_PTR(M2B4->list);
    if (list != 0) {
        while (list->head != 0) {
            struct Node_2b41a0 *node = (struct Node_2b41a0 *)PS2_PTR(list->head);
            list_remove(list, node);
            node->next = 0;
            node->prev = 0;
            list->count--;
            if (node != 0) {
                av1_fn_002b5280(node, 2);
                node->next = list->pool.free_head;
                list->pool.free_head = PS2_ADDR(node);
            }
        }
        pool_clear(&list->pool);
        if (list->flag != 0) {
            while (list->head != 0) {
                struct Node_2b41a0 *node = (struct Node_2b41a0 *)PS2_PTR(list->head);
                list_remove(list, node);
                if (list->flag != 0) {
                    if (node != 0) {
                        av1_fn_002b5280(node, 3);
                    }
                } else {
                    node->next = 0;
                    node->prev = 0;
                }
                list->count--;
            }
        }
        av1_fn_0021d2b8(list);
    }
    M2B4->list = 0;
    if (M2B4->p18 != 0) {
        av1_fn_0021d098(PS2_PTR(M2B4->p18));
    }
    av1_fn_00380e38(M2B4, 0, 0xa8);
}
