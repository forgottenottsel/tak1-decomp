#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
extern u8 *av1_fn_0021d158(s32 a0);
extern s32 av1_fn_003688a8(const char *name);
extern void av1_fn_0038131c(char *dst, const char *src);
struct Node { char name[0x80]; u8 flag; s32 prev; s32 next; };
struct List { s32 head; s32 tail; u32 pad; s32 count; };
struct Obj { u32 pad; struct List list; };
static inline void list_push(struct List *l, struct Node *n, s32 flag) {
    struct Node *h = (struct Node *)PS2_PTR(l->head);
    n->flag = (u8)flag;
    if (h == 0) {
        l->tail = PS2_ADDR(n);
        l->head = PS2_ADDR(n);
        n->next = 0;
        n->prev = 0;
    } else {
        n->next = 0;
        n->prev = l->tail;
        ((struct Node *)PS2_PTR(l->tail))->next = PS2_ADDR(n);
        l->tail = PS2_ADDR(n);
    }
    l->count++;
}
s32 func_003682B8(struct Obj *obj, const char *name, s32 flag) {
    struct Node *n;
    if (!av1_fn_003688a8(name)) return 0;
    n = (struct Node *)av1_fn_0021d158(0x8c);
    if (n == 0) return 0;
    av1_fn_0038131c(n->name, name);
    list_push(&obj->list, n, flag);
    return 1;
}
