#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { ps2_u128 row[4]; } Matrix;
typedef struct { f32 m[4][4]; } Floats;

/* One joint of a skeleton, with its place inside the model. */
typedef struct {
    Matrix transform;
    u8 pad40[0x9e];
    u8 index;           /* 0xde */
} Joint;

typedef struct { u8 pad00[0x10]; Matrix transform; } Node;
typedef struct { u8 pad00[0xa4]; s32 node; } Actor;

typedef struct {
    s32 id;
    s32 pad04;
    s32 owner;          /* 0x08 */
    f32 amount;         /* 0x0c */
    ps2_u128 position;  /* 0x10 */
    ps2_u128 local;     /* 0x20 */
    ps2_u128 colour;    /* 0x30 */
    s32 joint;          /* 0x40 */
    s16 kind;           /* 0x44 */
    s16 pad46;
    s32 instance;       /* 0x48 */
} Attachment;

enum { EFFECT = 2, SOUND = 4 };

extern void *av1_fn_0029b5c0(void);
extern void av1_fn_0029cf48(void *attachment);
extern ps2_u128 av1_fn_002dd218(void *actor, s32 joint);
extern s32 av1_fn_00332ea8(const void *matrix, void *inverse);
extern s32 av1_fn_0029e6d8(const void *position, f32 size, f32 amount, s32, s32, s32);

static __inline__ void multiply(Matrix *out, const Matrix *a, const Matrix *b) {
    ps2_u128 x = a->row[0], y = a->row[1], z = a->row[2], w = a->row[3];
    ps2_u128 bx = b->row[0], by = b->row[1], bz = b->row[2], bw = b->row[3];
    PS2_VU0J_MATMUL_ROW_IP_V(x, bx, by, bz, bw);
    PS2_VU0J_MATMUL_ROW_IP_V(y, bx, by, bz, bw);
    PS2_VU0J_MATMUL_ROW_IP_V(z, bx, by, bz, bw);
    PS2_VU0J_MATMUL_ROW_IP_V(w, bx, by, bz, bw);
    out->row[0] = x;
    out->row[1] = y;
    out->row[2] = z;
    out->row[3] = w;
}
static __inline__ void set_floats(Floats *to,
        f32 xx, f32 xy, f32 xz, f32 xw, f32 yx, f32 yy, f32 yz, f32 yw,
        f32 zx, f32 zy, f32 zz, f32 zw, f32 wx, f32 wy, f32 wz, f32 ww) {
    to->m[0][0] = xx; to->m[0][1] = xy; to->m[0][2] = xz; to->m[0][3] = xw;
    to->m[1][0] = yx; to->m[1][1] = yy; to->m[1][2] = yz; to->m[1][3] = yw;
    to->m[2][0] = zx; to->m[2][1] = zy; to->m[2][2] = zz; to->m[2][3] = zw;
    to->m[3][0] = wx; to->m[3][1] = wy; to->m[3][2] = wz; to->m[3][3] = ww;
}
static __inline__ void invert(Matrix *self) {
    Floats f;
    if (av1_fn_00332ea8(self, &f)) {
        set_floats((Floats *)(void *)self,
                   f.m[0][0], f.m[0][1], f.m[0][2], f.m[0][3], f.m[1][0], f.m[1][1], f.m[1][2], f.m[1][3],
                   f.m[2][0], f.m[2][1], f.m[2][2], f.m[2][3], f.m[3][0], f.m[3][1], f.m[3][2], f.m[3][3]);
    }
}
static __inline__ ps2_u128 transform(const Matrix *m, ps2_u128 p) {
    ps2_u128 r;
    PS2_VU0J_MATMUL_POINT(r, p, m->row[0], m->row[1], m->row[2], m->row[3]);
    return r;
}
/* Attaches to a joint, remembering where the joint is and the same point in the joint's own space. */
static __inline__ void follow(Attachment *self, Actor *actor, Joint *joint) {
    Matrix to_joint;
    self->position = av1_fn_002dd218(actor, joint->index);
    self->joint = PS2_ADDR(joint);
    multiply(&to_joint, &joint->transform, &((const Node *)PS2_PTR(actor->node))->transform);
    invert(&to_joint);
    self->local = transform(&to_joint, self->position);
}

/* Starts a sound on a joint of the actor. Returns the attachment's id, or 0. */
s32 func_0029C7E8(Actor *actor, Joint *joint, f32 size, f32 amount) {
    Attachment *self = (Attachment *)av1_fn_0029b5c0();

    if (self) {
        follow(self, actor, joint);
        self->instance = av1_fn_0029e6d8(&self->position, size, amount, 0, 0, 0);
        if (self->instance) {
            self->owner = PS2_ADDR(actor);
            self->kind = SOUND;
            self->amount = amount;
            return self->id;
        }
        av1_fn_0029cf48(self);
    }
    return 0;
}
