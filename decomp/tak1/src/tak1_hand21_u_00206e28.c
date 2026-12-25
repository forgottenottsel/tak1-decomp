#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { Vec3 right, up, forward; } Axes;
typedef struct { u8 pad000[0x320]; s32 kind; } Settings;
typedef struct {
    u8 pad000[0x50];
    Axes axes;         /* 0x0050 */
    u8 pad074[0x310];
    f32 heading;       /* 0x0384 */
    u8 pad388[0x3ac0];
    s32 settings;      /* 0x3e48 */
} Object;
typedef struct { u8 pad00[0x30]; s16 start_delta; s16 pad32; s32 start; } Methods;
typedef struct { u8 pad000[4]; s32 methods; u8 pad008[0x110]; } Mode;
typedef struct {
    s32 object;        /* 0x000 */
    u8 pad004[4];
    s32 mode;          /* 0x008: the one in use */
    s32 first_mode;    /* 0x00c */
    Mode close;        /* 0x010 */
    Mode far;          /* 0x128 */
    u8 pad240[0x40];
    f32 tilt, pitch, roll; /* 0x280 */
} Camera;

enum { KIND_CLOSE = 20 };

#define OBJECT(self) ((Object *)PS2_PTR((self)->object))

extern const f32 av1_gp_0042b848; /* a quarter turn */
extern f32 av1_fn_0037ccc8(f32 x);        /* asin */
extern f32 av1_fn_0037cdc8(f32 y, f32 x); /* atan2 */

static __inline__ ps2_u128 axes_up(const Axes *axes) {
    ps2_u128 q;
    f32 x = axes->up.x, y = axes->up.y, z = axes->up.z;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}
static __inline__ ps2_u128 axes_forward(const Axes *axes) {
    ps2_u128 q;
    f32 x = axes->forward.x, y = axes->forward.y, z = axes->forward.z;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}
static __inline__ f32 vec_x(ps2_u128 q) { f32 x; PS2_MMI_W0_F(x, q); return x; }
static __inline__ f32 vec_y(ps2_u128 q) { f32 y; PS2_MMI_PROT3W_W1_NV(y, q); return y; }
static __inline__ f32 vec_z(ps2_u128 q) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, q); return z; }
static __inline__ ps2_u128 negated(ps2_u128 v) { ps2_u128 r; PS2_VU0J_V3_VF0(sub, xyzw, r, v); return r; }
static __inline__ f32 minus_y(ps2_u128 v) { f32 r; ps2_u128 q; PS2_VU0J_VBC_VF0(sub, y, x, q, v); PS2_VU0J_QMFC2(r, q); return r; }
static __inline__ void mode_start(s32 mode) {
    const Methods *methods = (const Methods *)PS2_PTR(((const Mode *)PS2_PTR(mode))->methods);
    PS2_CALLFN(void, (s32), methods->start)(mode + methods->start_delta);
}

static __inline__ s32 is_close(const Camera *self) { return ((const Settings *)PS2_PTR(OBJECT(self)->settings))->kind == KIND_CLOSE; }

/* Takes heading and pitch over from the object it follows and starts the mode that fits it. */
s32 func_00206E28(Camera *self) {
    const Axes *axes = &OBJECT(self)->axes;
    ps2_u128 ahead = axes_forward(axes);
    f32 up = vec_y(ahead);
    /* Looking straight up or down: the heading comes from the up axis. */
    if (up > 0.9999f) {
        self->pitch = -av1_gp_0042b848;
        ahead = axes_up(axes);
        ahead = negated(ahead);
    } else if (up < -0.9999f) {
        self->pitch = av1_gp_0042b848;
        ahead = axes_up(axes);
    } else {
        self->pitch = av1_fn_0037ccc8(minus_y(ahead));
    }
    OBJECT(self)->heading = av1_fn_0037cdc8(vec_x(ahead), vec_z(ahead));
    self->tilt = 0.0f;
    self->roll = 0.0f;
    if (is_close(self)) {
        self->first_mode = PS2_ADDR(&self->close);
    } else {
        self->first_mode = PS2_ADDR(&self->far);
    }
    self->mode = self->first_mode;
    mode_start(self->mode);
    return self->mode;
}
