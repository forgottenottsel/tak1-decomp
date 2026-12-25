#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad000[0x80];
    ps2_u128 velocity;   /* 0x080 */
    u8 pad090[0x350];
    s32 collides_with;   /* 0x3e0 */
    u8 pad3e4[0x2ec];
} Pickup;                /* 0x6d0 */

typedef struct {
    u8 pad000[0x24c];
    s32 hero;            /* 0x24c */
    u8 pad250[4];
    s32 hero_count;      /* 0x254 */
} World;

typedef struct { s32 bits; } __attribute__((aligned(16))) Kinds;   /* set of object kinds */

extern s32 av1_gp_00421f38;
extern s32 av1_g_0042cdf0;
extern s32 av1_g_0042c6a0;
extern s32 av1_g_0042c6c0;
extern s32 av1_g_0042c6d0;
extern s32 av1_g_0042c6e8;
extern s32 av1_g_0042c700;
extern void *av1_fn_0021d158(s32 size);
extern f32 av1_fn_002c5f90(void *random, f32 low, f32 high);
extern void *av1_fn_0018e340(void *memory, s32 kind, ps2_u128 position, s32 owner);
extern void av1_fn_0032ee80(void *self);
extern void av1_fn_0018ee88(void *self, s32 on);
extern void av1_fn_00190578(void *self, f32 speed);
extern void av1_fn_0032f820(void *self);

static __inline__ s32 kinds_or(Kinds *result, s32 a, s32 b) { return result->bits = a | b; }
static __inline__ s32 kinds_and(Kinds *result, s32 a, s32 b) { return result->bits = a & b; }

static __inline__ s32 world_hero(const World *world) { return world->hero_count != 0 ? world->hero : 0; }

/* Drops a pickup: health with a chance that depends on how hurt the hero is, or the wanted sort. */
void func_00190108(const ps2_u128 *position, const ps2_u128 *velocity, s32 owner, s32 sort, f32 speed) {
    s32 hero = world_hero((const World *)PS2_PTR(av1_gp_00421f38));
    Pickup *pickup;
    Kinds others, movers, all, solid, walls, both;

#if !defined(__mips__)
    pickup = 0; /* retail leaves it unset for any other sort */
#endif
    if (sort == -1) {
        f32 health = *(f32 *)PS2_PTR(hero + 0x298);
        f32 chance;
        if (health < 0.25f) chance = 0.2f;
        else if (health < 0.5f) chance = 0.15f;
        else if (health < 0.74f) chance = 0.1f;
        else chance = 0.0f;
        if (av1_fn_002c5f90(&av1_g_0042cdf0, 0.0f, 1.0f) < chance && chance != 0.0f) sort = 0;
        else sort = 1;
    }
    if (sort == 0) pickup = av1_fn_0018e340(av1_fn_0021d158(sizeof(Pickup)), 0x28, *position, owner);
    else if (sort == 1) pickup = av1_fn_0018e340(av1_fn_0021d158(sizeof(Pickup)), 0x29, *position, owner);
    else if (sort == 2) pickup = av1_fn_0018e340(av1_fn_0021d158(sizeof(Pickup)), 0x2a, *position, owner);
    else if (sort == 3) pickup = av1_fn_0018e340(av1_fn_0021d158(sizeof(Pickup)), 1, *position, owner);
    others.bits = kinds_or(&all, kinds_or(&movers, av1_g_0042c6a0, av1_g_0042c700), av1_g_0042c6e8);
    solid.bits = kinds_and(&both, others.bits, kinds_or(&walls, av1_g_0042c6d0, av1_g_0042c6c0));
    pickup->collides_with = solid.bits;
    av1_fn_0032ee80(pickup);
    av1_fn_0018ee88(pickup, 0);
    pickup->velocity = *velocity;
    av1_fn_00190578(pickup, speed);
    av1_fn_0032f820(pickup);
}
