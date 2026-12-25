#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00440f70[];
extern u8 av1_g_70002300[];
extern s32 av1_fn_002af1c8(s32 a0);
extern void av1_fn_00394d68(f32 f12, void *a0);

typedef struct Node {
    s32 obj; /* u8 * */
    u8 pad[0x0c];
    s32 next; /* struct Node * */
} Node;

typedef struct Scene {
    u8 pad00[0x8dc];
    s32 count[4];
    s32 mode[4];
} Scene;

void func_003956E0(Scene *a0, s32 a1) {
    s32 start;
    s32 end;
    s32 step;
    s32 i;
    Node *node;

    if (av1_fn_002af1c8(a1) == 0) {
        return;
    }

    switch (a0->mode[a1]) {
    default:
    case 0:
        end = -1;
        start = a0->count[a1] - 1;
        step = -1;
        break;
    case 1:
        start = 0;
        end = a0->count[a1];
        step = 1;
        break;
    }

    for (i = start; i != end; i += step) {
        for (node = ((Node **)((u8 **)av1_g_00440f70)[a1])[i]; node != (Node *)0; node = (struct Node *)PS2_PTR(node->next)) {
            u8 *obj = (u8 *)PS2_PTR(node->obj);
            f32 *m = (f32 *)av1_g_70002300;
            av1_fn_00394d68(-(m[2] * *(f32 *)(obj + 0x40) + m[6] * *(f32 *)(obj + 0x44) + m[10] * *(f32 *)(obj + 0x48) + m[14]), obj);
        }
    }
}
