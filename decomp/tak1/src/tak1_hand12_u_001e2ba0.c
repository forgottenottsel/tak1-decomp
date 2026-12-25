#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u32 av1_fn_0020df38(void *inventory, s32 item);
extern void av1_fn_00287fe0(const void *name, s32 flags, f32 volume, f32 pitch);
extern void av1_fn_00124080(void *hints, s32 hint, s32 mode, f32 time);
extern void av1_fn_0013dd08(s32 speaker, const void *name, s32 flags);
extern void av1_fn_001e41e8(void *self);
extern s32 av1_fn_001e2b40(void *self);
extern s32 av1_fn_001e3d48(void *self);
extern void av1_fn_001c4ad8(s32 inventory, s32 item, s32 a2, s32 a3);
extern void av1_fn_001c4750(void *inventory, s32 item, s32 a2, s32 count);
extern void av1_fn_001c2658(s32 actor, s32 a1);
extern void av1_fn_001c1fc8(s32 actor, s32 a1);
extern ps2_u128 av1_fn_001b64b0(s32 actor);
extern void av1_fn_002a2f48(const void *name, void *position, s32 a2, s32 a3, s32 a4, s32 a5, f32 a6, f32 r, f32 g,
                            f32 b, s32 a10, s32 a11, s32 a12);
extern void av1_fn_002881e0(const void *name, s32 actor, s32 flags);
/* "buzzer", "GENP010", "Magic_Explosion_Convert" and "g_egg_xpld" */
extern u8 av1_g_00425aa8[];
extern u8 av1_g_00425ab0[];
extern u8 av1_g_003fc5d0[];
extern u8 av1_g_004229d8[];
extern s32 av1_gp_00421628;
extern s32 av1_gp_00421f38;

/* A spell the player can pick, and what it costs. */
typedef struct {
    s32 word_0, word_4;
    u32 cost;
} Spell;

typedef struct {
    u8 pad_000[0x314];
    s32 spells;
    u8 pad_318[0x1c];
    s32 selected;
} Inventory;

typedef struct {
    u8 pad_0000[0x3e48];
    s32 inventory;
} Actor;

typedef struct {
    s32 actor;
    u8 pad_004[0x194];
    u8 casting;
    u8 pad_199[3];
    s32 cast_time;
} Caster;

static __inline__ Inventory *inventory_of(Caster *self) {
    return (Inventory *)PS2_PTR(((Actor *)PS2_PTR(self->actor))->inventory);
}

static __inline__ u32 spell_cost(Inventory *inventory) {
    return ((Spell *)PS2_PTR(inventory->spells))[inventory->selected].cost;
}

/* True when the player has the magic for the selected spell. */
static __inline__ s32 can_afford(Inventory *inventory) {
    return av1_fn_0020df38(inventory, 6) >= spell_cost(inventory);
}

/* Plays the refusal sound and shows the hint that explains it. */
static __inline__ void refuse(s32 hint) {
    av1_fn_00287fe0(av1_g_00425aa8, 0, 1.0f, 0.0f);
    av1_fn_00124080(PS2_PTR(av1_gp_00421628 + 0x5114), hint, 1, 2.0f);
}

/* Takes the cost of the selected spell from the player's magic. */
static __inline__ void pay_for_spell(Caster *self) {
    Inventory *inventory = inventory_of(self);
    av1_fn_001c4750(inventory, 6, 0, spell_cost(inventory));
}

/* Shows the conversion explosion at the player. */
static __inline__ void show_conversion(Caster *self) {
    ps2_u128 position;
    av1_fn_001c2658(self->actor, 0);
    position = av1_fn_001b64b0(self->actor);
    av1_fn_002a2f48(av1_g_003fc5d0, &position, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0);
    av1_fn_002881e0(av1_g_004229d8, self->actor, 0);
}

/* Casts the selected spell, or refuses it when there is too little magic or no target. */
void func_001E2BA0(Caster *self) {
    Inventory *inventory = inventory_of(self);
    if (!can_afford(inventory)) {
        refuse(16);
        av1_fn_0013dd08(av1_gp_00421f38, av1_g_00425ab0, 4);
        return;
    }
    av1_fn_001e41e8(self);
    switch (inventory_of(self)->selected) {
    case 1:
        break;
    case 2:
        if (av1_fn_001e2b40(self)) {
            av1_fn_001c4ad8(((Actor *)PS2_PTR(self->actor))->inventory, 4, 0, 0);
            pay_for_spell(self);
            show_conversion(self);
        } else {
            refuse(17);
        }
        break;
    case 3:
        if (av1_fn_001e3d48(self)) pay_for_spell(self);
        break;
    case 7:
        self->casting = 1;
        self->cast_time = 0;
        break;
    case 9:
        av1_fn_001c1fc8(self->actor, 1);
        break;
    case 12:
        if (av1_fn_001e2b40(self)) {
            av1_fn_001c4ad8(((Actor *)PS2_PTR(self->actor))->inventory, 12, 0, 0);
            pay_for_spell(self);
            show_conversion(self);
        } else {
            refuse(17);
        }
        break;
    case 13:
        break;
    }
}
