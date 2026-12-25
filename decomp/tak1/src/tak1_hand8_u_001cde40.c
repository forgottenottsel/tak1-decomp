#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { Vec3 up; Vec3 side; Vec3 front; } Axes;
typedef struct { u8 pad_00[0x50]; Axes axes; } Frame;
typedef struct {
    s32 frame;          /* Frame */
    u8 pad_0004[0xf4c];
    u8 on_surface;      /* 0xf50 */
    u8 pad_0f51[0x2ef];
    ps2_u128 normal;    /* 0x1240 */
} Walker;

static __inline__ ps2_u128 vec4_from_vec3(const Vec3 *v) {
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(q, v->z, v->x);
    PS2_MMI_PEXTLW_NV(q, v->y, q);
    return q;
}

static __inline__ ps2_u128 front_axis(const Axes *axes) {
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(q, axes->front.z, axes->front.x);
    PS2_MMI_PEXTLW_NV(q, axes->front.y, q);
    return q;
}

static __inline__ ps2_u128 cross(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_CROSS(r, a, b);
    return r;
}

/* Walking direction: on a surface, at right angles to the frame's up axis and the surface normal; otherwise the
   frame's front axis. */
ps2_u128 func_001CDE40(const Walker *self) {
    ps2_u128 r;
    if (self->on_surface) {
        const Frame *frame = (const Frame *)PS2_PTR(self->frame);
        ps2_u128 normal = self->normal;
        r = cross(vec4_from_vec3(&frame->axes.up), normal);
    } else {
        const Axes *axes = &((const Frame *)PS2_PTR(self->frame))->axes;
        r = front_axis(axes);
    }
    return r;
}
