#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_00410e68[]; /* "Visibility: Normal" */
extern u8 av1_g_00410e80[]; /* "Visibility: Flash" */
extern u8 av1_g_00410e98[]; /* "Visibility: Show" */
extern u8 av1_g_00410eb0[]; /* "Visibility: Freeze" */
extern u8 av1_g_00429d20[]; /* "Visibility: All" */
extern u8 av1_g_00440f30[]; /* Renderer */
extern void *av1_fn_002ae140(s32 index);

typedef struct {
    s16 delta;
    s16 pad;
    s32 fn;
} TextSlot;

typedef struct {
    u8 pad_00[0x128];
    TextSlot set_text;   /* 0x128 */
} ItemTable;

typedef struct {
    u8 pad_00[0x10];
    s32 vt; /* 0x10 */
} Item;

typedef struct {
    u8 pad_00[0x84];
    u32 visibility;      /* 0x84 */
    s32 item;          /* 0x88: the menu item that shows it */
    u8 pad_8c[4];
    ps2_u128 frozen;     /* 0x90 */
} Renderer;

#define RENDERER ((Renderer *)(void *)av1_g_00440f30)

static __inline__ void item_set_text(Item *item, const void *text) {
    PS2_CALLFN(void, (void *self, const void *text), ((const ItemTable *)PS2_PTR(item->vt))->set_text.fn)((u8 *)item + ((const ItemTable *)PS2_PTR(item->vt))->set_text.delta, text);
}

/* Menu command: steps to the next visibility mode and shows its name. */
void func_002AF330(void) {
    RENDERER->visibility++;
    if (RENDERER->visibility >= 5) {
        RENDERER->visibility = 0;
    }
    if (RENDERER->item != 0) {
        switch (RENDERER->visibility) {
        default:
        case 0:
            item_set_text((Item *)PS2_PTR(RENDERER->item), av1_g_00410e68);
            break;
        case 1:
            item_set_text((Item *)PS2_PTR(RENDERER->item), av1_g_00410e80);
            break;
        case 2:
            item_set_text((Item *)PS2_PTR(RENDERER->item), av1_g_00429d20);
            break;
        case 3:
            item_set_text((Item *)PS2_PTR(RENDERER->item), av1_g_00410e98);
            break;
        case 4:
            item_set_text((Item *)PS2_PTR(RENDERER->item), av1_g_00410eb0);
            RENDERER->frozen = *(const ps2_u128 *)(const void *)((const u8 *)av1_fn_002ae140(0) + 0x8c0);
            break;
        }
    }
}
