#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 delta; s16 index; s32 fn; } VEntry;
typedef struct { u8 pad0[0x1a0]; s32 vtable; } Widget;

/* Virtual call: table entry at byte offset `off`, `this` adjusted by the entry's delta. */
#define ENTRY(w, off) ((const VEntry *)PS2_PTR((w)->vtable + (off)))
#define SELF(w, entry) (PS2_ADDR(w) + (entry)->delta)
#define VCALL(ret, types, w, off) PS2_CALLFN(ret, types, ENTRY(w, off)->fn)

typedef struct { u8 pad0[0x1c]; f32 seconds; } Clock;

#define CLOCK ((const Clock *)(const void *)av1_g_0043f9a0)

extern u8 av1_g_0043f9a0[];
extern f32 av1_g_0042b844;
extern f32 av1_g_0042ca8c;
extern f32 av1_g_0042ca90;
extern f32 av1_g_0042ca94;
extern f32 av1_g_0042ca98;
extern s32 av1_g_0042ca70;
extern s32 av1_g_00434b70[];
extern s32 av1_g_00434b90[];

/* Moves `value` towards zero by `step` without passing it. */
static __inline__ void approach_zero(f32 *value, f32 step) {
    if (*value > 0.0f) {
        *value -= step;
        if (*value < 0.0f) *value = 0.0f;
    } else if (*value < 0.0f) {
        *value += step;
        if (*value > 0.0f) *value = 0.0f;
    }
}

/* Sine of an angle in radians (VU0 microprogram at 0x88). */
static __inline__ f32 vu0_sin(f32 angle) {
    f32 r;
    PS2_VU0J_MICRO1(r, 0x88, angle);
    return r;
}

static __inline__ void widget_get_position(Widget *w, f32 *x, f32 *y) {
    VCALL(void, (s32, f32 *, f32 *), w, 0xa8)(SELF(w, ENTRY(w, 0xa8)), x, y);
}
static __inline__ void widget_set_position(Widget *w, f32 x, f32 y) {
    VCALL(void, (s32, f32, f32), w, 0xa0)(SELF(w, ENTRY(w, 0xa0)), x, y);
}

/* Moves every existing widget of a table sideways. */
#define MOVE_ALL(table, count, dx) \
    for (i = 0; i < (count); i++) { \
        if ((table)[i] != 0) { \
            widget_get_position((Widget *)PS2_PTR((table)[i]), &x, &y); \
            x += (dx); \
            widget_set_position((Widget *)PS2_PTR((table)[i]), x, y); \
        } \
    }

/* Slides the menu in from the side, then keeps it swinging: labels move one way, pictures the other. */
void func_0011F688(void) {
    s32 i;
    f32 dx, opposite, before;
    f32 x, y;

    before = av1_g_0042ca8c;
    if (before != 0.0f) {
        approach_zero(&av1_g_0042ca8c, CLOCK->seconds * 600.0f);
        opposite = before - av1_g_0042ca8c;
        dx = av1_g_0042ca8c - before;
        if (av1_g_0042ca8c == 0.0f) {
            av1_g_0042ca98 = 15.0f;
            av1_g_0042ca94 = 0.0f;
        }
    } else {
        before = av1_g_0042ca90;
        approach_zero(&av1_g_0042ca98, CLOCK->seconds * 15.0f);
        av1_g_0042ca94 += av1_g_0042b844 * (CLOCK->seconds * 4.0f);
        av1_g_0042ca90 = av1_g_0042ca98 * vu0_sin(av1_g_0042ca94);
        opposite = before - av1_g_0042ca90;
        dx = av1_g_0042ca90 - before;
    }
    MOVE_ALL((&av1_g_0042ca70), 3, dx)
    MOVE_ALL(av1_g_00434b70, 8, opposite)
    MOVE_ALL(av1_g_00434b90, 10, opposite)
}
