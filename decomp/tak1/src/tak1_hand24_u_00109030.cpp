#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern s32 av1_fn_0010b388(void *self); /* reports a mistake */
extern s32 av1_fn_0010b390(void *self, s32 token, s32 low, s32 high); /* reads what must follow */
extern s32 av1_fn_0010b550(void *self); /* reads the time of the next event */
extern void av1_fn_0010bbd0(void *self, f32 time);
extern void av1_fn_0010bd88(void *self);
extern s32 av1_fn_0010c350(void *self);
extern s32 av1_fn_0010c550(void *self);
extern s32 av1_fn_0010c618(void *self);
extern void av1_fn_0010c830(void *self, s32 on);
extern s32 av1_fn_0010cbc8(void *self); /* reads the next event */
extern s32 av1_fn_001c43d8(void *actions, s32 a1);
extern void av1_fn_00289418(void *model, s32 set);
extern const void *av1_fn_00298c70(const void *animations, s32 index); /* the name of an animation */
extern s32 av1_fn_002c15b0(s32 animation);
extern void av1_fn_002c1630(void *player, s32 frame);
extern void av1_fn_002db8b8(s32 shadow);
extern void av1_fn_002dcc10(void *object, s32 animation, s32 flags, s32 a3, s32 a4, s32 a5);
extern void av1_fn_002dd0b8(void *object, s32 part, s32 on);
extern s32 av1_fn_00381438(const void *text); /* strlen */
extern s32 av1_fn_00385390(const void *a, const void *b, s32 length); /* strncmp */
extern s32 av1_g_0042c820;
extern s32 av1_g_0042c824;
extern s32 av1_g_0042c860;
extern s32 av1_g_0042c864;
extern s32 av1_g_00440fa8[];
}

struct Vec3 { f32 x, y, z; };
struct Matrix { f32 m[4][4]; };
struct Method { s16 delta; s16 index; s32 fn; };
struct ShapeTable { u8 pad_00[0x20]; Method update_bounds; };

/* A mesh; its bounding sphere has this center. */
struct Mesh { u8 pad_00[4]; Vec3 center; };
/* Three versions of a mesh and the distances at which they change. */
struct MeshRanges { s32 near_mesh, middle_mesh; union { s32 far_mesh; f32 near_range; }; f32 middle_range; };
struct Animations { u16 unk_00; u16 count; };
struct Stamp { u8 pad_00[0xc]; s32 frame; };

struct Model {
    u8 kind;             /* 0x000 */
    u8 flags;            /* 0x001 */
    u16 flags2;          /* 0x002 */
    u8 pad_004[0xc];
    Matrix matrix;       /* 0x010 */
    Vec3 center;         /* 0x050 */
    f32 radius;          /* 0x05c */
    Vec3 low;            /* 0x060 */
    Vec3 high;           /* 0x06c */
    s32 mesh;            /* 0x078 */
    u8 pad_07c[0x18];
    s32 stamp;           /* 0x094 */
    u8 pad_098[0x70];
    u8 player[0x10];     /* 0x108 */
    s32 animation;       /* 0x118 */
    u8 pad_11c[0x4c];
    s32 animations;      /* 0x168 */
};

class Flags {
public:
    s32 bits;
    bool is(const Flags &kind, const Flags &mask) const { return (bits & mask.bits) == kind.bits; }
};
/* A constant that is a Flags object of its own. */
#define FLAGS(global) (*(const Flags *)(const void *)&(global))

struct Object {
    Flags kind;            /* 0x000 */
    u8 pad_004[0x3c];
    ps2_u128 position;   /* 0x040 */
    u8 pad_050[0x54];
    s32 model;           /* 0x0a4 */
    u8 pad_0a8[0x14];
    s32 shadow;          /* 0x0bc */
};

enum { ACTION_WAIT = 0x1d };
/* What the player is doing and will do next. */
struct Actions {
    u8 pad_000[0x174];
    s32 locked;          /* 0x174 */
    u8 pad_178[0x1a0];
    s32 current;         /* 0x318 */
    u8 pad_31c[4];
    s32 next;            /* 0x320 */
    bool is_current(s32 action) const { return current == action; }
    bool is_next(s32 action) const { return next == action; }
    bool is_waiting() const { return is_current(ACTION_WAIT) || is_next(ACTION_WAIT) || locked != 0; }
};
struct Player : Object {
    u8 pad_0c0[0x3d88];
    s32 actions;         /* 0x3e48 */
    u8 pad_3e4c[0x467];
    u8 third_part;       /* 0x42b3 */
    u8 second_part;      /* 0x42b4 */
    u8 first_part;       /* 0x42b5 */
};

struct Settings { u8 pad_00[0x8c]; f32 delay; };

enum {
    STARTED = 0x4000, SHOW_FIRST = 0x8000, SHOW_SECOND = 0x10000, SHOW_THIRD = 0x20000,
    ANIMATED = 0x40000, LOOPED = 0x80000
};
/* The events of the list. */
enum { PLAY = 3, CURVE = 5, POSITION = 6, ROTATION = 8, HIDE = 10, SHOW = 11 };
/* How an animation is played. */
enum { PLAY_ONCE = 0x20, PLAY_LOOPED = 0x60, LOOP = 0x40, PLAY_ON_ACTOR = 0x400 };

/* Plays a list of timed events on an object. */
struct Animator {
    u8 pad_000[8];
    s32 settings;        /* 0x008 */
    u8 pad_00c[0x1c];
    s32 object;          /* 0x028 */
    u8 pad_02c[0x18];
    f32 start_time;      /* 0x044 */
    u16 last_frame;      /* 0x048 */
    u8 pad_04a[0x56];
    Matrix matrix;       /* 0x0a0 */
    f32 next_time;       /* 0x0e0 */
    s32 flags;           /* 0x0e4 */
    u8 pad_0e8[0x6c];
    s32 number;          /* 0x154 */
    u8 pad_158[4];
    u8 text[0x64];       /* 0x15c */
    s32 event;           /* 0x1c0 */
};

#define OBJECT(address) ((Object *)PS2_PTR(address))
static inline Model *model_of(const Object *object) { return (Model *)PS2_PTR(object->model); }

static inline ps2_u128 vec(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static inline void store_vec(Vec3 *out, ps2_u128 v) {
    f32 y, z;
    PS2_MMI_SW_W0(&out->x, v);
    PS2_MMI_PROT3W_W1_NV(y, v);
    out->y = y;
    PS2_MMI_PEXTUW_Z_W2_NV(z, v);
    out->z = z;
}
static inline ps2_u128 transform(const Vec3 *p, const Matrix *by) {
    f32 x = p->x, y = p->y, z = p->z;
    return vec(x * by->m[0][0] + y * by->m[1][0] + z * by->m[2][0] + by->m[3][0],
               x * by->m[0][1] + y * by->m[1][1] + z * by->m[2][1] + by->m[3][1],
               x * by->m[0][2] + y * by->m[1][2] + z * by->m[2][2] + by->m[3][2]);
}
static inline void copy_matrix(Matrix *to, const Matrix *from) {
    to->m[0][0] = from->m[0][0];
    to->m[0][1] = from->m[0][1];
    to->m[0][2] = from->m[0][2];
    to->m[0][3] = from->m[0][3];
    to->m[1][0] = from->m[1][0];
    to->m[1][1] = from->m[1][1];
    to->m[1][2] = from->m[1][2];
    to->m[1][3] = from->m[1][3];
    to->m[2][0] = from->m[2][0];
    to->m[2][1] = from->m[2][1];
    to->m[2][2] = from->m[2][2];
    to->m[2][3] = from->m[2][3];
    to->m[3][0] = from->m[3][0];
    to->m[3][1] = from->m[3][1];
    to->m[3][2] = from->m[3][2];
    to->m[3][3] = from->m[3][3];
}
static inline ps2_u128 position_of(const Matrix *matrix) { return vec(matrix->m[3][0], matrix->m[3][1], matrix->m[3][2]); }

/* The mesh of a model at a distance: models with flag 4 have one for each of three ranges. */
static inline s32 mesh_at_distance(const Model *model, f32 distance) {
    if (!(model->flags2 & 4)) return model->mesh;
    {
        const MeshRanges *set = (const MeshRanges *)PS2_PTR(model->mesh);
        if (distance < set->near_range) return set->near_mesh;
        if (distance < set->middle_range) return set->middle_mesh;
        return set->far_mesh;
    }
}

static inline void set_vec(Vec3 *out, f32 x, f32 y, f32 z) {
    out->x = x;
    out->y = y;
    out->z = z;
}
/* a moved by -r along every axis. */
static inline void subtract(Vec3 *out, const Vec3 *a, f32 r) { set_vec(out, a->x - r, a->y - r, a->z - r); }
/* a moved by +r along every axis. */
static inline void add(Vec3 *out, const Vec3 *a, f32 r) { set_vec(out, a->x + r, a->y + r, a->z + r); }
/* Makes the box of a model enclose its bounding sphere. */
static inline void box_from_sphere(Model *model) {
    Vec3 corner = model->center;
    subtract(&corner, &model->center, model->radius);
    model->low = corner;
    add(&corner, &model->center, model->radius);
    model->high = corner;
}
/* Works out the bounds of a model again; special models do it themselves. */
static inline void update_bounds(Model *model) {
    if (model->flags & 0x20) {
        const s32 shape = model->mesh;
        const Method *method = &((const ShapeTable *)PS2_PTR(*(const s32 *)PS2_PTR(shape)))->update_bounds;
        PS2_CALLFN(void, (s32, void *), method->fn)(shape + method->delta, model);
    } else {
        const s32 mesh = mesh_at_distance(model, 0.0f);
        if (mesh != 0) {
            store_vec(&model->center, transform(&((const Mesh *)PS2_PTR(mesh))->center, &model->matrix));
            box_from_sphere(model);
        }
    }
}
static inline f32 distance_squared(const ps2_u128 *a, const ps2_u128 *b) {
    ps2_u128 sum, d;
    f32 f;
    PS2_VU0J_ONE(sum);
    PS2_VU0J_V3(sub, xyzw, d, *a, *b);
    PS2_VU0J_SQR(d, d);
    PS2_VU0J_ADDAY_MADDZK(sum, d);
    PS2_VU0J_QMFC2(f, sum);
    return f;
}

/* Plays every event up to the given time and moves the object; 0 when the list is at its end. */
extern "C" s32 func_00109030(Animator *self, f32 time) {
    ps2_u128 before;

    if (!(self->flags & STARTED)) {
        Player *player = (Player *)PS2_PTR(self->object);
        self->flags |= STARTED;
        if (player->kind.is(FLAGS(av1_g_0042c860), FLAGS(av1_g_0042c864))) {
            av1_fn_00289418(PS2_PTR(player->model), 0);
            if (!((const Actions *)PS2_PTR(player->actions))->is_waiting()) av1_fn_001c43d8(PS2_PTR(player->actions), 0);
            if (self->flags & SHOW_FIRST) av1_fn_002dd0b8(player, player->first_part, 1);
            if (self->flags & SHOW_SECOND) av1_fn_002dd0b8(player, player->second_part, 1);
            if (self->flags & SHOW_THIRD) av1_fn_002dd0b8(player, player->third_part, 1);
        }
    }
    before = OBJECT(self->object)->position;
    while (self->next_time <= time) {
        if (!av1_fn_0010cbc8(self)) return 0;
        switch (self->event) {
        case PLAY: {
            bool found;
            s32 set;
            s32 index;
            if (!av1_fn_0010b390(self, 0x11, -1, -1)) return 0;
            found = false;
            for (set = 1; set >= 0; set--) {
                av1_fn_00289418(PS2_PTR(OBJECT(self->object)->model), set);
                if (model_of(OBJECT(self->object))->animations != 0) {
                    for (index = 0; index < ((const Animations *)PS2_PTR(model_of(OBJECT(self->object))->animations))->count; index++) {
                        const void *name = av1_fn_00298c70(PS2_PTR(model_of(OBJECT(self->object))->animations), index);
                        if (av1_fn_00385390(self->text, name, av1_fn_00381438(self->text)) == 0) {
                            found = true;
                            break;
                        }
                    }
                    if (found) break;
                }
            }
            if (!found) index = -1;
            if (!av1_fn_0010b390(self, 0x1d, -1, -1)) return 0;
            if (index != -1) {
                Object *object = OBJECT(self->object);
                s32 how = self->number != 0 ? PLAY_LOOPED : PLAY_ONCE;
                if (object->kind.is(FLAGS(av1_g_0042c820), FLAGS(av1_g_0042c824))) how |= PLAY_ON_ACTOR;
                av1_fn_002dcc10(object, index, how, 0, 0, 0);
                self->flags |= ANIMATED;
                if (how & LOOP) self->flags |= LOOPED;
                self->last_frame = av1_fn_002c15b0(model_of(OBJECT(self->object))->animation) - 1;
                self->start_time = self->next_time;
                self->start_time += ((const Settings *)PS2_PTR(self->settings))->delay;
            }
            break;
        }
        case CURVE:
            if (!av1_fn_0010c350(self)) return 0;
            break;
        case POSITION:
            if (!av1_fn_0010c550(self)) return 0;
            break;
        case ROTATION:
            if (!av1_fn_0010c618(self)) return 0;
            break;
        case HIDE:
            av1_fn_0010c830(self, 0);
            break;
        case SHOW:
            av1_fn_0010c830(self, 1);
            break;
        default:
            av1_fn_0010b388(self);
            return 0;
        }
        if (!av1_fn_0010b550(self)) return 0;
    }
    av1_fn_0010bbd0(self, time);
    av1_fn_0010bd88(self);
    copy_matrix(&model_of(OBJECT(self->object))->matrix, &self->matrix);
    update_bounds(model_of(OBJECT(self->object)));
    OBJECT(self->object)->position = position_of(&self->matrix);
    if ((self->flags & (ANIMATED | LOOPED)) == ANIMATED) {
        u16 frame = (s32)((time - self->start_time) * 30.0f);
        if (frame > self->last_frame) frame = self->last_frame;
        av1_fn_002c1630(model_of(OBJECT(self->object))->player, frame);
    }
    if (OBJECT(self->object)->shadow != 0 && distance_squared(&OBJECT(self->object)->position, &before) > 1.0f)
        av1_fn_002db8b8(OBJECT(self->object)->shadow);
    ((Stamp *)PS2_PTR(model_of(OBJECT(self->object))->stamp))->frame = av1_g_00440fa8[0] + 1;
    return 1;
}
