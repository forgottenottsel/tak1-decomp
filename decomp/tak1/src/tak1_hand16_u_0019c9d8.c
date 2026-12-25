#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 m[3][3]; } Matrix3;
typedef struct { f32 m[4][4]; } Matrix4;
typedef struct { u8 pad00[0x10]; Matrix4 world; } Body;
typedef struct {
    u8 pad000[0xa4];
    s32 body;          /* 0x0a4 */
    u8 pad0a8[0x400];
    u8 is_attached;    /* 0x4a8 */
    u8 pad4a9[0x67];
    ps2_u128 position; /* 0x510 */
    Matrix3 rotation;  /* 0x520 */
} Actor;

#define BODY(actor) ((Body *)PS2_PTR((actor)->body))

static __inline__ void set_rotation(Matrix4 *to, const Matrix3 *from) {
    to->m[0][0] = from->m[0][0];
    to->m[0][1] = from->m[0][1];
    to->m[0][2] = from->m[0][2];
    to->m[0][3] = 0.0f;
    to->m[1][0] = from->m[1][0];
    to->m[1][1] = from->m[1][1];
    to->m[1][2] = from->m[1][2];
    to->m[1][3] = 0.0f;
    to->m[2][0] = from->m[2][0];
    to->m[2][1] = from->m[2][1];
    to->m[2][2] = from->m[2][2];
    to->m[2][3] = 0.0f;
    to->m[3][0] = 0.0f;
    to->m[3][1] = 0.0f;
    to->m[3][2] = 0.0f;
    to->m[3][3] = 1.0f;
}
static __inline__ f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

static __inline__ void set_position(Matrix4 *to, ps2_u128 from) {
    PS2_MMI_SW_W0(&to->m[3][0], from);
    to->m[3][1] = lane_y(from);
    to->m[3][2] = lane_z(from);
}

/* Copies the actor's rotation and position into its body, if it is attached. */
void func_0019C9D8(Actor *self) {
    if (self->is_attached) {
        set_rotation(&BODY(self)->world, &self->rotation);
        set_position(&BODY(self)->world, self->position);
    }
}
