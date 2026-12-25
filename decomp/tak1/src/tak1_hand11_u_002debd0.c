#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern const u8 av1_g_00413768[]; /* message: an animation is already playing */
extern const u8 av1_g_004137b8[]; /* message: no such animation */
extern const u8 av1_g_004137f0[]; /* message: no head bone */
extern const u8 av1_g_00413828[]; /* message: could not start */
extern const u8 av1_g_0042ab78[]; /* "head" */
extern void av1_fn_002174f0(const void *, ...);
extern u8 av1_fn_002dcd88(void *, const void *, void *);
extern ps2_u128 av1_fn_002dce70(void *, u8);
extern s32 av1_fn_00350058(void *, s32, ps2_u128);
extern s32 av1_fn_003508a0(void *, s32);
extern s32 av1_fn_00350938(void *, s32);
extern void av1_fn_00350990(void *, void *);

typedef struct {
    s16 adjust;
    s16 pad;
    s32 code;
} Method;

typedef struct {
    u8 pad_00[0x10];
    Method find;        /* 0x10 */
} PlayerTable;

typedef struct {
    u8 pad_00[0x3c];
    s32 vtable;         /* 0x3c */
} Player;

typedef struct {
    s32 model;          /* 0x00 */
    s32 player;         /* 0x04 */
    s32 current;        /* 0x08 */
} Speaker;

static __inline__ ps2_u128 vec_make(s32 x, s32 y, s32 z) {
    ps2_u128 xz, v;
    PS2_MMI_PEXTLW_NV(xz, z, x);
    PS2_MMI_PEXTLW_NV(v, y, xz);
    return v;
}

static __inline__ s32 player_find(Player *player, s32 name) {
    const PlayerTable *table = (const PlayerTable *)PS2_PTR(player->vtable);
    return PS2_CALLFN(s32, (void *, s32), table->find.code)((u8 *)player + table->find.adjust, name);
}

#define PLAYER(self) ((Player *)PS2_PTR((self)->player))

/* Starts a sound at the position of the model's head, unless one is still playing. */
void func_002DEBD0(Speaker *self, s32 name) {
    s32 sound;
    ps2_u128 position;
    u8 bone;

    if (self->current != 0 && av1_fn_00350938(PLAYER(self), self->current) == 0) {
        av1_fn_00350990(PLAYER(self), &self->current);
    } else if (self->current != 0) {
        av1_fn_002174f0(av1_g_00413768, name);
        return;
    }
    sound = player_find(PLAYER(self), name);
    if (sound == 0) {
        av1_fn_002174f0(av1_g_004137b8, name);
    }
    position = vec_make(0, 0, 0);
    if (av1_fn_002dcd88(PS2_PTR(self->model), av1_g_0042ab78, &bone)) {
        position = av1_fn_002dce70(PS2_PTR(self->model), bone);
    } else {
        av1_fn_002174f0(av1_g_004137f0);
    }
    av1_fn_00350058(PLAYER(self), sound, position);
    if (av1_fn_003508a0(PLAYER(self), sound) == 0) {
        av1_fn_002174f0(av1_g_00413828, name);
    }
    self->current = sound;
}
