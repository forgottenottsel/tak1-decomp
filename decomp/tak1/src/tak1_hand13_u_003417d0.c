#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* An entry of a class's table of functions: what to add to the object, and the function. */
typedef struct {
    s16 offset;
    s16 pad2;
    u32 call;
} Method;

typedef struct Item {
    s32 pad000;
    s32 first;     /* 0x004: of the items in it */
    s32 next;      /* 0x008 */
    u8 pad00c[0x194];
    s32 methods;        /* 0x1a0 */
} Item;

#define ARRANGE 70
#define BOUNDS 71

/* Widens the bounds until all the items in this one fit. */
void func_003417D0(Item *item, f32 *left, f32 *top, f32 *right, f32 *bottom) {
    f32 item_left;
    f32 item_top;
    f32 item_right;
    f32 item_bottom;

    PS2_CALLFN(void, (void *), ((Method *)PS2_PTR(item->methods))[ARRANGE].call)((u8 *)item + ((Method *)PS2_PTR(item->methods))[ARRANGE].offset);
    for (item = (struct Item *)PS2_PTR(item->first); item; item = (struct Item *)PS2_PTR(item->next)) {
        PS2_CALLFN(void, (void *, f32 *, f32 *, f32 *, f32 *), ((Method *)PS2_PTR(item->methods))[BOUNDS].call)((u8 *)item + ((Method *)PS2_PTR(item->methods))[BOUNDS].offset, &item_left, &item_top, &item_right, &item_bottom);
        if (item_left < *left) *left = item_left;
        if (*top > item_top) *top = item_top;
        if (*right < item_right) *right = item_right;
        if (*bottom < item_bottom) *bottom = item_bottom;
    }
}
