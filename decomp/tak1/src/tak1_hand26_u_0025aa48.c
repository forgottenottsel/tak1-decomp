#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* A sprite's prepared packet. */
typedef struct {
    u8 packet[0x74];
    u16 flags;
    u8 pad76[0xa];
} Sprite;

enum { SPRITE_USED = 1, SPRITE_VISIBLE = 0x20 };

extern s32 av1_gp_00428b10; /* the sprite pool */
extern s32 av1_gp_00428b14; /* its size */
extern s32 av1_gp_00428b18; /* this frame's copy of the pool */
extern s32 av1_gp_00428b1c; /* sprites in the copy */
extern s32 av1_fn_0021ca78(s32 size, s32 alignment, s32 flags);
extern void *av1_fn_00380c84(void *to, const void *from, u32 size);

#define SPRITES ((Sprite *)PS2_PTR(av1_gp_00428b10))
#define COPY ((Sprite *)PS2_PTR(av1_gp_00428b18))

/* Copies the sprites up to the last visible one into this frame's memory and releases those in the copy. */
void func_0025AA48(void) {
    s32 i;
    for (av1_gp_00428b1c = av1_gp_00428b14; av1_gp_00428b1c > 0; av1_gp_00428b1c--) {
        if (SPRITES[av1_gp_00428b1c - 1].flags & SPRITE_VISIBLE) break;
    }
    if (av1_gp_00428b1c == 0) return;
    av1_gp_00428b18 = av1_fn_0021ca78(av1_gp_00428b1c * (s32)sizeof(Sprite), 16, 0);
    av1_fn_00380c84(PS2_PTR(av1_gp_00428b18), SPRITES, av1_gp_00428b1c * (u32)sizeof(Sprite));
    for (i = 0; i < av1_gp_00428b1c; i++) {
        Sprite *sprite = &COPY[i];
        if ((sprite->flags & (SPRITE_USED | SPRITE_VISIBLE)) == SPRITE_USED) sprite->flags &= ~SPRITE_USED;
    }
}
