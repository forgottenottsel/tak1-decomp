#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0034b9a8(s32 music, const void *name, s32 a2, f32 volume, f32 a4); /* plays a piece of music */
extern s32 av1_fn_0034df28(s32 music, f32 a1);
extern void av1_fn_0034e1d8(s32 music);
extern s32 av1_fn_0034e260(s32 music, f32 volume);
extern s32 av1_fn_00381438(const void *text); /* the length of a text */
extern s32 av1_g_003ded38[][7]; /* the levels: 0x1c bytes each, the third word names the music */
extern s32 av1_g_0042b988; /* the music player */
extern s32 av1_gp_00421628; /* the program */

typedef struct {
    u8 pad_0000[0x7c];
    u8 is_paused;
    u8 pad_007d[0xb];
    s32 state;
} Music;

typedef struct {
    u8 pad_0000[0xf4];
    f32 music_volume;
} App;

typedef struct {
    u8 pad_0000[0x4];
    s32 level;
} GameState;

typedef struct {
    u8 pad_0000[0x21c];
    s32 state;
} Session;

static __inline__ Music *music(void) { return (Music *)PS2_PTR(av1_g_0042b988); }

/* Starts the music of the current level. */
void func_0013DC50(Session *self, s32 restart) {
    const void *name;
    if (restart) {
        (void)av1_fn_0034df28(av1_g_0042b988, 1.0f);
        music()->is_paused = 0;
        music()->state = 3;
    }
    (void)av1_fn_0034e260(av1_g_0042b988, ((const App *)PS2_PTR(av1_gp_00421628))->music_volume);
    av1_fn_0034e1d8(av1_g_0042b988);
    name = PS2_PTR(av1_g_003ded38[((const GameState *)PS2_PTR(self->state))->level][2]);
    if (av1_fn_00381438(name)) av1_fn_0034b9a8(av1_g_0042b988, name, 1, 4.0f, 0.0f);
}
