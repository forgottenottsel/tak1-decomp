#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { f32 x, y, z; } Vec3;
typedef struct { f32 m[3][3]; } Matrix3;
/* A part of the water that moves up and down; the thing itself is a model on the level. */
typedef struct {
    s32 thing;
    s32 pad_04[7];
} WaterPart;
typedef struct {
    f32 low;
    f32 top; /* 0x04, how high the surface is */
    u8 pad_08[0x1c];
} Basin;
typedef struct {
    u8 pad_00[0x10];
    s16 delta; /* 0x10 */
    s32 tell;  /* 0x14 */
} ListenerVtbl;
typedef struct {
    u8 pad_00[0x18];
    s32 vtbl; /* 0x18 */
} Listener;
typedef struct {
    u8 pad_000[0x40];
    ps2_u128 position;   /* 0x040 */
    Matrix3 rotation;    /* 0x050 */
    u8 pad_074[0x18c];
    Listener listener;   /* 0x200 */
    u8 pad_21c[0xa4];
    ps2_u128 tilt;       /* 0x2c0 */
    u8 pad_2d0[0x140];
    ps2_u128 half_size;  /* 0x410 */
    u8 pad_420[0x1d0];
    Basin basins[2];     /* 0x5f0 */
    WaterPart surfaces[2]; /* 0x638 */
    WaterPart streams[2];  /* 0x678 */
    s32 up_effect;       /* 0x6b8 */
    s32 right_effect;    /* 0x6bc */
    s32 left_effect;     /* 0x6c0 */
    s32 effects_a[3];    /* 0x6c4 */
    s32 effects_b[3];    /* 0x6d0 */
    s32 count_a;         /* 0x6dc */
    s32 count_b;         /* 0x6e0 */
    Vec3 up;             /* 0x6e4 */
    Vec3 back;           /* 0x6f0 */
    Vec3 forward;        /* 0x6fc */
    Vec3 point_a;        /* 0x708 */
    Vec3 point_b;        /* 0x714 */
    ps2_u128 offset_a;   /* 0x720, in the space of the seesaw */
    ps2_u128 offset_b;   /* 0x730 */
    Vec3 points_a[3];    /* 0x740 */
    Vec3 points_b[3];    /* 0x764 */
} WaterSeesaw;
/* A place in the data of the level where an effect goes. */
typedef struct {
    Vec3 at;
    u8 pad_0c[0xc];
    u16 kind; /* 0x18 */
} Marker;
typedef struct { u8 count_low; u8 count_high; } MarkerList;
typedef struct {
    u8 pad_00[0x28];
    f32 speed; /* 0x28 */
} Scroller;
typedef struct {
    u8 pad_00[0x8c];
    f32 opacity;  /* 0x8c */
    s32 scroller; /* 0x90 */
} Model;
typedef struct {
    u8 pad_00[0xa4];
    s32 model; /* 0xa4 */
} Thing;
typedef struct {
    u8 pad_00[0x64];
    s32 texture; /* 0x64 */
} Material;
typedef struct {
    u8 pad_00[0x10];
    s32 heap; /* 0x10 */
} Level;

extern "C" {
extern s32 av1_fn_001238f8(s32 flags, const char *name); /* whether a flag of the game is set */
extern void av1_fn_001a2370(void *self, s32 side);
extern void av1_fn_001a24c8(void *self, s32 side, const char *name);
extern void av1_fn_001a2550(void *self, s32 side, s32 basin, const char *name);
extern void av1_fn_001a2618(void *self);
extern void av1_fn_001a2c68(void *self);
extern void av1_fn_001a2f98(void *self);
extern void av1_fn_00252ed8(s32 scroller);
extern s32 av1_fn_00254738(s32 texture); /* makes a scroller */
extern s32 av1_fn_0028d5c0(s32 kind, const char *name, s32 heap, s32 a3);
extern s32 av1_fn_0028e020(s32 list, s32 index);
extern s32 av1_fn_0028e648(s32 model); /* the material of a model */
extern s32 av1_fn_002a8638(const char *name, const void *at, s32 a2, const void *direction, s32 is_aimed, s32 a5, s32 is_upright, s32 a7, s32 a8); /* starts an effect */
extern s32 av1_fn_002c4db0(const void *places, const char *name, s32 a2); /* finds a model */
extern s32 av1_fn_002fed30(const char *name); /* finds a thing */
extern void av1_fn_00326ec0(void *self);
extern void av1_fn_00328098(void *self, f32 a1);
extern s32 av1_gp_00421628;        /* the game */
extern u8 av1_g_00444350[];        /* the level */
extern const char av1_g_003fb2f8[]; /* "water_blocker_down" */
extern const char av1_g_003fb310[]; /* "GM_Water_Blocker" */
extern const char av1_g_00420c40[]; /* "1000" */
extern const char av1_g_00425488[]; /* "GM_Water1a" */
extern const char av1_g_00425498[]; /* "GM_Water2a" */
extern const char av1_g_004254a8[]; /* "GM_Water1b" */
extern const char av1_g_004254b8[]; /* "GM_Water2b" */
extern const char av1_g_004254c8[]; /* "fountain_splash" */
extern const char av1_g_004254d8[]; /* "Water_drop2" */
void func_001A1610(WaterSeesaw *self);
}

static inline f32 lane_x(ps2_u128 v) { f32 x; PS2_MMI_W0_F(x, v); return x; }
/* The first angle, kept as the bits the sine program takes. */
static inline f32 angle_x(ps2_u128 v) { f32 x; PS2_MMI_W0_MOVE_NV(x, v); return x; }
static inline f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static inline f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
static inline ps2_u128 make_vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static inline ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
/* A number times the third lane of a vector. */
static inline f32 times_z(f32 number, ps2_u128 v) {
    ps2_u128 n;
    f32 r;
    PS2_VU0J_QMTC2(n, number);
    PS2_VU0J_VBC(mul, z, x, n, n, v);
    PS2_MMI_W0_F(r, n);
    return r;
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
static inline ps2_u128 turned(ps2_u128 v, const Matrix3 *m) {
    return make_vector(lane_x(v) * m->m[0][0] + lane_y(v) * m->m[1][0] + lane_z(v) * m->m[2][0],
                       lane_x(v) * m->m[0][1] + lane_y(v) * m->m[1][1] + lane_z(v) * m->m[2][1],
                       lane_x(v) * m->m[0][2] + lane_y(v) * m->m[1][2] + lane_z(v) * m->m[2][2]);
}

/* Stores the first three lanes of a vector and returns what was stored. */
static inline Vec3 vec3_set(Vec3 *out, ps2_u128 v) {
    PS2_MMI_SW_W0(&out->x, v);
    out->y = lane_y(v);
    out->z = lane_z(v);
    return *out;
}
static inline Vec3 vec3_negate(Vec3 *v) {
    f32 x = v->x, y = v->y, z = v->z;
    Vec3 r;
    r.x = -x;
    r.y = -y;
    r.z = -z;
    *v = r;
    return *v;
}
static inline ps2_u128 to_world(const WaterSeesaw *self, const ps2_u128 *offset) { return vec_add(self->position, turned(*offset, &self->rotation)); }
/* The second and third axes of a matrix. */
static inline ps2_u128 axis_y(const Matrix3 *m) { return make_vector(m->m[1][0], m->m[1][1], m->m[1][2]); }
static inline ps2_u128 axis_z(const Matrix3 *m) { return make_vector(m->m[2][0], m->m[2][1], m->m[2][2]); }

/* How many markers a list holds; the count is kept low byte first. */
static inline s32 count_of(const MarkerList *list) { u64 count = (u64)list->count_high << 8 | list->count_low; return (u16)count; }
static inline Model *model_of(const WaterPart *part) { return (Model *)PS2_PTR(((const Thing *)PS2_PTR(part->thing))->model); }
/* The material whose texture a model shows. */
static inline const Material *material_of(const Model *model) { return (const Material *)PS2_PTR(av1_fn_0028e648(PS2_ADDR(model))); }
static inline void set_speed(Scroller *scroller, f32 speed) {
    scroller->speed = speed;
    av1_fn_00252ed8(PS2_ADDR(scroller));
}
/* Lets the texture of a water part flow. */
static inline void start_flow(WaterPart *parts, s32 index, const f32 &speed) {
    WaterPart *part = &parts[index];
    if (part->thing) {
        if (!model_of(part)->scroller) {
            const Material *material = material_of(model_of(part));
            model_of(part)->scroller = av1_fn_00254738(material->texture);
        }
        set_speed((Scroller *)PS2_PTR(model_of(part)->scroller), speed);
        model_of(part)->opacity = 0.5f;
    }
}

/* Sets up a seesaw that lies in water: its water surfaces and streams, and the splashes at its ends. */
void func_001A1610(WaterSeesaw *self) {
    s32 i;
    s32 list;
    Model *drop;

    av1_fn_00326ec0(self);
    for (i = 0; i < 2; i++) av1_fn_001a2370(self, i);
    av1_fn_001a24c8(self, 0, av1_g_00425488);
    av1_fn_001a24c8(self, 1, av1_g_00425498);
    av1_fn_001a2550(self, 0, 0, av1_g_004254a8);
    av1_fn_001a2550(self, 1, 1, av1_g_004254b8);

    set_rotation_x(&self->rotation, angle_x(self->tilt));
    rotate_y(&self->rotation, lane_y(self->tilt));
    rotate_z(&self->rotation, lane_z(self->tilt));
    {
        f32 length = times_z(2.0f, self->half_size);
        self->offset_a = make_vector(0.0f, -0.25f, length * -0.5f);
        self->offset_b = make_vector(0.0f, -0.25f, length * 0.5f);
    }
    vec3_set(&self->point_a, to_world(self, &self->offset_a));
    vec3_set(&self->point_b, to_world(self, &self->offset_b));

    list = av1_fn_0028d5c0(0x90, av1_g_00420c40, ((const Level *)(const void *)av1_g_00444350)->heap, 0);
    if (!list) return;
    for (i = 0; i < count_of((const MarkerList *)PS2_PTR(list)); i++) {
        Marker *marker = (Marker *)PS2_PTR(av1_fn_0028e020(list, i));
        s32 *effect;
        s32 *count;
        Vec3 *at;
        Vec3 *direction;
        s32 is_aimed;
        s32 is_upright;
        if (marker->kind == 3 && self->left_effect) marker->kind = 2;
        switch (marker->kind) {
        case 1:
            effect = &self->up_effect;
            count = 0;
            at = &marker->at;
            direction = &self->up;
            vec3_set(direction, axis_y(&self->rotation));
            is_aimed = 1;
            is_upright = 1;
            break;
        case 2:
            effect = &self->right_effect;
            count = 0;
            at = &self->point_a;
            direction = &self->back;
            vec3_set(direction, axis_z(&self->rotation));
            vec3_negate(direction);
            is_aimed = 1;
            is_upright = 0;
            break;
        case 3:
            effect = &self->left_effect;
            count = 0;
            at = &self->point_b;
            direction = &self->forward;
            vec3_set(direction, axis_z(&self->rotation));
            is_aimed = 1;
            is_upright = 0;
            break;
        case 4:
            if (self->count_a >= 3) self->count_a = 2;
            effect = &self->effects_a[self->count_a];
            at = &self->points_a[self->count_a];
            count = &self->count_a;
            direction = 0;
            is_aimed = 0;
            is_upright = 1;
            *at = marker->at;
            if (at->y > self->basins[0].top) at->y = self->basins[0].top;
            break;
        case 5:
            if (self->count_b >= 3) self->count_b = 2;
            effect = &self->effects_b[self->count_b];
            at = &self->points_b[self->count_b];
            count = &self->count_b;
            direction = 0;
            is_aimed = 0;
            is_upright = 1;
            *at = marker->at;
            if (at->y > self->basins[1].top) at->y = self->basins[1].top;
            break;
        default:
            effect = 0;
            break;
        }
        if (effect) {
            *effect = av1_fn_002a8638(av1_g_004254c8, at, 0, direction, is_aimed, 0, is_upright, 0, -1);
            if (*effect && count) ++*count;
        }
    }
    av1_fn_001a2c68(self);
    av1_fn_001a2f98(self);
    av1_fn_00328098(self, 0.4f);
    for (i = 0; i < 2; i++) {
        start_flow(self->surfaces, i, -0.5f);
        start_flow(self->streams, i, -0.6f);
    }
    drop = (Model *)PS2_PTR(av1_fn_002c4db0(av1_g_00444350, av1_g_004254d8, 0));
    if (drop && !drop->scroller) {
        s32 scroller = av1_fn_00254738(material_of(drop)->texture);
        drop->scroller = scroller;
        set_speed((Scroller *)PS2_PTR(scroller), -1.5f);
    }
    av1_fn_001a2618(self);
    if (av1_fn_001238f8(av1_gp_00421628 + 0x104, av1_g_003fb2f8)) {
        s32 blocker = av1_fn_002fed30(av1_g_003fb310);
        if (blocker) {
            const ListenerVtbl *vtbl = (const ListenerVtbl *)PS2_PTR(self->listener.vtbl);
            const Listener *listener = &self->listener;
            PS2_CALLFN(void, (s32, s32, s32, s32), vtbl->tell)(PS2_ADDR(listener) + vtbl->delta, 0xa003b, 0, blocker);
        }
    }
}
