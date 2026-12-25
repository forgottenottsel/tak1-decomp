#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 adjust; s16 pad; s32 fn; } Method;
typedef struct {
    s32 actor;            /* 0x00: the actor this part belongs to */
    u8 pad04[0x18];
    f32 size;             /* 0x1c */
    u8 pad20[0x5c];
    s32 vtable;           /* 0x7c */
    u8 enabled;           /* 0x80 */
} Beam;
typedef struct { u8 pad00[4]; u8 flags; } Variables;
typedef struct { u8 pad00[0xfc]; s32 variables; } Model;
typedef struct {
    u8 pad000[0x10];
    u32 type_bits;        /* 0x010 */
    u8 pad014[0x1c];
    s32 vtable;           /* 0x030 */
    u8 pad034[0xc];
    ps2_u128 position;    /* 0x040 */
    u8 pad050[0x54];
    s32 model;            /* 0x0a4 */
    u8 pad0a8[0xb8];
    u32 state;            /* 0x160 */
    u8 pad164[0x104];
    s32 id;               /* 0x268 */
    u8 pad26c[0x234];
    Beam beam;            /* 0x4a0 */
} BeamActor;
typedef struct { u8 pad00[0xc8]; s32 actor; } Script;

extern u8 av1_g_700023c0[];
extern s32 av1_gp_00423e60; /* type name of the beam actor */
extern const char av1_g_003f9470[]; /* "pDeathNotifyActor" */
extern const char av1_g_003f9488[];
extern const char av1_g_00423e08[]; /* "pBurningActor" */
extern const char av1_g_00423e18[]; /* "nType" */
extern const char av1_g_00423e20[]; /* "pBoneName" */
extern const char av1_g_00423e30[]; /* "pSwooshName" */
extern const char av1_g_00423e40[]; /* "pEmitterName" */
extern const char av1_g_00423e50[]; /* "fPctWidth" */
extern const char av1_g_00423e68[]; /* "nCloneCount" */
extern const char av1_g_00423e78[]; /* "bClone" */
extern const char av1_g_00423e80[]; /* "pClone%d" */
extern u8 av1_g_0042cdf0[8];
extern s32 av1_fn_002be098(const void *script, s32 args);
extern s32 av1_fn_002be530(s32 model, s32 args, const char *name);
extern s32 av1_fn_002be5b0(s32 model, s32 args, const char *name, void *out);
extern f32 av1_fn_002be570(s32 model, s32 args, const char *name);
extern void av1_fn_002be390(s32 model, s32 args, const char *name, s32 value);
extern void av1_fn_002be430(s32 model, s32 args, const char *name, s32 value);
extern void av1_fn_002be3e0(s32 model, s32 args, const char *name, f32 value);
extern s32 av1_fn_001525f8(s32 type);
extern void av1_fn_00152578(u32 *bits, s32 type);
extern void av1_fn_00322a60(void *beam, const void *from);
extern f32 av1_fn_002c5f90(void *random, f32 low, f32 high);
extern void av1_fn_002fec78(s32 model, const char *script, s32 a2);
extern void av1_fn_002fece0(s32 model);
extern s32 av1_fn_003821d0(char *str, const char *fmt, ...);

#define BEAM_TYPE PS2_ADDR(&av1_gp_00423e60)
#define ORIGIN (*(const ps2_u128 *)(const void *)av1_g_700023c0) /* kept in the scratchpad */
#define VARIABLES(a) ((Variables *)PS2_PTR(((Model *)PS2_PTR((a)->model))->variables))

/* The beam part of an actor, or none without an actor. */
static __inline__ Beam *beam_of(BeamActor *actor) { return actor != 0 ? &actor->beam : 0; }
/* Starts the actor and gives it its id. */
static __inline__ void actor_start(BeamActor *actor, s32 id) {
    const Method *m = (const Method *)PS2_PTR(actor->vtable + 0x168);
    PS2_CALLFN(s32, (s32), m->fn)(PS2_ADDR(actor) + m->adjust);
    actor->id = id;
}
static __inline__ f32 beam_size(const Beam *beam) { return beam->size; }
#define METHOD(a, slot) ((const Method *)PS2_PTR((a)->beam.vtable + (slot)))
static __inline__ s32 beam_self(const Beam *beam, const Method *m) { return PS2_ADDR(beam) + m->adjust; }
static __inline__ void beam_call(BeamActor *actor, s32 slot, f32 value) {
    const Method *m = METHOD(actor, slot);
    PS2_CALLFN(s32, (s32, f32), m->fn)(beam_self(&actor->beam, m), value);
}
static __inline__ void add_type(BeamActor *actor, u32 bits) { actor->type_bits |= bits; }
/* Ties the beam to its actor and switches it on or off. */
static __inline__ void beam_attach(BeamActor *actor, Beam *beam, u8 on) {
    beam->actor = PS2_ADDR(actor);
    actor->beam.enabled = on;
}
/* Scales the beam by a random amount. */
static __inline__ void beam_vary_size(BeamActor *actor, f32 low, f32 high) {
    const Method *m = METHOD(actor, 0x78);
    PS2_CALLFN(s32, (s32, f32), m->fn)(beam_self(&actor->beam, m), beam_size(&actor->beam) * av1_fn_002c5f90(av1_g_0042cdf0, low, high));
}

/* Script function: makes copies of the script's beam actor, hands them its variables and lists the first ten in it. */
void func_0016A8C8(const Script *script, s32 args) {
    char text[16];
    s32 count = av1_fn_002be098(script, args);
    if (count != 0) {
        BeamActor *self = (BeamActor *)PS2_PTR(script->actor);
        s32 burning = av1_fn_002be530(self->model, args, av1_g_00423e08);
        s32 death = av1_fn_002be530(self->model, args, av1_g_003f9470);
        s32 type = av1_fn_002be530(self->model, args, av1_g_00423e18);
        s32 bone = av1_fn_002be5b0(self->model, args, av1_g_00423e20, text);
        s32 swoosh = av1_fn_002be5b0(self->model, args, av1_g_00423e30, text);
        s32 emitter = av1_fn_002be5b0(self->model, args, av1_g_00423e40, text);
        f32 width = av1_fn_002be570(self->model, args, av1_g_00423e50);
        s32 i;
        for (i = 0; i < count; i++) {
            u32 type_bits[4];
            BeamActor *clone = (BeamActor *)PS2_PTR(av1_fn_001525f8(BEAM_TYPE));
            Beam *beam = beam_of(clone);
            clone->position = ORIGIN;
            actor_start(clone, 123);
            av1_fn_00152578(type_bits, BEAM_TYPE);
            add_type(clone, type_bits[0]);
            av1_fn_00322a60(beam, beam_of(self));
            beam_attach(clone, beam, 1);
            if (type == 0) beam_call(clone, 0x60, (f32)(i + 1) * 10.0f);
            beam_vary_size(clone, 0.85f, 1.15f);
            beam_call(clone, 0x78, beam_size(&clone->beam) * 1.5f);
            beam_call(clone, 0x80, beam_size(&clone->beam));
            av1_fn_002fec78(clone->model, av1_g_003f9488, 0);
            VARIABLES(clone)->flags |= 2;
            av1_fn_002be390(clone->model, 3, av1_g_00423e68, 0);
            av1_fn_002be390(clone->model, 3, av1_g_00423e08, burning);
            av1_fn_002be390(clone->model, 3, av1_g_00423e18, type);
            av1_fn_002be390(clone->model, 3, av1_g_003f9470, death);
            av1_fn_002be430(clone->model, 3, av1_g_00423e20, bone);
            av1_fn_002be430(clone->model, 3, av1_g_00423e30, swoosh);
            av1_fn_002be430(clone->model, 3, av1_g_00423e40, emitter);
            av1_fn_002be3e0(clone->model, 3, av1_g_00423e50, width);
            av1_fn_002be390(clone->model, 3, av1_g_00423e78, 1);
            if (i < 10) {
                char name[16];
                av1_fn_003821d0(name, av1_g_00423e80, i + 1);
                av1_fn_002be390(self->model, 3, name, PS2_ADDR(clone));
            }
            VARIABLES(clone)->flags &= ~2;
            av1_fn_002fece0(clone->model);
            clone->state = (clone->state & 0xffffff) | 0x40000000;
        }
    }
}
