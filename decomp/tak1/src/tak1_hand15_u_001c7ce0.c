#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 adjust; s16 index; s32 call; } Method;
typedef struct { u8 pad000[0x38]; Method update; u8 pad040[0xd8]; Method set_opacity; } LabelVtable;
typedef struct { u8 pad000[0x1a0]; s32 vtable; } Label;
typedef struct { u8 pad00000[0x77add]; u8 is_paused; } Level;
typedef struct { u8 pad0000[0x38d8]; s32 level; } Game;

extern s32 av1_gp_00421f38;   /* the game */
extern s32 av1_g_004350c8[7]; /* the labels of the score screen */
extern void av1_fn_0021f800(s32 frames);

#define GAME ((const Game *)PS2_PTR(av1_gp_00421f38))

static __inline__ const Level *game_level(const Game *game) { return (const Level *)PS2_PTR(game->level); }
static __inline__ const LabelVtable *label_vtable(s32 label) { return (const LabelVtable *)PS2_PTR(((const Label *)PS2_PTR(label))->vtable); }
static __inline__ void label_set_opacity(s32 label, f32 opacity) {
    const LabelVtable *v = label_vtable(label);
    PS2_CALLFN(void, (s32, f32), v->set_opacity.call)(label + v->set_opacity.adjust, opacity);
}
static __inline__ void label_update(s32 label) {
    const LabelVtable *v = label_vtable(label);
    PS2_CALLFN(void, (s32), v->update.call)(label + v->update.adjust);
}

/* Thread: fades the score labels out to 0.15 while the level is paused and back in afterwards. */
void func_001C7CE0(void) {
    f32 opacity = 1.0f;

    for (;;) {
        s32 changed = 0;
        s32 i;

        if (game_level(GAME)->is_paused && opacity != 0.15f) {
            opacity -= 0.05f;
            if (opacity < 0.15f) opacity = 0.15f;
            changed = 1;
        }
        if (!game_level(GAME)->is_paused && opacity != 1.0f) {
            opacity += 0.05f;
            if (opacity > 1.0f) opacity = 1.0f;
            changed = 1;
        }
        if (changed) {
            for (i = 0; i < 7; i++) {
                if (av1_g_004350c8[i] != 0) {
                    label_set_opacity(av1_g_004350c8[i], opacity);
                    label_update(av1_g_004350c8[i]);
                }
            }
        }
        av1_fn_0021f800(1);
    }
}
