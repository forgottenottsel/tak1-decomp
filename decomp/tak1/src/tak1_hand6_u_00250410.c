#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void *av1_fn_00380e38(void *dst, s32 val, u32 len);
extern void av1_fn_002529e0(void *cam, s32 on);
extern void av1_fn_00252a00(void *cam, f32 x, f32 y, f32 w, f32 h);
extern u8 av1_g_003e5700[];

typedef struct {
    u8 r, g, b, a;
} Rgba;

typedef struct {
    f32 fov;       /* 0x00 */
    f32 near_z;    /* 0x04 */
    f32 far_z;     /* 0x08 */
    u8 pad0c[4];
    f32 fog_near;  /* 0x10 */
    f32 fog_far;   /* 0x14 */
    u8 fog_on;     /* 0x18 */
    Rgba fog;      /* 0x19 */
    u8 pad1d[3];
    s32 f20;       /* 0x20 */
    f32 f24;       /* 0x24 */
    u8 pad28[0x48];
    u8 proj_dirty; /* 0x70 */
    u8 pad71[0x1f];
    u8 dirty;      /* 0x90 */
    u8 pad91[0x7cf];
    Rgba clear;    /* 0x860 */
    u8 pad864[0xc];
} Camera;

typedef struct {
    u8 pad00[0x10];
    f32 fov;      /* 0x10 */
    f32 near_z;   /* 0x14 */
    f32 far_z;    /* 0x18 */
    f32 fog_near; /* 0x1c */
    f32 fog_far;  /* 0x20 */
    u8 fog_on;    /* 0x24 */
    Rgba fog;     /* 0x25 */
    u8 pad29[3];
    s32 f2c;      /* 0x2c */
    f32 f30;      /* 0x30 */
    Rgba clear;   /* 0x34 */
    u32 flags;    /* 0x38 */
} CameraDefaults;

#define DEFAULTS ((CameraDefaults *)(void *)av1_g_003e5700)

static __inline__ void set_fov(Camera *c, f32 v) {
    if (c->fov != v) {
        c->fov = v;
        c->proj_dirty = c->dirty = 1;
    }
}
static __inline__ void set_near(Camera *c, f32 v) {
    if (c->near_z != v) {
        c->near_z = v;
        c->proj_dirty = c->dirty = 1;
    }
}
static __inline__ void set_far(Camera *c, f32 v) {
    if (c->far_z != v) {
        c->far_z = v;
        c->proj_dirty = c->dirty = 1;
    }
}
static __inline__ void set_fog_near(Camera *c, f32 v) {
    if (c->fog_near != v) {
        c->fog_near = v;
        c->dirty = 1;
    }
}
static __inline__ void set_fog_far(Camera *c, f32 v) {
    if (c->fog_far != v) {
        c->fog_far = v;
        c->dirty = 1;
    }
}
static __inline__ void set_fog_on(Camera *c, u8 on) {
    if (c->fog_on != on) {
        c->fog_on = on;
        c->dirty = 1;
    }
}

/* Resets a camera to the default settings, with a full-screen viewport. */
void func_00250410(Camera *c) {
    Rgba color;

    av1_fn_00380e38(c, 0, sizeof(Camera));
    set_fov(c, DEFAULTS->fov);
    set_near(c, DEFAULTS->near_z);
    set_far(c, DEFAULTS->far_z);
    set_fog_near(c, DEFAULTS->fog_near);
    set_fog_far(c, DEFAULTS->fog_far);
    set_fog_on(c, DEFAULTS->fog_on);
    color = DEFAULTS->fog;
    c->fog = color;
    c->f20 = DEFAULTS->f2c;
    c->f24 = DEFAULTS->f30;
    color = DEFAULTS->clear;
    c->clear = color;
    av1_fn_002529e0(c, DEFAULTS->flags & 1);
    av1_fn_00252a00(c, 0.0f, 0.0f, 1.0f, 1.0f);
}
