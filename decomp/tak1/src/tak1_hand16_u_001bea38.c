#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[0x38]; s16 play_delta; s16 pad3a; s32 play; } SoundMethods;
typedef struct { u8 pad00[0x70]; s32 methods; } SoundPlayer;
typedef struct { u8 pad000[0x3c8]; s16 hit_delta; s16 pad3ca; s32 on_hit; } GameMethods;
typedef struct { u8 pad000[0x1a0]; s32 methods; } Game;
typedef struct { u8 pad0000[0x38d8]; s32 game; } World;
typedef struct { u8 pad0000[0x298]; f32 health; u8 pad029c[0x401c]; u8 kind; } Actor;

extern u8 av1_g_00425a28[]; /* name of the hit effect */
extern s32 av1_g_0043f9dc[]; /* nonzero: sounds are on */
extern s32 av1_gp_00421f38; /* the world */
extern s32 av1_fn_002dcdb8(const void *actor, s32 kind);
extern void av1_fn_0029c5e0(void *name, const void *actor, s32 bone, f32 scale);
extern s32 av1_fn_001b94d0(const void *actor);
extern void av1_fn_001beb80(void *actor, f32 health);

static __inline__ s32 play_sound(s32 address, s32 volume, s32 sound, s32 flags) {
    const SoundMethods *methods = (const SoundMethods *)PS2_PTR(((const SoundPlayer *)PS2_PTR(address))->methods);
    return PS2_CALLFN(s32, (s32, s32, s32, s32), methods->play)(address + methods->play_delta, volume, sound, flags);
}
static __inline__ void on_hit(s32 address) {
    const GameMethods *methods = (const GameMethods *)PS2_PTR(((const Game *)PS2_PTR(address))->methods);
    PS2_CALLFN(void, (s32), methods->on_hit)(address + methods->hit_delta);
}

/* Changes an actor's health; a loss shows the hit effect, plays a sound that depends on its size and tells the game. */
void func_001BEA38(Actor *self, f32 change) {
    s32 sound;
    if (change < 0.0f) av1_fn_0029c5e0(av1_g_00425a28, self, av1_fn_002dcdb8(self, self->kind), 1.0f);
    sound = 0;
    if (change < -0.5f) sound = 0x1c8;
    else if (change < -0.2f) sound = 0x196;
    else if (change < 0.0f) sound = 0x150;
    if (av1_g_0043f9dc[0] != 0) play_sound(*(const s32 *)PS2_PTR(av1_fn_001b94d0(self)), 1000, sound, 0);
    av1_fn_001beb80(self, self->health + change);
    if (change < 0.0f) on_hit(((const World *)PS2_PTR(av1_gp_00421f38))->game);
}
