#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* A part that slides up and down. */
typedef struct {
    s32 object;             /* 0x00 */
    f32 start, height;      /* 0x04 */
    f32 top, bottom;        /* 0x0c */
    f32 speed;              /* 0x14 */
    f32 down_speed, up_speed; /* 0x18 */
    u8 has_effect;          /* 0x20 */
} Bobber;

/* A part that turns between two angles. */
typedef struct {
    s32 object;             /* 0x00 */
    f32 angle;              /* 0x04 */
    f32 high, low;          /* 0x08 */
    f32 speed;              /* 0x10 */
    f32 down_speed, up_speed; /* 0x14 */
    u8 has_effect;          /* 0x1c */
} Turner;

/* What a swinging part comes to rest on. */
typedef struct {
    u8 pad00[8];
    f32 angle;              /* 0x08 */
} Rest;

/* A part that swings down until it meets `floor`. */
typedef struct {
    s32 object;             /* 0x00 */
    s32 floor;              /* 0x04: Rest */
    f32 shown, angle;       /* 0x08 */
    f32 low;                /* 0x10 */
    f32 speed;              /* 0x14 */
    f32 rest;               /* 0x18 */
    u8 has_effect;          /* 0x1c */
} Swinger;

typedef struct {
    u8 pad000[0x2c0];
    ps2_u128 weight;        /* 0x2c0 */
    u8 pad2d0[0x320];
    Bobber bobbers[2];      /* 0x5f0 */
    Turner turners[2];      /* 0x638 */
    Swinger swingers[2];    /* 0x678 */
    u8 pad6b8[0xd0];
    f32 last_weight;        /* 0x788 */
} Actor;

/* The game clock; `step` is the length of this frame. */
typedef struct { u8 pad00[0x1c]; f32 step; } Clock;

extern "C" {
extern void av1_fn_001a2618(void *);
extern void av1_fn_001a2c68(void *);
extern void av1_fn_001a2f98(void *);
extern void av1_fn_00262328(s32 node, void *matrix);
extern void av1_fn_0028e390(s32);
extern void av1_fn_0028e3a0(s32);
extern void av1_fn_0030beb8(s32, f32);
extern void av1_fn_0032d7e0(void *);
extern u8 av1_g_0043f9a0[];
void func_001A26F8(void *actor);
}

/* The place of a part in the world. */
typedef struct {
    f32 rotation[3][4];     /* 0x00 */
    f32 x, y, z, w;         /* 0x30 */
} Matrix;

typedef struct {
    u8 pad00[0x10];
    Matrix matrix;          /* 0x10 */
} Effect;

typedef struct {
    u8 pad00[0x90];
    s32 effect;             /* 0x90: Effect */
    u8 pad94[0x10];
    s32 sound;              /* 0xa4 */
} Node;

#define STEP (((const Clock *)(const void *)av1_g_0043f9a0)->step)

/* A vector; passed around by value. */
class Vector {
public:
    ps2_u128 v;
    Vector() {}
    Vector(ps2_u128 from) : v(from) {}
};
static inline f32 lane_x(ps2_u128 v) { f32 x; PS2_MMI_W0_F(x, v); return x; }
static inline f32 lane_y(Vector a) { f32 y; PS2_MMI_PROT3W_W1_NV(y, a.v); return y; }
static inline f32 lane_z(Vector a) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, a.v); return z; }
static inline Vector vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return Vector(v);
}
static inline Vector at_height(Vector a, f32 y) { ps2_u128 v = a.v; PS2_VU0J_SETI_K(y, v, y); return Vector(v); }
static inline Vector matrix_position(const Matrix *m) { return vector(m->x, m->y, m->z); }
static inline void matrix_move(Matrix *m, Vector to) {
    PS2_MMI_SW_W0(&m->x, to.v);
    m->y = lane_y(to);
    m->z = lane_z(to);
}
static inline const Node *node_of(s32 object) { return (const Node *)PS2_PTR(object); }
static inline bool differ(f32 a, f32 b) { return a != b; }
static inline bool equal(f32 a, f32 b) { return a == b; }
static inline bool crosses_zero(f32 from, f32 to) { return (from <= 0.0f && to > 0.0f) || (from > 0.0f && to <= 0.0f); }

/* Moves the parts that follow the actor's weight, for one frame. */
void func_001A26F8(void *actor) {
    Actor *self = (Actor *)actor;
    s32 i, moved;

    if (differ(lane_x(self->weight), self->last_weight)) {
        if (crosses_zero(self->last_weight, lane_x(self->weight))) av1_fn_001a2618(self);
        av1_fn_001a2c68(self);
        PS2_MMI_SW_W0(&self->last_weight, self->weight);
    }

    moved = 0;
    for (i = 0; i < 2; i++) {
        Bobber *part = &self->bobbers[i];
        if (part->object && part->speed != 0.0f) {
            moved = 1;
            part->height += part->speed * STEP;
            if (part->height >= part->top) {
                part->height = part->top;
                part->speed = 0.0f;
            } else if (part->height <= part->bottom) {
                part->height = part->bottom;
                part->speed = 0.0f;
            }
            Effect *effect = (Effect *)PS2_PTR(node_of(part->object)->effect);
            Matrix *matrix = &effect->matrix;
            Vector place = at_height(matrix_position(matrix), part->height);
            matrix_move(matrix, place);
            av1_fn_00262328(part->object, matrix);
            if (part->has_effect) {
                if (equal(lane_y(place), part->bottom)) av1_fn_0028e3a0(PS2_ADDR(effect));
                else av1_fn_0028e390(PS2_ADDR(effect));
            }
        }
    }
    if (moved) av1_fn_001a2f98(self);

    for (i = 0; i < 2; i++) {
        Turner *part = &self->turners[i];
        if (part->object && part->speed != 0.0f) {
            part->angle += part->speed * STEP;
            if (part->angle >= part->high) {
                part->angle = part->high;
                part->speed = 0.0f;
            } else if (part->angle <= part->low) {
                part->angle = part->low;
                part->speed = 0.0f;
            }
            av1_fn_0030beb8(part->object, part->angle);
            if (part->has_effect) {
                if (part->angle == part->low) av1_fn_0028e3a0(node_of(part->object)->sound);
                else av1_fn_0028e390(node_of(part->object)->sound);
            }
        }
    }

    for (i = 0; i < 2; i++) {
        Swinger *part = &self->swingers[i];
        if (part->object) {
            f32 angle = ((const Rest *)PS2_PTR(part->floor))->angle + 1.9f;
            part->angle += part->speed * STEP;
            if (part->angle < part->low) {
                part->angle = part->low;
                part->speed = 0.0f;
            }
            if (part->angle < angle) angle = part->angle;
            if (angle < part->low) angle = part->low;
            if (angle != part->shown) {
                part->shown = angle;
                av1_fn_0030beb8(part->object, angle - part->rest);
                if (part->has_effect) {
                    if (part->shown == part->low) av1_fn_0028e3a0(node_of(part->object)->sound);
                    else av1_fn_0028e390(node_of(part->object)->sound);
                }
            }
        }
    }
    av1_fn_0032d7e0(self);
}
