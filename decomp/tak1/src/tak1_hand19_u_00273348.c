#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    f32 x, y, z;
} Point;

typedef struct {
    ps2_u128 row[4];
} Matrix;

typedef struct {
    u8 kind;
    u8 flags;
    u16 options;
    u8 pad04[0xc];
    Matrix matrix;
    u8 pad50[0x60];
} Node;

typedef struct {
    s32 vtable;
    Point center;
    f32 radius;
    Point box_min;
    Point box_max;
    char name[20];
    s32 node;  /* Node, on its own 16-byte aligned block */
    s32 extra; /* 64 bytes that belong to the node */
    s32 material;
    s32 texture;
    u8 pad50[0x18];
    s32 field_68;
    s32 field_6c;
    u8 pad70[8];
    u8 field_78;
    u8 field_79;
} TireTrack;

typedef struct {
    s32 kind;
    s32 rest[7];
} MaterialSetup;

extern u8 av1_g_00410090[];      /* the tire track's method table */
extern u8 av1_g_004103d8[];      /* the method table of its base class */
extern const char av1_g_004290b0[]; /* "TireTrack" */
extern s32 av1_fn_0021ca78(s32 size, s32 alignment, s32 heap);
extern void av1_fn_00258208(void *texture, s32 mode);
extern void av1_fn_00258298(void *texture);
extern void av1_fn_002583b8(void *texture, void *material);
extern void av1_fn_0025d278(void *material);
extern void av1_fn_0025d2d8(void *material, s32 size, s32 count, void *setup);
extern void av1_fn_00283ca8(s32 node);
extern s32 av1_fn_00285460(void *self, s32 node, s32 extra, s32 clear);
extern s32 av1_fn_002ae3e8(s32 node, s32 a1, s32 a2);
extern void *av1_fn_00380e38(void *dst, s32 value, u32 size);
extern char *av1_fn_0038131c(char *dst, const char *src);

#define NODE(self) ((Node *)PS2_PTR((self)->node))

static __inline__ void matrix_identity(Matrix *m) {
    ps2_u128 x, y, z;
    PS2_VU0J_V2_VF0(mr32, xyzw, z);
    PS2_VU0J_V2(mr32, xyzw, y, z);
    PS2_VU0J_V2(mr32, xyzw, x, y);
    PS2_VU0J_SQC2(y, 0x10, m);
    PS2_VU0J_SQC2(z, 0x20, m);
    PS2_VU0J_SQC2_VF0(0x30, m);
    m->row[0] = x;
}

static __inline__ void set_point(Point *p, f32 x, f32 y, f32 z) {
    p->x = x;
    p->y = y;
    p->z = z;
}
/* The box corners: the centre moved by the radius along each axis. */
static __inline__ void lower_corner(Point *corner, const Point *center, f32 radius) {
    set_point(corner, center->x - radius, center->y - radius, center->z - radius);
}
static __inline__ void upper_corner(Point *corner, const Point *center, f32 radius) {
    set_point(corner, center->x + radius, center->y + radius, center->z + radius);
}
/* Sets the bounding sphere and the box around it. */
static __inline__ void set_sphere(TireTrack *self, f32 x, f32 y, f32 z, f32 radius) {
    Point corner;
    set_point(&self->center, x, y, z);
    self->radius = radius;
    lower_corner(&corner, &self->center, self->radius);
    self->box_min = corner;
    upper_corner(&corner, &self->center, self->radius);
    self->box_max = corner;
}

static __inline__ TireTrack *init_base(TireTrack *self, const char *name) {
    self->vtable = PS2_ADDR(av1_g_004103d8);
    self->node = av1_fn_0021ca78(sizeof(Node), 16, 0);
    self->extra = av1_fn_0021ca78(64, 16, 0);
    av1_fn_0038131c(self->name, name);
    set_sphere(self, 0.0f, 0.0f, 0.0f, 100000.0f);
    av1_fn_00285460(self, self->node, self->extra, 1);
    NODE(self)->options |= 0x1408;
    NODE(self)->flags |= 1;
    matrix_identity(&NODE(self)->matrix);
    av1_fn_00283ca8(self->node);
    av1_fn_002ae3e8(self->node, 0, 0);
    return self;
}

static __inline__ void allocate_material(void *material, s32 size, s32 count) {
    MaterialSetup setup;
    av1_fn_00380e38(&setup, 0, sizeof(setup));
    setup.kind = 2;
    av1_fn_0025d2d8(material, size, count, &setup);
}

/* Sets up a tire track: a node that is never culled, with its own material and texture. */
TireTrack *func_00273348(TireTrack *self) {
    init_base(self, av1_g_004290b0);
    self->vtable = PS2_ADDR(av1_g_00410090);
    av1_fn_0025d278(&self->material);
    av1_fn_00258298(&self->texture);
    self->field_78 = 0;
    self->field_79 = 0;
    self->field_68 = 0;
    allocate_material(&self->material, 32, 1);
    av1_fn_00258208(&self->texture, 0);
    av1_fn_002583b8(&self->texture, &self->material);
    self->field_6c = -1;
    return self;
}
