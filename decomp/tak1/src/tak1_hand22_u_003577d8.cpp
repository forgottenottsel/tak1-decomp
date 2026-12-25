#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Retail emitted these functions unoptimised: a first parameter marked IN_REG stays in a register. */
#if defined(__mips__)
#define IN_REG register
#else
#define IN_REG
#endif

typedef struct {
    s32 kind;     /* 0x0 */
    f32 loudness; /* 0x4 */
    s32 delay;    /* 0x8 */
    s32 feedback; /* 0xc */
} ReverbMode;

typedef struct {
    u8 pad00[0x40];
    s32 mode;   /* 0x40 */
    s32 volume; /* 0x44 */
} Reverb;

enum { LOUDEST = 0x7fff };

extern "C" {
extern u8 av1_g_003e72f0[]; /* the reverb modes; the first is "none" */
extern ps2_bool8 av1_fn_00357a40(void *self, s32 kind);
extern s32 av1_fn_00359738(s32 value, s32 lowest, s32 highest);
extern s32 av1_fn_0035dc18(s32 core, s32 kind, s32 left, s32 right, s32 delay, s32 feedback);
extern s32 av1_fn_0035de90(s32 core, s32 left, s32 right);
}

/* Sets the reverb's mode and volume on both sound cores; returns whether it worked. */
extern "C" bool func_003577D8(IN_REG Reverb *self, s32 number, f32 loudness) {
    ReverbMode &mode = ((ReverbMode *)av1_g_003e72f0)[number];
    s32 volume;
    bool worked;
    if (!av1_fn_00357a40(self, mode.kind)) mode = *(ReverbMode *)av1_g_003e72f0;
    volume = av1_fn_00359738((s32)(loudness * mode.loudness * 32767.0f), 0, LOUDEST);
    worked = true;
    if (number != self->mode) {
        s32 first = av1_fn_0035dc18(0, mode.kind, volume, volume, mode.delay, mode.feedback);
        s32 second = av1_fn_0035dc18(1, mode.kind, volume, volume, mode.delay, mode.feedback);
        worked = first == 0 && second == 0;
        self->mode = number;
    }
    if (volume != self->volume) {
        av1_fn_0035de90(0, volume, volume);
        av1_fn_0035de90(1, volume, volume);
        self->volume = volume;
    }
    return worked;
}
