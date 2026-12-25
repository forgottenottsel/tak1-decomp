/* Console system library, reconstructed from the retail binary only. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s16 interlaced;      /* 0x00 */
    s16 system;          /* 0x02 */
    s16 whole_frames;    /* 0x04 */
} VideoMode;

/* What the video output shows, as values of its registers. */
typedef struct {
    s64 mode;            /* 0x00 */
    s64 sync;            /* 0x08 */
    s64 source;          /* 0x10 */
    s64 area;            /* 0x18 */
    s64 background;      /* 0x20 */
} ScreenSetup;

enum { NTSC = 2, PAL = 3 };

extern void *av1_fn_0036bcd8(void); /* the VideoMode in use */
extern s32 av1_fn_00381fe8(const char *format, ...);
extern const char av1_g_0041d328[]; /* "sceGsDefDispEnv:Not support displaymode for %d!!\n" */

/* How often each pixel is repeated, for a picture this wide to fill the 2560 steps of a line. */
#define REPEAT(width) (((width) + 2559) / (width))
/* Where on the screen the picture goes: left, top, how often each pixel is repeated, width and height, less one each. */
#define AREA(left, top, repeat, width, height) \
    (((s64)(repeat) << 23) | ((s64)(height) << 44) | ((s64)((left) & 0xfff)) | ((s64)((top) & 0xfff) << 12) | ((s64)(width) << 32))

/* Fills in how to show a picture of the given format and size at a place on the screen. */
void func_0036BCE8(ScreenSetup *setup, s16 format, s16 width, s16 height, s16 x, s16 y) {
    const VideoMode *video = (const VideoMode *)av1_fn_0036bcd8();

    setup->mode = 0x66;
    if (video->interlaced) {
        if (video->whole_frames) setup->sync = 3;
        else setup->sync = 1;
    } else {
        setup->sync = 2;
    }
    setup->source = (s64)(format & 15) << 15 | (s64)(((width + 63) >> 6) & 63) << 9;
    if (video->system == NTSC) {
        if (video->interlaced == 1) {
            setup->area = AREA((s64)(x * REPEAT(width)) + 636, y + 50, REPEAT(width) - 1, REPEAT(width) * width - 1, video->whole_frames ? height * 2 - 1 : height - 1);
        } else {
            setup->area = AREA((s64)(x * REPEAT(width)) + 636, y + 25, REPEAT(width) - 1, REPEAT(width) * width - 1, height - 1);
        }
    } else if (video->system == PAL) {
        if (video->interlaced == 1) {
            setup->area = AREA((s64)(x * REPEAT(width)) + 656, y + 72, REPEAT(width) - 1, REPEAT(width) * width - 1, video->whole_frames ? height * 2 - 1 : height - 1);
        } else {
            setup->area = AREA((s64)(x * REPEAT(width)) + 656, y + 36, REPEAT(width) - 1, REPEAT(width) * width - 1, height - 1);
        }
    } else {
        av1_fn_00381fe8(av1_g_0041d328, video->system);
    }
    setup->background = 0;
}
