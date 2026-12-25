#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00144710(s32 weapon); /* sets up a weapon of the first kind */
extern s32 av1_fn_0014b808(s32 weapon); /* sets up a weapon of the second kind */
extern s32 av1_fn_0021d158(s32 size); /* new */
extern s32 av1_fn_0021d208(s32 size); /* malloc */
extern void av1_fn_0021d2b8(s32 memory); /* free */
extern s32 av1_fn_002c4808(const void *folder, s32 name, s32 a2, s32 a3); /* loads a file */
extern void av1_fn_00380c84(s32 to, s32 from, s32 size); /* memcpy */
extern void av1_fn_00380d34(s32 to, s32 from, s32 size); /* memmove */
extern void av1_fn_00380e38(s32 to, s32 value, s32 size); /* memset */
extern void av1_fn_003836b8(s32 items, s32 count, s32 size, const void *compare); /* qsort */
extern u8 av1_g_00151de8[]; /* compares two weapons */
extern u8 av1_g_00422fa0[]; /* "WEAPONS\\" */
extern s32 av1_gp_00421f38; /* the game being played */

typedef struct {
    s16 delta;
    s16 index;
    s32 fn;
} Method;

/* A list that grows when it is full. */
typedef struct {
    s32 items;
    s32 count;
    s32 room;
    s32 growth;
    u8 is_cleared;
} List;

/* A list item, copied without taking it to be aligned. */
typedef struct {
    s32 value;
} __attribute__((packed)) Item;

/* What the level says about a weapon. */
typedef struct {
    s32 file;
    s32 kind;
    u64 levels; /* one bit for each level that has it */
    u8 settings[8];
    s32 model;
    u8 pad_001c[0x44];
} WeaponInfo;

typedef struct {
    s32 list;
} Weapons;

typedef struct {
    u8 pad_0000[0x21c];
    s32 state;
} Session;

typedef struct {
    u8 pad_0000[0x4];
    s32 level;
} GameState;

typedef struct {
    u8 pad_0000[0x18];
    Method set_up;
} WeaponVtbl;

typedef struct {
    u8 pad_0000[0x60];
    s32 vtbl;
} Weapon;

static __inline__ List *list(const Weapons *self) { return (List *)PS2_PTR(self->list); }

static __inline__ s32 current_level(void) {
    return ((const GameState *)PS2_PTR(((const Session *)PS2_PTR(av1_gp_00421f38))->state))->level;
}

static __inline__ void set_up(Weapon *self, const u8 *settings) {
    const Method *method = &((const WeaponVtbl *)PS2_PTR(self->vtbl))->set_up;
    PS2_CALLFN(void, (void *, const u8 *), method->fn)((u8 *)self + method->delta, settings);
}

/* Puts an item into a list; gives whether there was memory for it. */
static __inline__ u8 insert(List *self, s32 at, const void *item) {
    s32 place;
    s32 after;
    if (self->count == self->room) {
        s32 old_size = at * 4;
        s32 size = (at + self->growth) * 4;
        s32 items = av1_fn_0021d208(size);
        if (!items) return 0;
        if (self->items) {
            av1_fn_00380c84(items, self->items, old_size);
            if (self->items) av1_fn_0021d2b8(self->items);
        }
        self->items = items;
        self->room += self->growth;
        if (self->is_cleared) av1_fn_00380e38(items + old_size, 0, size - old_size);
    }
    place = self->items + at * 4;
    after = self->count - at;
    if (after) av1_fn_00380d34(place + 4, place, after * 4);
    *(Item *)PS2_PTR(place) = *(const Item *)item;
    self->count++;
    return 1;
}

static __inline__ s32 item_at(const List *self, s32 at) {
    if (at >= self->count) return 0;
    return self->items + at * 4;
}

static __inline__ void sort(const List *self, const void *compare) {
    s32 count = self->count;
    if (count) av1_fn_003836b8(item_at(self, 0), count, 4, compare);
}

/* Makes the weapons that the current level has and sorts them; gives whether there was memory for all. */
s32 func_00151A38(Weapons *self, WeaponInfo *infos, u32 count) {
    u64 level;
    u32 i;
    if (!count) return 1;
    level = (u64)1 << current_level();
    for (i = 0; i < count; i++) {
        s32 weapon;
        s32 item;
        if (!(infos[i].levels & level)) continue;
        if (infos[i].file) infos[i].model = *(const s32 *)PS2_PTR(av1_fn_002c4808(av1_g_00422fa0, infos[i].file, 0, 0));
        else infos[i].model = 0;
        weapon = 0;
        switch (infos[i].kind) {
        case 0:
            weapon = av1_fn_00144710(av1_fn_0021d158(0xb0));
            break;
        case 1:
            weapon = av1_fn_0014b808(av1_fn_0021d158(0x110));
            break;
        }
        if (!weapon) return 0;
        set_up((Weapon *)PS2_PTR(weapon), infos[i].settings);
        item = weapon;
        if (!insert(list(self), list(self)->count, &item)) return 0;
    }
    sort(list(self), av1_g_00151de8);
    return 1;
}
