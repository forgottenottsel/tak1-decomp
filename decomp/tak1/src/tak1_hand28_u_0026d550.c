#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern f32 av1_g_0043f9bc[];
extern void av1_fn_0026d1c0(void *group, s32 parts, s32 count, s32 hidden);
extern s32 av1_fn_0026d478(void *group, void *member, void *points, void *directions, s32 count);
extern s32 av1_fn_0026d500(void *group, void *member, ps2_u128 point, ps2_u128 direction);
extern void av1_fn_0026d900(void *group, void *member);
extern void av1_fn_0026d978(void *group, void *member, s32 part);
extern void av1_fn_0026e690(void *group, void *member, s32 part, f32 time);

/* What the group keeps about one of its objects. */
typedef struct {
    s32 object;          /* 0x00: Object */
    u8 pad04[0x14];
    f32 speed_squared;   /* 0x18 */
    f32 speed_scale;     /* 0x1c */
    ps2_u128 forward;    /* 0x20 */
    ps2_u128 right;      /* 0x30 */
    f32 speed;           /* 0x40 */
    s32 surface;         /* 0x44: Surface */
    f32 height;          /* 0x48 */
    s32 pad4c[2];
    f32 reach;           /* 0x54 */
    s32 pad58;
    f32 near_squared;    /* 0x5c */
    s32 by_height;       /* 0x60 */
    s32 parts;           /* 0x64: Part *, 0x220 bytes each */
    s32 part_count;      /* 0x68 */
    u8 pooled;           /* 0x6c */
    u8 shown;            /* 0x6d */
} Member;

/* Movement state of a part. */
typedef struct {
    u8 pad00[0x30];
    ps2_u128 position;   /* 0x30 */
    u8 pad40[0xc4];
    f32 ground;          /* 0x104 */
} Body;

/* One part that is drawn around a member. */
typedef struct {
    u16 pad00;
    u16 flags;           /* 0x002: 1 hides it */
    u8 pad04[0x88];
    f32 alpha;           /* 0x08c */
    u8 pad90[0x70];
    Body body;           /* 0x100 */
    u8 pad210[0x10];
} Part;

typedef struct { f32 x, y, z; } Vec3;
typedef struct { Vec3 right, up, forward; } Mat3;

typedef struct {
    u8 pad00[0x40];
    ps2_u128 position;   /* 0x40 */
    Mat3 axes;           /* 0x50 */
    u8 pad74[0xc];
    ps2_u128 velocity;   /* 0x80 */
} Object;

/* A virtual function in a table: how far to move the object pointer, then the function. */
typedef struct {
    s16 self_offset;
    s16 unused_02;
    s32 function;
} Virtual;

typedef struct {
    u8 pad00[0x20];
    Virtual height_at;   /* 0x20: the height at a position */
} SurfaceTable;

typedef struct {
    u8 pad00[0x14];
    s32 table;           /* 0x14: SurfaceTable */
} Surface;

typedef struct {
    u8 pad000[0x2b4];
    f32 fade_scale;      /* 0x2b4 */
    f32 fade_start;      /* 0x2b8: squared distance */
    f32 fade_speed;      /* 0x2bc */
} Group;

static __inline__ ps2_u128 vec3(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

static __inline__ ps2_u128 vec_one(void) { ps2_u128 v; PS2_VU0J_ONE(v); return v; }

static __inline__ f32 dot(ps2_u128 a, ps2_u128 b) {
    ps2_u128 one = vec_one(), d, total;
    PS2_VU0J_ACC(acc);
    f32 sum;
    PS2_VU0J_V3(mul, xyzw, d, a, b);
    PS2_VU0J_ADDAY_H(acc, d);
    PS2_VU0J_MADDZ_H(total, one, acc, d);
    PS2_VU0J_QMFC2(sum, total);
    return sum;
}
static __inline__ f32 length_squared(ps2_u128 v) { return dot(v, v); }
static __inline__ f32 square_root(f32 f) { f32 r; PS2_FPU_SQRT_S(r, f); return r; }
static __inline__ f32 smaller(f32 a, f32 b) { f32 r; PS2_FPU_MIN_S(r, a, b); return r; }
static __inline__ f32 larger(f32 a, f32 b) { f32 r; PS2_FPU_MAX_S(r, a, b); return r; }

static __inline__ ps2_u128 matrix_forward(const Mat3 *matrix) { return vec3(matrix->forward.x, matrix->forward.y, matrix->forward.z); }
static __inline__ ps2_u128 matrix_right(const Mat3 *matrix) { return vec3(matrix->right.x, matrix->right.y, matrix->right.z); }

static __inline__ f32 surface_height(const Surface *surface, ps2_u128 position) {
    const Virtual *height_at = &((const SurfaceTable *)PS2_PTR(surface->table))->height_at;
    return PS2_CALLFN(f32, (s32, ps2_u128), height_at->function)(PS2_ADDR(surface) + height_at->self_offset, position);
}

static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) { ps2_u128 d; PS2_VU0J_V3(sub, xyzw, d, a, b); return d; }
static __inline__ f32 clamp_unit(f32 f) { return smaller(larger(f, 0.0f), 1.0f); }

/* Refreshes a member's speed, directions and ground height. */
static __inline__ void member_refresh(Member *member) {
    const Object *object = (const Object *)PS2_PTR(member->object);
    f32 speed;
    member->speed_squared = length_squared(object->velocity);
    speed = smaller(square_root(member->speed_squared * member->speed_scale), 1.0f);
    member->forward = matrix_forward(&object->axes);
    member->right = matrix_right(&object->axes);
    member->speed = speed;
    if (member->surface != 0) member->height = larger(surface_height((const Surface *)PS2_PTR(member->surface), object->position), 0.0f);
}

/* Is the body's ground close enough below the member? */
static __inline__ s32 near_ground(const Member *member, const Body *body) {
    return member->height - body->ground < member->reach * 0.4f;
}

/* In front of the viewer, or close by. */
static __inline__ ps2_bool8 in_view(ps2_u128 offset, ps2_u128 direction, f32 near_squared) {
    if (dot(offset, direction) > 0.0f) return 1;
    return dot(offset, offset) < near_squared;
}

#define PARTS(member) ((Part *)PS2_PTR((member)->parts))

static __inline__ ps2_u128 body_offset(const Body *body, ps2_u128 from) { return vec_sub(body->position, from); }

static __inline__ const Body *part_body(const Part *part) { return &part->body; }

/* Updates a member as seen from the nearest of the given points: shows or hides its parts and fades them with distance. */
void func_0026D550(Group *self, Member *member, ps2_u128 *points, ps2_u128 *directions, s32 count) {
    s32 nearest;
    s32 shown;
    member_refresh(member);
    nearest = av1_fn_0026d478(self, member, points, directions, count);
    shown = av1_fn_0026d500(self, member, points[nearest], directions[nearest]);
    if (shown != member->shown) {
        if (!shown) av1_fn_0026d1c0(self, member->parts, member->part_count, 0);
        else if (member->pooled) av1_fn_0026d900(self, member);
        member->shown = shown;
    }
    if (shown) {
        f32 time = av1_g_0043f9bc[0];
        s32 i;
        for (i = 0; i < member->part_count; i++) {
            ps2_u128 offset;
            s32 visible;
            av1_fn_0026e690(self, member, PS2_ADDR(&PARTS(member)[i]), time);
            if (member->by_height) {
                const Body *body = part_body(&PARTS(member)[i]);
                offset = body_offset(body, points[nearest]);
                visible = near_ground(member, body);
            } else {
                offset = body_offset(part_body(&PARTS(member)[i]), points[nearest]);
                visible = in_view(offset, directions[nearest], member->near_squared);
            }
            if (visible) {
                PARTS(member)[i].alpha = clamp_unit(1.0f - (dot(offset, offset) - self->fade_start) * self->fade_scale);
            } else if (PARTS(member)[i].alpha > 0.1f) {
                PARTS(member)[i].alpha = clamp_unit(PARTS(member)[i].alpha - time * self->fade_speed);
            } else if (member->pooled) {
                av1_fn_0026d978(self, member, PS2_ADDR(&PARTS(member)[i]));
            } else {
                PARTS(member)[i].flags |= 1;
            }
        }
    }
}
