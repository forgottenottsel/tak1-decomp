#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad0[0x288]; u8 can_jump; u8 pad289[0x167]; ps2_u128 top; f32 speed; f32 height; } Jumper;

extern const f32 av1_g_0042b7d0[]; /* marks a height that is not set */

static __inline__ ps2_u128 sub_y(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_VBC(sub, y, y, r, a, b); return r; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ s32 is_below(ps2_u128 a, ps2_u128 b) { return lane_y(a) < lane_y(b); }
static __inline__ f32 height_between(ps2_u128 low, ps2_u128 high) { return lane_y(sub_y(high, low)); }

/* Works out the take-off speed for the jump height, or the height when only the speed is given. Returns 0 when the
   jump is impossible, and clears can_jump. */
s32 func_00327D88(Jumper *self, ps2_u128 from, f32 gravity) {
    if (!self->can_jump) return 0;
    if (self->height != av1_g_0042b7d0[0]) {
        f32 height;

        if (self->height < 0.0f) {
            self->can_jump = 0;
            return 0;
        }
        height = self->height;
        if ((u8)is_below(from, self->top)) height += height_between(from, self->top);
        PS2_FPU_SQRT_S(self->speed, (gravity + gravity) * height);
    } else {
        if (self->speed < 0.0f) {
            self->can_jump = 0;
            return 0;
        }
        self->height = self->speed * (self->speed * 0.5f) / gravity;
        if ((u8)is_below(from, self->top)) self->height -= height_between(from, self->top);
        if (self->height < 0.0f) {
            self->can_jump = 0;
            return 0;
        }
    }
    return 1;
}
