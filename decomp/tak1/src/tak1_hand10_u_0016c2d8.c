#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_00421f38;
extern s32 av1_gp_0042820c;
extern s32 av1_gp_0042c494; /* camera mode to go back to */
extern void av1_fn_00136e80(s32 player, s32 on);
extern s32 av1_fn_001b0ad8(s32 mode, s32 name);
extern void av1_fn_0021d348(s32 mem);
extern s32 av1_fn_00226b30(void *modes, s32 number);
extern void av1_fn_002271f8(void *camera, f32 seconds);
extern s32 av1_fn_002be098(s32 script, s32 ctx);
extern f32 av1_fn_002be0f8(s32 script, s32 ctx);
extern s32 av1_fn_002be150(s32 script, s32 ctx, u8 *is_copy);
extern f32 av1_fn_002d27d0(s32 path);

#define MODE_PATH 12

#define S32_AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define F32_AT(p, o) (*(f32 *)PS2_PTR((p) + (o)))
#define VEC_AT(p, o) (*(ps2_u128 *)PS2_PTR((p) + (o)))

typedef struct {
    u8 pad_00[0x10];
    s32 mode;
} Modes;

typedef struct {
    u8 pad_00[0x40];
    ps2_u128 position;
    f32 rotation[9];
    Modes modes;
    u8 has_blend;
    u8 pad_89[3];
    f32 blend_time;
    f32 blend_left;
    u8 is_blending;
    u8 pad_95[0xb];
    ps2_u128 from_position;
    f32 from_rotation[9];
} Camera;

static __inline__ void mat3_copy(f32 *out, const f32 *in) {
    out[0] = in[0];
    out[1] = in[1];
    out[2] = in[2];
    out[3] = in[3];
    out[4] = in[4];
    out[5] = in[5];
    out[6] = in[6];
    out[7] = in[7];
    out[8] = in[8];
}

/* The number of the mode that is on, or 0. */
static __inline__ s32 modes_number(const Modes *modes) {
    s32 mode = modes->mode;
    if (mode == 0) return 0;
    return PS2_CALLFN(s32, (s32), S32_AT(S32_AT(mode, 0xc), 0x2c))(mode + *(s16 *)PS2_PTR(S32_AT(mode, 0xc) + 0x28));
}

/* Switches the mode; when it changed, the camera blends over from where it is. */
static __inline__ void camera_switch(Camera *camera, s32 number) {
    if (av1_fn_00226b30(&camera->modes, number)) {
        camera->blend_left = camera->blend_time;
        camera->from_position = camera->position;
        mat3_copy(camera->from_rotation, camera->rotation);
    }
}

typedef struct {
    u8 pad_00[0x14];
    f32 speed;
    s32 pad_18;
    s32 target;
    s32 anchor;
    u8 pad_24[0x20];
    s32 path;
} PathMode;

/* Starts moving, with or without a blend. */
static __inline__ void camera_go(Camera *camera, f32 seconds, u8 is_blending) {
    camera->is_blending = is_blending;
    av1_fn_002271f8(camera, seconds);
}

static __inline__ Modes *camera_modes(Camera *camera) { return &camera->modes; }

/* Script function: plays a camera path by name, or puts the old mode back. */
void func_0016C2D8(s32 script, s32 ctx) {
    s32 target = 0;
    s32 anchor = 0;
    u8 is_copy;
    f32 seconds = av1_fn_002be0f8(script, ctx);
    s32 name = av1_fn_002be150(script, ctx, &is_copy);
    f32 speed = av1_fn_002be0f8(script, ctx);
    s32 anchor_object = av1_fn_002be098(script, ctx);
    s32 target_object = av1_fn_002be098(script, ctx);
    s32 on = av1_fn_002be098(script, ctx) == 1;
    Camera *camera;

    if (target_object) target = S32_AT(target_object, 0xa4); /* retail reads it twice */
    if (anchor_object) anchor = S32_AT(anchor_object, 0xa4);
    camera = (Camera *)PS2_PTR(av1_gp_0042820c);
    if (target_object) target = S32_AT(target_object, 0xa4);
    if (on && av1_gp_0042c494 != MODE_PATH) {
        if (modes_number(camera_modes(camera)) != MODE_PATH) {
            PathMode *mode;
            av1_gp_0042c494 = modes_number(camera_modes(camera));
            av1_fn_002271f8(camera, 1.0f);
            camera_switch(camera, MODE_PATH);
            mode = (PathMode *)PS2_PTR(camera_modes(camera)->mode);
            av1_fn_001b0ad8(PS2_ADDR(mode), name);
            mode->target = target;
            mode->anchor = anchor;
            if (speed < 0.0f) speed = av1_fn_002d27d0(mode->path) / -speed;
            mode->speed = speed;
            av1_fn_00136e80(av1_gp_00421f38, 0);
            *(u8 *)PS2_PTR(av1_gp_00421f38 + 0x3911) = 1;
        }
    } else {
        if (seconds <= 0.0f) {
            av1_fn_002271f8(camera, 0.01f);
        } else {
            camera->has_blend = 1;
            camera_go(camera, seconds, 1);
        }
        camera_switch(camera, av1_gp_0042c494);
        *(u8 *)PS2_PTR(av1_gp_00421f38 + 0x3911) = 0;
        av1_fn_00136e80(av1_gp_00421f38, 1);
    }
    if (is_copy && name) av1_fn_0021d348(name);
}
