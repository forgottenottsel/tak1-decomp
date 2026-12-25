/* Built with -fno-regmove: every plain profile merges the copy before the lane that is set last. No promoted neighbour
 * breaks with the flag; the nearest that do are 0x186510 and 0x1acec8. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

static __inline__ void set_x(ps2_u128 *v, f32 to) { ps2_u128 r = *v; PS2_VU0J_SETI_K(x, r, to); *v = r; }
static __inline__ void set_y(ps2_u128 *v, f32 to) { ps2_u128 r = *v; PS2_VU0J_SETI_K(y, r, to); *v = r; }
static __inline__ void set_z(ps2_u128 *v, f32 to) { ps2_u128 r = *v; PS2_VU0J_SETI_K(z, r, to); *v = r; }

typedef struct {
    u8 pad00[0x20];
    ps2_u128 angles;     /* 0x20: degrees */
    ps2_u128 field_30;
    ps2_u128 field_40;
    s32 field_50;
    f32 field_54, field_58, field_5c, field_60, field_64, field_68, field_6c;
    f32 field_70;
    u8 pad74, field_75, pad76[2];
    f32 field_78, field_7c;
} Settings;

/* Sets the default values. */
extern "C" void func_001A5FE8(Settings *self) {
    ps2_u128 zero;
    PS2_MMI_ZERO_NV(zero);
    set_x(&self->angles, 0.0f);
    set_z(&self->angles, 0.0f);
    set_y(&self->angles, 90.0f);
    self->field_30 = zero;
    self->field_40 = zero;
    self->field_6c = 0.0f;
    self->field_54 = 0.0f;
    self->field_58 = 1.5f;
    self->field_5c = 0.0f;
    self->field_60 = 3.0f;
    self->field_50 = 2;
    self->field_64 = 0.0f;
    self->field_68 = 2.0f;
    self->field_70 = 0.0f;
    self->field_78 = 0.0f;
    self->field_75 = 0;
    self->field_7c = 0.0f;
}
