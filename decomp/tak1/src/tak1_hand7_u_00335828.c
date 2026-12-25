#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_00345200(s32 text, s32 out_box);
extern void av1_fn_00340248(s32 item, f32 x, f32 y);
extern void av1_fn_00341d70(s32 self);

#define S32_AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define F32_AT(p, o) (*(f32 *)PS2_PTR((p) + (o)))

/* Where the caption sits relative to the icon (field 0x578). */
enum { CAPTION_LEFT_TOP, CAPTION_RIGHT_TOP, CAPTION_LEFT_BOTTOM, CAPTION_RIGHT_BOTTOM };

/* Bit pattern of a float; for values >= 0 the patterns compare like the floats. */
static __inline__ s32 float_bits(f32 f) {
    union {
        f32 f;
        s32 i;
    } u;
    u.f = f;
    return u.i;
}

static __inline__ f32 max_positive(f32 a, f32 b) {
    return float_bits(a) < float_bits(b) ? b : a;
}

/* Lays out an icon with a caption: sizes the box to hold both when it has no size yet, then places the icon and the caption. */
void func_00335828(s32 self) {
    f32 box[8];
    f32 icon_w;
    f32 icon_h;
    f32 text_w;
    f32 text_h;
    f32 width;
    f32 height;
    f32 icon_x;
    f32 top;
    f32 text_x;
    f32 text_y;

#if !defined(__mips__)
    text_x = text_y = 0.0f; /* retail leaves them unset for any other mode */
#endif
    av1_fn_00345200(self + 0x370, PS2_ADDR(box));
    icon_h = F32_AT(self, 0x1f0) * F32_AT(self, 0x1f8);
    icon_w = F32_AT(self, 0x1ec) * F32_AT(self, 0x1f4);
    text_w = box[4];
    text_h = box[5];
    width = icon_w + text_w;
    height = max_positive(icon_h, text_h);
    if (S32_AT(self, 0x2c) == 0) {
        F32_AT(self, 0x2c) = width;
    }
    if (S32_AT(self, 0x30) == 0) {
        F32_AT(self, 0x30) = height;
    }
    icon_x = F32_AT(self, 0x2c) * 0.5f - width * 0.5f;
    top = F32_AT(self, 0x30) * 0.5f;
    switch (S32_AT(self, 0x578)) {
    case CAPTION_LEFT_TOP:
        text_x = icon_x + icon_w;
        text_y = top - text_h * 0.5f;
        break;
    case CAPTION_RIGHT_TOP:
        text_x = icon_x - text_w;
        text_y = top - text_h * 0.5f;
        break;
    case CAPTION_LEFT_BOTTOM:
        text_x = icon_x + icon_w;
        text_y = top + icon_h * 0.5f - text_h;
        break;
    case CAPTION_RIGHT_BOTTOM:
        text_x = icon_x - text_w;
        text_y = top + icon_h * 0.5f - text_h;
        break;
    }
    av1_fn_00340248(self + 0x1c0, icon_x, top - icon_h * 0.5f);
    av1_fn_00340248(self + 0x370, text_x, text_y);
    av1_fn_00341d70(self);
}
