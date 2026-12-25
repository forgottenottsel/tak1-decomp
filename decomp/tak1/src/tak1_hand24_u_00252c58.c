#include "ps2_types.h"


typedef struct {
    u8 pad00[8];
    u16 timer;       /* 0x08, time left on this frame */
    s16 frame_time;  /* 0x0a, -1: the frame never changes */
    u16 frame;       /* 0x0c */
    u16 flags; /* 0x0e */
    u8 pad10[8];
    f32 u;           /* 0x18 */
    f32 v;
    f32 angle;
    f32 u_speed;     /* 0x24 */
    f32 v_speed;
    f32 angle_speed;
} Animation;

extern f32 av1_g_0042b840;   /* pi */
extern f32 av1_g_0042b844[]; /* two pi */
extern void av1_fn_00252e90(void *self, u16 frame);

static __inline__ u8 is_active(const Animation *self) {
    return (self->flags >> 1) & 1;
}

static __inline__ void wrap_unit(f32 *value) {
    if (*value > 1.0f)
        *value -= 1.0f;
    else if (*value < 0.0f)
        *value += 1.0f;
}

static __inline__ f32 wrap_angle(f32 angle) {
    while (angle < -av1_g_0042b840) angle += av1_g_0042b844[0];
    while (angle > av1_g_0042b840) angle -= av1_g_0042b844[0];
    return angle;
}

/* Advances a texture animation: its frame, then its scrolling and turning. */
void func_00252C58(Animation *self, s16 elapsed) {
    u16 frame;
    if (!is_active(self)) return;
    frame = self->frame;
    if (self->frame_time != -1) {
        self->timer -= elapsed;
        while ((s16)self->timer <= 0) {
            frame++;
            self->timer += self->frame_time;
        }
    }
    av1_fn_00252e90(self, frame);
    if (self->flags & 1) {
        f32 step = elapsed * 0.001f;
        f32 angle;
        self->u += self->u_speed * step;
        wrap_unit(&self->u);
        self->v += self->v_speed * step;
        wrap_unit(&self->v);
        angle = self->angle + self->angle_speed * step;
        if (angle > 1000.0f || angle < -1000.0f) angle = 0.0f;
        self->angle = wrap_angle(angle);
    }
}
