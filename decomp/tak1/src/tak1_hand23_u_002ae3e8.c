#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern const f32 av1_g_00429cf8[]; /* marks a value that is not known yet */
extern s32 av1_fn_00289768(const void *a, const void *b, void *overlap);
extern s32 av1_fn_00385298(const char *a, const char *b);   /* strcmp */
extern s32 av1_fn_0028e020(s32 skeleton, s32 bone);
extern void av1_fn_00298ce0(void *body, void *contact);
extern s32 av1_fn_002ae118(s32 id);
extern s32 av1_fn_002ae318(s32 actor, s32 id);
extern s32 av1_fn_002ae3e8(s32 actor, s32 id, const char *name);
extern s32 av1_fn_002aee68(void);
extern u8 av1_g_00440f30[];
extern s32 av1_gp_0042c820[2]; /* a kind and the mask for it */

typedef struct {
    u8 pad_00[0x10];
    s32 first;           /* 0x10: Recorder */
    u8 pad_14[0x19];
    u8 enabled;          /* 0x2d */
    u8 per_bone;         /* 0x2e: attach to single bones */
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
    s32 bone_count;      /* 0x8d8 */
    u8 pad_8dc[0x37];
    u8 ignored;          /* 0x913 */
} Recorder;

typedef struct {
    f32 x, y, z;
} Vec3;

typedef struct {
    Vec3 low;
    Vec3 high;
} Box;

typedef struct {
    Box box;             /* 0x00 */
    char name[0x70];     /* 0x18 */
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
    u8 pad_00[0x60];
    Box box;             /* 0x60 */
    u8 pad_78[0x1c];
    s32 controller;      /* 0x94: Controller */
} Actor;

#define RECORDER(p) ((Recorder *)PS2_PTR(p))
#define BODY(p) ((Body *)PS2_PTR(p))
#define ACTOR(p) ((Actor *)PS2_PTR(p))
#define CONTROLLER(p) ((Controller *)PS2_PTR(p))
#define BODY_VISITED 0x10000000

/* Loads a vector that is not quad aligned. */
static __inline__ ps2_u128 vec3_load(const Vec3 *v) {
    ps2_u128 q;
    PS2_MMI_LOAD_UNALIGNED_SEP(q, v);
    return q;
}

static __inline__ void vec3_set(Vec3 *v, f32 x, f32 y, f32 z) {
    v->x = x;
    v->y = y;
    v->z = z;
}

static __inline__ void vec3_sub(Vec3 *out, const Vec3 *a, const Vec3 *b) {
    vec3_set(out, a->x - b->x, a->y - b->y, a->z - b->z);
}

/* Volume of a box of the given size. */
static __inline__ f32 volume_of(const Vec3 *size) {
    ps2_u128 v = vec3_load(size);
    ps2_u128 product;
    f32 volume;
    PS2_VU0J_VBC(mul, y, x, product, v, v);
    PS2_VU0J_VBC(mul, z, x, product, product, v);
    PS2_VU0J_QMFC2(volume, product);
    return volume;
}

/* Whether a bone that shares more with the actor, or as much but is smaller, beats the best one so far. */
static __inline__ s32 is_better(f32 shared, f32 most, f32 volume, f32 smallest) {
    return shared > most || (shared == most && volume < smallest);
}

/* Attaches an actor to the bone of the given name of a recorder, or without a name to the bone that it overlaps
 * most, or of all recorders if the id is 0. The whole body is the last resort.
 * Returns whether that worked for all of them. */
s32 func_002AE3E8(s32 actor, s32 id, const char *name) {
    if (!POOL->enabled) {
        return 0;
    }
    if (id != 0) {
        Recorder *r;
        s32 body;
        s32 bone;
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
        bone = -1;
        if (r->skeleton != 0 && POOL->per_bone) {
            s32 bone_body = 0;
            s32 i;
            if (name != 0) {
                for (i = 0; i < r->bone_count; i++) {
                    const Bone *b = (const Bone *)PS2_PTR(av1_fn_0028e020(r->skeleton, i));
                    if (av1_fn_00385298(name, b->name) == 0) {
                        bone_body = b->body;
                        bone = i;
                        break;
                    }
                }
            } else {
                f32 most = 0.1f;
                f32 smallest = av1_g_00429cf8[0];
                for (i = 0; i < r->bone_count; i++) {
                    const Bone *b = (const Bone *)PS2_PTR(av1_fn_0028e020(r->skeleton, i));
                    Box overlap;
                    if (av1_fn_00289768(&b->box, &ACTOR(actor)->box, &overlap)) {
                        Vec3 size;
                        f32 shared;
                        vec3_sub(&size, &overlap.high, &overlap.low);
                        shared = volume_of(&size);
                        if (shared >= most) {
                            f32 volume;
                            vec3_sub(&size, &b->box.high, &b->box.low);
                            volume = volume_of(&size);
                            if (is_better(shared, most, volume, smallest)) {
                                bone_body = b->body;
                                most = shared;
                                smallest = volume;
                                bone = i;
                            }
                        }
                    }
                }
            }
            if (bone_body != 0) {
                body = bone_body;
            }
        }
        contact = (Contact *)PS2_PTR(av1_fn_002aee68());
        contact->actor = actor;
        contact->flags = (s32)((u32)contact->flags & 0xfffffffcU);
        av1_fn_00298ce0(PS2_PTR(body), contact);
        state = (State *)PS2_PTR(CONTROLLER(ACTOR(actor)->controller)->state);
        if (state != 0 && (state->kind & av1_gp_0042c820[1]) == av1_gp_0042c820[0]) {
            state->hit_bone = bone;
        }
        return 1;
    } else {
        Recorder *r;
        s32 all;
        for (r = RECORDER(POOL->first); r != 0; r = RECORDER(r->next)) {
            if (r->body != 0) {
                BODY(r->body)->flags &= ~BODY_VISITED;
            }
        }
        all = 1;
        for (r = RECORDER(POOL->first); r != 0; r = RECORDER(r->next)) {
            if (r->body != 0 && !((BODY(r->body)->flags >> 28) & 1)) {
                if (!av1_fn_002ae3e8(actor, r->id, name)) {
                    all = 0;
                }
                BODY(r->body)->flags |= BODY_VISITED;
            }
        }
        return all;
    }
}
