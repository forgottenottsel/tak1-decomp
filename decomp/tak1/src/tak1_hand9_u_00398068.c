#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_0042c2b8; /* pads are being read */
extern u8 av1_g_00458600[];
extern u8 av1_g_00458f80[];

typedef struct {
    s32 is_on;
    s32 pad_04[3];
    ps2_u128 pad_10[3];
    f32 axis[9];
    f32 force[3];
} Pad;

typedef struct {
    ps2_u128 pad_00[3];
    Pad pads[1];
} PadState;

#define STATE ((PadState *)(void *)av1_g_00458600)
#define SAVED ((Pad *)(void *)av1_g_00458f80)

/* Switches a pad on or off: off saves its state and clears its axes, on brings the state back. */
void func_00398068(s32 pad, s32 on) {
    if (av1_gp_0042c2b8 != 0) {
        if (on == STATE->pads[pad].is_on) return;
        if (on) {
            *(STATE->pads + pad) = *(SAVED + pad);
        } else {
            *(SAVED + pad) = *(STATE->pads + pad);
            STATE->pads[pad].axis[8] = STATE->pads[pad].force[0] = STATE->pads[pad].force[1] = STATE->pads[pad].force[2] =
                STATE->pads[pad].axis[0] = STATE->pads[pad].axis[1] = STATE->pads[pad].axis[2] = STATE->pads[pad].axis[3] =
                STATE->pads[pad].axis[4] = STATE->pads[pad].axis[5] = STATE->pads[pad].axis[6] = STATE->pads[pad].axis[7] = 0.0f;
        }
    }
    STATE->pads[pad].is_on = on;
}
