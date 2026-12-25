#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad_000[0x2f0];
    u8 limited;         /* 0x2f0: plane 6 cuts the depth short */
} Frustum;

typedef struct {
    f32 low[3];         /* 0x00 */
    f32 high[3];        /* 0x0c */
} Box;

typedef struct {
    f32 centre[3];      /* 0x00 */
    f32 radius;         /* 0x0c */
} Sphere;

/* Planes that a view test leaves out: one bit each, x to w = 0x80 to 0x10. All other bits have to be set. */
enum {
    ASK_ALL = 0xff0f,
    ASK_NOT_FAR = 0xff4f,       /* without plane 1 */
    ASK_NOT_7 = 0xff1f,         /* planes 4 to 7 without 7 */
    ASK_4_AND_5 = 0xff3f,
    PLANE_6 = 0x20
};

extern s32 av1_g_0042cdbc;  /* Frustum: the view that is drawn */

/* Whether a sphere reaches into the view. */
s32 func_0028A608(const Sphere *sphere, s32 without_far) {
    s32 first = ASK_ALL, second = ASK_NOT_7;
    s32 outside;
    ps2_u128 bits;
    PS2_VU0J_ARG(where, vf18);
    PS2_MMI_LOAD_UNALIGNED(bits, sphere);
    where = bits;
    if (without_far) {
        first = ASK_NOT_FAR;
        second = ASK_4_AND_5;
    }
    if (!((const Frustum *)PS2_PTR(av1_g_0042cdbc))->limited) second |= PLANE_6;
    PS2_VU0J_VIEW_SPHERE(outside, where, first, second);
    return outside == 0;
}
