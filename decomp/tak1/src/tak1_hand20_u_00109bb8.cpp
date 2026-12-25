#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 m[3][3]; } Matrix3;
typedef struct {
    u8 pad_00[0x14];
    f32 volume;   /* 0x14 */
    f32 speed;    /* 0x18 */
    s32 model;    /* 0x1c */
} Player;
typedef struct {
    u8 pad_00[0xa4];
    s32 model; /* 0xa4 */
} Actor;
/* Plays the recorded path of a camera. */
typedef struct {
    u8 pad_000[0x28];
    s32 target;         /* 0x028, the actor it looks at */
    s32 pad_02c;
    s32 player;         /* 0x030 */
    s32 node;           /* 0x034, the node it moves */
    u8 pad_038[0x18];
    ps2_u128 position;  /* 0x050 */
    ps2_u128 angles;    /* 0x060 */
    u8 pad_070[0x10];
    f32 focal_length;   /* 0x080 */
    f32 width;          /* 0x084 */
    f32 height;         /* 0x088 */
    u8 pad_08c[0x54];
    f32 next_time;      /* 0x0e0 */
    u32 flags;          /* 0x0e4 */
    u8 pad_0e8[0x6c];
    s32 read_int;       /* 0x154 */
    f32 read_float;     /* 0x158 */
    u8 pad_15c[0x64];
    u32 event;          /* 0x1c0 */
} CameraPath;
typedef struct {
    u8 pad_00[8];
    f32 fov;            /* 0x08 */
    f32 aspect;         /* 0x0c */
    u8 pad_10[0x60];
    u8 is_view_old;     /* 0x70 */
    u8 pad_71[0x1f];
    u8 is_clip_old;     /* 0x90 */
} View;

extern "C" {
extern s32 av1_fn_0010b388(void *self);
extern s32 av1_fn_0010b390(void *self, s32 token, s32 a2, s32 a3); /* reads one value */
extern s32 av1_fn_0010b550(void *self);
extern s32 av1_fn_0010b658(void *self, s32 a1);
extern void av1_fn_0010bab8(void *self, s32 state);
extern void av1_fn_0010bbd0(void *self, f32 time);
extern s32 av1_fn_0010c2f0(void *self);
extern s32 av1_fn_0010c350(void *self);
extern s32 av1_fn_0010c550(void *self);
extern s32 av1_fn_0010c618(void *self);
extern s32 av1_fn_0010cbc8(void *self);  /* reads the next event */
extern void av1_fn_00228e80(s32 node, const void *forward);
extern void av1_fn_00228e90(s32 node, const void *target);
extern void av1_fn_00228ea8(s32 node, const void *position);
extern void av1_fn_00228eb8(s32 node, const void *up);
extern s32 av1_fn_002ae140(s32 index);   /* a camera */
extern f32 av1_fn_0037c878(f32 tangent); /* the angle that has a tangent */
extern f32 av1_g_0042b864;               /* degrees in a radian */
s32 func_00109BB8(CameraPath *self, f32 time);
}

static inline f32 angle_x(ps2_u128 v) { f32 x; PS2_MMI_W0_MOVE_NV(x, v); return x; }
static inline f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static inline f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
static inline ps2_u128 make_vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static inline void sine_cosine(f32 angle, f32 *sine, f32 *cosine) { PS2_VU0J_MICRO2(*sine, *cosine, 0xd0, angle); }
static inline void set_rotation_x(Matrix3 *r, f32 angle) {
    f32 s;
    f32 c;
    sine_cosine(angle, &s, &c);
    r->m[0][0] = 1.0f; r->m[0][1] = 0.0f; r->m[0][2] = 0.0f;
    r->m[1][0] = 0.0f; r->m[1][1] = c;    r->m[1][2] = s;
    r->m[2][0] = 0.0f; r->m[2][1] = -s;   r->m[2][2] = c;
}
static inline const Matrix3 *set_rotation_y(Matrix3 *r, f32 angle) {
    f32 s;
    f32 c;
    sine_cosine(angle, &s, &c);
    r->m[0][0] = c;    r->m[0][1] = 0.0f; r->m[0][2] = -s;
    r->m[1][0] = 0.0f; r->m[1][1] = 1.0f; r->m[1][2] = 0.0f;
    r->m[2][0] = s;    r->m[2][1] = 0.0f; r->m[2][2] = c;
    return r;
}
static inline const Matrix3 *set_rotation_z(Matrix3 *r, f32 angle) {
    f32 s;
    f32 c;
    sine_cosine(angle, &s, &c);
    r->m[0][0] = c;    r->m[0][1] = s;    r->m[0][2] = 0.0f;
    r->m[1][0] = -s;   r->m[1][1] = c;    r->m[1][2] = 0.0f;
    r->m[2][0] = 0.0f; r->m[2][1] = 0.0f; r->m[2][2] = 1.0f;
    return r;
}
/* m = m * by */
static inline void multiply_by(Matrix3 *m, const Matrix3 *by) {
    Matrix3 product;
    product.m[0][0] = m->m[0][0] * by->m[0][0] + m->m[0][1] * by->m[1][0] + m->m[0][2] * by->m[2][0];
    product.m[0][1] = m->m[0][0] * by->m[0][1] + m->m[0][1] * by->m[1][1] + m->m[0][2] * by->m[2][1];
    product.m[0][2] = m->m[0][0] * by->m[0][2] + m->m[0][1] * by->m[1][2] + m->m[0][2] * by->m[2][2];
    product.m[1][0] = m->m[1][0] * by->m[0][0] + m->m[1][1] * by->m[1][0] + m->m[1][2] * by->m[2][0];
    product.m[1][1] = m->m[1][0] * by->m[0][1] + m->m[1][1] * by->m[1][1] + m->m[1][2] * by->m[2][1];
    product.m[1][2] = m->m[1][0] * by->m[0][2] + m->m[1][1] * by->m[1][2] + m->m[1][2] * by->m[2][2];
    product.m[2][0] = m->m[2][0] * by->m[0][0] + m->m[2][1] * by->m[1][0] + m->m[2][2] * by->m[2][0];
    product.m[2][1] = m->m[2][0] * by->m[0][1] + m->m[2][1] * by->m[1][1] + m->m[2][2] * by->m[2][1];
    product.m[2][2] = m->m[2][0] * by->m[0][2] + m->m[2][1] * by->m[1][2] + m->m[2][2] * by->m[2][2];
    m->m[0][0] = product.m[0][0]; m->m[0][1] = product.m[0][1]; m->m[0][2] = product.m[0][2];
    m->m[1][0] = product.m[1][0]; m->m[1][1] = product.m[1][1]; m->m[1][2] = product.m[1][2];
    m->m[2][0] = product.m[2][0]; m->m[2][1] = product.m[2][1]; m->m[2][2] = product.m[2][2];
}
static inline void rotate_y(Matrix3 *m, f32 angle) { Matrix3 step; multiply_by(m, set_rotation_y(&step, angle)); }
static inline void rotate_z(Matrix3 *m, f32 angle) { Matrix3 step; multiply_by(m, set_rotation_z(&step, angle)); }
static inline ps2_u128 row_of(const Matrix3 *m, s32 row) { return make_vector(m->m[row][0], m->m[row][1], m->m[row][2]); }
static inline void set_changed(View *view) {
    view->is_clip_old = 1;
    view->is_view_old = 1;
}
static inline void set_fov(View *view, f32 fov) {
    if (view->fov != fov) {
        view->fov = fov;
        set_changed(view);
    }
}
static inline void set_aspect(View *view, f32 aspect) {
    if (view->aspect != aspect) {
        view->aspect = aspect;
        set_changed(view);
    }
}
/* What an event of the path changes in the player of its sounds. */
static inline void set_speed(CameraPath *self, f32 speed) { ((Player *)PS2_PTR(self->player))->speed = speed; }
static inline void set_volume(CameraPath *self, f32 volume) { ((Player *)PS2_PTR(self->player))->volume = volume; }
static inline View *view_of(s32 camera) { return (View *)PS2_PTR(camera + 0x10); }

/* Plays the events of a camera's path up to a time, then puts the camera where the path has it. 0 when the path is over or wrong. */
s32 func_00109BB8(CameraPath *self, f32 time) {
    while (self->next_time <= time) {
        if (!av1_fn_0010cbc8(self)) return 0;
        switch (self->event) {
        case 0:
            if (!av1_fn_0010c2f0(self)) return 0;
            av1_fn_0010bab8(self, 1);
            break;
        case 1:
            if (!av1_fn_0010b390(self, 10, -1, -1)) return 0;
            set_speed(self, self->read_float);
            break;
        case 2:
            if (!av1_fn_0010b390(self, 11, -1, -1)) return 0;
            set_volume(self, self->read_float);
            break;
        case 4:
            if (!av1_fn_0010b390(self, 18, -1, -1)) return 0;
            self->target = av1_fn_0010b658(self, 1);
            if (self->target) ((Player *)PS2_PTR(self->player))->model = ((const Actor *)PS2_PTR(self->target))->model;
            break;
        case 5:
            if (!av1_fn_0010c350(self)) return 0;
            av1_fn_0010bab8(self, 2);
            break;
        case 6:
            if (!av1_fn_0010c550(self)) return 0;
            break;
        case 8:
            if (!av1_fn_0010c618(self)) return 0;
            break;
        case 12:
            if (!av1_fn_0010b390(self, 30, -1, -1)) return 0;
            self->focal_length = self->read_float;
            if (!av1_fn_0010b390(self, 31, -1, -1)) return 0;
            self->width = self->read_float;
            if (!av1_fn_0010b390(self, 32, -1, -1)) return 0;
            self->height = self->read_float;
            if (!av1_fn_0010b390(self, 33, -1, -1)) return 0;
            if (self->read_int == 1) self->flags |= 4;
            else self->flags &= 0xfffffffbU;
            break;
        case 3:
        case 7:
        case 9:
        case 10:
        case 11:
        default:
            av1_fn_0010b388(self);
            return 0;
        }
        if (!av1_fn_0010b550(self)) return 0;
    }
    av1_fn_0010bbd0(self, time);
    f32 half_width = self->width * 12.700019f;
    f32 fov = av1_fn_0037c878(half_width / self->focal_length) * 2.0f;
    set_fov(view_of(av1_fn_002ae140(0)), fov * av1_g_0042b864);
    set_aspect(view_of(av1_fn_002ae140(0)), self->height / self->width);
    if (self->flags & 2) {
        av1_fn_00228ea8(self->node, &self->position);
        if (self->target) {
            av1_fn_00228e90(self->node, (const u8 *)PS2_PTR(self->target) + 0x40);
        } else {
            ps2_u128 angles = self->angles;
            Matrix3 rotation;
            set_rotation_x(&rotation, angle_x(angles));
            if (self->flags & 4) {
                rotate_z(&rotation, lane_z(angles));
                rotate_y(&rotation, lane_y(angles));
            } else {
                rotate_y(&rotation, lane_y(angles));
                rotate_z(&rotation, lane_z(angles));
            }
            ps2_u128 direction = row_of(&rotation, 1);
            av1_fn_00228eb8(self->node, &direction);
            direction = row_of(&rotation, 2);
            av1_fn_00228e80(self->node, &direction);
        }
    }
    return 1;
}
