#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 gp_0042a20c;
extern u8 gp_0042a20d;
extern f32 gp_0042a210;
extern const s8 *gp_0042a268;
extern u8 g_003e7278[];
extern s32 func_00385298(const s8 *s1, const s8 *s2);
extern void func_002d53f8(u8 *a0);
extern void func_002d6238(u8 *a0, f32 f12);

struct Node {
    s32 obj; /* u8 * */
    s32 next; /* struct Node * */
};

struct Mgr {
    u8 pad[8];
    s32 buckets[32]; /* u8 * */
};

void func_002D33E0(struct Mgr *a0) {
    s32 i;

    if (!gp_0042a20c && !gp_0042a20d) {
        return;
    }

    for (i = 0; i < 32; i++) {
        u8 *bucket = (u8 *)PS2_PTR(a0->buckets[i]);
        if (bucket != 0 && g_003e7278[i] != 0) {
            struct Node *node = *(struct Node **)(bucket + 0xc);
            while (node != 0) {
                s32 match = 1;
                if (gp_0042a268 != 0) {
                    s32 done;
                    match = 0;
                    for (done = 0; !done; done++) {
                        if (gp_0042a268 != 0) {
                            if (func_00385298(gp_0042a268, *(const s8 **)(((u8 *)PS2_PTR(node->obj)) + 4)) == 0) {
                                match = 1;
                                break;
                            }
                        }
                    }
                }
                if (match) {
                    if (gp_0042a20c) {
                        func_002d53f8((u8 *)PS2_PTR(node->obj));
                    }
                    if (gp_0042a20d) {
                        func_002d6238((u8 *)PS2_PTR(node->obj), gp_0042a210);
                    }
                }
                node = (struct Node *)PS2_PTR(node->next);
            }
        }
    }
}
