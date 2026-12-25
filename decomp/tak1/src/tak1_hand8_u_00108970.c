#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0010b550(s32 self);
extern s32 av1_fn_00226b80(s32 list, s32 kind);
extern s32 av1_g_0042820c; /* player table */

#define S32_AT(p, o) (*(s32 *)PS2_PTR((p) + (o)))
#define PLAYER_SIZE 0xf0
#define PLAYER(self) (S32_AT((self)->owner, 0x40) * PLAYER_SIZE + av1_g_0042820c)

typedef struct {
    u8 pad_00[8];
    s32 owner; /* player number at +0x40 */
    u8 pad_0c[0x1c];
    s32 state;
    u8 pad_2c[4];
    s32 object_30;
    s32 object_34;
    u8 pad_38[0x18];
    ps2_u128 position;
    ps2_u128 velocity;
} Follower;

/* Starts at the owning player's position with no velocity and looks up the two objects of that player it needs. */
void func_00108970(Follower *self) {
    ps2_u128 zero;
    PS2_MMI_ZERO_NV(zero);
    self->position = PS2_LQ(PS2_PTR(PLAYER(self) + 0x40));
    self->velocity = zero;
    self->state = 0;
    self->object_34 = av1_fn_00226b80(PLAYER(self) + 0x74, 4);
    self->object_30 = av1_fn_00226b80(PLAYER(self) + 0x74, 12);
    av1_fn_0010b550(PS2_ADDR(self));
}
