#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0028e020(s32 skeleton, s32 bone);
extern void av1_fn_00298ce0(void *body, void *contact);
extern s32 av1_fn_002ae118(s32 id);
extern s32 av1_fn_002ae318(s32 actor, s32 id);
extern s32 av1_fn_002ae788(s32 actor, s32 bone, s32 id);
extern s32 av1_fn_002aee68(void);
extern u8 av1_g_00440f30[];
extern s32 av1_g_0042c820[2];
extern s32 av1_gp_0042c820; /* the kind that av1_g_0042c820[0] holds; [1] is the mask for it */

typedef struct {
    u8 pad_00[0x10];
    s32 first;           /* 0x10: Recorder */
    u8 pad_14[0x19];
    u8 enabled;          /* 0x2d */
} Pool;

#define POOL ((Pool *)(void *)av1_g_00440f30)

typedef struct {
    u8 pad_00[0x14];
    s32 flags;           /* 0x14 */
} Body;

typedef struct {
    s32 next;            /* 0x000: Recorder */
    s32 id;              /* 0x004 */
    u8 pad_008[0x8c8];
    s32 body;            /* 0x8d0: Body */
    s32 skeleton;        /* 0x8d4 */
    u8 pad_8d8[0x3b];
    u8 ignored;          /* 0x913 */
} Recorder;

typedef struct {
    u8 pad_00[0x88];
    s32 body;            /* 0x88: Body */
} Bone;

typedef struct {
    s32 actor;           /* 0x00 */
    u8 pad_04[0x10];
    s32 flags;           /* 0x14 */
} Contact;

typedef struct {
    s32 kind;            /* 0x000 */
    u8 pad_004[0x494];
    s32 hit_bone;        /* 0x498 */
} State;

typedef struct {
    u8 pad_00[0x18];
    s32 state;           /* 0x18: State */
} Controller;

typedef struct {
    u8 pad_00[0x94];
    s32 controller;      /* 0x94: Controller */
} Actor;

#define RECORDER(p) ((Recorder *)PS2_PTR(p))
#define BODY(p) ((Body *)PS2_PTR(p))
#define ACTOR(p) ((Actor *)PS2_PTR(p))
#define CONTROLLER(p) ((Controller *)PS2_PTR(p))
#define BODY_VISITED 0x10000000

/* Attaches an actor to a bone (or -1 for the whole body) of a recorder, or of all recorders if the id is 0.
 * Returns whether that worked for all of them. */
s32 func_002AE788(s32 actor, s32 bone, s32 id) {
    Recorder *r;
    s32 all;
    if (!POOL->enabled) {
        return 0;
    }
    if (id != 0) {
        s32 body;
        Contact *contact;
        State *state;
        r = RECORDER(av1_fn_002ae118(id));
        if (r == 0) {
            return 0;
        }
        if (r->ignored) {
            return 1;
        }
        if (r->body == 0) {
            return 0;
        }
        if (av1_fn_002ae318(actor, id)) {
            return 1;
        }
        body = r->body;
        if (bone != -1) {
            body = ((Bone *)PS2_PTR(av1_fn_0028e020(r->skeleton, bone)))->body;
        }
        contact = (Contact *)PS2_PTR(av1_fn_002aee68());
        contact->actor = actor;
        contact->flags = (s32)((u32)contact->flags & 0xfffffffcU);
        av1_fn_00298ce0(PS2_PTR(body), contact);
        state = (State *)PS2_PTR(CONTROLLER(ACTOR(actor)->controller)->state);
        if (state != 0 && (state->kind & av1_g_0042c820[1]) == av1_gp_0042c820) {
            state->hit_bone = bone;
        }
        return 1;
    }
    for (r = RECORDER(POOL->first); r != 0; r = RECORDER(r->next)) {
        if (r->body != 0) {
            BODY(r->body)->flags &= ~BODY_VISITED;
        }
    }
    all = 1;
    for (r = RECORDER(POOL->first); r != 0; r = RECORDER(r->next)) {
        if (r->body != 0 && !((BODY(r->body)->flags >> 28) & 1)) {
            if (!av1_fn_002ae788(actor, bone, r->id)) {
                all = 0;
            }
            BODY(r->body)->flags |= BODY_VISITED;
        }
    }
    return all;
}
