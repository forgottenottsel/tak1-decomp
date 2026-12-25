#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct Node_2a1498 {
    s32 next; /* struct Node_2a1498 * */
    s32 val;
    char name[1];
} Node_2a1498;

typedef struct {
    s32 head; /* Node_2a1498 * */
    s32 pad4;
    s32 pad8;
    s32 def;
} List_2a1498;

extern void *av1_fn_002a15c0(void *arg0, const char *arg1);
extern s32 av1_fn_003811d0(const char *s1, const char *s2);
extern s32 av1_fn_00381438(const char *s);

s32 func_002A1498(List_2a1498 *a0, const char *a1) {
    Node_2a1498 *n = (Node_2a1498 *)PS2_PTR(a0->head);
    if (a1 == (const char *)0 || a1 == (const char *)-1 || av1_fn_00381438(a1) == 0) {
        return a0->def;
    }
    while (n != (Node_2a1498 *)0 && av1_fn_003811d0(a1, n->name) != 0) {
        n = (struct Node_2a1498 *)PS2_PTR(n->next);
    }
    if (n == (Node_2a1498 *)0) {
        n = (Node_2a1498 *)av1_fn_002a15c0(a0, a1);
    }
    return n->val;
}
