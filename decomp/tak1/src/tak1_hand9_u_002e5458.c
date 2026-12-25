#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s32 p; s32 n; } PtrArray;
typedef struct { s32 x; s32 y; s32 a; } ArrayOwner;
typedef struct { s32 a; s32 b; s16 off; s16 idx; s32 fn; } NodeVtable;
typedef struct ListNode { s32 a; s32 b; s32 vt; s32 prev; s32 next; } ListNode;
typedef struct { s32 head; s32 tail; u8 owns_nodes; s32 n; } NodeList;
typedef struct { s32 a; s32 b; s32 vt; } BaseObj;
typedef struct { s32 p; ArrayOwner array0; u8 p0[0x14]; BaseObj base0; BaseObj base1; NodeList l; ArrayOwner array1; } Object;
extern void av1_fn_0021d348(void *a0);
extern void av1_fn_0021d2b8(void *a0);
extern void av1_fn_002ded78(void *a0, s32 a1);
extern const u8 av1_g_00414050[];
static __inline__ void *array_at(ArrayOwner *h, s32 i) { void **e = &((void **)PS2_PTR(((PtrArray *)PS2_PTR(h->a))->p))[i]; return *e; }
static __inline__ void array_clear(ArrayOwner *h) {
    if (h->a != 0) {
        s32 i;
        s32 n = ((PtrArray *)PS2_PTR(h->a))->n;
        for (i = 0; i < n; i++) {
            if (array_at(h, i) != 0) av1_fn_0021d348(array_at(h, i));
        }
        {
            PtrArray *a = (PtrArray *)PS2_PTR(h->a);
            if (a != 0) {
                if (a->p != 0) av1_fn_0021d2b8((void **)PS2_PTR(a->p));
                av1_fn_0021d2b8(a);
            }
        }
        h->a = 0;
    }
}
static __inline__ void list_remove(NodeList *l, ListNode *x) {
    l->head = x->next;
    if (((ListNode *)PS2_PTR(l->tail)) == x) l->tail = x->prev;
    else ((struct ListNode *)PS2_PTR(x->next))->prev = x->prev;
    if (l->owns_nodes) {
        if (x != 0) PS2_CALLFN(void, (s32, s32), ((const NodeVtable *)PS2_PTR(x->vt))->fn)(PS2_ADDR(x) + ((const NodeVtable *)PS2_PTR(x->vt))->off, 3);
    } else {
        x->prev = 0;
        x->next = 0;
    }
    l->n--;
}
static __inline__ void list_clear(NodeList *l) {
    if (l->owns_nodes) {
        while (l->head != 0) list_remove(l, (ListNode *)PS2_PTR(l->head));
    }
}
static __inline__ void base_destroy(BaseObj *b) { b->vt = PS2_ADDR(av1_g_00414050); av1_fn_002ded78(b, 2); }

/* Destructor: frees both owned pointer arrays, empties the node list, destroys two members, then frees the object if bit 0 is set. */
void func_002E5458(Object *o, s32 flags) {
    array_clear(&o->array1);
    list_clear(&o->l);
    base_destroy(&o->base1);
    base_destroy(&o->base0);
    array_clear(&o->array0);
    if (flags & 1) av1_fn_0021d2b8(o);
}
