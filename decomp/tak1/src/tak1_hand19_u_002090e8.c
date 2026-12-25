#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* A panel made of five pictures: resizes them to the panel and puts them in place. Pictures 1 to 3 are stacked between
 * picture 0 on the left and picture 4 on the right. */

typedef struct {
    u8 pad00[0x1c];
    s32 width;            /* 0x1c, of the texture */
    s32 height;           /* 0x20 */
    u8 pad24[8];
    f32 scale_x;          /* 0x2c */
    f32 scale_y;          /* 0x30 */
    u8 pad34[0x17c];
} Picture;                /* 0x1b0 */

typedef struct {
    u8 pad000[0x2a8];
    s16 update_adjust;    /* 0x2a8 */
    u8 pad2aa[2];
    s32 update;           /* 0x2ac */
} VTable;

typedef struct {
    u8 pad000[0x2c];
    f32 width;            /* 0x02c */
    f32 height;           /* 0x030 */
    u8 pad034[0xdc];
    s32 depth;            /* 0x110 */
    u8 pad114[4];
    u8 red;               /* 0x118 */
    u8 green;             /* 0x119 */
    s8 blue;              /* 0x11a */
    s8 alpha;             /* 0x11b */
    u8 pad11c[0x84];
    s32 vtable;           /* 0x1a0 */
    u8 pad1a4[0x737c];
    Picture pictures[5];  /* 0x7520 */
} Panel;

extern void av1_fn_00340248(void *picture, f32 x, f32 y);
extern void av1_fn_00340328(void *picture);
extern void av1_fn_003403f0(void *picture, s32 depth);
extern void av1_fn_00340fb0(void *picture, s32 red, s32 green, s32 blue, s32 alpha);

void func_002090E8(Panel *self) {
    const VTable *vt = (const VTable *)PS2_PTR(self->vtable);
    f32 scale;
    f32 left;
    f32 right;
    f32 top;
    f32 bottom;

    PS2_CALLFN(void, (void *), vt->update)((u8 *)self + vt->update_adjust);
    scale = self->width / ((f32)self->pictures[0].width + (f32)self->pictures[1].width + (f32)self->pictures[4].width);
    av1_fn_00340328(&self->pictures[0]);
    av1_fn_00340328(&self->pictures[1]);
    av1_fn_00340328(&self->pictures[2]);
    av1_fn_00340328(&self->pictures[3]);
    av1_fn_00340328(&self->pictures[4]);
    self->pictures[0].scale_x = (f32)self->pictures[0].width * scale;
    self->pictures[1].scale_x = (f32)self->pictures[1].width * scale;
    self->pictures[2].scale_x = (f32)self->pictures[2].width * scale;
    self->pictures[3].scale_x = (f32)self->pictures[3].width * scale;
    self->pictures[4].scale_x = (f32)self->pictures[4].width * scale;
    scale = self->height / self->pictures[0].scale_y;
    self->pictures[0].scale_y = (f32)self->pictures[0].height * scale;
    self->pictures[1].scale_y = (f32)self->pictures[1].height * scale;
    self->pictures[2].scale_y = (f32)self->pictures[2].height * scale;
    self->pictures[3].scale_y = (f32)self->pictures[3].height * scale;
    self->pictures[4].scale_y = (f32)self->pictures[4].height * scale;
    left = self->pictures[0].scale_x;
    right = self->pictures[0].scale_x + self->pictures[1].scale_x;
    top = self->pictures[1].scale_y;
    bottom = self->pictures[1].scale_y + self->pictures[2].scale_y;
    av1_fn_00340248(&self->pictures[0], 0.0f, 0.0f);
    av1_fn_00340248(&self->pictures[1], left, 23.0f);
    av1_fn_00340248(&self->pictures[2], left, top + 23.0f);
    av1_fn_00340248(&self->pictures[3], left, bottom + 23.0f);
    av1_fn_00340248(&self->pictures[4], right, 0.0f);
    av1_fn_003403f0(&self->pictures[0], self->depth - 100);
    av1_fn_003403f0(&self->pictures[1], self->depth - 100);
    av1_fn_003403f0(&self->pictures[2], self->depth - 100);
    av1_fn_003403f0(&self->pictures[3], self->depth - 100);
    av1_fn_003403f0(&self->pictures[4], self->depth - 100);
    av1_fn_00340fb0(&self->pictures[0], self->red, self->green, self->blue, self->alpha);
    av1_fn_00340fb0(&self->pictures[1], self->red, self->green, self->blue, self->alpha);
    av1_fn_00340fb0(&self->pictures[2], self->red, self->green, self->blue, self->alpha);
    av1_fn_00340fb0(&self->pictures[3], self->red, self->green, self->blue, self->alpha);
    av1_fn_00340fb0(&self->pictures[4], self->red, self->green, self->blue, self->alpha);
}
