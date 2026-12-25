#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u32 av1_g_0042c984[];
extern u32 av1_gp_0042c980;
extern u8 *av1_fn_002be098(void *a0, void *a1);
extern u8 *av1_g_0042ad84[];
extern void av1_fn_002bdf98(void *a0, void *a1, s32 a2);

struct Node1609B8 {
    s32 key; /* u8 * */
    u8 pad[0x10];
    s32 next; /* struct Node1609B8 * */
};

static inline u8 list_has_1609b8(u8 *obj) {
    struct Node1609B8 *n = *(struct Node1609B8 **)(av1_g_0042ad84[0] + 0x14);
    while (n != 0) {
        if (obj == ((u8 *)PS2_PTR(n->key))) {
            return 1;
        }
        n = (struct Node1609B8 *)PS2_PTR(n->next);
    }
    return 0;
}

void av1_gp1_001609b8(void *a0, void *a1) {
    u8 *obj = av1_fn_002be098(a0, a1);
    u8 found = list_has_1609b8(obj);

    if (found) {
        if ((*(u32 *)obj & av1_g_0042c984[0]) == av1_gp_0042c980 && obj[0x660] != 0) {
            found = 0;
        }
    }
    av1_fn_002bdf98(a0, a1, found);
}
