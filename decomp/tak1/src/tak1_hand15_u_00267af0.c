#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00267d70(s32 self, void *item);
extern s32 av1_fn_00268218(s32 self, s32 view, void *item, f32 *distance);
extern void av1_fn_002681f8(void *item);
extern void av1_fn_00268208(void *item);

typedef struct {
    u8 pad000[0x184];
    s32 draw;       /* 0x184 */
    u8 pad188[4];
    s32 next;       /* 0x18c */
} Item;
typedef struct { u8 pad00[0x10]; s32 first; } ItemList;

/* Draws every item of a list that can be seen, and marks the others as hidden. */
void func_00267AF0(ItemList *self, s32 view) {
    Item *item;
    for (item = (Item *)PS2_PTR(self->first); item != 0; item = (Item *)PS2_PTR(item->next)) {
        s32 hidden = 0;
        f32 distance;
        if (av1_fn_00267d70(PS2_ADDR(self), item) || !av1_fn_00268218(PS2_ADDR(self), view, item, &distance)) hidden = 1;
        if (hidden) {
            av1_fn_002681f8(item);
        } else {
            av1_fn_00268208(item);
            PS2_CALLFN(void, (Item *, f32), item->draw)(item, distance);
        }
    }
}
