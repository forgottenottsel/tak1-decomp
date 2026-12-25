#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 this_offset; s16 pad; s32 function; } Method;
typedef struct { ps2_u128 rows[4]; } Matrix;
typedef struct { u8 pad00[0x40]; Matrix local; } Node;

/* A control mode of the actor (walking, swimming, ...); the first word is unused here. */
typedef struct { s32 unused; s32 methods; } Mode;

typedef struct {
    u8 pad0000[0x30];
    s32 methods;         /* 0x0030 */
    u8 pad0034[0x70];
    s32 model;           /* 0x00a4 */
    u8 pad00a8[0x284];
    s32 mode_index;      /* 0x032c */
    u8 pad0330[0xc0];
    s32 flags[14];       /* 0x03f0 */
    s32 mode;            /* 0x0428 */
    s32 modes[10];       /* 0x042c */
    u8 pad0454[0x3d28];
    s32 player;          /* 0x417c */
    u8 pad4180[0x4c];
    s32 left_trail;      /* 0x41cc */
    s32 right_trail;     /* 0x41d0 */
} Actor;

typedef struct { u8 data[0x2a0]; } Player;
typedef struct { u8 pad0000[0x2ed0]; Player players[2]; } Game;
typedef struct { u8 pad[0xc]; s32 hierarchy; } Model;

extern const char av1_g_00424170[]; /* "Tak" */
extern s32 av1_fn_00136bf0(void);
extern void av1_fn_001ae080(void *player);
extern void av1_fn_0029d018(s32 trail, s32 on);
extern void av1_fn_002bf828(s32 node);
extern s32 av1_fn_002c0900(s32 hierarchy, void *node, const char *name);
extern void av1_fn_002ddea8(void *self);

#define METHOD(object, offset) ((const Method *)PS2_PTR(((const Mode *)PS2_PTR(object))->methods + (offset)))
#define CALL(type, object, offset) \
    PS2_CALLFN(type, (s32), METHOD(object, offset)->function)((object) + METHOD(object, offset)->this_offset)
#define CALL_AT(type, object, offset, position, angle) \
    PS2_CALLFN(type, (s32, ps2_u128, f32), METHOD(object, offset)->function)((object) + METHOD(object, offset)->this_offset, position, angle)

/* Each row of the identity is the one below it rotated by a lane, from vf0 = (0, 0, 0, 1). */
static __inline__ void set_identity(Matrix *m) {
    ps2_u128 x, y, z;
    PS2_VU0J_V2_VF0(mr32, xyzw, z);
    PS2_VU0J_V2(mr32, xyzw, y, z);
    PS2_VU0J_V2(mr32, xyzw, x, y);
    PS2_VU0J_SQC2(y, 0x10, m);
    PS2_VU0J_SQC2(z, 0x20, m);
    PS2_VU0J_SQC2_VF0(0x30, m);
    m->rows[0] = x;
}

/* Puts the actor back at a position: clears its flags and trails and starts the first control mode that accepts the place. */
void func_001BAD48(Actor *self, ps2_u128 position, f32 angle) {
    s32 node;
    s32 flag;
    s32 i;

    for (flag = 0; flag < 14; flag++) {
        if (self->flags[flag] != 0) *(u8 *)PS2_PTR(self->flags[flag]) = 0;
    }
    if ((u8)av1_fn_002c0900(((Model *)PS2_PTR(self->model))->hierarchy, &node, av1_g_00424170)) {
        set_identity(&((Node *)PS2_PTR(node))->local);
        av1_fn_002bf828(node);
    }
    if (self->left_trail != 0) av1_fn_0029d018(self->left_trail, 0);
    if (self->right_trail != 0) av1_fn_0029d018(self->right_trail, 0);
    for (i = 0; i < 10; i++) {
        if (!CALL_AT(s32, self->modes[i], 0x18, position, angle)) continue;
        if (i != self->mode_index) {
            if (self->mode_index < 10) CALL(void, self->modes[self->mode_index], 0x48);
            self->mode_index = i;
            CALL_AT(void, self->modes[i], 0x20, position, angle);
            self->mode = CALL(s32, self->modes[self->mode_index], 0x40);
        } else {
            CALL_AT(void, self->modes[i], 0x20, position, angle);
            self->mode = CALL(s32, self->modes[i], 0x50);
        }
        break;
    }
    PS2_CALLFN(void, (s32), ((const Method *)PS2_PTR(self->methods + 0x90))->function)(PS2_ADDR(self) + ((const Method *)PS2_PTR(self->methods + 0x90))->this_offset);
    PS2_CALLFN(void, (s32), ((const Method *)PS2_PTR(self->methods + 0xa8))->function)(PS2_ADDR(self) + ((const Method *)PS2_PTR(self->methods + 0xa8))->this_offset);
    av1_fn_001ae080(&((Game *)PS2_PTR(av1_fn_00136bf0()))->players[self->player]);
    av1_fn_002ddea8(self);
}
