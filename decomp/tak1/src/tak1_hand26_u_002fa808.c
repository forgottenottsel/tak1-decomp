#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002fc0d0(void *mover, void *other, ps2_u128 point, ps2_u128 normal);
extern s32 av1_fn_00366510(void *contact, ps2_u128 *point, ps2_u128 *normal);
extern void av1_fn_00366fc8(void *contact, ps2_u128 point, ps2_u128 normal, f32 *first_depth, f32 *second_depth);
extern s32 av1_g_0042ac60[];
extern s32 av1_g_0042ad48[];
extern s32 av1_g_0042ad4c[];
extern s32 av1_g_0042ad64[];
extern s32 av1_g_0042c770[];
extern s32 av1_g_0042c774[];
extern s32 av1_g_0042c800[];
extern s32 av1_g_0042c804[];
extern s32 av1_gp_0042ad60;

#define LAST_COUNT 0x7ffffffe
#define HISTORY_SIZE 64

/* A number on its way into a VU0 register, which takes its bits. */
typedef union {
    f32 value;
    s32 bits;
} Number;

typedef union {
    ps2_u128 q;
    f32 f[4];
} Vector;

typedef struct {
    s16 this_offset;
    s16 unk2;
    s32 call;
} Method;

typedef struct {
    u8 unk0[0xe8];
    Method touch;
    u8 unkf0[0x80];
    Method push;
    Method stop;
} BodyMethods;

typedef struct {
    s32 kind;
    u8 unk4[0x2c];
    s32 vtable;
    u8 unk34[0x84];
    s32 mover_ref;
    u8 unkbc[0x134];
    u8 mover[1];
} Body;

typedef struct {
    u8 unk0[0x68];
    Method current;
    Method apply;
} SurfaceMethods;

/* What the body moves over: a history of materials, newest at `latest`. */
typedef struct {
    s32 vtable;
    s32 usual_material;
    s32 latest;
    s32 unkc;
    s32 count;
    s32 total;
    u8 has_wrapped;
    u8 unk19[3];
    s32 materials[HISTORY_SIZE];
} Surface;

typedef struct {
    u8 unk0[6];
    u8 material;
} Triangle;

typedef struct {
    u8 unk0[0x24];
    s32 count;
    s32 unk28;
    s32 triangles;
} Mesh;

typedef struct {
    u8 unk0[0x5a];
    u8 material;
} Terrain;

enum { SHAPE_MESH = 2, SHAPE_TERRAIN = 3 };

typedef struct {
    u8 unk0[0x20];
    s32 kind;
    u8 unk24[0x10];
    s32 terrain;
    u8 unk38[0x14];
    s32 mesh;
} Shape;

typedef struct {
    u8 unk0[0x28];
    s32 shape;
} Collider;

typedef struct {
    u8 unk0[0x24];
    s32 second;
    s32 collider;
} Contact;

static __inline__ const BodyMethods *methods(const Body *body) { return (const BodyMethods *)PS2_PTR(body->vtable); }

static __inline__ u8 body_is(const Body *body, s32 mask, s32 kind) { return (body->kind & mask) == kind; }

static __inline__ s32 body_touch(Body *body, Body *by) {
    return PS2_CALLFN(s32, (s32, s32), methods(body)->touch.call)(PS2_ADDR(body) + methods(body)->touch.this_offset, PS2_ADDR(by));
}

static __inline__ void body_push(Body *body, ps2_u128 by) {
    PS2_CALLFN(s32, (s32, ps2_u128), methods(body)->push.call)(PS2_ADDR(body) + methods(body)->push.this_offset, by);
}

static __inline__ void body_stop(Body *body) {
    PS2_CALLFN(void, (s32), methods(body)->stop.call)(PS2_ADDR(body) + methods(body)->stop.this_offset);
}

static __inline__ s32 surface_current(Surface *surface) {
    const SurfaceMethods *m = (const SurfaceMethods *)PS2_PTR(surface->vtable);
    return PS2_CALLFN(s32, (s32), m->current.call)(PS2_ADDR(surface) + m->current.this_offset);
}

static __inline__ void surface_apply(Surface *surface) {
    const Method *apply = &((const SurfaceMethods *)PS2_PTR(surface->vtable))->apply;
    s32 target = PS2_ADDR(surface) + apply->this_offset;
    PS2_CALLFN(void, (s32, s32), apply->call)(target, surface_current(surface));
}

/* Remembers the material just touched; a negative one stands for the surface's usual material. */
static __inline__ void surface_touch(Surface *surface, s32 material) {
    if (surface->count <= LAST_COUNT) {
        surface->count++;
    } else {
        surface->count = 0;
        surface->has_wrapped = 0;
    }
    if (surface->total <= LAST_COUNT) {
        surface->total++;
    } else {
        surface->total = 0;
        surface->has_wrapped = 1;
    }
    surface->latest = surface->count;
    if (material >= 0) surface->materials[surface->latest & (HISTORY_SIZE - 1)] = material;
    else surface->materials[surface->latest & (HISTORY_SIZE - 1)] = surface->usual_material;
    surface_apply(surface);
}

static __inline__ Surface *the_ground(void) { return (Surface *)PS2_PTR(av1_g_0042ac60[0]); }

static __inline__ const Triangle *mesh_triangle(const Mesh *mesh, s32 i) {
    if (!mesh || i >= mesh->count) return NULL;
    return (const Triangle *)PS2_PTR(((const s32 *)PS2_PTR(mesh->triangles))[i]);
}

static __inline__ ps2_u128 vec_scale(ps2_u128 v, f32 by) {
    ps2_u128 factor;
    ps2_u128 out;
    Number number;
    number.value = by;
    PS2_VU0J_QMTC2(factor, number.bits);
    PS2_VU0J_VBC(mul, x, xyzw, out, v, factor);
    return out;
}

/* A solid body touches something: moves it out, stops it and makes it bounce off what it hit. */
s32 func_002FA808(Body *self, Body *other, Contact *contact) {
    Vector point;
    Vector normal;
    f32 depth;
    f32 other_depth;
    Surface *hit;

    if (body_is(other, av1_g_0042c804[0], av1_g_0042c800[0])) {
        s32 answer = body_touch(other, self);
        if (answer & av1_g_0042ad48[0]) return av1_gp_0042ad60;
        if (!(answer & av1_g_0042ad4c[0])) return av1_gp_0042ad60;
        hit = (Surface *)PS2_PTR(other->mover_ref);
    } else {
        const Shape *shape = (const Shape *)PS2_PTR(((const Collider *)PS2_PTR(contact->collider))->shape);
        Surface *ground = the_ground();
        hit = the_ground();
        if (shape->kind == SHAPE_MESH) {
            const Triangle *triangle = mesh_triangle((const Mesh *)PS2_PTR(shape->mesh), 0);
            if (triangle) surface_touch(ground, triangle->material);
        } else if (shape->kind == SHAPE_TERRAIN) {
            if (body_is(other, av1_g_0042c774[0], av1_g_0042c770[0])) {
                surface_touch(ground, ((const Terrain *)PS2_PTR(shape->terrain))->material);
            }
        }
    }
    if (!av1_fn_00366510(contact, &point.q, &normal.q)) return av1_gp_0042ad60;
    av1_fn_00366fc8(contact, point.q, normal.q, &depth, &other_depth);
    depth += other_depth;
    if (PS2_ADDR(self) == contact->second) PS2_VU0J_V3_VF0(sub, xyzw, normal.q, normal.q);
    body_push(self, vec_scale(normal.q, depth));
    body_stop(self);
    av1_fn_002fc0d0(self->mover, hit, point.q, normal.q);
    return av1_g_0042ad64[0];
}
