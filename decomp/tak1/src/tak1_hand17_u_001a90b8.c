#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad000[0x14];
    u32 flags;      /* 0x014 */
    u8 pad018[0x10c];
    f32 angle;      /* 0x124, in degrees */
} Turner;

extern f32 av1_g_0042b840;
extern f32 av1_g_0042b844; /* pi and 2 pi */
extern f32 av1_g_0042b860;
extern f32 av1_g_0042b864; /* radians per degree, degrees per radian */

#define FLAG_TURNING 0x200U
#define FLAG_STILL 0x4000000U

static __inline__ f32 wrap_angle(f32 angle) {
    if (angle > 1000.0f || angle < -1000.0f) angle = 0.0f;
    while (angle < -av1_g_0042b840) angle += av1_g_0042b844;
    while (angle > av1_g_0042b840) angle -= av1_g_0042b844;
    return angle;
}
static __inline__ f32 wrap_degrees(f32 degrees) { return wrap_angle(degrees * av1_g_0042b860) * av1_g_0042b864; }

/* Turns by the given speed; a speed of zero sets the angle back to zero. */
void func_001A90B8(Turner *self, f32 speed, f32 seconds) {
    if (speed != 0.0f) {
        self->angle += speed * seconds;
        self->flags |= FLAG_TURNING;
        self->flags &= ~FLAG_STILL;
    } else {
        self->angle = 0.0f;
        self->flags &= ~FLAG_TURNING;
    }
    self->angle = wrap_degrees(self->angle);
}
