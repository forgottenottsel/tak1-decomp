#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad_00[0x38];
    s32 place; /* 0x38 */
} Warp;

typedef struct {
    u8 pad_00[4];
    s32 place; /* 0x04 */
} Area;

typedef struct {
    u8 pad_000[0x21c];
    s32 area; /* 0x21c, Area the player is in */
} Player;

typedef struct {
    u8 pad_0000[0x104];
    u8 loader[0x50dc]; /* 0x0104 */
    s32 world;         /* 0x51e0 */
} Game;

extern s32 av1_gp_00421628; /* Game */
extern s32 av1_g_00421f38;  /* Player */
extern u8 av1_g_00421c18[]; /* "warp" */
extern s32 av1_fn_001237a0(s32 loader, s32 kind, s32 level, s32 name, s32 wait);
extern s32 av1_fn_00123970(s32 found, s32 kind, s32 level, s32 name, s32 unused, s32 flags);
extern void av1_fn_00137c18(s32 player, s32 out, f32 seconds);
extern void av1_fn_00138808(s32 player, s32 place, s32 unused);
extern void av1_fn_0013d530(s32 player, s32 unused);
extern void av1_fn_00141040(s32 world, s32 place);

/* Sends the player to a named warp, loading it first when it is not there yet. */
void func_001232B0(s32 *warp, s32 name, s32 level, s32 wait) {
    *warp = av1_fn_00123970(PS2_ADDR(warp), PS2_ADDR(av1_g_00421c18), level, name, 0, 7);
    if (*warp == 0) {
        av1_fn_001237a0(PS2_ADDR(((Game *)PS2_PTR(av1_gp_00421628))->loader), PS2_ADDR(av1_g_00421c18), level, name, wait);
        *warp = av1_fn_00123970(PS2_ADDR(warp), PS2_ADDR(av1_g_00421c18), level, name, 0, 7);
    }
    if (((const Warp *)PS2_PTR(*warp))->place == ((const Area *)PS2_PTR(((const Player *)PS2_PTR(av1_g_00421f38))->area))->place) {
        av1_fn_0013d530(av1_g_00421f38, 0);
    } else {
        av1_fn_00141040(((const Game *)PS2_PTR(av1_gp_00421628))->world, ((const Warp *)PS2_PTR(*warp))->place);
        av1_fn_00137c18(av1_g_00421f38, 1, 0.5f);
        av1_fn_00138808(av1_g_00421f38, ((const Warp *)PS2_PTR(*warp))->place, 0);
    }
}
