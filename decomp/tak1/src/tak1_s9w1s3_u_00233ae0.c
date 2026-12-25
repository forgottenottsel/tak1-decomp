#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s32 head; /* u8 * */
    s32 tail; /* u8 * */
    u32 unk8;
    s32 count;
} ListHeader;

typedef struct {
    s32 unk0;
    s32 unk4;
    s32 unk8;
    s32 unkC;
    s32 prev;
    s32 next;
} Node233;

extern void *av1_s9w1s3_fn_0021d158(s32);
extern void *av1_s9w1s3_fn_00245d40(s32, s32);
extern void *av1_s9w1s3_fn_0024b490(s32, s32);

void * av1_s9w1s3_00233ae0(u8 *arg0, s32 arg1, s32 arg2) {
    ListHeader *l1;
    ListHeader *l2;
    ListHeader *l3;
    Node233 *node;
    void *n1;
    void *n2;
    s32 a;
    s32 b;
    void *h3;

    node = av1_s9w1s3_fn_0021d158(0x18);
    a = *(s32 *)(arg0 + 0x6C);
    node->unk0 = arg1;
    node->unk4 = arg2;
    n1 = av1_s9w1s3_fn_0024b490(arg2, a);
    if (n1 != NULL) {
        l1 = (ListHeader *)(arg0 + 0x70);
        if (*(void **)(arg0 + 0x70) == NULL) {
            l1->tail = PS2_ADDR((u8 *)n1);
            *(void **)(arg0 + 0x70) = n1;
            *(s32 *)((u8 *)n1 + 0x48C) = 0;
            *(void **)((u8 *)n1 + 0x488) = NULL;
        } else {
            *(s32 *)((u8 *)n1 + 0x48C) = 0;
            *(u8 **)((u8 *)n1 + 0x488) = (u8 *)PS2_PTR(l1->tail);
            *(void **)(((u8 *)PS2_PTR(l1->tail)) + 0x48C) = n1;
            l1->tail = PS2_ADDR((u8 *)n1);
        }
        l1->count += 1;
    }
    b = *(s32 *)(arg0 + 0x10BC);
    node->unk8 = PS2_ADDR(n1);
    n2 = av1_s9w1s3_fn_00245d40(arg2, b);
    if (n2 != NULL) {
        l2 = (ListHeader *)(arg0 + 0x10C0);
        if (*(void **)(arg0 + 0x10C0) == NULL) {
            l2->tail = PS2_ADDR((u8 *)n2);
            *(void **)(arg0 + 0x10C0) = n2;
            *(s32 *)((u8 *)n2 + 0x10C) = 0;
            *(void **)((u8 *)n2 + 0x108) = NULL;
        } else {
            *(s32 *)((u8 *)n2 + 0x10C) = 0;
            *(u8 **)((u8 *)n2 + 0x108) = (u8 *)PS2_PTR(l2->tail);
            *(void **)(((u8 *)PS2_PTR(l2->tail)) + 0x10C) = n2;
            l2->tail = PS2_ADDR((u8 *)n2);
        }
        l2->count += 1;
    }
    h3 = *(void **)(arg0 + 0x10E4);
    l3 = (ListHeader *)(arg0 + 0x10E4);
    node->unkC = PS2_ADDR(n2);
    if (h3 == NULL) {
        l3->tail = PS2_ADDR((u8 *)node);
        *(void **)(arg0 + 0x10E4) = node;
        node->next = 0;
        node->prev = 0;
    } else {
        node->next = 0;
        node->prev = l3->tail;
        ((Node233 *)PS2_PTR(l3->tail))->next = PS2_ADDR(node);
        l3->tail = PS2_ADDR((u8 *)node);
    }
    l3->count += 1;
    return node;
}
