#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define MAX_LEVELS 3

extern void av1_fn_00255b08(void);
extern void av1_fn_00255b38(void);
extern s32 av1_fn_00255b68(s32 pages);
extern void av1_fn_00255f80(s32 address, u32 width, u32 height, u8 format);
extern void av1_fn_00255fb8(const f32 *weights, s32 address, u32 width, u32 height, u8 format);
extern void av1_fn_00256820(u32 from, u32 from_width, u32 from_height, u8 from_format, u32 to, u32 to_width, u32 to_height,
                            u8 to_format, u8 is_blended, s32 x, s32 y);

/* How a level is softened before it is scaled. */
enum { SOFTEN_NONE, SOFTEN_BOX, SOFTEN_WEIGHTED };

/* Blurs a picture in video memory: scales it down level by level and back up again. Returns the address of the first smaller
 * level, or 0 when the number of levels is out of range. */
s32 func_002561A8(s32 address, u32 width, u32 height, u8 format, u8 level_count, s32 soften_down, s32 soften_up, f32 blur) {
    s32 levels[MAX_LEVELS + 1];
    f32 weights[3];
    u32 w;
    u32 h;
    u32 size;
    s32 i;
    s32 level_format;

    if (level_count < 1 || level_count > MAX_LEVELS) return 0;
    av1_fn_00255b08();
    levels[0] = address;
    w = width;
    h = height;
    level_format = format;
    size = 0;
    for (i = 0; i < level_count; i++) {
        u32 pages;
        w >>= 1;
        h >>= 1;
        size += w * h * 4;
        pages = (size + 0xfff) >> 12;
        size = pages << 12;
        levels[i + 1] = av1_fn_00255b68(pages) << 5;
        if (i == 0) av1_fn_00255b08();
    }
    weights[1] = 1.0f - blur;
    weights[2] = weights[0] = blur * 0.5f;
    w = width;
    h = height;
    for (i = 0; i < level_count; i++) {
        switch (soften_down) {
        case SOFTEN_WEIGHTED:
            av1_fn_00255fb8(weights, levels[i], w, h, level_format);
            break;
        case SOFTEN_BOX:
            av1_fn_00255f80(levels[i], w, h, level_format);
            break;
        }
        av1_fn_00256820(levels[i], w, h, level_format, levels[i + 1], w >> 1, h >> 1, 0, 0, 8, 8);
        w >>= 1;
        h >>= 1;
        level_format = 0;
    }
    for (i = level_count; i > 0; i--) {
        if (i == 1) level_format = format;
        switch (soften_up) {
        case SOFTEN_WEIGHTED:
            av1_fn_00255fb8(weights, levels[i], w, h, 0);
            break;
        case SOFTEN_BOX:
            av1_fn_00255f80(levels[i], w, h, 0);
            break;
        }
        if (i > 1) av1_fn_00256820(levels[i], w, h, 0, levels[i - 1], w * 2, h * 2, level_format, 0, 8, 8);
        w *= 2;
        h *= 2;
    }
    av1_fn_00255b38();
    return levels[1];
}
