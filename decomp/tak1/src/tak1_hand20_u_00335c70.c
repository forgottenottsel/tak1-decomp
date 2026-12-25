#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 state[0x1b0];
} Picture;

typedef struct {
    u8 pad000[0x2c];
    f32 width;       /* 0x02c */
    f32 height;      /* 0x030 */
    u8 pad034[0x17c];
    Picture track;   /* 0x1b0 */
    Picture up;      /* 0x360 */
    Picture down;    /* 0x510 */
    Picture thumb;   /* 0x6c0 */
    s32 last;        /* 0x870 */
    s32 first;       /* 0x874 */
    s32 position;    /* 0x878 */
    s32 page;        /* 0x87c */
} ScrollBar;

extern void av1_fn_00340348(void *picture, f32 width, f32 height); /* size */
extern void av1_fn_00340248(void *picture, f32 x, f32 y);          /* position */

/* Lays out a scroll bar: a square button at each end, and a thumb as long as the page. */
void func_00335C70(ScrollBar *bar) {
    f32 button = bar->width;
    f32 space = bar->height - (button + button);
    f32 steps = (f32)(bar->last - bar->first + bar->page);
    f32 step = (space - button * 0.25f) / steps;
    f32 length = step * (f32)bar->page;

    av1_fn_00340348(&bar->track, button, space);
    av1_fn_00340248(&bar->track, 0.0f, button);
    av1_fn_00340348(&bar->up, bar->width, button);
    av1_fn_00340248(&bar->up, 0.0f, 0.0f);
    av1_fn_00340348(&bar->down, bar->width, button);
    av1_fn_00340248(&bar->down, 0.0f, bar->height - button);
    av1_fn_00340348(&bar->thumb, bar->width * 0.75f, length);
    av1_fn_00340248(&bar->thumb, bar->width * 0.125f, bar->width * 0.125f + step * (f32)bar->position);
}
