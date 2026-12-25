#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u32 flags; u8 pad04[0x36]; char sound[0x96]; } ItemInfo; /* 0xd0 bytes */
typedef struct { u32 count; u32 flags; s32 unused; } Slot;

typedef struct {
    s32 unused0;
    s32 last_item;    /* 0x04 */
    u8 pad08[8];
    f32 show_time;    /* 0x10 */
    s32 power;        /* 0x14 */
    Slot slots[1];    /* 0x18 */
    u8 pad24[0x2e8];
    s32 items;        /* 0x30c */
    u8 pad310[0x10];
    s32 power_item;   /* 0x320 */
    u8 pad324[0x5c];
    s32 owner;        /* 0x380 */
} Bag;

typedef struct { u8 pad[0x298]; f32 health; } Owner;

extern const char av1_g_00420b48[];
extern s32 av1_fn_00385298(const char *a, const char *b);
extern void av1_fn_001c4f00(void *bag, s32 a1, s32 a2, s32 a3);
extern void av1_fn_002881e0(const char *name, s32 owner, s32 a2);

#define ITEMS(bag) ((ItemInfo *)PS2_PTR((bag)->items))

static __inline__ u8 has_flag(u64 flags, s32 bit) { return (flags >> bit) & 1; }

/* Takes count items out of the bag, with their sound, and clears the given flags of the slot. */
void func_001C4750(Bag *bag, s32 item, u32 flags, u32 count) {
    if (count == 0) return;
    if (av1_fn_00385298(ITEMS(bag)[item].sound, av1_g_00420b48) != 0) {
        if (item != 0x14 || ((Owner *)PS2_PTR(bag->owner))->health > 0.0f)
            av1_fn_002881e0(ITEMS(bag)[item].sound, bag->owner, 0);
    }
    if (item == bag->power_item) {
        av1_fn_001c4f00(bag, 0, 0, 1);
        bag->power = 0;
        return;
    }
    if (bag->slots[item].count < count) bag->slots[item].count = 0;
    else bag->slots[item].count -= count;
    bag->slots[item].flags &= ~flags;
    if (has_flag(ITEMS(bag)[item].flags, 5)) {
        bag->last_item = item;
        bag->show_time = 3.0f;
    }
}
