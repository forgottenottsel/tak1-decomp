#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001be198(s32 actor, s32 channel);
extern u16 av1_fn_002c15b0(s32 anim);

#define S32_AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define ACTOR(self) S32_AT(self, 0)
#define HIT_BOX(self) S32_AT(S32_AT(ACTOR(self), 0xa4), 0xf0)

/* Turns the actor's hit box on during the three frames after the current one, once per frame flag, and off otherwise. */
void func_001EDA30(s32 self) {
    s32 flag = av1_fn_001be198(ACTOR(self), 0);
    s32 first = av1_fn_001be198(ACTOR(self), 0);
    s32 frame = av1_fn_001be198(ACTOR(self), 0);

    if ((S32_AT(self, 0x1144) & flag) == 0) {
        s32 count = av1_fn_002c15b0(S32_AT(S32_AT(ACTOR(self), 0xa4), 0x114));
        s32 end = (first + 3) % count;

        /* The window wraps past the last frame when end < first. */
        if (end < first ? (frame >= 0 && frame < end) || (frame >= first && frame < count)
                        : frame >= first && frame < end) {
            S32_AT(self, 0x1144) = flag;
            S32_AT(HIT_BOX(self), 0x14) = 1;
            return;
        }
    }
    S32_AT(HIT_BOX(self), 0x14) = 0;
}
