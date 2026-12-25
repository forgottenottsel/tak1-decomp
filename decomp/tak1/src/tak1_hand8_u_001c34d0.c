#include "ps2_types.h"

typedef struct { s32 w[3]; } Entry;
typedef struct {
    s32 pad0; s32 f4; s32 f8; s32 fc; s32 f10; s32 f14; Entry main[43]; Entry menu[6]; Entry extra[14];
    u8 pad30c[0xc]; s32 f318; s32 pad31c; s32 f320; s32 f324; s32 pad328; s32 f32c; s32 f330; s32 f334; s32 f338; s32 f33c;
    u8 pad340[8]; u8 enabled; u8 dirty;
} Settings;

extern u8 av1_g_0040ce20[];
extern u8 av1_g_0040d070[];
extern u8 av1_g_0040d160[];

/* Loads the three default tables and clears the state. */
void func_001C34D0(Settings *self) {
    s32 i;

    for (i = 0; i < 43; i++) self->main[i] = ((Entry *)(void *)av1_g_0040ce20)[i];
    for (i = 0; i < 6; i++) self->menu[i] = ((Entry *)(void *)av1_g_0040d070)[i];
    for (i = 0; i < 14; i++) self->extra[i] = ((Entry *)(void *)av1_g_0040d160)[i];
    self->enabled = 1;
    self->f318 = 0;
    self->f320 = 0;
    self->f324 = 0;
    self->f330 = 0;
    self->f334 = 0;
    self->f338 = 0;
    self->f33c = 0;
    self->dirty = 0;
    self->f4 = 0;
    self->f8 = 0;
    self->f10 = 0;
    self->f14 = 0;
    self->fc = 0;
    self->f32c = 0;
}
