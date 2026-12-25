#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[0xa8]; s16 delta; s16 padAA; s32 update; } Methods;
typedef struct { u8 pad0000[0x30]; s32 methods; u8 pad0034[0xc]; ps2_u128 position; u8 pad0050[0x334]; f32 angle; u8 pad0388[0x40e0]; f32 start_angle; u8 pad446c[0x14]; ps2_u128 start; } Body;
typedef struct { s32 body; } Actor;

#define BODY(self) ((Body *)PS2_PTR((self)->body))

static __inline__ void copy_start_x(s32 body) { PS2_VU0_LQC2(vf1, 0x40, body); PS2_VU0_LQC2(vf2, 0x4480, body); PS2_VU0_VBC(add, x, x, vf1, vf0, vf2); PS2_VU0_SQC2(vf1, 0x40, body); }
static __inline__ void copy_start_z(s32 body) { PS2_VU0_LQC2(vf1, 0x40, body); PS2_VU0_LQC2(vf2, 0x4480, body); PS2_VU0_VBC(add, z, z, vf1, vf0, vf2); PS2_VU0_SQC2(vf1, 0x40, body); }
static __inline__ void update(s32 body) {
    const Methods *methods = (const Methods *)PS2_PTR(((const Body *)PS2_PTR(body))->methods);
    PS2_CALLFN(void, (s32), methods->update)(body + methods->delta);
}

/* Moves an actor's body back to its starting point at its present height, facing the way it did there, and updates it. */
void func_001FA670(const Actor *self) {
    copy_start_x(self->body);
    copy_start_z(self->body);
    BODY(self)->angle = BODY(self)->start_angle;
    update(self->body);
}
