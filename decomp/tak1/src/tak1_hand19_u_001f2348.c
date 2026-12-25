#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_001c2ac8(f32 x, f32 y);
extern f32 av1_fn_001c2b28(f32 x, f32 y);
extern f32 av1_fn_001c2b08(f32 x, f32 y);
extern f32 av1_fn_0037cdc8(f32 y, f32 x);
extern f32 av1_fn_001ac988(s32 view);
extern f32 av1_fn_001f41b8(void *ground, s32 kind);
extern f32 av1_g_0042b840; /* pi */
extern f32 av1_g_0042b844; /* two pi */

typedef struct {
    u8 pad_00[0x28];
    s16 delta;
    s16 index;
    s32 kind; /* s32 kind(s32 view) */
} ViewVtbl;

typedef struct {
    u8 pad_00[0xc];
    s32 vtbl;
    u8 pad_10[4];
    s32 mode;
} View;

typedef struct {
    u8 pad_00[0x68];
    f32 facing_x;
    u8 pad_6c[4];
    f32 facing_z;
    u8 pad_74[0x10];
    s32 view;
} Camera;

typedef struct {
    u8 pad_00[0x44];
    f32 dead_zone;
} Tuning;

typedef struct {
    u8 pad_000[0x104];
    s32 flags;
} Status;

typedef struct {
    u8 pad_0000[0xa4];
    s32 status;
    u8 pad_00a8[0x3d94];
    s32 camera;
} Actor;

/* What the player asks the character controller to do. */
typedef struct {
    u8 pad_000[0xe8];
    s32 tuning;
    u8 pad_0ec[0xed8];
    s32 mode;
    f32 speed;
    f32 angle;
    f32 turn;
    f32 vertical;
    f32 run;
    u8 pad_fdc[0x18];
    s32 ground_kind;
} Controller;

typedef struct {
    s32 actor;
    u8 pad_04[0x98];
    s32 controller;
    u8 pad_a0[0x10];
    u8 locked;
    u8 pad_b1[3];
    f32 locked_run;
} Steering;

static __inline__ Controller *controller_of(Steering *self) { return (Controller *)PS2_PTR(self->controller); }

/* What kind of view the camera shows, 0 for none; the view answers through its method table. */
static __inline__ s32 view_kind(Camera *camera) {
    View *view = (View *)PS2_PTR(camera->view);
    s32 kind;
    if (view == 0) {
        kind = 0;
    } else {
        const ViewVtbl *vtbl = (const ViewVtbl *)PS2_PTR(view->vtbl);
        kind = PS2_CALLFN(s32, (s32), vtbl->kind)(PS2_ADDR(view) + vtbl->delta);
    }
    return kind;
}

static __inline__ f32 wrap_angle(f32 angle) {
    if (angle > 1000.0f || angle < -1000.0f) angle = 0.0f;
    while (angle < -av1_g_0042b840) angle += av1_g_0042b844;
    while (angle > av1_g_0042b840) angle -= av1_g_0042b844;
    return angle;
}

/* The angle of the stick, relative to the way the camera faces. */
static __inline__ f32 camera_angle(Camera *camera, f32 x, f32 y) {
    f32 facing = av1_fn_0037cdc8(-camera->facing_x, -camera->facing_z);
    return wrap_angle(facing + av1_fn_001c2b08(x, y));
}

static __inline__ void move_along(Controller *controller, f32 angle, f32 speed) {
    controller->speed = speed;
    controller->mode = 0;
    controller->turn = 0.0f;
    controller->angle = angle;
}

static __inline__ void move_turning(Controller *controller, f32 turn) {
    controller->mode = 3;
    controller->turn = turn;
}

static __inline__ void set_run(Controller *controller, f32 run) {
    controller->vertical = 0.0f;
    controller->run = run;
}

static __inline__ f32 magnitude(f32 v) {
    f32 size;
    PS2_FPU_ABS_S(size, v);
    return size;
}

/* Turns the stick into a movement request that suits the current camera. */
void func_001F2348(Steering *self, f32 x, f32 y, f32 rate) {
    s32 kind = 0;
    Camera *camera = (Camera *)PS2_PTR(((Actor *)PS2_PTR(self->actor))->camera);
    if (!av1_fn_001c2ac8(x, y) && camera) kind = view_kind(camera);
    if (self->locked) {
        move_turning(controller_of(self), 0.0f);
        set_run(controller_of(self), self->locked_run);
    } else if (kind == 1 || kind == 6 || kind == 9 || kind == 10 || kind == 17 || kind == 13) {
        if (!(((Status *)PS2_PTR(((Actor *)PS2_PTR(self->actor))->status))->flags & 0x1000)) {
            f32 dead_zone = ((Tuning *)PS2_PTR(controller_of(self)->tuning))->dead_zone;
            f32 push = av1_fn_001c2b28(x, y);
            f32 angle;
#if !defined(__mips__)
            angle = 0.0f; /* the game leaves it unset in the remaining view modes */
#endif
            if (kind != 10) {
                if (kind != 13) {
                    angle = camera_angle(camera, x, y);
                } else {
                    s32 mode = ((View *)PS2_PTR(camera->view))->mode;
                    if (mode == 3 || mode == 9 || mode == 4 || mode == 8) angle = camera_angle(camera, x, y);
                }
            } else {
                f32 facing = av1_fn_001ac988(camera->view);
                angle = wrap_angle(facing + av1_fn_001c2b08(x, y));
            }
            if (push < dead_zone) {
                move_along(controller_of(self), angle, push / dead_zone);
                set_run(controller_of(self), 0.0f);
            } else {
                move_along(controller_of(self), angle, 1.0f);
                if (((Status *)PS2_PTR(((Actor *)PS2_PTR(self->actor))->status))->flags & 0x8000) {
                    set_run(controller_of(self), 0.0f);
                } else {
                    set_run(controller_of(self), rate * (push - dead_zone) / (1.0f - dead_zone));
                }
            }
        } else {
            controller_of(self)->mode = 5;
            set_run(controller_of(self), 0.0f);
        }
    } else {
        f32 grip = av1_fn_001f41b8((u8 *)controller_of(self) + 0xe8, controller_of(self)->ground_kind);
        if (magnitude(x) < 0.0001f) x = 0.0f;
        move_turning(controller_of(self), -x * grip);
        set_run(controller_of(self), y * rate);
    }
}
