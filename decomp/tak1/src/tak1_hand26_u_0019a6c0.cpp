#include "ps2_types.h"
#include "ps2_vu0_mmi.h"
#include "ps2_new.h"

struct Vec3 {
    f32 x, y, z;
    Vec3() {}
    Vec3(f32 x_, f32 y_, f32 z_) : x(x_), y(y_), z(z_) {}
    f32 get_x() const { return x; }
    f32 get_y() const { return y; }
    f32 get_z() const { return z; }
    void set_x(f32 to) { x = to; }
    void set_y(f32 to) { y = to; }
    void set_z(f32 to) { z = to; }
    Vec3 operator-() const { return Vec3(-x, -y, -z); }
};
typedef struct { u8 r, g, b, a; } Color;

/* A 3x3 rotation, copied number by number. */
struct Mat3 {
    f32 m[9];
    void set(const Mat3 &from) {
        m[0] = from.m[0]; m[1] = from.m[1]; m[2] = from.m[2];
        m[3] = from.m[3]; m[4] = from.m[4]; m[5] = from.m[5];
        m[6] = from.m[6]; m[7] = from.m[7]; m[8] = from.m[8];
    }
    void set_identity() {
        m[0] = 1.0f; m[1] = 0.0f; m[2] = 0.0f;
        m[3] = 0.0f; m[4] = 1.0f; m[5] = 0.0f;
        m[6] = 0.0f; m[7] = 0.0f; m[8] = 1.0f;
    }
};

/* A set of object kinds, one bit for each kind. */
class Kinds {
public:
    Kinds() {}
    Kinds(const Kinds &other) : bits(other.bits) {}
    Kinds &operator=(const Kinds &other) { bits = other.bits; return *this; }
    Kinds operator|(const Kinds &other) const { Kinds result; result.bits = bits | other.bits; return result; }

private:
    u32 bits;
};

typedef struct {
    s16 offset;
    s16 index;
    s32 function;
} Method;
typedef struct {
    Method unk00[49];
    Method set_188;         /* 0x188 */
} Methods;

/* How a trampoline moves. */
struct Tuning {
    f32 empty_mass;         /* 0x00 */
    f32 rider_mass;         /* 0x04 */
    f32 rest_position;      /* 0x08 */
    f32 unk0c;
    f32 frequency;          /* 0x10: in radians a second */
    f32 unk14;
    f32 decay_rate;         /* 0x18 */
    f32 unk1c;
    f32 grow_rate;          /* 0x20 */
    f32 asymptote_speed;    /* 0x24 */
    f32 max_speed;          /* 0x28 */
};

/* Where a trampoline throws its rider. */
struct Target {
    u8 is_set;              /* 0x00 */
    u8 pad01[0xf];
    ps2_u128 position;      /* 0x10 */
    f32 height;             /* 0x20 */
    f32 xz_speed;           /* 0x24 */
    f32 miss;               /* 0x28 */
    s32 pad2c;
};

extern "C" {
extern s32 av1_fn_002c5a90(void *variable); /* constructor of the base */
extern u8 av1_g_003fdf98[];                 /* method table */
extern u8 av1_g_003fdfc8[];                 /* method table */
}

/* A variable that can be tuned while the game runs: a list node with a name. */
struct Variable {
    u8 pad00[0x18];
    s32 methods;            /* 0x18 */
    s32 name;               /* 0x1c */
    s32 next;               /* 0x20 */
    Variable() { av1_fn_002c5a90(this); }
};
struct TuningVariable : Variable {
    Tuning value;           /* 0x24 */
    TuningVariable() { methods = PS2_ADDR(av1_g_003fdfc8); }
};
struct TargetVariable : Variable {
    u8 pad24[0xc];
    Target value;           /* 0x30 */
    TargetVariable() { methods = PS2_ADDR(av1_g_003fdf98); }
};

/* One change waiting to be made. */
typedef struct { s32 is_set; f32 by; } Change;

struct Box {
    Vec3 low;
    Vec3 high;
};
typedef struct {
    s32 unk0;
    Box box;                /* 0x04 */
    f32 radius;             /* 0x1c */
    s32 rotation;           /* 0x20: Mat3 * */
} Bounds;

typedef struct {
    u8 pad000[0x14];
    Kinds kinds;            /* 0x014 */
    u8 pad018[0x18];
    s32 methods;            /* 0x030 */
    u8 pad034[0xc];
    ps2_u128 position;      /* 0x040 */
    Mat3 rotation;          /* 0x050 */
    u8 pad074[0xc];
    ps2_u128 velocity;      /* 0x080 */
    ps2_u128 spin;          /* 0x090 */
    u8 pad0a0[0x20];
    s32 model;              /* 0x0c0 */
    u8 pad0c4[0xbc];
    s32 collides_with;      /* 0x180 */
    u8 pad184[8];
    s32 state;              /* 0x18c */
    Bounds bounds;          /* 0x190 */
    u8 pad1b4[0xb8];
    s32 group;              /* 0x26c */
    u8 pad270[0x40];
    ps2_u128 center;        /* 0x2b0 */
    u8 pad2c0[0x1e0];
    s32 tuning;             /* 0x4a0: Tuning * */
    s32 target;             /* 0x4a4: Target * */
    u8 is_moving_platform;  /* 0x4a8 */
    u8 pad4a9[7];
    ps2_u128 axis;          /* 0x4b0 */
    ps2_u128 mount;         /* 0x4c0 */
    Mat3 mount_rotation;    /* 0x4d0 */
    u8 pad4f4[8];
    f32 unk4fc;
    f32 offset;             /* 0x500 */
    f32 speed;              /* 0x504 */
    f32 push;               /* 0x508 */
    u8 pad50c[4];
    ps2_u128 rest_position; /* 0x510 */
    Mat3 rest_rotation;     /* 0x520 */
    u8 pad544[0xc];
    ps2_u128 rest_velocity; /* 0x550 */
    u8 pad560[0x18];
    Change now[3];          /* 0x578 */
    Change next[3];         /* 0x590 */
    u8 must_wake;           /* 0x5a8 */
} Trampoline;

typedef struct { u8 pad00[0x10]; f32 matrix[4][4]; } SceneNode;

extern "C" {
extern s32 av1_g_0042a028;           /* list of all variables */
extern s32 av1_g_0042ad4c;
extern s32 av1_g_0042ad50;
extern s32 av1_g_0042ae8c;
extern f32 av1_g_0042b844;           /* 2 * pi */
extern u8 av1_g_0042c688[4];
extern u8 av1_g_0042c6b0[4];
extern s32 av1_g_0042c6c8;
extern u8 av1_g_0042cf10[];          /* the properties of the object being loaded */
extern u8 av1_g_00444350[];          /* the scene */
extern const f32 av1_g_00424fc0[];   /* what a missing number reads as */
extern const char av1_g_00422e20[];  /* "var" */
extern const char av1_g_00424168[];  /* "True" */
extern const char av1_g_00424e50[];  /* "trampoline" */
extern const char av1_g_00424e60[];  /* "trampoline_info" */
extern const char av1_g_00424e70[];  /* "moving_platform" */
extern const char av1_g_00424e80[];  /* "x_axis" */
extern const char av1_g_00424e88[];  /* "y_axis" */
extern const char av1_g_00424e90[];  /* "z_axis" */
extern const char av1_g_00424e98[];  /* "tune_in_game" */
extern const char av1_g_00424ea8[];  /* "context" */
extern const char av1_g_00424eb0[];  /* "empty_mass" */
extern const char av1_g_00424ec0[];  /* "rest_position" */
extern const char av1_g_00424ed0[];  /* "frequency" */
extern const char av1_g_00424ee0[];  /* "asymptote_speed" */
extern const char av1_g_00424ef0[];  /* "max_speed" */
extern const char av1_g_00424f00[];  /* "tramp_target" */
extern const char av1_g_00424f10[];  /* "target_context" */
extern const char av1_g_00424f20[];  /* "Named" */
extern const char av1_g_00424f28[];  /* "point" */
extern const char av1_g_00424f30[];
extern const char av1_g_00424f40[];  /* "target_height" */
extern const char av1_g_00424f50[];  /* "target_xzVel" */
extern const char av1_g_00424f60[];  /* "target_miss" */
extern const char av1_g_00424f70[];  /* "diffuse_color" */
extern const char av1_g_00424f80[];  /* "diffuse_red" */
extern const char av1_g_00424f90[];  /* "diffuse_green" */
extern const char av1_g_00424fa0[];  /* "diffuse_blue" */
extern const char av1_g_00424fb0[];  /* "diffuse_alpha" */
extern const char av1_g_003fad58[];  /* "trampoline_moving_platform" */
extern const char av1_g_003fad78[];  /* "trampoline_x_axis" */
extern const char av1_g_003fad90[];  /* "trampoline_y_axis" */
extern const char av1_g_003fada8[];  /* "trampoline_z_axis" */
extern const char av1_g_003fadc0[];  /* "trampoline_tune_in_game" */
extern const char av1_g_003fadd8[];  /* "trampoline_context" */
extern const char av1_g_003fadf0[];  /* "trampoline_empty_mass" */
extern const char av1_g_003fae08[];  /* "trampoline_default_rider_mass" */
extern const char av1_g_003fae28[];  /* "default_rider_mass" */
extern const char av1_g_003fae40[];  /* "trampoline_rest_position" */
extern const char av1_g_003fae60[];  /* "trampoline_frequency" */
extern const char av1_g_003fae78[];  /* "trampoline_decay_time_constant" */
extern const char av1_g_003fae98[];  /* "decay_time_constant" */
extern const char av1_g_003faeb0[];  /* "trampoline_grow_time_constant" */
extern const char av1_g_003faed0[];  /* "grow_time_constant" */
extern const char av1_g_003faee8[];  /* "trampoline_asymptote_speed" */
extern const char av1_g_003faf08[];  /* "trampoline_max_speed" */
extern const char av1_g_003faf20[];  /* "target_tune_in_game" */
extern const char av1_g_003faf38[];  /* "tramp_target_type" */
extern const char av1_g_003faf50[];  /* "tramp_target_name" */
extern const char av1_g_003faf68[];  /* "trampoline_diffuse_color" */
extern const char av1_g_003faf88[];  /* "trampoline_diffuse_red" */
extern const char av1_g_003fafa0[];  /* "trampoline_diffuse_green" */
extern const char av1_g_003fafc0[];  /* "trampoline_diffuse_blue" */
extern const char av1_g_003fafd8[];  /* "trampoline_diffuse_alpha" */
extern void av1_fn_0019b978(void *self);
extern void av1_fn_00297a70(s32 model, s32 color);
extern s32 av1_fn_002c4db0(void *scene, const char *name, s32);
extern s32 av1_fn_002c4f20(void *scene, const char *name, s32);
extern s32 av1_fn_002c59d0(s32 variables, const char *name, s32 size);
extern void av1_fn_002c5a80(s32 variables, void *variable);
extern void av1_fn_002c5b28(void *variable, const char *name, const char *folder);
extern s32 av1_fn_002c6370(s32 groups, const char *name, s32);
extern void av1_fn_0030ba40(void *properties);
extern void av1_fn_0030ba48(void *properties, const char *section);
extern s32 av1_fn_0030ba50(void *properties, const char *name, const char *key);
extern f32 av1_fn_0030ba78(void *properties, const char *name, const char *key);
extern const char *av1_fn_0030baa0(void *properties, const char *name, const char *key);
extern s32 av1_fn_00324e30(void *self);
extern s32 av1_fn_003811d0(const char *a, const char *b); /* strcmp */
extern s32 av1_fn_00385298(const char *a, const char *b); /* strcmp, ignoring case */
}

#define KINDS(global) (*(const Kinds *)(const void *)(global))
#define NO_NUMBER av1_g_00424fc0[0]
#define THINNEST 0.1f

static inline s32 get_integer(const char *name, const char *key) { return av1_fn_0030ba50(av1_g_0042cf10, name, key); }
static inline f32 get_number(const char *name, const char *key) { return av1_fn_0030ba78(av1_g_0042cf10, name, key); }
static inline const char *get_text(const char *name, const char *key) { return av1_fn_0030baa0(av1_g_0042cf10, name, key); }
#define IS_TRUE(text) (av1_fn_003811d0(text, av1_g_00424168) == 0)
static inline bool get_flag(const char *name, const char *key) {
    const char *text = get_text(name, key);
    return text != 0 && IS_TRUE(text);
}

static inline ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v, xz;
    PS2_MMI_PEXTLW_NV(xz, z, x);
    PS2_MMI_PEXTLW_NV(v, y, xz);
    return v;
}
static inline ps2_u128 vec_zero(void) { ps2_u128 v; PS2_MMI_ZERO_NV(v); return v; }
static inline f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static inline f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static inline f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static inline ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) { PS2_VU0J_V3(add, xyzw, a, a, b); return a; }
static inline ps2_u128 load_unaligned(const ps2_u128 *at) {
    ps2_u128 v;
    PS2_MMI_LOAD_UNALIGNED(v, at);
    return v;
}
static inline ps2_u128 matrix_position(const f32 (*matrix)[4]) { return vec_make(matrix[3][0], matrix[3][1], matrix[3][2]); }

static inline ps2_u128 rotate(const Mat3 &by, ps2_u128 v) {
    f32 x = vec_x(v), y = vec_y(v), z = vec_z(v);
    return vec_make(x * by.m[0] + y * by.m[3] + z * by.m[6], x * by.m[1] + y * by.m[4] + z * by.m[7],
                    x * by.m[2] + y * by.m[5] + z * by.m[8]);
}
static inline ps2_u128 rotate_back(const Mat3 &by, ps2_u128 v) {
    f32 x = vec_x(v), y = vec_y(v), z = vec_z(v);
    return vec_make(x * by.m[0] + y * by.m[1] + z * by.m[2], x * by.m[3] + y * by.m[4] + z * by.m[5],
                    x * by.m[6] + y * by.m[7] + z * by.m[8]);
}
/* Rotation a seen from b. */
static inline Mat3 relative_to(const Mat3 &a, const Mat3 &b) {
    Mat3 r;
    r.m[0] = a.m[0] * b.m[0] + a.m[1] * b.m[1] + a.m[2] * b.m[2];
    r.m[1] = a.m[0] * b.m[3] + a.m[1] * b.m[4] + a.m[2] * b.m[5];
    r.m[2] = a.m[0] * b.m[6] + a.m[1] * b.m[7] + a.m[2] * b.m[8];
    r.m[3] = a.m[3] * b.m[0] + a.m[4] * b.m[1] + a.m[5] * b.m[2];
    r.m[4] = a.m[3] * b.m[3] + a.m[4] * b.m[4] + a.m[5] * b.m[5];
    r.m[5] = a.m[3] * b.m[6] + a.m[4] * b.m[7] + a.m[5] * b.m[8];
    r.m[6] = a.m[6] * b.m[0] + a.m[7] * b.m[1] + a.m[8] * b.m[2];
    r.m[7] = a.m[6] * b.m[3] + a.m[7] * b.m[4] + a.m[8] * b.m[5];
    r.m[8] = a.m[6] * b.m[6] + a.m[7] * b.m[7] + a.m[8] * b.m[8];
    return r;
}

static inline f32 length(const Vec3 &v) {
    Vec3 squares;
    f32 r;
    squares.x = v.x * v.x;
    squares.y = v.y * v.y;
    squares.z = v.z * v.z;
    r = squares.x + squares.y + squares.z;
    PS2_FPU_SQRT_S(r, r);
    return r;
}

static inline void set_x(ps2_u128 *v, f32 to) { ps2_u128 r = *v; PS2_VU0J_SETI_K(x, r, to); *v = r; }
static inline void set_y(ps2_u128 *v, f32 to) { ps2_u128 r = *v; PS2_VU0J_SETI_K(y, r, to); *v = r; }
static inline void set_z(ps2_u128 *v, f32 to) { ps2_u128 r = *v; PS2_VU0J_SETI_K(z, r, to); *v = r; }

/* Whether some part of a vector was missing from the properties. */
static inline bool is_missing(ps2_u128 v, f32 none) { return vec_x(v) == none || vec_y(v) == none || vec_z(v) == none; }

/* The variable of that name, made when there is none yet. */
template <class T> static inline T *find_variable(s32 variables, const char *name, const char *folder, s32 size) {
    T *variable = (T *)PS2_PTR(av1_fn_002c59d0(variables, name, size));
    if (variable == 0) {
        variable = PS2_NEW T;
        av1_fn_002c5b28(variable, name, folder);
        av1_fn_002c5a80(variables, variable);
    }
    return variable;
}

/* Sets a trampoline up from its properties: axis, movement, where it throws its rider and color; then makes its bounds thick enough. */
extern "C" s32 func_0019A6C0(Trampoline *self) {
    const Method *method;
    const char *tune;
    const char *text;
    const char *colored;
    f32 number, none;
    ps2_u128 way, moved;
    s32 is_shared;
    s32 i;

    self->is_moving_platform = 0;
    if (!av1_fn_00324e30(self)) return 0;
    self->state = av1_g_0042c6c8;
    self->velocity = vec_zero();
    self->spin = vec_zero();
    self->group = av1_fn_002c6370(av1_g_0042ae8c, av1_g_00424e50, -1);
    self->collides_with = av1_g_0042ad4c | av1_g_0042ad50;
    self->kinds = KINDS(av1_g_0042c6b0) | KINDS(av1_g_0042c688);
    self->mount = vec_zero();
    self->mount_rotation.set_identity();
    for (i = 0; i < 3; i++) {
        self->now[i].is_set = 0;
        self->next[i].is_set = 0;
    }
    method = &((const Methods *)PS2_PTR(self->methods))->set_188;
    PS2_CALLFN(void, (s32, s32), method->function)(PS2_ADDR(self) + method->offset, 0);

    av1_fn_0030ba40(av1_g_0042cf10);
    av1_fn_0030ba48(av1_g_0042cf10, av1_g_00424e60);
    self->is_moving_platform = get_flag(av1_g_003fad58, av1_g_00424e70);
    set_x(&self->axis, get_number(av1_g_003fad78, av1_g_00424e80));
    set_y(&self->axis, get_number(av1_g_003fad90, av1_g_00424e88));
    number = get_number(av1_g_003fada8, av1_g_00424e90);
    none = NO_NUMBER;
    set_z(&self->axis, number);
    if (is_missing(self->axis, none)) self->axis = vec_make(0.0f, 1.0f, 0.0f); /* up */
    self->axis = rotate_back(self->rotation, self->axis);

    is_shared = 0;
    tune = get_text(av1_g_003fadc0, av1_g_00424e98);
    if (tune != 0 && IS_TRUE(tune)) {
        const char *context = get_text(av1_g_003fadd8, av1_g_00424ea8);
        if (context != 0) {
            self->tuning = PS2_ADDR(&find_variable<TuningVariable>(av1_g_0042a028, context, av1_g_00422e20, sizeof(Tuning))->value);
            is_shared = 1;
        }
    }
    if (!is_shared) {
        self->tuning = PS2_ADDR(&find_variable<TuningVariable>(av1_g_0042a028, 0, 0, sizeof(Tuning))->value);
        number = get_number(av1_g_003fadf0, av1_g_00424eb0);
        if (number != NO_NUMBER) ((Tuning *)PS2_PTR(self->tuning))->empty_mass = number;
        number = get_number(av1_g_003fae08, av1_g_003fae28);
        if (number != NO_NUMBER) ((Tuning *)PS2_PTR(self->tuning))->rider_mass = number;
        number = get_number(av1_g_003fae40, av1_g_00424ec0);
        if (number != NO_NUMBER) ((Tuning *)PS2_PTR(self->tuning))->rest_position = number;
        number = get_number(av1_g_003fae60, av1_g_00424ed0);
        if (number != NO_NUMBER) ((Tuning *)PS2_PTR(self->tuning))->frequency = number * av1_g_0042b844;
        number = get_number(av1_g_003fae78, av1_g_003fae98);
        if (number != NO_NUMBER) ((Tuning *)PS2_PTR(self->tuning))->decay_rate = 1.0f / number;
        number = get_number(av1_g_003faeb0, av1_g_003faed0);
        if (number != NO_NUMBER) ((Tuning *)PS2_PTR(self->tuning))->grow_rate = 1.0f / number;
        number = get_number(av1_g_003faee8, av1_g_00424ee0);
        if (number != NO_NUMBER) ((Tuning *)PS2_PTR(self->tuning))->asymptote_speed = number;
        number = get_number(av1_g_003faf08, av1_g_00424ef0);
        if (number != NO_NUMBER) ((Tuning *)PS2_PTR(self->tuning))->max_speed = number;
    }

    text = get_text(av1_g_00424f00, av1_g_00424f00);
    is_shared = 0;
    if (text != 0 && av1_fn_003811d0(text, av1_g_003faf20) == 0) {
        const char *context = get_text(av1_g_00424f10, av1_g_00424f10);
        if (context != 0) {
            self->target = PS2_ADDR(&find_variable<TargetVariable>(av1_g_0042a028, context, av1_g_00422e20, sizeof(Target))->value);
            is_shared = 1;
        }
    }
    if (!is_shared) {
        Target *target = &find_variable<TargetVariable>(av1_g_0042a028, 0, 0, sizeof(Target))->value;
        self->target = PS2_ADDR(target);
        target->is_set = 0;
        if (text != 0 && av1_fn_003811d0(text, av1_g_00424f20) == 0) {
            const char *type = get_text(av1_g_003faf38, av1_g_003faf38);
            const char *name = get_text(av1_g_003faf50, av1_g_003faf50);
            if (type != 0 && *type != 0 && name != 0 && *name != 0) {
                if (av1_fn_00385298(type, av1_g_00424f28) == 0) {
                    s32 point = av1_fn_002c4f20(av1_g_00444350, name, 0);
                    if (point != 0) {
                        ((Target *)PS2_PTR(self->target))->position = load_unaligned((const ps2_u128 *)PS2_PTR(point));
                        ((Target *)PS2_PTR(self->target))->is_set = 1;
                    }
                } else if (av1_fn_00385298(type, av1_g_00424f30) == 0) {
                    s32 node = av1_fn_002c4db0(av1_g_00444350, name, 0);
                    if (node != 0) {
                        ((Target *)PS2_PTR(self->target))->position = matrix_position(((const SceneNode *)PS2_PTR(node))->matrix);
                        ((Target *)PS2_PTR(self->target))->is_set = 1;
                    }
                }
                {
                    f32 height = get_number(av1_g_00424f40, av1_g_00424f40);
                    if (height != NO_NUMBER) ((Target *)PS2_PTR(self->target))->height = height;
                }
                {
                    f32 xz_speed = get_number(av1_g_00424f50, av1_g_00424f50);
                    if (xz_speed != NO_NUMBER) ((Target *)PS2_PTR(self->target))->xz_speed = xz_speed;
                }
                {
                    f32 miss = get_number(av1_g_00424f60, av1_g_00424f60);
                    if (miss != NO_NUMBER) ((Target *)PS2_PTR(self->target))->miss = miss;
                }
            }
        }
    }

    colored = get_text(av1_g_003faf68, av1_g_00424f70);
    if (colored != 0 && IS_TRUE(colored)) {
        Color color;
        color.r = get_integer(av1_g_003faf88, av1_g_00424f80);
        color.g = get_integer(av1_g_003fafa0, av1_g_00424f90);
        color.b = get_integer(av1_g_003fafc0, av1_g_00424fa0);
        color.a = get_integer(av1_g_003fafd8, av1_g_00424fb0);
        if (self->model != 0) av1_fn_00297a70(self->model, *(const s32 *)(const void *)&color);
    }

    self->rest_position = self->position;
    self->offset = 0.0f;
    self->speed = 0.0f;
    self->unk4fc = 0.0f;
    self->push = 0.0f;
    self->rest_rotation.set(self->rotation);
    self->rest_velocity = vec_zero();
    self->must_wake = 0;
    /* The box must be at least that thick each way; the side that faces along the axis stays in place. */
    Bounds *bounds = &self->bounds;
    Box *box = &self->bounds.box;
    Mat3 turned = relative_to(self->rotation, *(const Mat3 *)PS2_PTR(bounds->rotation));
    way = rotate(turned, self->axis);
    moved = vec_make(0.0f, 0.0f, 0.0f);
    if (box->high.get_x() < THINNEST) {
        if (vec_x(way) >= 0.0f) PS2_VU0J_SETI_K(x, moved, box->high.get_x() - THINNEST);
        else PS2_VU0J_SETI_K(x, moved, THINNEST - box->high.get_x());
        box->high.set_x(THINNEST);
    }
    if (box->high.get_y() < THINNEST) {
        if (vec_y(way) >= 0.0f) PS2_VU0J_SETI_K(y, moved, box->high.get_y() - THINNEST);
        else PS2_VU0J_SETI_K(y, moved, THINNEST - box->high.get_y());
        box->high.set_y(THINNEST);
    }
    if (box->high.get_z() < THINNEST) {
        if (vec_z(way) >= 0.0f) PS2_VU0J_SETI_K(z, moved, box->high.get_z() - THINNEST);
        else PS2_VU0J_SETI_K(z, moved, THINNEST - box->high.get_z());
        box->high.set_z(THINNEST);
    }
    self->center = vec_add(self->center, rotate_back(turned, moved));
    box->low = -box->high;
    bounds->radius = length(self->bounds.box.high);
    av1_fn_0019b978(self);
    return 1;
}
