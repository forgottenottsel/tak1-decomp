#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[0xc]; s32 frame_count; } Animation;
typedef struct {
    u8 pad00[0xc];
    u16 frame;      /* 0x0c */
    u8 pad0e[2];
    s32 animation;  /* 0x10 */
} Player;

#define ANIMATION(self) ((const Animation *)PS2_PTR((self)->animation))

/* Sets the frame an animation is at; past the end it starts over. */
void func_00252E90(Player *self, u16 frame) {
    if (self->animation) {
        while (frame >= (u32)ANIMATION(self)->frame_count) frame -= ANIMATION(self)->frame_count;
    }
    self->frame = frame;
}
