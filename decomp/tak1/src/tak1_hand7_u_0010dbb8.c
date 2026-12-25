#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Orientation and lens values of a camera view. */
typedef struct {
    f32 v[9];
} Lens_10dbb8;

/* One player's camera slot (0xf0 bytes). */
typedef struct {
    u8 pad_00[0x40];
    ps2_u128 pos;           /* 0x40 */
    Lens_10dbb8 lens;       /* 0x50 */
    u8 modes[0x14];         /* 0x74: list of camera modes */
    u8 blending;            /* 0x88 */
    u8 pad_89[3];
    f32 blend_time;         /* 0x8c */
    f32 blend_left;         /* 0x90 */
    u8 pad_94[0xc];
    ps2_u128 from_pos;      /* 0xa0 */
    Lens_10dbb8 from_lens;  /* 0xb0 */
    u8 pad_d4[0x1c];
} CameraSlot_10dbb8;

/* Render view settings; the two flags mark the projection as changed. */
typedef struct {
    u8 pad_00[8];
    f32 near_z;
    f32 far_z;
    u8 pad_10[0x60];
    u8 dirty_70;
    u8 pad_71[0x1f];
    u8 dirty_90;
} Projection_10dbb8;

typedef struct {
    u8 pad_00[0x40];
    s32 player;
    s32 mode;
    u8 pad_48[8];
    u8 params[0x10];        /* 0x50 */
    f32 near_z;             /* 0x60 */
    f32 far_z;              /* 0x64 */
} CameraTrigger_10dbb8;

extern s32 av1_fn_00226b30(void *modes, s32 mode);
extern u8 *av1_fn_00226b80(void *modes, s32 mode);
extern void av1_fn_00228eb8(u8 *mode, u8 *params);
extern s32 av1_fn_002ae140(s32 index);
extern s32 av1_g_0042820c;

static __inline__ CameraSlot_10dbb8 *camera_slot(s32 player) {
    s32 slot = player * (s32)sizeof(CameraSlot_10dbb8);
    slot += av1_g_0042820c;
    return (CameraSlot_10dbb8 *)PS2_PTR(slot);
}

static __inline__ void copy_lens(Lens_10dbb8 *dst, const Lens_10dbb8 *src) {
    dst->v[0] = src->v[0];
    dst->v[1] = src->v[1];
    dst->v[2] = src->v[2];
    dst->v[3] = src->v[3];
    dst->v[4] = src->v[4];
    dst->v[5] = src->v[5];
    dst->v[6] = src->v[6];
    dst->v[7] = src->v[7];
    dst->v[8] = src->v[8];
}

static __inline__ void select_mode(CameraSlot_10dbb8 *slot, s32 mode) {
    if (av1_fn_00226b30(slot->modes, mode) != 0) {
        slot->blend_left = 0.0f;
        if (slot->blending) {
            slot->blend_left = slot->blend_time;
            slot->from_pos = slot->pos;
            copy_lens(&slot->from_lens, &slot->lens);
        }
    }
}

static __inline__ void set_near(Projection_10dbb8 *proj, f32 z) {
    if (proj->near_z != z) {
        proj->near_z = z;
        proj->dirty_90 = 1;
        proj->dirty_70 = 1;
    }
}

static __inline__ void set_far(Projection_10dbb8 *proj, f32 z) {
    if (proj->far_z != z) {
        proj->far_z = z;
        proj->dirty_90 = 1;
        proj->dirty_70 = 1;
    }
}

/* Switches the player's camera to the trigger's mode, hands mode 4 its parameters and sets the clip planes. */
void func_0010DBB8(CameraTrigger_10dbb8 *self) {
    select_mode(camera_slot(self->player), self->mode);
    av1_fn_00228eb8(av1_fn_00226b80(camera_slot(self->player)->modes, 4), self->params);
    set_near((Projection_10dbb8 *)PS2_PTR(av1_fn_002ae140(0) + 0x10), self->near_z);
    set_far((Projection_10dbb8 *)PS2_PTR(av1_fn_002ae140(0) + 0x10), self->far_z);
}
