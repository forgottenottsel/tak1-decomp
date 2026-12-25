#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad0[0x68]; s16 adjust; u8 pad6a[2]; s32 seek; } AnimTable;
typedef struct { u8 pad0[4]; s32 clip; u8 pad8[8]; f32 time; u8 pad14[0x68]; s32 table; } Anim;
typedef struct { u8 pad0[0x4a0]; Anim anim; } Actor;
typedef struct { u8 pad0[0xc8]; s32 actor; } Script;

extern f32 av1_fn_002d27d0(void *clip);
extern void av1_fn_002bdf98(void *script, s32 args, s32 value);
extern void *av1_fn_002be098(void *script, s32 args);

/* Script op: if the animation is past the given fraction of its length, seeks back to it. Returns whether it did. */
void func_0015F398(Script *script, s32 args) {
    s32 moved = 0;
    f32 *limit = av1_fn_002be098(script, args);
    Actor *actor = (Actor *)PS2_PTR(script->actor);
    Anim *anim = &actor->anim;

    if (*limit < anim->time / av1_fn_002d27d0(PS2_PTR(anim->clip))) {
        AnimTable *table = (AnimTable *)PS2_PTR(actor->anim.table);
        moved = 1;
        PS2_CALLFN(void, (void *, f32), table->seek)((u8 *)anim + table->adjust, *limit);
    }
    av1_fn_002bdf98(script, args, moved);
}
