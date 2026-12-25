#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    f32 m[9]; /* rows: right, up, forward */
} Matrix3;

/* What the head turns by: an angle for each axis. */
typedef struct {
    ps2_u128 angles;
} Turn;

typedef struct {
    s32 type;            /* 0x000 */
    u8 pad004[0x4c];
    Matrix3 rotation;    /* 0x050 */
    u8 pad074[0x24c];
    Turn look;           /* 0x2c0 */
    u8 pad2d0[0x174];
    s32 target;          /* 0x444: address of the object looked at, or 0 */
    u8 mode;             /* 0x448 */
    u8 pad449[3];
    f32 limit;           /* 0x44c */
    u8 pad450[0x10];
    f32 heading;         /* 0x460: to the target's, when it was chosen */
    s32 unk464;          /* 0x464 */
    u8 pad468[0x24];
    s32 sound;           /* 0x48c */
} Character;

extern f32 av1_g_0042b840; /* half a turn */
extern f32 av1_g_0042b844; /* a whole turn */
extern s32 av1_g_0042c824; /* the class of objects that are gone: mask */
extern s32 av1_gp_0042c820; /* and number */
extern s32 av1_gp_00429030; /* sound player */
extern s32 av1_fn_00267da8(s32 player, s32 sound, f32 volume, f32 seconds);
extern s32 av1_fn_002eea88(void *self, s32 target);
extern void av1_fn_0032ee80(void *self);
extern s32 av1_fn_00331bd8(const void *rotation, void *angles); /* the angles of a rotation */
extern f32 av1_fn_0037cdc8(f32 x, f32 z); /* atan2 */

static __inline__ ps2_u128 vec_pack(f32 x, f32 y, f32 z) {
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}

static __inline__ f32 lane_x(ps2_u128 q) { f32 f; PS2_MMI_W0_F(f, q); return f; }
static __inline__ f32 lane_y(ps2_u128 q) { f32 f; PS2_MMI_PROT3W_W1_NV(f, q); return f; }
static __inline__ f32 lane_z(ps2_u128 q) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, q); return f; }

/* The same angle between minus half a turn and half a turn. */
static __inline__ f32 wrap_angle(f32 angle) {
    if (angle > 1000.0f || angle < -1000.0f) angle = 0.0f;
    while (angle < -av1_g_0042b840) angle += av1_g_0042b844;
    while (angle > av1_g_0042b840) angle -= av1_g_0042b844;
    return angle;
}

static __inline__ f32 heading_of(const Matrix3 *rotation) {
    ps2_u128 forward = vec_pack(rotation->m[6], rotation->m[7], rotation->m[8]);
    f32 x = lane_x(forward);
    f32 z = lane_z(forward);
    return av1_fn_0037cdc8(x, z);
}

/* Makes the character look at `target`, or stops it when there is none, and fades its sound out or in. */
void func_0032CD78(Character *self, Character *target, u8 mode, f32 limit) {
    if (target) {
        f32 heading;

        self->mode = mode;
        self->limit = limit;
        self->target = PS2_ADDR(target);
        heading = heading_of(&target->rotation);
        heading = wrap_angle(heading_of(&self->rotation) - heading);
        self->unk464 = 0;
        self->heading = heading;
        av1_fn_002eea88(self, PS2_ADDR(target));
        if (self->sound) av1_fn_00267da8(av1_gp_00429030, self->sound, 0.0f, 1.0f);
    } else {
        const Character *old = (const Character *)PS2_PTR(self->target);
        s32 gone = av1_gp_0042c820;

        if (old && (old->type & av1_g_0042c824) != gone) {
            f32 x, y, z;

            av1_fn_00331bd8(&self->rotation, &self->look);
            x = wrap_angle(lane_x(self->look.angles));
            y = wrap_angle(lane_y(self->look.angles));
            z = wrap_angle(lane_z(self->look.angles));
            self->look.angles = vec_pack(x, y, z);
        }
        self->target = 0;
        av1_fn_002eea88(self, 0);
        if (self->sound) av1_fn_00267da8(av1_gp_00429030, self->sound, 1.0f, 0.5f);
    }
    av1_fn_0032ee80(self);
}
