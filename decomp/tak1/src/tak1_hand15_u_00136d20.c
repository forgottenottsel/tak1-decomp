#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00138790(void *self, void *file, const void *name); /* the name of the level's settings file */
extern s32 av1_fn_0022a950(s32 settings, const void *section); /* starts a section */
extern void av1_fn_0022ad28(s32 settings, const void *section, const void *file); /* reads a section from a file */
extern void av1_fn_0022af58(s32 settings, const void *section); /* ends a section */
extern s32 av1_fn_0022b4a0(s32 settings, const void *section, const void *name, void *value, s32 kind, s32 a5, s32 a6, s32 a7);
extern s32 av1_fn_0022bcd8(s32 settings, const void *section, const void *name, void *value, s32 kind, s32 a5, s32 a6, s32 a7);
extern s32 av1_fn_003821d0(void *to, const void *format, ...); /* sprintf */
extern u8 av1_g_00422028[]; /* "player" */
extern u8 av1_g_00422030[]; /* "startPos%d" */
extern u8 av1_g_00422040[]; /* "startRot%d" */
extern s32 av1_g_004283ac; /* the settings reader */

typedef struct {
    ps2_u128 xyzw;
} Vector;

typedef struct {
    u8 pad_0000[0x40];
    Vector start_position[2];
    f32 start_rotation[2];
} Level;

static __inline__ void clear_vector(Vector *vector) {
    ps2_u128 zero;
    PS2_MMI_ZERO_NV(zero);
    vector->xyzw = zero;
}

/* Reads where the two players start from the level's settings. */
void func_00136D20(Level *self) {
    u8 file[0x80];
    u8 name[0x10];
    const u8 *section = av1_g_00422028;
    s32 i;
    av1_fn_00138790(self, file, section);
    (void)av1_fn_0022a950(av1_g_004283ac, section);
    av1_fn_0022ad28(av1_g_004283ac, section, file);
    for (i = 0; i < 2; i++) {
        (void)av1_fn_003821d0(name, av1_g_00422030, i);
        clear_vector(&self->start_position[i]);
        (void)av1_fn_0022bcd8(av1_g_004283ac, section, name, &self->start_position[i], 0, 0, -1, 0);
        (void)av1_fn_003821d0(name, av1_g_00422040, i);
        self->start_rotation[i] = 0.0f;
        (void)av1_fn_0022b4a0(av1_g_004283ac, section, name, &self->start_rotation[i], 2, 0, -1, 0);
    }
    av1_fn_0022af58(av1_g_004283ac, section);
}
