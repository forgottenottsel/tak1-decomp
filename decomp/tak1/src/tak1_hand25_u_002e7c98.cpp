#include "ps2_types.h"
#include "ps2_new.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern s32 av1_g_0042a028;  /* the game's list of variables */
extern u8 av1_g_0042ac80[]; /* the kind of a rope variable */
extern u8 av1_g_00413ea8[]; /* method table of a rope variable */
extern s32 av1_fn_002bfd28(s32 model, s32 part);
extern s32 av1_fn_002c09a8(s32 model, void *part, const void *name);
extern void *av1_fn_002c59d0(s32 table, s32 name, s32 size);
extern void av1_fn_002c5a80(s32 table, void *entry);
extern void *av1_fn_002c5a90(void *entry);
extern void av1_fn_002c5b28(void *entry, s32 name, const void *kind);
extern void *av1_fn_0038131c(void *to, const void *from);
void func_002E7C98(void *body);
}

typedef struct OPENTAK_MAY_ALIAS { f32 m[4][4]; } Matrix;
typedef struct { u8 pad00[0xd0]; s32 model; } ModelOwner;
typedef struct { s32 owner; /* ModelOwner */ } Joint;

typedef struct {
    s32 unk00;
    s32 flags;               /* 0x04 */
    u8 pad08[0x68];
    f32 unk70;               /* 0x70 */
    f32 weight;              /* 0x74 */
    f32 unk78, unk7c, unk80; /* 0x78 */
    u8 pad84[0xc];
} Point;

typedef struct {
    u8 pad00[4];
    s32 name;                /* 0x004: text */
    s32 count;               /* 0x008 */
    s32 joints;              /* 0x00c: Joint[count] */
    u8 pad10[0x44];
    s32 points;              /* 0x054: Point[count] */
    f32 unk58;               /* 0x058 */
    f32 rate;                /* 0x05c */
    ps2_u128 unk60;          /* 0x060 */
    u8 pad70[0x2e];
    u8 has_part;             /* 0x09e */
    char part_name[0x11];    /* 0x09f */
    ps2_u128 offset;         /* 0x0b0 */
    ps2_u128 angles;         /* 0x0c0 */
    s32 part;                /* 0x0d0 */
    u8 padd4[0xc];
    Matrix part_place;       /* 0x0e0 */
    ps2_u128 unk120;         /* 0x120 */
    u8 pad130[0x10];
    Matrix place;            /* 0x140 */
    f32 scale;               /* 0x180 */
} Body;

/* What the game remembers of one point */
typedef struct { s32 flags; f32 unk70, unk78, unk7c, unk80; } PointSettings;

/* What the game remembers of a body */
struct Settings {
    s32 count;               /* 0x00: holds the body itself until the variable has its name */
    s32 points;              /* 0x04: PointSettings[count] */
    f32 unk08;               /* 0x08 */
    f32 rate;                /* 0x0c */
    ps2_u128 unk10;          /* 0x10 */
    u8 has_part;             /* 0x20 */
    char part_name[0x1f];    /* 0x21 */
    ps2_u128 offset;         /* 0x40 */
    ps2_u128 angles;         /* 0x50 */
    ps2_u128 unk60;          /* 0x60 */
    f32 scale;               /* 0x70 */
    Settings() { count = 0; }
};

/* The part that all variables share */
struct VariableBase {
    u8 pad00[0x18];
    s32 methods;             /* 0x18 */
    u8 pad1c[8];
    VariableBase() { av1_fn_002c5a90(this); }
};

struct Variable : VariableBase {
    Settings value;          /* 0x30 */
    Variable() { methods = PS2_ADDR(av1_g_00413ea8); }
};

#define POINTS(body) ((Point *)PS2_PTR((body)->points))
#define JOINTS(body) ((const Joint *)PS2_PTR((body)->joints))
#define SAVED(settings) ((PointSettings *)PS2_PTR((settings)->points))

static __inline__ f32 lane_x(ps2_u128 v) { f32 x; PS2_MMI_W0_MOVE_NV(x, v); return x; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 y; PS2_MMI_PROT3W_W1_NV(y, v); return y; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 z; PS2_MMI_PEXTUW_Z_W2_NV(z, v); return z; }
static __inline__ void sine_cosine(f32 angle, f32 *sine, f32 *cosine) {
    PS2_VU0J_MICRO2(*sine, *cosine, 0xd0, angle);
}
static __inline__ void set_rotation_x(Matrix *r, f32 angle) {
    f32 s;
    f32 c;
    sine_cosine(angle, &s, &c);
    r->m[0][0] = 1.0f; r->m[0][1] = 0.0f; r->m[0][2] = 0.0f; r->m[0][3] = 0.0f;
    r->m[1][0] = 0.0f; r->m[1][1] = c;    r->m[1][2] = s;    r->m[1][3] = 0.0f;
    r->m[2][0] = 0.0f; r->m[2][1] = -s;   r->m[2][2] = c;    r->m[2][3] = 0.0f;
    r->m[3][0] = 0.0f; r->m[3][1] = 0.0f; r->m[3][2] = 0.0f; r->m[3][3] = 1.0f;
}
static __inline__ void set_rotation_y(Matrix *r, f32 angle) {
    f32 s;
    f32 c;
    sine_cosine(angle, &s, &c);
    r->m[0][0] = c;    r->m[0][1] = 0.0f; r->m[0][2] = -s;   r->m[0][3] = 0.0f;
    r->m[1][0] = 0.0f; r->m[1][1] = 1.0f; r->m[1][2] = 0.0f; r->m[1][3] = 0.0f;
    r->m[2][0] = s;    r->m[2][1] = 0.0f; r->m[2][2] = c;    r->m[2][3] = 0.0f;
    r->m[3][0] = 0.0f; r->m[3][1] = 0.0f; r->m[3][2] = 0.0f; r->m[3][3] = 1.0f;
}
static __inline__ void set_rotation_z(Matrix *r, f32 angle) {
    f32 s;
    f32 c;
    sine_cosine(angle, &s, &c);
    r->m[0][0] = c;    r->m[0][1] = s;    r->m[0][2] = 0.0f; r->m[0][3] = 0.0f;
    r->m[1][0] = -s;   r->m[1][1] = c;    r->m[1][2] = 0.0f; r->m[1][3] = 0.0f;
    r->m[2][0] = 0.0f; r->m[2][1] = 0.0f; r->m[2][2] = 1.0f; r->m[2][3] = 0.0f;
    r->m[3][0] = 0.0f; r->m[3][1] = 0.0f; r->m[3][2] = 0.0f; r->m[3][3] = 1.0f;
}
/* a * b */
static __inline__ void multiply(Matrix *r, const Matrix *a, const Matrix *b) {
    const ps2_u128 *p = (const ps2_u128 *)(const void *)a;
    const ps2_u128 *q = (const ps2_u128 *)(const void *)b;
    ps2_u128 *out = (ps2_u128 *)(void *)r;
    ps2_u128 a0 = p[0], a1 = p[1], a2 = p[2], a3 = p[3];
    ps2_u128 b0 = q[0], b1 = q[1], b2 = q[2], b3 = q[3];
    PS2_VU0J_MATMUL_ROW_IP_V(a0, b0, b1, b2, b3);
    PS2_VU0J_MATMUL_ROW_IP_V(a1, b0, b1, b2, b3);
    PS2_VU0J_MATMUL_ROW_IP_V(a2, b0, b1, b2, b3);
    PS2_VU0J_MATMUL_ROW_IP_V(a3, b0, b1, b2, b3);
    out[0] = a0;
    out[1] = a1;
    out[2] = a2;
    out[3] = a3;
}
/* Turns around x, then y, then z. */
static __inline__ void set_rotation(Matrix *to, ps2_u128 angles) {
    Matrix x, y, z, turn;
    set_rotation_x(&x, lane_x(angles));
    set_rotation_y(&y, lane_y(angles));
    set_rotation_z(&z, lane_z(angles));
    multiply(&turn, &x, &y);
    multiply(to, &z, &turn);
}

static __inline__ void set_position(Matrix *to, ps2_u128 position) {
    PS2_MMI_SW_W0(&to->m[3][0], position);
    to->m[3][1] = lane_y(position);
    to->m[3][2] = lane_z(position);
}

/* Takes the settings of a rope from the variable of its name, or makes that variable from the settings it has now. Then
 * finds the part of the model the rope hangs from and places it. */
void func_002E7C98(void *body) {
    Body *self = (Body *)body;
    Variable *entry = (Variable *)av1_fn_002c59d0(av1_g_0042a028, self->name, sizeof(Settings));
    s32 i;
    u8 part;

    if (entry == 0) {
        entry = PS2_NEW Variable;
        Settings *to = &entry->value;
        to->points = 0;
        to->count = PS2_ADDR(self);
        av1_fn_002c5b28(entry, self->name, av1_g_0042ac80);
        av1_fn_002c5a80(av1_g_0042a028, entry);
        to->count = self->count;
        to->points = PS2_ADDR(PS2_NEW PointSettings[self->count]);
        for (i = 0; i < self->count; i++) {
            SAVED(to)[i].flags = POINTS(self)[i].flags;
            SAVED(to)[i].unk70 = POINTS(self)[i].unk70;
            SAVED(to)[i].unk78 = POINTS(self)[i].unk78;
            SAVED(to)[i].unk7c = POINTS(self)[i].unk7c;
            SAVED(to)[i].unk80 = POINTS(self)[i].unk80;
        }
        to->unk08 = self->unk58;
        to->rate = self->rate;
        to->unk10 = self->unk60;
        to->has_part = self->has_part;
        av1_fn_0038131c(to->part_name, self->part_name);
        to->offset = self->offset;
        to->angles = self->angles;
        to->unk60 = self->unk120;
        to->scale = self->scale;
    } else {
        const Settings *from = &entry->value;
        for (i = 0; i < self->count; i++) {
            POINTS(self)[i].flags = SAVED(from)[i].flags;
            POINTS(self)[i].unk70 = SAVED(from)[i].unk70;
            POINTS(self)[i].unk78 = SAVED(from)[i].unk78;
            POINTS(self)[i].unk7c = SAVED(from)[i].unk7c;
            POINTS(self)[i].unk80 = SAVED(from)[i].unk80;
        }
        self->unk58 = from->unk08;
        self->rate = from->rate;
        self->unk60 = from->unk10;
        self->has_part = from->has_part;
        av1_fn_0038131c(self->part_name, from->part_name);
        self->offset = from->offset;
        self->angles = from->angles;
        self->unk120 = from->unk60;
        self->scale = from->scale;
    }
    if (av1_fn_002c09a8(((const ModelOwner *)PS2_PTR(JOINTS(self)->owner))->model, &part, self->part_name)) {
        self->part = av1_fn_002bfd28(((const ModelOwner *)PS2_PTR(JOINTS(self)->owner))->model, part);
        set_rotation(&self->part_place, self->angles);
        set_position(&self->part_place, self->offset);
    } else {
        self->part = 0;
        set_rotation(&self->place, self->angles);
        set_position(&self->place, self->offset);
    }
}
