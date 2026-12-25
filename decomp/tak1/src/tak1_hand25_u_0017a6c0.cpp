#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

#define DIGIT_COUNT 4
#define DIGIT_WIDTH 32.0f
#define SCREEN_WIDTH 512.0f
#define SCREEN_HEIGHT 448.0f

class Vector {
public:
    Vector() {}
    void set(f32 x, f32 y, f32 z) {
        ps2_u128 v;
        PS2_MMI_PEXTLW_NV(v, z, x);
        PS2_MMI_PEXTLW_NV(v, y, v);
        q = v;
    }

private:
    ps2_u128 q;
};

class TexCoord {
public:
    TexCoord() {}
    void set(f32 new_u, f32 new_v) { u = new_u; v = new_v; }

private:
    f32 u, v;
};

/* One bar on the screen: a filled part, a frame around it and a cap at its end. */
struct Meter {
    f32 x, y;               /* 0x00 */
    f32 width, height;      /* 0x08 */
    f32 low, high;          /* 0x10: where the filled part starts and ends in the picture */
    u8 mirrored;            /* 0x18: grows to the left */
    f32 amount;             /* 0x1c: shown now */
    f32 target;             /* 0x20: amount to move to */
    s32 fill;               /* 0x24 */
    s32 frame;              /* 0x28 */
    s32 cap;                /* 0x2c */
};
struct Meters {
    s32 texture;            /* 0x00 */
    Meter meters[3];        /* 0x04 */
    s32 digits[DIGIT_COUNT]; /* 0x94 */
    s32 digit_count;        /* 0xa4 */
    s32 digit;              /* 0xa8 */
};
typedef struct { u32 kinds; u8 pad004[0x264]; s32 id; } Actor;

extern "C" {
extern u8 av1_g_0042c820[8]; /* kind */
extern u8 av1_g_0042c860[8];  /* kind */
extern s32 av1_gp_0042409c;  /* the meters */
extern void av1_fn_002b2448(s32 layer);
extern s32 av1_fn_002b2640(s32 texture, s32 b, s32 c, s32 flags, const void *corners, const void *coords, s32, u32 user);
extern void av1_fn_002b2da0(s32 sprite);
extern s32 av1_fn_002be098(s32 script, s32 state);
}

/* A kind of actor: which bits to look at and what they must be. */
typedef struct { u32 bits, mask; } Kind;
#define KIND(global) ((const Kind *)(const void *)(global))

static __inline__ void set_corners(Vector *corners, f32 left, f32 top, f32 width, f32 height) {
    f32 right = left + width;
    f32 bottom = top + height;
    left *= 1.0f / SCREEN_WIDTH;
    right *= 1.0f / SCREEN_WIDTH;
    top *= 1.0f / SCREEN_HEIGHT;
    bottom *= 1.0f / SCREEN_HEIGHT;
    corners[0].set(left, top, 0.0f);
    corners[1].set(right, top, 0.0f);
    corners[2].set(right, bottom, 0.0f);
    corners[3].set(left, bottom, 0.0f);
}
/* Makes the sprite of one digit, `slot` digits to the right of the place. */
static __inline__ s32 digit_show(const Meters *all, s32 digit, s32 slot) {
    Vector corners[4];
    TexCoord coords[4];
    const Meter *meter = &all->meters[0];
    set_corners(corners, all->meters[0].x + slot * DIGIT_WIDTH, meter->height + meter->y, DIGIT_WIDTH, meter->height);
    coords[0].set(0.0f, 0.0f);
    coords[1].set(1.0f, 0.0f);
    coords[2].set(1.0f, 1.0f);
    coords[3].set(0.0f, 1.0f);
    return av1_fn_002b2640(digit + 5, 0x8000, 0x2000, 0x408, corners, coords, 0, 0xffffffffU);
}

/* Script command: shows a number of equal digits on the head-up display, or fills one of its two bars. */
extern "C" void func_0017A6C0(s32 script, s32 state) {
    s32 actor = av1_fn_002be098(script, state);
    s32 value = av1_fn_002be098(script, state);
    s32 digit = av1_fn_002be098(script, state);
    s32 count = av1_fn_002be098(script, state);
    Meters *all = (Meters *)PS2_PTR(av1_gp_0042409c);
    const Actor *who = (const Actor *)PS2_PTR(actor);
    s32 i;

    if (all == 0) return;
    if ((who->kinds & KIND(av1_g_0042c860)->mask) == KIND(av1_g_0042c860)->bits) {
        if (count == all->digit_count && digit == all->digit) return;
        all->digit_count = count;
        all->digit = digit;
        for (i = 0; i < DIGIT_COUNT; i++) {
            if (all->digits[i] != 0) av1_fn_002b2da0(all->digits[i]);
        }
        av1_fn_002b2448(all->texture);
        for (i = 0; i < count; i++) {
            all->digits[i] = digit_show(all, digit, i);
        }
    } else if ((who->kinds & KIND(av1_g_0042c820)->mask) == KIND(av1_g_0042c820)->bits) {
        if (who->id == 120) all->meters[1].target = value * 0.01f;
        else if (who->id == 121) all->meters[2].target = value * 0.01f;
    }
}
