#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern s32 av1_fn_002b2640(s32 mode, s32 type, s32 group, s32 flags, const void *corners, const void *texture, const void *colour, u32 mask);
extern u8 av1_g_0042e1d0[]; /* corners of the bar along the bottom */
extern u8 av1_g_0042e210[]; /* corners of the bar along the top */
extern s32 av1_gp_00420c48; /* the bars' colour */
extern s32 av1_gp_0042c434; /* the bottom corners are filled in */
extern s32 av1_gp_0042c438; /* the top corners are filled in */
}

typedef struct {
    u8 pad00[0x30];
    s32 bottom_mesh; /* 0x30 */
    s32 top_mesh;    /* 0x34 */
} Letterbox;

struct Vector {
    ps2_u128 q;
    void set(f32 x, f32 y, f32 z) {
        ps2_u128 v;
        PS2_MMI_PEXTLW_NV(v, z, x);
        PS2_MMI_PEXTLW_NV(v, y, v);
        q = v;
    }
};

#define BOTTOM_CORNERS ((Vector *)(void *)av1_g_0042e1d0)
#define TOP_CORNERS ((Vector *)(void *)av1_g_0042e210)

static __inline__ s32 make_bar(const Vector *corners) {
    return av1_fn_002b2640(0x12345678, 0, 0xffff, 0x20, corners, 0, &av1_gp_00420c48, 0xffffffffU);
}

/* Creates the two bars at the bottom and the top of the screen the first time it is called. */
extern "C" void func_0010D9B8(Letterbox *self) {
    if (self->bottom_mesh == 0) {
        if (!av1_gp_0042c434) {
            Vector *corner = BOTTOM_CORNERS;
            corner->set(0.0f, 0.0f, 0.0f);
            corner++;
            corner->set(1.0f, 0.0f, 0.0f);
            corner++;
            corner->set(1.0f, 0.05f, 0.0f);
            corner++;
            corner->set(0.0f, 0.05f, 0.0f);
            av1_gp_0042c434 = 1;
        }
        if (!av1_gp_0042c438) {
            Vector *corner = TOP_CORNERS;
            corner->set(0.0f, 0.95f, 0.0f);
            corner++;
            corner->set(1.0f, 0.95f, 0.0f);
            corner++;
            corner->set(1.0f, 1.0f, 0.0f);
            corner++;
            corner->set(0.0f, 1.0f, 0.0f);
            av1_gp_0042c438 = 1;
        }
        self->bottom_mesh = make_bar(BOTTOM_CORNERS);
        self->top_mesh = make_bar(TOP_CORNERS);
    }
}
