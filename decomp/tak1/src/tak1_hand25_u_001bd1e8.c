#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 this_offset; s16 pad; s32 function; } Method;
typedef struct { s32 unused; s32 methods; } Mode;
typedef struct { f32 m[9]; } Matrix3;

typedef struct {
    u8 pad0000[0x40];
    ps2_u128 position;     /* 0x040 */
    Matrix3 rotation;      /* 0x050 */
    u8 pad0074[0x2cc];
    ps2_u128 local_center; /* 0x340 */
    ps2_u128 world_center; /* 0x350 */
    ps2_u128 world_head;   /* 0x360 */
    ps2_u128 local_head;   /* 0x370 */
    u8 pad0380[0xa8];
    s32 mode;              /* 0x428 */
} Actor;

typedef struct { u8 pad[0x24]; s32 first; } Contact;

extern s32 av1_g_0042ad6c; /* answer: collide */
extern s32 av1_g_0042ad70; /* answer: pushed out */
extern s32 av1_gp_0042ad60;  /* answer: nothing */
extern s32 av1_fn_001bda80(void *self, s32 other, s32 *contact, s32 a3, f32 *depth);
extern s32 av1_fn_00366510(s32 contact, ps2_u128 *point, ps2_u128 *normal);
extern void av1_fn_00366fc8(s32 contact, ps2_u128 point, ps2_u128 normal, f32 *before, f32 *after);

static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 q;
    PS2_MMI_PEXTLW_NV(q, z, x);
    PS2_MMI_PEXTLW_NV(q, y, q);
    return q;
}
static __inline__ ps2_u128 rotate(const Matrix3 *r, ps2_u128 v) {
    f32 x, y, z;
    PS2_MMI_W0_F(x, v);
    PS2_MMI_PROT3W_W1_NV(y, v);
    PS2_MMI_PEXTUW_Z_W2_NV(z, v);
    return vector(x * r->m[0] + y * r->m[3] + z * r->m[6],
                  x * r->m[1] + y * r->m[4] + z * r->m[7],
                  x * r->m[2] + y * r->m[5] + z * r->m[8]);
}
static __inline__ ps2_u128 vec_add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 vec_negate(ps2_u128 v) { ps2_u128 r; PS2_VU0J_V3_VF0(sub, xyzw, r, v); return r; }
static __inline__ ps2_u128 vec_scale(ps2_u128 v, f32 factor) {
    ps2_u128 k;
    PS2_VU0J_QMTC2(k, factor);
    PS2_VU0J_VBC(mul, x, xyzw, v, v, k);
    return v;
}

/* Collision of the actor with another object: asks the control mode what to do; if they touch, moves the actor out along the
 * contact normal, just past the surface, and refreshes its centre and head positions. */
s32 func_001BD1E8(Actor *self, s32 other, s32 contact, s32 a3) {
    f32 depth;
    ps2_u128 point, normal;
    f32 before, after;
    f32 distance;
    s32 mode = self->mode;
    const Method *m = (const Method *)PS2_PTR(((const Mode *)PS2_PTR(mode))->methods + 0x88);
    s32 answer = PS2_CALLFN(s32, (s32, s32, s32, s32), m->function)(mode + m->this_offset, other, contact, a3);

    if (!(answer & av1_g_0042ad6c)) return answer;
    if (!av1_fn_001bda80(self, other, &contact, a3, &depth) || !av1_fn_00366510(contact, &point, &normal)) return av1_gp_0042ad60;
    av1_fn_00366fc8(contact, point, normal, &before, &after);
    distance = 0.001f;
    if (PS2_ADDR(self) == ((Contact *)PS2_PTR(contact))->first) {
        normal = vec_negate(normal);
        if (depth >= 0.0f) distance = ((1.0f - depth) * after) + distance;
        else distance = (after - depth * before) + distance;
    } else {
        if (depth >= 0.0f) distance = ((1.0f - depth) * before) + distance;
        else distance = (before - depth * after) + distance;
    }
    self->position = vec_add(self->position, vec_scale(normal, distance));
    self->world_center = vec_add(rotate(&self->rotation, self->local_center), self->position);
    self->world_head = vec_add(rotate(&self->rotation, self->local_head), self->position);
    return av1_g_0042ad70;
}
