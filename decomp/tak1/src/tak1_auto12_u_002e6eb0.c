#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct Node_2e6eb0 {
    u8 pad0[0x2c];
    s32 prev[2]; /* struct Node_2e6eb0 * */
    s32 next[2]; /* struct Node_2e6eb0 * */
} Node_2e6eb0;

typedef struct {
    u8 pad0[0x14];
    s32 head[2]; /* Node_2e6eb0 * */
    s32 tail[2]; /* Node_2e6eb0 * */
} List_2e6eb0;

void func_002E6EB0(List_2e6eb0 *l, Node_2e6eb0 *n) {
    u32 i;
    for (i = 0; i < 2; i++) {
        if (((Node_2e6eb0 *)PS2_PTR(l->head[i])) == n) {
            l->head[i] = n->next[i];
        } else {
            ((struct Node_2e6eb0 *)PS2_PTR(n->prev[i]))->next[i] = n->next[i];
        }
        if (((Node_2e6eb0 *)PS2_PTR(l->tail[i])) == n) {
            l->tail[i] = n->prev[i];
        } else {
            ((struct Node_2e6eb0 *)PS2_PTR(n->next[i]))->prev[i] = n->prev[i];
        }
        n->prev[i] = 0;
        n->next[i] = 0;
    }
}
