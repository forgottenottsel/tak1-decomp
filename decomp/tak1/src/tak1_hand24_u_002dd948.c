#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_g_0043f9bc[]; /* seconds since the last frame */
extern s32 av1_g_00440fa8[]; /* the player's scene */
extern void av1_fn_00220980(s32);
extern void av1_fn_00220ae0(s32);
extern s32 av1_fn_0029f7c0(s32, s32);
extern void av1_fn_0029f830(s32, s32);
extern void av1_fn_002b88a8(void *, s32, s32);
extern void av1_fn_002c2410(void *, s16, s32);
extern void av1_fn_002db9c0(void *, f32);
extern void av1_fn_002ddcd0(void *, f32);

typedef struct { f32 x, y, z; } Vec3;
typedef struct OPENTAK_MAY_ALIAS { f32 m[4][4]; } Matrix;

typedef struct { s32 methods; Vec3 center; f32 radius; } Model;
/* Three models and the distances where they change. The game reads the third word both as a distance and as the far model. */
typedef struct { s32 near_model; s32 middle_model; union { s32 far_model; f32 near_end; } u; f32 middle_end; } ModelLevels;

enum { HAS_LEVELS = 0x04, HAS_METHODS = 0x20 };

/* The part of a class's method table with the call that updates the sphere and box. */
typedef struct {
    u8 pad00[0x20];
    s16 offset;         /* 0x20 */
    u8 pad22[2];
    s32 update_bounds;  /* 0x24 */
} Methods;

typedef struct {
    u8 pad_00[0xc];
    s32 playing;        /* 0x0c */
} Channel;

typedef struct {
    u8 pad_00[0xc];
    s32 scene;          /* 0x0c */
} Place;

typedef struct {
    u8 pad_00;
    u8 kind;            /* 0x01 */
    u16 flags;          /* 0x02 */
    u8 pad_04[0xc];
    Matrix transform;   /* 0x10 */
    Vec3 center;        /* 0x50 */
    f32 radius;         /* 0x5c */
    Vec3 low;           /* 0x60 */
    Vec3 high;          /* 0x6c */
    s32 shape;          /* 0x78 */
    u8 pad_7c[0x18];
    s32 place;          /* 0x94 */
    u8 pad_98[0x58];
    s32 channels[3];    /* 0xf0 */
    u8 pad_fc[0x78];
    s32 effects;        /* 0x174 */
} Node;

typedef struct {
    u8 pad_00[0xa4];
    s32 node;           /* 0xa4 */
    u8 pad_a8[0xc];
    u8 active;          /* 0xb4 */
    u8 pad_b5[7];
    s32 blend;          /* 0xbc */
    s32 next;           /* 0xc0 */
} Actor;

enum { PROFILE_BLEND = 0x1c, PROFILE_POSE = 0x1d };

#define NODE(self) ((Node *)PS2_PTR((self)->node))

#define S32_AT(address) (*(const s32 *)PS2_PTR(address))

static __inline__ f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static __inline__ void assign(Vec3 *to, ps2_u128 v) {
    PS2_MMI_SW_W0(&to->x, v);
    to->y = lane_y(v);
    to->z = lane_z(v);
}
/* Moves v by `by` along every axis. */
static __inline__ void vec_set(Vec3 *to, f32 x, f32 y, f32 z) { to->x = x; to->y = y; to->z = z; }
static __inline__ void move_down(Vec3 *to, const Vec3 *from, f32 by) {
    vec_set(to, from->x - by, from->y - by, from->z - by);
}
static __inline__ void move_up(Vec3 *to, const Vec3 *from, f32 by) {
    vec_set(to, from->x + by, from->y + by, from->z + by);
}
static __inline__ void set_box(Node *self) {
    const Vec3 *center = &self->center;
    Vec3 corner = self->center;
    move_down(&corner, center, self->radius);
    self->low = corner;
    move_up(&corner, center, self->radius);
    self->high = corner;
}
static __inline__ ps2_u128 transform(const Matrix *by, const Vec3 *v) {
    f32 x = v->x, y = v->y, z = v->z;
    return vector(x * by->m[0][0] + y * by->m[1][0] + z * by->m[2][0] + by->m[3][0],
                  x * by->m[0][1] + y * by->m[1][1] + z * by->m[2][1] + by->m[3][1],
                  x * by->m[0][2] + y * by->m[1][2] + z * by->m[2][2] + by->m[3][2]);
}
static __inline__ s32 model_for(const Node *self, f32 distance) {
    const ModelLevels *levels;
    if (!(self->flags & HAS_LEVELS)) return self->shape;
    levels = (const ModelLevels *)PS2_PTR(self->shape);
    if (distance < levels->u.near_end) return levels->near_model;
    if (distance < levels->middle_end) return levels->middle_model;
    return levels->u.far_model;
}
static __inline__ void update_bounds(Node *node) {
    if (node->kind & HAS_METHODS) {
        s32 shape = node->shape;
        const Methods *methods = (const Methods *)PS2_PTR(S32_AT(shape));
        PS2_CALLFN(void, (s32, Node *), methods->update_bounds)(shape + methods->offset, node);
    } else {
        s32 model = model_for(node, 0.0f);
        if (model) {
            assign(&node->center, transform(&node->transform, &((const Model *)PS2_PTR(model))->center));
            set_box(node);
        }
    }
}

/* Moves an actor's animation on by one frame, poses its node and measures the box around it. */
void func_002DD948(Actor *self, s32 force) {
    s16 ticks = (s16)(s32)(av1_g_0043f9bc[0] * 300.0f + 0.5f);
    f32 seconds;
    s32 i;

    av1_fn_00220980(PROFILE_BLEND);
    if (!self->active && !force) {
        return;
    }
    seconds = (f32)ticks;
    if (self->blend != 0) {
        av1_fn_002db9c0(PS2_PTR(self->blend), seconds * (1.0f / 300.0f));
    }
    if (self->blend != 0 || self->next != 0) {
        if (av1_fn_0029f7c0(0, 0x10)) {
            av1_fn_0029f830(0, 0);
        }
    }
    av1_fn_00220ae0(PROFILE_BLEND);

    av1_fn_00220980(PROFILE_POSE);
    for (i = 0; i < 3; i++) {
        s32 channel = NODE(self)->channels[i];
        if (channel != 0 && ((const Channel *)PS2_PTR(channel))->playing != 0) {
            av1_fn_002b88a8(NODE(self), i, (u16)ticks);
        }
    }
    if (ticks != 0 || force) {
        if (NODE(self)->effects != 0) {
            av1_fn_002c2410(PS2_PTR(NODE(self)->effects), ticks,
                (((const Place *)PS2_PTR(NODE(self)->place))->scene == av1_g_00440fa8[0]) | (force != 0));
        }
    }
    av1_fn_002ddcd0(self, seconds * (1.0f / 300.0f));
    update_bounds(NODE(self));
    av1_fn_00220ae0(PROFILE_POSE);
}
