#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 m[9]; } Mat3;
typedef struct { f32 x, y, z, w; } Vec4;
typedef struct { Vec4 row[4]; } Mat4;
typedef struct { u8 pad00[0x10]; Mat4 world; } Node;
typedef struct { u8 pad00[0x30]; s32 vt; u8 pad34[0xc]; ps2_u128 pos; Mat3 rot; u8 pad74[0x30]; s32 node; } Actor;

static __inline__ void set_rotation(Mat4 *out, const Mat3 *r) {
    out->row[0].x = r->m[0];
    out->row[0].y = r->m[1];
    out->row[0].z = r->m[2];
    out->row[0].w = 0.0f;
    out->row[1].x = r->m[3];
    out->row[1].y = r->m[4];
    out->row[1].z = r->m[5];
    out->row[1].w = 0.0f;
    out->row[2].x = r->m[6];
    out->row[2].y = r->m[7];
    out->row[2].z = r->m[8];
    out->row[2].w = 0.0f;
    out->row[3].x = 0.0f;
    out->row[3].y = 0.0f;
    out->row[3].z = 0.0f;
    out->row[3].w = 1.0f;
}

static __inline__ void set_position(Mat4 *out, ps2_u128 pos) {
    f32 y, z;
    PS2_MMI_PEXTUW_Z_W2_NV(z, pos);
    PS2_MMI_PROT3W_W1_NV(y, pos);
    PS2_MMI_SW_W0(&out->row[3].x, pos);
    out->row[3].y = y;
    out->row[3].z = z;
}

/* Copies the actor's rotation and position into its scene node's matrix, then notifies the actor. */
void func_002DD2C8(Actor *self) {
    set_rotation(&((Node *)PS2_PTR(self->node))->world, &self->rot);
    set_position(&((Node *)PS2_PTR(self->node))->world, self->pos);
    PS2_CALLFN(void, (s32), *(s32 *)PS2_PTR(self->vt + 0xb4))(PS2_ADDR(self) + *(s16 *)PS2_PTR(self->vt + 0xb0));
}
