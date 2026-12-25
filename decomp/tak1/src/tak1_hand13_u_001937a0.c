#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct Node {
    s32 child;           /* 0x0 */
    u8 pad004[0x18c];
    s32 next;            /* 0x190 */
} Node;

extern void av1_fn_0023e978(s32 emitter, s32 on);
extern void av1_fn_002dba68(s32 model, void *low, void *high, s32 flags);
extern void av1_fn_00285668(ps2_u128 low, ps2_u128 high, s32 a, s32 b, s32 kind);
extern void av1_fn_002e1290(s32 node, s32 index, s32 single);
extern void av1_fn_002ed828(s32 node, s32 index, s32 single);
extern u32 av1_g_0043f9b4;

#define S32AT(p, off) (*(s32 *)PS2_PTR((p) + (off)))

/* The node after this one: its child if it has one, else its neighbour. */
static __inline__ s32 node_next(s32 node) {
    const Node *n = (const Node *)PS2_PTR(node);
    if (n->child != 0) return n->child;
    return n->next;
}

/* Number of nodes in a model. */
static __inline__ s32 node_count(s32 model) {
    s32 node = S32AT(model, 0);
    s32 count = 0;
    while (node != 0) {
        count++;
        node = node_next(node);
    }
    return count;
}

/* Debug aid: draws the object's box, then highlights its nodes in turn, a step every 1.5 s. */
void func_001937A0(s32 self) {
    ps2_u128 low, high;
    s32 count;
    u32 step;
    if (*(u8 *)PS2_PTR(self + 0x4e4) != 0) av1_fn_0023e978(self + 0x190, 0);
    if (S32AT(self, 0xbc) == 0) return;
    av1_fn_002dba68(S32AT(self, 0xbc), &low, &high, 0);
    av1_fn_00285668(low, high, 0, 0, 6);
    count = node_count(S32AT(self, 0xbc));
    if (count == 0) return;
    step = av1_g_0043f9b4 / 1500 % (u32)(count * 2 + 3);
    if (step == 0) {
        s32 node, i;
        for (node = S32AT(S32AT(self, 0xbc), 0), i = 0; node != 0; node = node_next(node)) av1_fn_002e1290(node, i++, 0);
    } else if (step == 1) {
        s32 node, i;
        for (node = S32AT(S32AT(self, 0xbc), 0), i = 0; node != 0; node = node_next(node)) av1_fn_002ed828(node, i++, 0);
    } else if (step != 2) {
        step -= 3;
        if ((step & 1) == 0) {
            s32 node, i;
            step >>= 1;
            for (node = S32AT(S32AT(self, 0xbc), 0), i = 0; node != 0; i++, node = node_next(node)) {
                if (step == (u32)i) {
                    av1_fn_002e1290(node, i, 1);
                    return;
                }
            }
        } else {
            s32 node, i;
            step >>= 1;
            for (node = S32AT(S32AT(self, 0xbc), 0), i = 0; node != 0; i++, node = node_next(node)) {
                if (step == (u32)i) {
                    av1_fn_002ed828(node, i, 1);
                    return;
                }
            }
        }
    }
}
