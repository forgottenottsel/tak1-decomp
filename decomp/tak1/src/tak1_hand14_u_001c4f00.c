#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u32 flags; u8 pad04[0xcc]; } ItemInfo; /* 0xd0 bytes */
typedef struct { s32 count; u32 flags; s32 unused; } Slot;

typedef struct {
    u8 pad000[0x18];
    Slot slots[63];   /* 0x18 */
    s32 items;        /* 0x30c */
    u8 pad310[0x10];
    s32 power_item;   /* 0x320 */
    u32 power_flags;  /* 0x324 */
    u8 pad328[0x58];
    s32 owner;        /* 0x380 */
} Bag;

typedef struct { s16 adjust; s16 index; s32 call; } Method;
typedef struct { s32 unk0; s32 vtable; } Listener;
typedef struct { u8 pad000[0x424]; s32 listener; } Owner;

extern void av1_fn_001be308(s32 owner, s32 a1);
extern void av1_fn_001be468(s32 owner, s32 a1);
extern s32 av1_fn_001c2db8(s32 shifter, s32 form);

#define ITEMS(bag) ((ItemInfo *)PS2_PTR((bag)->items))
#define SHIFTER(bag) ((bag)->owner + 0x40d0)

static __inline__ u8 has_flag(u64 flags, s32 bit) { return (flags >> bit) & 1; }

/* Is there one of the item, with any of the flags if flags are given? */
static __inline__ s32 has_item(const Bag *bag, s32 item, u32 flags) {
    return bag->slots[item].count != 0 && (flags == 0 || (bag->slots[item].flags & flags) != 0);
}

static __inline__ void put_power_back(Bag *bag) {
    bag->slots[bag->power_item].count++;
    bag->slots[bag->power_item].flags |= bag->power_flags;
}

static __inline__ void take_out(Bag *bag, s32 item, u32 flags) {
    bag->slots[item].count--;
    bag->slots[item].flags &= ~flags;
}

/* Tells the owner's listener that nothing is held any more. */
static __inline__ void notify(const Bag *bag) {
    s32 event = 0;
    s32 listener = ((const Owner *)PS2_PTR(bag->owner))->listener;
    const Method *m = (const Method *)PS2_PTR(((const Listener *)PS2_PTR(listener))->vtable + 8);
    PS2_CALLFN(void, (s32, s32 *), m->call)(listener + m->adjust, &event);
}

/* Drops the owner's current pose and changes its form. */
static __inline__ s32 change_form(const Bag *bag, s32 form) {
    av1_fn_001be308(bag->owner, 0);
    av1_fn_001be468(bag->owner, 0);
    return av1_fn_001c2db8(SHIFTER(bag), form);
}

/* Makes an item the active power, if the bag has it and the owner can change form; the old one goes back unless lost. */
s32 func_001C4F00(Bag *bag, s32 item, u32 flags, s32 lost) {
    if (item == bag->power_item && (flags == 0 || flags == bag->power_flags)) return 1;
    if (item != 0) {
        u8 has = has_item(bag, item, flags);
        if (!has) return 0;
    }
    if (item != bag->power_item) {
        switch (item) {
        case 0:
            if (!av1_fn_001c2db8(SHIFTER(bag), 0)) return 0;
            break;
        case 0x14:
            if (!change_form(bag, 1)) return 0;
            notify(bag);
            break;
        case 0x18:
            if (!change_form(bag, 2)) return 0;
            break;
        case 0x1a:
            if (!change_form(bag, 3)) return 0;
            break;
        case 0x1f:
            if (!change_form(bag, 4)) return 0;
            break;
        case 0x20:
            if (!change_form(bag, 5)) return 0;
            break;
        case 0x21:
            if (!change_form(bag, 6)) return 0;
            break;
        case 0x22:
            if (!change_form(bag, 7)) return 0;
            break;
        case 0x23:
            if (!change_form(bag, 8)) return 0;
            break;
        case 0x25:
            if (!change_form(bag, 9)) return 0;
            break;
        default:
            return 0;
        }
    }
    if (!lost && has_flag(ITEMS(bag)[bag->power_item].flags, 1)) put_power_back(bag);
    if (item != 0) take_out(bag, item, flags);
    bag->power_item = item;
    bag->power_flags = flags;
    return 1;
}
