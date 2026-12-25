#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s32 object;
    u8 pad_04[0x10];
    s32 next; /* 0x14, Node */
} Node;

typedef struct {
    u8 pad_00[0x14];
    s32 first; /* 0x14, Node */
} List;

/* Flags an object must have, and the mask they are compared under. */
typedef struct {
    s32 wanted;
    s32 mask;
} Filter;

extern s32 av1_g_0042ad84;       /* the List of all objects */
extern u8 av1_arr_0042c820[8]; /* the whole Filter */
extern void av1_fn_00324e20(s32 object);

/* The node after this one; the first node when there is none. */
static __inline__ s32 node_next(s32 node) {
    if (node != 0) return ((const Node *)PS2_PTR(node))->next;
    return ((const List *)PS2_PTR(av1_g_0042ad84))->first;
}

/* Clears the result, then handles every listed object that passes the filter. */
void func_0030B8F8(s32 *result) {
    const List *list = (const List *)PS2_PTR(av1_g_0042ad84);
    s32 node;

    *result = 0;
    for (node = list->first; node != 0; node = node_next(node)) {
        const Filter *filter = (const Filter *)(const void *)av1_arr_0042c820;
        s32 object = ((const Node *)PS2_PTR(node))->object;

        if ((*(const s32 *)PS2_PTR(object) & filter->mask) == filter->wanted) {
            av1_fn_00324e20(object);
        }
    }
}
