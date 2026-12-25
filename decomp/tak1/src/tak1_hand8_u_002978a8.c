#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002912b0(s32 anim, s32 is_current, f32 dt);
extern u8 av1_g_00440f30[];

typedef struct {
    s16 this_delta;
    s16 index;
    s32 fn;
} VSlot;

typedef struct {
    u8 pad0[0x78];
    s32 anim; /* 0x78 */
    u8 pad7c[0x18];
    s32 owner; /* 0x94 */
    u8 pad98[0x18];
} Entry; /* 0xb0 bytes */

typedef struct {
    s32 pad0;
    s32 count; /* 0x04 */
    s32 pad8;
    s32 entries; /* 0x0c */
    u8 active;   /* 0x10 */
} EntryList;

#define ENTRIES(list) ((Entry *)PS2_PTR((list)->entries))

/* Advances every entry's animation, notes whether any is still running, and updates each entry's object. */
void func_002978A8(EntryList *list, f32 dt) {
    s32 i;

    list->active = 0;
    for (i = 0; i < list->count; i++) {
        u8 *game = av1_g_00440f30;
        s32 anim;
        VSlot *slot;
        list->active = list->active ||
            av1_fn_002912b0(ENTRIES(list)[i].anim,
                            *(s32 *)PS2_PTR(ENTRIES(list)[i].owner + 0xc) == *(s32 *)(game + 0x78), dt);
        anim = ENTRIES(list)[i].anim;
        slot = (VSlot *)PS2_PTR(*(s32 *)PS2_PTR(anim) + 0x20);
        PS2_CALLFN(void, (s32, Entry *), slot->fn)(anim + slot->this_delta, &ENTRIES(list)[i]);
    }
}
