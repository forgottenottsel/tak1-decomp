#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002ac0c0(void);
extern u8 av1_g_004413d8[];

typedef struct Node_2abd00 {
    s32 next; /* struct Node_2abd00 * */
    u8 pad[0xc4];
    s32 fc8;
} Node_2abd00;

typedef struct {
    u32 f0;
    s32 head; /* Node_2abd00 * */
    u8 pad[0x1c];
    u8 f24;
} G_2abd00;

void func_002ABD00(void) {
    Node_2abd00 *n;
    av1_fn_002ac0c0();
    for (n = (Node_2abd00 *)PS2_PTR(((G_2abd00 *)(void *)av1_g_004413d8)->head); n != 0; n = (struct Node_2abd00 *)PS2_PTR(n->next)) {
        n->fc8 = 0;
    }
    ((G_2abd00 *)(void *)av1_g_004413d8)->f24 = 1;
}
