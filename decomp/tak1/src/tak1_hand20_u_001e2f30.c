#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s32 body; } State;

enum { MESSAGE_HIT = 0x200d2 };

extern f32 av1_g_0042b860;       /* pi / 180 */
extern u8 av1_g_0042c970[8];      /* what can be hit */
extern u8 av1_g_004442a8[];      /* message queue */
extern s32 av1_fn_001bfbb0(s32 body, const void *filter, s32 a2, s32 *found, s32 t0, f32 reach, f32 angle);
extern void av1_fn_002c3a80(void *queue, s32 message, const void *data, s32 sender, s32 to);

static __inline__ f32 radians(f32 degrees) { return degrees * av1_g_0042b860; }

/* Tells whatever stands within reach in front of the body that it was hit. */
void func_001E2F30(State *self) {
    s32 found;
    if (av1_fn_001bfbb0(self->body, av1_g_0042c970, 0, &found, 1, 5.0f, radians(90.0f)) && found)
        av1_fn_002c3a80(av1_g_004442a8, MESSAGE_HIT, 0, self->body, found);
}
