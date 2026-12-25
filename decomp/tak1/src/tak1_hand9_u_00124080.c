#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 shown; u8 limit; u8 loaded; u8 pad3; f32 delay; } Hint;
typedef struct {
    Hint hints[23]; s32 current; /* 0xb8 */ f32 time; u8 mode;
} HintBox;
typedef struct { u8 pad0[0x21c]; s32 screen; u8 pad220[0x36b8]; s32 hud; } Game;
typedef struct { s32 pad0; s32 id; } GameScreen;
typedef struct { u8 pad0[0x104]; u8 counters[0x50d8]; s32 options; } Save;
typedef struct { u8 pad0[0x2c]; s32 flags; } Options;

#define GAME ((Game *)PS2_PTR(av1_g_00421f38))
#define SAVE ((Save *)PS2_PTR(av1_gp_00421628))

extern s32 av1_g_00421f38;
extern s32 av1_gp_00421628;
extern s32 av1_g_003df358[];
extern u8 av1_g_00421c68[];
extern s32 av1_fn_001238f8(void *counters, void *name);
extern void av1_fn_00123920(void *counters, void *name, s32 value);
extern void av1_fn_0012d460(s32 hud, s32 text);
extern void av1_fn_0012da80(s32 hud);
extern s32 av1_fn_003821d0(void *out, void *format, ...);

/* Shows hint `hint` for `time` seconds unless hints are off, blocked, or it was shown often enough. Hint 0 clears. */
void func_00124080(HintBox *self, s32 hint, s32 mode, f32 time) {
    s32 screen = ((GameScreen *)PS2_PTR(GAME->screen))->id;

    if (screen == 0x21 || screen == -1) return;
    if (self->mode != 0) return;
    if (self->current == 11) return;
    if ((((Options *)PS2_PTR(SAVE->options))->flags >> 11) & 1) return;
    if (self->hints[hint].delay > 0.0f) hint = 0;
    if (hint == self->current) return;
    self->current = hint;
    if (self->hints[hint].limit != 0) {
        u8 name[16];

        av1_fn_003821d0(name, av1_g_00421c68, hint);
        if (self->hints[hint].loaded == 0) {
            self->hints[hint].shown = av1_fn_001238f8(SAVE->counters, name);
            self->hints[hint].loaded = 1;
        }
        if (self->hints[hint].shown < self->hints[hint].limit) {
            self->hints[hint].shown++;
            av1_fn_00123920(SAVE->counters, name, self->hints[hint].shown);
        } else {
            if (hint == 8) self->hints[10].shown = self->hints[8].shown;
            return;
        }
    }
    if (hint == 0) av1_fn_0012da80(GAME->hud);
    else av1_fn_0012d460(GAME->hud, av1_g_003df358[hint]);
    self->time = time;
    self->mode = mode;
}
