#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0025e420(void *self, void *layer);
extern void av1_fn_00380e38(void *dst, s32 val, u32 len);

typedef struct { u8 pad00[0xf0]; } Layer;
typedef struct {
    u8 pad000[0x68];
    f32 scale_x;          /* 0x068 */
    f32 scale_y;          /* 0x06c */
    s32 start_color[4];   /* 0x070 */
    u8 pad080[2];
    u8 enabled;           /* 0x082 */
    u8 pad083[5];
    s32 end_color[4];     /* 0x088 */
    u8 pad098[8];
    ps2_u128 direction;   /* 0x0a0 */
    s32 percent[4];       /* 0x0b0 */
    f32 speed;            /* 0x0c0 */
    f32 range;            /* 0x0c4 */
    u8 pad0c8[4];
    f32 middle;           /* 0x0cc */
    f32 step;             /* 0x0d0 */
    u8 pad0d4[4];
    f32 near_size;        /* 0x0d8 */
    f32 far_size;         /* 0x0dc */
    f32 distance;         /* 0x0e0 */
    u8 pad0e4[0xfc];
    Layer layers[6];      /* 0x1e0 */
    u8 pad780[0x10];
} Settings;

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

/* Clears a block of effect settings and fills in the defaults. */
void func_0025E300(void *self, Settings *settings) {
    s32 i;
    av1_fn_00380e38(settings, 0, sizeof(*settings));
    settings->direction = vec_make(0.0f, 1.0f, 0.0f);
    settings->scale_x = 1.0f;
    settings->scale_y = 1.0f;
    settings->percent[0] = 100;
    settings->percent[1] = 100;
    settings->percent[2] = 100;
    settings->percent[3] = 100;
    settings->speed = 1.0f;
    settings->range = 100.0f;
    settings->start_color[0] = 255;
    settings->start_color[1] = 255;
    settings->start_color[2] = 255;
    settings->start_color[3] = 255;
    settings->end_color[0] = 255;
    settings->end_color[1] = 255;
    settings->end_color[2] = 255;
    settings->end_color[3] = 255;
    settings->middle = 0.5f;
    settings->step = 0.01f;
    settings->near_size = 10.0f;
    settings->far_size = 20.0f;
    settings->distance = 100.0f;
    settings->enabled = 1;
    for (i = 0; i < 6; i++) av1_fn_0025e420(self, &settings->layers[i]);
}
