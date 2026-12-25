#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_002dfc00(void *);
extern void av1_fn_002dffe0(void *);

typedef struct {
    u8 pad_00[0xdc];
    u8 ready;           /* 0xdc */
} Node;

typedef struct {
    s32 node;
    u8 pad_04[0x2c];
    ps2_u128 position;  /* 0x30 */
} Joint;

typedef struct {
    u8 pad_00[0x20];
    ps2_u128 position;  /* 0x20 */
    ps2_u128 velocity;  /* 0x30 */
    ps2_u128 older;     /* 0x40: the two positions before this one */
    ps2_u128 previous;  /* 0x50 */
    u8 pad_60[0x30];
} Body;

typedef struct {
    u8 pad_00[8];
    s32 count;          /* 0x08 */
    s32 joints;         /* 0x0c: Joint[count] */
    u8 pad_10[0x44];
    s32 bodies;         /* 0x54: Body[count] */
    u8 pad_58[0x40];
    f32 time;           /* 0x98 */
    u8 moving;          /* 0x9c */
} Rig;

#define JOINTS(self) ((const Joint *)PS2_PTR((self)->joints))
#define BODIES(self) ((Body *)PS2_PTR((self)->bodies))

/* A yes/no answer handed back as a one-byte object, as in 0x2dfba8. */
typedef struct {
    u8 set;
} Flag;

static __inline__ Flag rig_is_ready(const Rig *self) {
    Flag f;
    const Node *root = (const Node *)PS2_PTR(JOINTS(self)[0].node);
    f.set = 0;
    if (root != 0) {
        f.set = root->ready != 0;
    }
    return f;
}

static __inline__ ps2_u128 vec_zero(void) {
    ps2_u128 v;
    PS2_MMI_ZERO_NV(v);
    return v;
}

static __inline__ void body_push(Body *b, ps2_u128 v) {
    b->velocity = v;
}

/* Puts every body of a rig where its joint is now, at rest. */
void func_002E8480(Rig *self) {
    s32 i;

    if (rig_is_ready(self).set) {
        av1_fn_002dfc00(self);
        BODIES(self)[0].position = JOINTS(self)[0].position;
        body_push(&BODIES(self)[0], vec_zero());
        for (i = 1; i < self->count; i++) {
            BODIES(self)[i].position = JOINTS(self)[i].position;
            body_push(&BODIES(self)[i], vec_zero());
            BODIES(self)[i].previous = BODIES(self)[i].position;
            BODIES(self)[i].older = BODIES(self)[i].previous;
        }
        self->time = 0.0f;
        self->moving = 0;
        av1_fn_002dffe0(self);
    }
}
