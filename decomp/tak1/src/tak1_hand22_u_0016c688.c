#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_00421f38;
extern s32 av1_gp_0042820c;
extern s32 av1_gp_0042c498; /* camera mode to go back to */
extern void av1_fn_00136e80(s32 player, s32 on);
extern s32 av1_fn_00226b30(void *modes, s32 number);
extern void av1_fn_002271f8(void *camera, f32 seconds);
extern void av1_fn_00228e90(s32 mode, void *position);
extern void av1_fn_00228ea8(s32 mode, void *target);
extern void av1_fn_002bdf98(s32 script, s32 ctx, s32 result);
extern s32 av1_fn_002be098(s32 script, s32 ctx);

#define MODE_LOOK 4

#define S32_AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define F32_AT(p, o) (*(f32 *)PS2_PTR((p) + (o)))
#define VEC_AT(p, o) (*(ps2_u128 *)PS2_PTR((p) + (o)))

typedef struct { s16 delta; s16 pad; s32 fn; } Method;
typedef struct { u8 pad_00[0x28]; Method number; } ModeTable;
typedef struct { u8 pad_00[0xc]; s32 table; } Mode;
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
    const ModeTable *table;
    s32 mode = modes->mode;
    if (mode == 0) return 0;
    table = (const ModeTable *)PS2_PTR(((const Mode *)PS2_PTR(mode))->table);
    return PS2_CALLFN(s32, (s32), table->number.fn)(mode + table->number.delta);
}

static __inline__ Modes *camera_modes(Camera *camera) { return &camera->modes; }

/* Switches the mode; when it changed, the camera blends over from where it is. */
static __inline__ void camera_switch(Camera *camera, s32 number) {
    if (av1_fn_00226b30(camera_modes(camera), number)) {
        camera->blend_left = camera->blend_time;
        camera->from_position = camera->position;
        mat3_copy(camera->from_rotation, camera->rotation);
    }
}

/* Loads a vector that is not quad aligned. */
static __inline__ ps2_u128 vec_load(const ps2_u128 *at) {
    ps2_u128 v;
    PS2_MMI_LOAD_UNALIGNED(v, at);
    return v;
}


/* Script function: lets the camera look from the object at a point, or puts the old mode back. */
void func_0016C688(s32 script, s32 ctx) {
    s32 self = S32_AT(script, 0xc8);
    s32 point = av1_fn_002be098(script, ctx);
    s32 on = av1_fn_002be098(script, ctx);
    Camera *camera = (Camera *)PS2_PTR(av1_gp_0042820c);

    if (on && av1_gp_0042c498 != MODE_LOOK) {
        s32 mode;
        ps2_u128 target;
        av1_gp_0042c498 = modes_number(camera_modes(camera));
        av1_fn_002271f8(camera, 1.0f);
        camera_switch(camera, MODE_LOOK);
        mode = camera_modes(camera)->mode;
        av1_fn_00228e90(mode, PS2_PTR(self + 0x40));
        target = vec_load((const ps2_u128 *)PS2_PTR(point));
        av1_fn_00228ea8(mode, &target);
        av1_fn_00136e80(av1_gp_00421f38, 0);
    } else {
        av1_fn_002271f8(camera, 1.0f);
        camera_switch(camera, av1_gp_0042c498);
        av1_fn_00136e80(av1_gp_00421f38, 1);
    }
    av1_fn_002bdf98(script, ctx, on);
}
