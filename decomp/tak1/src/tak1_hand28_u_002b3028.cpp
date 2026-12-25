#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Built with -fno-regmove: it matches only with it, and no function known to break under that flag lies in this file. */

/* The constructor does nothing; the loop over an array stays in the program. */
struct Vector {
    ps2_u128 v;
    Vector() {}
};

typedef struct {
    u8 r, g, b, a;
} Colour;

typedef struct {
    u8 pad_00[0x48];
    s32 bars;           /* 0x48: array of images, one bar a timer */
    s32 bar_count;      /* 0x4c */
} Manager;

extern "C" {
extern u8 av1_g_00441408[]; /* Manager */
extern s32 av1_fn_0021ca78(s32 size, s32 alignment, s32 flags);
extern void av1_fn_0021d098(s32 block);
extern s32 av1_fn_00220de0(void);
extern const void *av1_fn_00220e30(s32 timer);
extern f32 av1_fn_00220e88(s32 timer);
extern s32 av1_fn_002b2640(s32 texture, s32 layer, s32 order, s32 mode, const void *corners, const void *uvs, const void *colours, u32 cell);
extern void av1_fn_002b2aa8(s32 image, s32 frame, void *corners, void *uvs, void *colours);
extern s32 av1_fn_002b2da0(s32 image);
}

#define MANAGER ((Manager *)(void *)av1_g_00441408)
#define BARS ((s32 *)PS2_PTR(MANAGER->bars))

/* Where the bars are, in parts of the screen. */
#define BAR_LEFT 0.13f
#define BAR_WIDTH 0.8f
#define BAR_HEIGHT 0.005f
#define BAR_GAP 0.0075f
#define FIRST_BAR_TOP 0.04f

static __inline__ void set_x(Vector *at, f32 x) {
    ps2_u128 v = at->v;
    PS2_VU0J_SETI_K(x, v, x);
    at->v = v;
}
static __inline__ void set_y(Vector *at, f32 y) {
    ps2_u128 v = at->v;
    PS2_VU0J_SETI_K(y, v, y);
    at->v = v;
}
static __inline__ void set_z(Vector *at, f32 z) {
    ps2_u128 v = at->v;
    PS2_VU0J_SETI_K(z, v, z);
    at->v = v;
}

/* Draws one bar for each of the timers, as long as its share of the frame. */
extern "C" void func_002B3028(void) {
    Vector corners[4];
    s32 count = av1_fn_00220de0();
    s32 i;
    if (count != MANAGER->bar_count) {
        f32 top;
        if (MANAGER->bars != 0) {
            for (i = 0; i < MANAGER->bar_count; i++) av1_fn_002b2da0(BARS[i]);
            av1_fn_0021d098(MANAGER->bars);
        }
        MANAGER->bar_count = count;
        MANAGER->bars = av1_fn_0021ca78(count * (s32)sizeof(s32), 16, 0);
        top = FIRST_BAR_TOP;
        set_x(&corners[0], BAR_LEFT);
        set_x(&corners[3], BAR_LEFT);
        set_x(&corners[1], BAR_LEFT + 0.01f);
        set_x(&corners[2], BAR_LEFT + 0.01f);
        set_z(&corners[0], 0.0f);
        set_z(&corners[1], 0.0f);
        set_z(&corners[2], 0.0f);
        set_z(&corners[3], 0.0f);
        for (i = 0; i < count; i++) {
            Colour colour;
            set_y(&corners[0], top);
            set_y(&corners[1], top);
            set_y(&corners[2], top + BAR_HEIGHT);
            set_y(&corners[3], top + BAR_HEIGHT);
            top += BAR_HEIGHT + BAR_GAP;
            colour = *(const Colour *)av1_fn_00220e30(i);
            BARS[i] = av1_fn_002b2640(0x12345678, 0, 0x8000, 0x20, corners, 0, &colour, 0xffffffffU);
        }
    }
    for (i = 0; i < count; i++) {
        Vector *at;
        f32 share = av1_fn_00220e88(i);
        f32 right;
        if (share < BAR_HEIGHT) share = BAR_HEIGHT;
        if (share > 1.0f) share = 1.0f;
        av1_fn_002b2aa8(BARS[i], 0, &at, 0, 0);
        right = share * BAR_WIDTH + BAR_LEFT;
        set_x(&at[1], right);
        set_x(&at[2], right);
    }
}
