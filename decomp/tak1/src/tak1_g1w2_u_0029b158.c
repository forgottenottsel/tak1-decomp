#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#if defined(__GNUC__) && (__GNUC__ < 3) && !defined(__clang__)
typedef u32 tak_uptr_29b158;
#else
typedef uintptr_t tak_uptr_29b158;
#endif

struct Node_29b158 {
    u8 pad0[0xc4];
    s32 next; /* struct Node_29b158 * */
    s32 child0; /* struct Node_29b158 * */
    s32 child1; /* struct Node_29b158 * */
    u8 padD0[0x8];
    s32 meta; /* struct Meta_29b158 * */
};

struct Meta_29b158 {
    u8 pad0[0xc8];
    u8 bucket;
};

struct Bucket_29b158 {
    u32 pad0;
    s32 head; /* struct Node_29b158 * */
};

void func_0029B158(struct Node_29b158 *node, struct Bucket_29b158 *buckets) {
    if (((struct Meta_29b158 *)PS2_PTR(node->meta))->bucket < 0x20) {
        tak_uptr_29b158 off = (tak_uptr_29b158)((struct Meta_29b158 *)PS2_PTR(node->meta))->bucket * 8;
        struct Bucket_29b158 *b = (struct Bucket_29b158 *)(off + (tak_uptr_29b158)buckets);
        struct Node_29b158 *cur = (struct Node_29b158 *)PS2_PTR(b->head);
        if (cur == 0) {
            b->head = PS2_ADDR(node);
        } else {
            while (cur != 0) {
                if (cur->next == 0) {
                    cur->next = PS2_ADDR(node);
                    break;
                }
                cur = (struct Node_29b158 *)PS2_PTR(cur->next);
            }
        }
    }
    if (node->child0 != 0) {
        func_0029B158((struct Node_29b158 *)PS2_PTR(node->child0), buckets);
    }
    if (node->child1 != 0) {
        func_0029B158((struct Node_29b158 *)PS2_PTR(node->child1), buckets);
    }
}
