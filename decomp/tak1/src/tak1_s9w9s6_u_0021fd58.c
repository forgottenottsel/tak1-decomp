#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void *av1_s9w9s6_g_0042cb10[4];
extern u8 av1_s9w9s6_g_0042cae0[];
extern void av1_s9w9s6_fn_0021fc78(void *a0);
extern void *av1_s9w9s6_fn_00221988(void *a0);

void av1_s9w9s6_0021fd58(u32 a0, u32 a1) {
    struct Node {
        u32 unk0;
        u32 unk4;
        s32 next; /* struct Node * */
        u32 unkC;
        u32 flags;
    };
    struct Node *p;
    struct Node *next;

    a0 &= a1;
    p = (struct Node *)av1_s9w9s6_fn_00221988(av1_s9w9s6_g_0042cae0);
    while (p != NULL) {
        if (p == (struct Node *)av1_s9w9s6_g_0042cb10[0]) {
            p = (struct Node *)PS2_PTR(p->next);
            continue;
        }
        if (a0 != (p->flags & a1)) {
            p = (struct Node *)PS2_PTR(p->next);
            continue;
        }
        next = p;
        p = (struct Node *)PS2_PTR(p->next);
        av1_s9w9s6_fn_0021fc78(next);
    }
}
