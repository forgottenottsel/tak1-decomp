#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u32 av1_fn_003781a8(void *a0, u8 *cur);
extern void *av1_fn_00377b58(void *a0, u32 a1, s32 a2, s32 a3);
extern void av1_fn_00377b80(void *a0, u32 sz);
extern void av1_fn_00377bf8(void *a0, u32 cnt);
extern void av1_fn_003781d8(void *a0, u8 *p, u32 a2, void *a3);

typedef struct ListNode {
    s32 next; /* struct ListNode * */
    s32 data;
} ListNode;

typedef struct Item1 {
    s32 flag;
    u32 a2;
    s32 p; /* u8 * */
} Item1;

typedef struct Sub2 {
    u32 pad;
    u32 sz;
} Sub2;

typedef struct Item2 {
    u32 pad0;
    u32 pad4;
    s32 sub; /* Sub2 * */
    s32 res;
    s32 a2;
    s32 zero;
} Item2;

typedef struct Mgr {
    s32 alloc;
    s32 list1; /* ListNode * */
    s32 ptr; /* u8 * */
    s32 list2; /* ListNode * */
} Mgr;

void func_00377E60(Mgr *mgr) {
    ListNode *node;
    ListNode *node2;
    u32 max_sz;
    u32 sz;

    max_sz = 0;
    node = (ListNode *)PS2_PTR(mgr->list1);
    while (node != (ListNode *)0) {
        Item1 *it1 = (Item1 *)PS2_PTR(node->data);
        sz = av1_fn_003781a8(mgr, (u8 *)PS2_PTR(it1->p));
        if (it1->flag != 0) {
            void *res = av1_fn_00377b58(PS2_PTR(mgr->alloc), sz, 0, (s32)it1->a2);
            av1_fn_003781d8(mgr, (u8 *)PS2_PTR(it1->p), it1->a2, res);
        } else {
            if (sz > max_sz) {
                max_sz = sz;
            }
            av1_fn_003781d8(mgr, (u8 *)PS2_PTR(it1->p), it1->a2, (void *)0);
        }
        node = (struct ListNode *)PS2_PTR(node->next);
    }

    node2 = (ListNode *)PS2_PTR(mgr->list2);
    while (node2 != (ListNode *)0) {
        Item2 *it2 = (Item2 *)PS2_PTR(node2->data);
        it2->res = PS2_ADDR(av1_fn_00377b58(PS2_PTR(mgr->alloc), ((Sub2 *)PS2_PTR(it2->sub))->sz, it2->a2, 0));
        it2->zero = 0;
        node2 = (struct ListNode *)PS2_PTR(node2->next);
    }

    sz = av1_fn_003781a8(mgr, (u8 *)PS2_PTR(mgr->ptr));
    av1_fn_003781d8(mgr, (u8 *)PS2_PTR(mgr->ptr), 0, (void *)0);
    av1_fn_00377b80(PS2_PTR(mgr->alloc), (sz > max_sz) ? sz : max_sz);
    av1_fn_00377bf8(PS2_PTR(mgr->alloc), 1);
}
