#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 *av1_g_0042b988;
extern u8 av1_g_003ff5b0[];
extern u8 av1_g_00422ef8[];
extern void av1_fn_0014c2c8(void *a0, s32 a1);
extern void av1_fn_0021d2b8(void *a0);
extern void av1_fn_0021d348(void *a0);
extern void av1_fn_002c3688(void *obj, s32 flags);
extern s32 av1_fn_0034ab30(void *a0, const u8 *a1);
extern void av1_fn_0034b260(void *a0, void *a1, s32 a2);

struct Node_14dcf8 {
    s32 next; /* struct Node_14dcf8 * */
    s32 prev; /* struct Node_14dcf8 * */
};

struct Table_14dcf8 {
    s32 items;
    s32 count;
};

struct Pool_14dcf8 {
    s32 free_head; /* struct Node_14dcf8 * */
    s32 pad4;
    s32 table; /* struct Table_14dcf8 * */
};

struct List_14dcf8 {
    s32 head; /* struct Node_14dcf8 * */
    s32 tail; /* struct Node_14dcf8 * */
    u8 flag;
    u8 pad9[3];
    s32 count;
    struct Pool_14dcf8 pool;
};

struct Self_14dcf8 {
    u8 pad0[0x18];
    s32 vt;
    struct List_14dcf8 list;
    u8 pad38[4];
    s32 f3c;
};

static inline void list_remove(struct List_14dcf8 *list, struct Node_14dcf8 *node) {
    list->head = node->prev;
    if (((struct Node_14dcf8 *)PS2_PTR(list->tail)) == node) {
        list->tail = node->next;
    } else {
        ((struct Node_14dcf8 *)PS2_PTR(node->prev))->next = node->next;
    }
}

static inline void pool_clear(struct Pool_14dcf8 *pool) {
    if (pool->table != 0) {
        s32 i;
        s32 n = ((struct Table_14dcf8 *)PS2_PTR(pool->table))->count;
        for (i = 0; i < n; i++) {
            u32 off = (u32)i * 4;
            void *p = *(void **)(off + (u8 *)PS2_PTR(((struct Table_14dcf8 *)PS2_PTR(pool->table))->items));
            if (p != 0) {
                av1_fn_0021d348(p);
            }
        }
        {
            struct Table_14dcf8 *t = (struct Table_14dcf8 *)PS2_PTR(pool->table);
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

void func_0014DCF8(struct Self_14dcf8 *self, s32 flags) {
    struct List_14dcf8 *list = &self->list;

    self->vt = PS2_ADDR(av1_g_003ff5b0);
    av1_fn_0034b260(av1_g_0042b988, PS2_PTR(self->f3c), 0);
    self->f3c = 0;
    av1_fn_0034ab30(av1_g_0042b988, av1_g_00422ef8);

    while (list->head != 0) {
        struct Node_14dcf8 *node = (struct Node_14dcf8 *)PS2_PTR(list->head);
        list_remove(list, node);
        node->next = 0;
        node->prev = 0;
        list->count--;
        if (node != 0) {
            av1_fn_0014c2c8(node, 2);
            node->next = list->pool.free_head;
            list->pool.free_head = PS2_ADDR(node);
        }
    }
    pool_clear(&list->pool);
    if (list->flag != 0) {
        while (list->head != 0) {
            struct Node_14dcf8 *node = (struct Node_14dcf8 *)PS2_PTR(list->head);
            list_remove(list, node);
            if (list->flag != 0) {
                if (node != 0) {
                    av1_fn_0014c2c8(node, 3);
                }
            } else {
                node->next = 0;
                node->prev = 0;
            }
            list->count--;
        }
    }
    av1_fn_002c3688(self, flags);
}
