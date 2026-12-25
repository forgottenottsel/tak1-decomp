#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_002edfa0(void *object); /* constructor of the base: returns the object */
extern u8 av1_g_00414798[];
extern u8 av1_g_00414858[];
extern u8 av1_g_004149e0[];

typedef struct {
    f32 m[9];
} Matrix3;

typedef struct {
    s32 vtable;
    s32 target;
    u8 is_enabled;
    u8 unk9[7];
} Link;

typedef struct {
    u8 unk0[0x20];
    s32 rotation;
    s32 position;
} Pose;

typedef struct {
    u8 unk0[0x30];
    s32 vtable;
    u8 unk34[0xc];
    ps2_u128 position;
    Matrix3 rotation;
    u8 unk74[0x44];
    s32 link_ref;
    u8 unkbc[0xd4];
    Pose pose;
    u8 unk1b8[0x38];
    Link link;
    f32 scale;
    f32 speed;
    Matrix3 turn;
    Matrix3 last_turn;
    ps2_u128 offset;
    Matrix3 lean;
    u8 unk284[0xcc];
    ps2_u128 shown_position;
    Matrix3 shown_rotation;
    u8 unk384[0xc];
    ps2_u128 velocity;
    Matrix3 spin;
    u8 unk3c4[0xc];
    ps2_u128 history[4];
    u8 unk410[8];
    u8 is_moving;
} Object;

static __inline__ void matrix_identity(Matrix3 *m) {
    m->m[0] = 1.0f;
    m->m[1] = 0.0f;
    m->m[2] = 0.0f;
    m->m[3] = 0.0f;
    m->m[4] = 1.0f;
    m->m[5] = 0.0f;
    m->m[6] = 0.0f;
    m->m[7] = 0.0f;
    m->m[8] = 1.0f;
}

static __inline__ void matrix_copy(Matrix3 *to, const Matrix3 *from) {
    to->m[0] = from->m[0];
    to->m[1] = from->m[1];
    to->m[2] = from->m[2];
    to->m[3] = from->m[3];
    to->m[4] = from->m[4];
    to->m[5] = from->m[5];
    to->m[6] = from->m[6];
    to->m[7] = from->m[7];
    to->m[8] = from->m[8];
}

static __inline__ void pose_attach(Pose *pose, const ps2_u128 *position, const Matrix3 *rotation) {
    pose->rotation = PS2_ADDR(rotation);
    pose->position = PS2_ADDR(position);
}

static __inline__ void link_init(Link *link) {
    link->vtable = PS2_ADDR(av1_g_004149e0);
    link->target = 0;
    link->is_enabled = 1;
}

/* Builds the object: no motion yet, shown exactly where it is. */
s32 func_002F8B20(Object *self) {
    ps2_u128 zero;

    av1_fn_002edfa0(self);
    link_init(&self->link);
    self->link.vtable = PS2_ADDR(av1_g_00414798);
    self->vtable = PS2_ADDR(av1_g_00414858);
    self->scale = 1.0f;
    self->speed = 1.0f;
    matrix_identity(&self->turn);
    matrix_identity(&self->last_turn);
    PS2_MMI_ZERO_NV(zero);
    self->offset = zero;
    matrix_identity(&self->lean);
    self->history[0] = zero;
    self->history[1] = zero;
    self->history[2] = zero;
    self->history[3] = zero;
    self->velocity = zero;
    matrix_identity(&self->spin);
    self->shown_position = self->position;
    matrix_copy(&self->shown_rotation, &self->rotation);
    pose_attach(&self->pose, &self->shown_position, &self->shown_rotation);
    self->link_ref = PS2_ADDR(&self->link);
    self->is_moving = 0;
    return PS2_ADDR(self);
}
