#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern const u8 av1_g_00429058[];
extern const u8 av1_g_00429060[];

typedef struct { u8 r, g, b; } Tint;
typedef struct { u8 r, g, b, a; } Color;

typedef struct {
    u8 pad00[0xf0];
    Color corner[4];     /* 0xf0 */
} Panel;

static __inline__ s32 clamp_byte(s32 value) {
    PS2_MMI_PMAXW_NV(value, value, 0);
    PS2_MMI_PMINW_NV(value, value, 255);
    return value;
}

static __inline__ void set_tinted(Color *out, const Tint *tint, s32 r, s32 g, s32 b) {
    out->r = clamp_byte(tint->r + r);
    out->g = clamp_byte(tint->g + g);
    out->b = clamp_byte(tint->b + b);
}

/* Colours the four corners of a panel with a 5:6:5 colour shifted by a tint: one for dark colours, one for bright ones. */
void func_0026D2B8(s32 unused, Panel *panel, u16 rgb565) {
    Tint bright_tint = *(const Tint *)(const void *)av1_g_00429058;
    Tint dark_tint = *(const Tint *)(const void *)av1_g_00429060;
    s32 r = (rgb565 & 0x1f) << 3;
    s32 g = (rgb565 >> 3) & 0xfc;
    s32 b = (rgb565 >> 11) << 3;
    Color color;
    (void)unused;
    if (g >= 128) set_tinted(&color, &bright_tint, r, g, b);
    else set_tinted(&color, &dark_tint, r, g, b);
    color.a = 255;
    panel->corner[0] = color;
    panel->corner[1] = color;
    panel->corner[2] = color;
    panel->corner[3] = color;
}
