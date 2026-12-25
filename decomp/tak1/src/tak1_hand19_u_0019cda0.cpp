#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* A set of object kinds, one bit for each kind. */
class Kinds {
public:
    Kinds() {}
    Kinds(const Kinds &other) : bits(other.bits) {}
    Kinds &operator=(const Kinds &other) { bits = other.bits; return *this; }
    Kinds &operator|=(const Kinds &other) { bits |= other.bits; return *this; }
    Kinds &operator&=(const Kinds &other) { bits &= other.bits; return *this; }
    Kinds operator|(const Kinds &other) const { Kinds result; result.bits = bits | other.bits; return result; }
    Kinds operator&(const Kinds &other) const { Kinds result; result.bits = bits & other.bits; return result; }
    Kinds operator~() const { Kinds result; result.bits = ~bits; return result; }

private:
    u32 bits;
};

typedef struct {
    s32 name;           /* 0x00 */
    s32 kind;           /* 0x04 */
    u32 flags;          /* 0x08 */
    u8 pad0c[0x14];
} TriggerType;          /* 0x20 */
typedef struct { TriggerType types[52]; } TriggerTypes;

typedef struct {
    u8 pad00[0x60];
    s16 set_hidden_offset; /* 0x60 */
    s16 pad62;
    s32 set_hidden;        /* 0x64 */
} TriggerVtable;
typedef void (*SetHidden)(void *self, s32 is_hidden);

struct Trigger {
    u8 pad000[0x10];
    Kinds kinds;             /* 0x010 */
    u8 pad014[0x1c];
    s32 vtable;              /* 0x030 */
    u8 pad034[0x1cc];
    u8 node[0x1e0];          /* 0x200 */
    Kinds collides_with;     /* 0x3e0 */
    u8 pad3e4[0xa4];
    s32 unk488;
    u8 pad48c[0xd4];
    s32 type;                /* 0x560 */
    s32 unk564;
    u8 pad568[8];
    ps2_u128 camera_position; /* 0x570 */
    ps2_u128 camera_focus;    /* 0x580 */
    f32 camera_time;          /* 0x590 */
    s32 unk594;
    u8 pad598[4];
    s32 path;                /* 0x59c */
    u8 is_active;            /* 0x5a0 */
    u8 unk5a1;
    u8 has_camera;           /* 0x5a2 */
    u8 unk5a3;
    u8 pad5a4[4];
    s32 unk5a8;
    u32 flags;               /* 0x5ac */
    u8 is_checkpoint_once;   /* 0x5b0 */
    u8 pad5b1[3];
    s32 volume;              /* 0x5b4 */
};

typedef struct { u8 pad00[0x10]; f32 matrix[4][4]; } SceneNode;

#define TRIGGER_ONCE 0x1u
#define TRIGGER_STEPPED_ON 0x4u
#define TRIGGER_VOLUMETRIC 0x40u
#define TRIGGER_BY_AVATAR 0x80u
#define TRIGGER_BY_ENV 0x100u
#define NO_NUMBER 0x7fffffff
#define VOLUME_SIZE 0x44

extern "C" {
extern const u8 av1_g_003e2d58[];    /* the trigger types, up to an empty name */
extern u8 av1_g_0042cf10[];          /* the properties of the object being loaded */
extern u8 av1_g_00444350[];          /* the scene */
extern u8 av1_g_004442a8[];
extern const char av1_g_00425298[];  /* "trigger_info" */
extern const char av1_g_004252a8[];  /* "trigger_type" */
extern const char av1_g_00422220[];  /* "type" */
extern const char av1_g_004252b8[];  /* "trigger_hidden" */
extern const char av1_g_004252c8[];  /* "hidden" */
extern const char av1_g_004252d0[];  /* "spline_path" */
extern const char av1_g_003fb1b0[];  /* "TRIGGER_ONLY_ONCE" */
extern const char av1_g_003fb1c8[];  /* "Disable_Env_Actors" */
extern const char av1_g_003fb1e0[];  /* "ALLOW_TRIGGER_AVATAR" */
extern const char av1_g_003fb1f8[];  /* "ALLOW_ENV_AVATAR" */
extern const char av1_g_003fb210[];  /* "TRIGGER_VOLUMETRIC" */
extern const char av1_g_003fb228[];  /* "TRIGGER_STEPPED_ON" */
extern const char av1_g_004252f0[];  /* "TRIGGER_ONCE" */
extern const char av1_g_003fb240[];  /* "Checkpoint_Trigger_Once" */
extern const char av1_g_00425300[];  /* "trigger_camera" */
extern const char av1_g_003fb258[];  /* "trigger_camera_loc" */
extern const char av1_g_003fb270[];  /* "trigger_camera_loc_name" */
extern const char av1_g_003fb288[];  /* "trigger_camera_focus" */
extern const char av1_g_003fb2a0[];  /* "trigger_camera_focus_name" */
extern const char av1_g_003fb2c0[];  /* "trigger_camera_time" */
extern const char av1_g_004252e0[];  /* "false" */
extern const char av1_g_004252e8[];  /* "true" */
extern const char av1_g_00424168[];  /* "True" */
extern const char av1_g_00424f28[];  /* "point" */
extern const char av1_g_00424f30[];
extern const f32 av1_g_00425310[];   /* what a missing number reads as */
extern s32 av1_gp_00425058[2];       /* by the last field of the trigger type */
extern u32 av1_gp_0042c6a0;
extern u32 av1_gp_0042c6a8;
extern u32 av1_gp_0042c6f0; /* sets of kinds */
extern u8 av1_g_0042c6b0[4];
extern u8 av1_g_0042c6c0[4];
extern u8 av1_g_0042c6d0[4];
extern u8 av1_g_0042c6e0[4]; /* sets of kinds */
extern s32 av1_fn_0019d838(void *self);
extern s32 av1_fn_0021ca78(s32 size, s32 alignment, s32 heap);
extern void av1_fn_002c3768(void *a, void *node, u32 flags);
extern s32 av1_fn_002c4db0(void *scene, const char *name, s32);
extern s32 av1_fn_002c4f20(void *scene, const char *name, s32);
extern s32 av1_fn_002d2be0(void);
extern s32 av1_fn_002d2fc8(s32 paths, const char *name, s32);
extern void av1_fn_002eff90(void *self);
extern void av1_fn_0030ba40(void *properties);
extern void av1_fn_0030ba48(void *properties, const char *section);
extern s32 av1_fn_0030ba50(void *properties, const char *name, const char *key);
extern f32 av1_fn_0030ba78(void *properties, const char *name, const char *key);
extern const char *av1_fn_0030baa0(void *properties, const char *name, const char *key);
extern s32 av1_fn_0030bd90(void *self);
extern void av1_fn_0032bad0(void *self, s32);
extern void av1_fn_0032ee80(void *self);
extern void av1_fn_00380e38(s32 memory, s32 value, u32 size);        /* memset */
extern s32 av1_fn_003811d0(const char *a, const char *b);            /* strcmp */
extern s32 av1_fn_00381438(const char *text);                        /* strlen */
extern s32 av1_fn_00385298(const char *a, const char *b);            /* strcmp, ignoring case */
}

#define KINDS(global) (*(const Kinds *)(const void *)(global))
#define TRIGGER_TYPES (((const TriggerTypes *)(const void *)av1_g_003e2d58)->types)
#define TYPE_NAME(i) ((const char *)PS2_PTR(TRIGGER_TYPES[i].name))

static __inline__ const char *get_text(const char *name) { return av1_fn_0030baa0(av1_g_0042cf10, name, name); }

/* A flag that is off when the property says "false" (or `off`) and on when it says anything else. */
#define READ_FLAG_UNLESS(self, flag, name, off) { \
    const char *value = get_text(name); \
    if (value != 0) { \
        if (av1_fn_00385298(off, value) == 0) (self)->flags &= ~(flag); \
        else (self)->flags |= (flag); \
    } \
}

/* A flag that is on when the property says "true" and off when it says anything else. */
#define READ_FLAG(self, flag, name) { \
    const char *value = get_text(name); \
    if (value != 0) { \
        if (av1_fn_00385298(av1_g_004252e8, value) == 0) (self)->flags |= (flag); \
        else (self)->flags &= ~(flag); \
    } \
}

static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

static __inline__ ps2_u128 matrix_position(const f32 (*matrix)[4]) { return vector(matrix[3][0], matrix[3][1], matrix[3][2]); }

static __inline__ ps2_u128 load_unaligned(const ps2_u128 *at) {
    ps2_u128 v;
    PS2_MMI_LOAD_UNALIGNED(v, at);
    return v;
}

/* A place of the trigger's camera, given by the name of a point or of a scene node. */
#define READ_CAMERA_PLACE(self, place, kind_name, place_name) { \
    const char *kind = get_text(kind_name); \
    const char *name = get_text(place_name); \
    if (kind != 0 && *kind != 0 && name != 0 && *name != 0) { \
        if (av1_fn_00385298(kind, av1_g_00424f28) == 0) { \
            s32 point = av1_fn_002c4f20(av1_g_00444350, name, 0); \
            if (point != 0) (self)->place = load_unaligned((const ps2_u128 *)PS2_PTR(point)); \
            else (self)->has_camera = 0; \
        } else if (av1_fn_00385298(kind, av1_g_00424f30) == 0) { \
            s32 node = av1_fn_002c4db0(av1_g_00444350, name, 0); \
            if (node != 0) (self)->place = matrix_position(((const SceneNode *)PS2_PTR(node))->matrix); \
            else (self)->has_camera = 0; \
        } \
    } else { \
        (self)->has_camera = 0; \
    } \
}

/* Of the wanted kinds, only the solid ones can be collided with. */
static __inline__ void set_collides_with(Trigger *self, Kinds wanted) {
    self->collides_with = wanted & (KINDS(av1_g_0042c6d0) | KINDS(av1_g_0042c6c0));
    av1_fn_0032ee80(self);
}

/* Sets a trigger up from the properties it has in the level: its type, what sets it off and its camera. */
extern "C" s32 func_0019CDA0(Trigger *self) {
    const char *type_name;
    const char *path_name;
    const char *once;
    const char *camera;
    s32 hidden;
    s32 i;
    Kinds kinds;

    if (av1_fn_0030bd90(self) == 0) return 0;
    self->kinds |= KINDS(&av1_gp_0042c6f0);
    self->is_active = 1;
    av1_fn_0032ee80(self);
    self->unk5a1 = 0;
    self->unk5a3 = 0;
    self->unk488 = 3;
    av1_fn_0030ba40(av1_g_0042cf10);
    av1_fn_0030ba48(av1_g_0042cf10, av1_g_00425298);
    self->type = -1;
    type_name = av1_fn_0030baa0(av1_g_0042cf10, av1_g_004252a8, av1_g_00422220);
    if (type_name != 0) {
        for (i = 0; av1_fn_00381438(TYPE_NAME(i)) != 0; i++) {
            if (av1_fn_00385298(type_name, TYPE_NAME(i)) == 0) {
                self->type = i;
                break;
            }
        }
    }
    self->flags = TRIGGER_TYPES[self->type].flags;
    hidden = av1_fn_0030ba50(av1_g_0042cf10, av1_g_004252b8, av1_g_004252c8);
    if (hidden != NO_NUMBER && hidden != 0) {
        const TriggerVtable *vtable = (const TriggerVtable *)PS2_PTR(self->vtable);
        ((SetHidden)PS2_PTR(vtable->set_hidden))((u8 *)self + vtable->set_hidden_offset, 1);
    }
    path_name = get_text(av1_g_004252d0);
    self->path = 0;
    if (path_name != 0) {
        self->path = av1_fn_002d2fc8(av1_fn_002d2be0(), path_name, -1);
        if (self->path == 0) self->path = *(const s32 *)PS2_PTR(av1_fn_002d2be0());
    }
    READ_FLAG_UNLESS(self, TRIGGER_ONCE, av1_g_003fb1b0, av1_g_004252e0);
    if (TRIGGER_TYPES[self->type].kind == 1) {
        READ_FLAG_UNLESS(self, TRIGGER_BY_ENV, av1_g_003fb1c8, av1_g_004252e8);
    }
    if (TRIGGER_TYPES[self->type].kind == 0) {
        READ_FLAG_UNLESS(self, TRIGGER_BY_AVATAR, av1_g_003fb1e0, av1_g_004252e0);
        READ_FLAG_UNLESS(self, TRIGGER_BY_ENV, av1_g_003fb1f8, av1_g_004252e0);
    }
    if (TRIGGER_TYPES[self->type].kind == 5) {
        READ_FLAG(self, TRIGGER_BY_AVATAR, av1_g_003fb1e0);
        READ_FLAG(self, TRIGGER_BY_ENV, av1_g_003fb1f8);
        READ_FLAG(self, TRIGGER_VOLUMETRIC, av1_g_003fb210);
        READ_FLAG(self, TRIGGER_STEPPED_ON, av1_g_003fb228);
        READ_FLAG(self, TRIGGER_ONCE, av1_g_004252f0);
    }
    if (TRIGGER_TYPES[self->type].kind == 3) {
        once = get_text(av1_g_003fb240);
        if (once != 0 && av1_fn_00385298(av1_g_004252e8, once) == 0) self->is_checkpoint_once = 1;
    }
    camera = get_text(av1_g_00425300);
    if (camera != 0 && av1_fn_003811d0(camera, av1_g_00424168) == 0) {
        self->has_camera = 1;
        READ_CAMERA_PLACE(self, camera_position, av1_g_003fb258, av1_g_003fb270);
        READ_CAMERA_PLACE(self, camera_focus, av1_g_003fb288, av1_g_003fb2a0);
        self->camera_time = av1_fn_0030ba78(av1_g_0042cf10, av1_g_003fb2c0, av1_g_003fb2c0);
        if (self->camera_time == av1_g_00425310[0]) self->camera_time = 5.0f;
    } else {
        self->has_camera = 0;
    }
    if (self->flags & 0x2) self->kinds |= KINDS(&av1_gp_0042c6a8);
    if (self->flags & 0x800) av1_fn_002c3768(av1_g_004442a8, self->node, 0x20000);
    if (self->flags & TRIGGER_VOLUMETRIC) {
        av1_fn_002eff90(self);
        if (self->flags & 0x20000) {
            self->volume = av1_fn_0021ca78(VOLUME_SIZE, 16, 0);
            av1_fn_00380e38(self->volume, 0, VOLUME_SIZE);
        }
    }
    if (av1_fn_0019d838(self) != -1) av1_fn_0032bad0(self, av1_gp_00425058[av1_fn_0019d838(self)]);
    kinds = KINDS(av1_g_0042c6c0);
    if (!(self->flags & 0x8000)) {
        if (self->flags & TRIGGER_BY_AVATAR) kinds |= KINDS(&av1_gp_0042c6a0);
        if (self->flags & TRIGGER_BY_ENV) kinds |= KINDS(av1_g_0042c6b0);
        if (self->flags & 0x4000) kinds |= KINDS(av1_g_0042c6e0);
    }
    set_collides_with(self, kinds);
    self->unk5a8 = 0;
    if (self->flags & 0x400) {
        self->is_active = 0;
        av1_fn_0032ee80(self);
    }
    if (self->flags & TRIGGER_STEPPED_ON) {
        self->kinds &= ~KINDS(&av1_gp_0042c6f0);
    }
    self->unk564 = 0;
    self->unk594 = 0;
    return 1;
}
