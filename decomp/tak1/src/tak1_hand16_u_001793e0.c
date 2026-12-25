#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 m[9]; } Matrix3;
typedef struct { f32 u, v; } Uv;
typedef struct { f32 sine, cosine; } SineCosine;

/* The timer shown on screen: a picture whose filled part grows, swinging about a pivot. */
typedef struct {
    f32 x, y, width, height;    /* 0x00, in 512x448 pixels */
    f32 swing_speed;            /* 0x10 */
    f32 swing_size;             /* 0x14 */
    f32 empty, full;            /* 0x18, parts of the picture */
    ps2_u128 pivot;             /* 0x20 */
    s32 texture;                /* 0x30 */
    s32 quad[2];                /* 0x34 */
} Timer;

extern s32 av1_gp_00424098; /* the timer */
typedef struct { u8 pad00[0x20]; f32 seconds; } Clock;
extern u8 av1_g_0043f9a0[];
#define CLOCK ((const Clock *)(const void *)av1_g_0043f9a0)
extern const char av1_g_004224a8[]; /* "fluff\\timer.dbl" */
extern s32 av1_fn_0021d158(s32 size);
extern s32 av1_fn_0028c110(const char *name, s32, s32);
extern s32 av1_fn_002b2448(s32 texture);
extern s32 av1_fn_002b2640(s32 id, s32 type, s32 group, s32 flags, void *corners, void *uv, s32, u32);
extern void av1_fn_0020fa58(const void *timer, const void *turn, void *corners, void *uv, f32 x, f32 y, f32 width, f32 height, f32 part);

static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ f32 sine(f32 angle) { f32 r; PS2_VU0J_MICRO1(r, 0x88, angle); return r; }
static __inline__ void sine_cosine(f32 angle, f32 *sine, f32 *cosine) {
    SineCosine r;
    PS2_VU0J_MICRO2(r.sine, r.cosine, 0xd0, angle);
    *sine = r.sine;
    *cosine = r.cosine;
}
static __inline__ void set_rotation_z(Matrix3 *r, f32 angle) {
    f32 s;
    f32 c;
    sine_cosine(angle, &s, &c);
    r->m[0] = c;    r->m[1] = s;    r->m[2] = 0.0f;
    r->m[3] = -s;   r->m[4] = c;    r->m[5] = 0.0f;
    r->m[6] = 0.0f; r->m[7] = 0.0f; r->m[8] = 1.0f;
}
/* The game constructs its arrays with an empty loop. */
static __inline__ void construct(s32 count) {
    s32 left;
    for (left = count - 1; left != -1; left--) {}
}

static __inline__ s32 create_timer(void) {
    Timer *timer;
    Matrix3 turn;
    s32 i;

    timer = (Timer *)PS2_PTR(av1_fn_0021d158(sizeof(Timer)));
    timer->width = 64.0f;
    timer->height = 128.0f;
    timer->x = 416.0f;
    timer->y = 288.0f;
    timer->pivot = vec_make(0.8625f, 0.8142857f, 0.0f);
    timer->swing_speed = 5.0f;
    timer->swing_size = 0.05f;
    timer->empty = 0.265625f;
    timer->full = 0.8359375f;
    timer->texture = av1_fn_0028c110(av1_g_004224a8, 0, 0);
    av1_fn_002b2448(timer->texture);
    set_rotation_z(&turn, sine(CLOCK->seconds * timer->swing_speed) * timer->swing_size);
    for (i = 0; i < 2; i++) {
        ps2_u128 corners[4];
        Uv uv[4];
        construct(4);
        construct(4);
        av1_fn_0020fa58(timer, &turn, corners, uv, timer->x, timer->y, timer->width, timer->height, 0.0f);
        timer->quad[i] = av1_fn_002b2640(i, 0x8000, (u16)(0x1ffe + i), 0x108, corners, uv, 0, 0xffffffffU);
    }
    return PS2_ADDR(timer);
}

/* Creates the timer and its two quads, once. */
void func_001793E0(void) {
    if (av1_gp_00424098 == 0) av1_gp_00424098 = create_timer();
}
