#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 delta; s16 index; s32 fn; } Method;
typedef struct {
    u8 pad_000[0x38];
    Method destroy;    /* 0x038 */
    u8 pad_040[0x128];
    Method initialise; /* 0x168 */
} ActorVtbl;
/* Anything placed in a level: a pickup or an actor of the surroundings. */
typedef struct {
    s32 kind;           /* 0x000 */
    u8 pad_004[0xc];
    s32 type_bits;      /* 0x010 */
    u8 pad_014[0x1c];
    s32 vtbl;           /* 0x030 */
    u8 pad_034[0xc];
    ps2_u128 position;  /* 0x040 */
    u8 pad_050[0x54];
    s32 model;          /* 0x0a4 */
    u8 pad_0a8[4];
    u8 is_placed;       /* 0x0ac */
    u8 pad_0ad[0xb3];
    s32 phases;         /* 0x160 */
    u8 pad_164[0xc0];
    char name[0xcc];    /* 0x224 */
    ps2_u128 colour;    /* 0x2f0 */
    u8 pad_300[0x198];
    s32 parameter;      /* 0x498 */
    u8 pad_49c[0x1e8];
    s32 respawn;        /* 0x684 */
} Actor;
typedef struct {
    u8 pad_00;
    u8 pad_01;
    u16 flags;       /* 0x02 */
    u8 pad_04[0xec];
    s32 slots[4];    /* 0xf0 */
} Model;
typedef struct { u8 pad_00[4]; u8 flags; } Slot;
typedef struct {
    ps2_u128 position;
    s32 phases;      /* 0x10 */
    s32 kind;        /* 0x14 */
    u8 pad_18[8];
    ps2_u128 colour; /* 0x20 */
    s32 respawn;     /* 0x30 */
    s32 parameter;   /* 0x34 */
    u8 levels;       /* 0x38 */
    u8 pad_39[7];
} PickupRecord;
typedef struct {
    s32 phases;
    u8 pad_04[4];
    s32 extra_size;     /* 0x08 */
    s32 kind;           /* 0x0c */
    u32 type;           /* 0x10 */
    s32 animations[4];  /* 0x14 */
    u8 pad_24[0xc];
    ps2_u128 position;  /* 0x30 */
    s32 parameter;      /* 0x40 */
    u16 has_data;       /* 0x44 */
    u16 data_size;      /* 0x46 */
    u8 levels;          /* 0x48 */
    s8 name[0x27];      /* 0x49 */
    u8 data[1];         /* 0x70 */
} ActorRecord;
typedef struct {
    u8 pad_00[0x24];
    s32 pickups;      /* 0x24, offset in the data */
    s32 actors;       /* 0x28, offset in the data */
    u32 pickup_count; /* 0x2c */
    u32 actor_count;  /* 0x30 */
} LevelHeader;
typedef struct {
    u8 pad_00[0x18];
    s32 data;    /* 0x18 */
    u8 pad_1c[4];
    s32 header;  /* 0x20 */
    u8 pad_24[0x10];
    s32 world;   /* 0x34 */
    s32 player;  /* 0x38 */
} Level;

extern "C" {
extern s32 av1_gp_00421628;
extern s32 av1_gp_0042c990[2]; /* the kind of a player: its bits and their mask */
extern s32 av1_g_0042ad84; /* the list of things to update */
extern u8 av1_g_00421b50[]; /* "phase" */
extern u8 av1_g_003f3580[]; /* "- Creating Pickup -" */
extern u8 av1_g_003f3598[];
extern u8 av1_g_003f35b0[]; /* "- Creating Env Actor -" */
extern s32 av1_fn_001238f8(s32 settings, const void *name);
extern s32 av1_fn_00143000(void *self, s32 phases);
extern void av1_fn_00143d90(void *self, const void *text, s32 actor);
extern s32 av1_fn_00146fe0(s32 memory);
extern s32 av1_fn_00152540(s32 kind);
extern void av1_fn_00152578(u32 *type_bits, s32 name);
extern s32 av1_fn_001525f8(s32 name);
extern s32 av1_fn_00153508(s32 world, void *data, s32 size);
extern void av1_fn_00182db8(s32 player);
extern s32 av1_fn_0018e340(s32 memory, s32 kind, ps2_u128 position, s32 parameter);
extern s32 av1_fn_0021d158(s32 size);
extern void av1_fn_002174f0(const void *format, ...);
extern s32 av1_fn_0028c2f0(s32 name, s32 a1);
extern s32 av1_fn_002b8128(s32 model, s32 slot, s32 animation, s32 flags, s32 a4);
extern void av1_fn_002b8838(s32 model, s32 slot, s32 a2);
extern void av1_fn_002b88a8(s32 model, s32 slot, s32 a2);
extern void av1_fn_002dca58(s32 actor, ps2_u128 position, const f32 *facing);
extern void av1_fn_002f1938(s32 list, s32 actor);
extern void av1_fn_00324dc0(s32 actor, const void *name);
extern void av1_fn_00324df0(s32 actor, const void *name);
extern void av1_fn_0032a160(s32 actor, void *colour);
extern void av1_fn_0038131c(void *to, const void *from);
void func_00142A48(Level *self, s32 phases);
}


static inline const LevelHeader *header_of(const Level *self) { return (const LevelHeader *)PS2_PTR(self->header); }
static inline Actor *actor_at(s32 actor) { return (Actor *)PS2_PTR(actor); }
static inline Model *model_of(s32 actor) { return (Model *)PS2_PTR(actor_at(actor)->model); }
static inline const ActorVtbl *vtbl_of(s32 actor) { return (const ActorVtbl *)PS2_PTR(actor_at(actor)->vtbl); }
static inline s32 initialise(s32 actor) {
    const Method *method = &vtbl_of(actor)->initialise;
    return PS2_CALLFN(s32, (s32), method->fn)(actor + method->delta);
}
static inline void destroy(s32 actor) {
    if (actor != 0) {
        const Method *method = &vtbl_of(actor)->destroy;
        PS2_CALLFN(void, (s32, s32), method->fn)(actor + method->delta, 3);
    }
}
static inline ps2_u128 vec_make(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}
static inline f32 vec_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static inline f32 vec_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static inline f32 vec_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static inline bool is_white(ps2_u128 colour) {
    return vec_x(colour) == 1.0f && vec_y(colour) == 1.0f && vec_z(colour) == 1.0f;
}
typedef struct { f32 m[9]; } Matrix3;
static inline void sine_cosine(f32 angle, f32 *sine, f32 *cosine) { PS2_VU0J_MICRO2(*sine, *cosine, 0xd0, angle); }
/* The rotation by an angle about y. */
static inline void matrix3_turn(Matrix3 *r, f32 angle) {
    f32 s, c;
    sine_cosine(angle, &s, &c);
    r->m[0] = c; r->m[1] = 0.0f; r->m[2] = -s;
    r->m[3] = 0.0f; r->m[4] = 1.0f; r->m[5] = 0.0f;
    r->m[6] = s; r->m[7] = 0.0f; r->m[8] = c;
}
static inline void set_colour(s32 pickup, PickupRecord *record) {
    u16 flags = model_of(pickup)->flags;
    av1_fn_0032a160(pickup, &record->colour);
    model_of(pickup)->flags = flags;
}
static inline s32 size_of(const ActorRecord *record) { return record->extra_size + 0x70; }

/* Creates the pickups and actors of a level that belong to the given phases of the game. */
void func_00142A48(Level *self, s32 phases) {
    const LevelHeader *header = header_of(self);
    PickupRecord *pickup = (PickupRecord *)PS2_PTR(self->data + header->pickups);
    ActorRecord *record = (ActorRecord *)PS2_PTR(self->data + header->actors);
    u8 level = 1 << av1_fn_001238f8(av1_gp_00421628 + 0x104, av1_g_00421b50);
    u32 i;

    for (i = 0; i < header_of(self)->pickup_count; i++, pickup++) {
        s32 made;
        if (av1_fn_00143000(self, pickup->phases)) continue;
        if (!(pickup->levels & level)) continue;
        if (!(pickup->phases & phases)) continue;
        made = av1_fn_0018e340(av1_fn_0021d158(0x6d0), pickup->kind, pickup->position, pickup->parameter);
        actor_at(made)->respawn = pickup->respawn;
        actor_at(made)->phases = pickup->phases;
        if (is_white(actor_at(made)->colour)) set_colour(made, pickup);
        av1_fn_00143d90(self, av1_g_003f3580, made);
    }
    for (i = 0; i < header_of(self)->actor_count; i++) {
        s32 animated = 0;
        if (av1_fn_00143000(self, record->phases)) {
            s32 player = self->player;
            if (player != 0 && ((actor_at(player)->phases >> 28) & 1) &&
                (actor_at(player)->kind & av1_gp_0042c990[1]) == av1_gp_0042c990[0]) {
                av1_fn_00182db8(player);
                av1_fn_002174f0(av1_g_003f3598);
            }
        }
        if (!av1_fn_00143000(self, record->phases) && (record->phases & phases) && (record->levels & level)) {
            switch (record->type) {
            case 0: {
                ps2_u128 origin = vec_make(0.0f, 0.0f, 0.0f);
                animated = av1_fn_0018e340(av1_fn_0021d158(0x6d0), record->kind, origin, record->parameter);
                /* Retail takes this from behind the last pickup record. */
                actor_at(animated)->respawn = pickup->respawn;
                actor_at(animated)->phases = record->phases;
                av1_fn_00143d90(self, av1_g_003f3580, animated);
                break;
            }
            case 1:
                break;
            case 3: {
                s32 made;
                if (record->has_data) {
                    animated = 0; /* it sets up its own animations */
                    made = av1_fn_00153508(self->world, record->data, record->data_size);
                    actor_at(made)->phases = record->phases;
                } else {
                    char name[32];
                    Matrix3 facing;
                    name[0] = 0;
                    made = av1_fn_001525f8(av1_fn_00152540(record->kind));
                    actor_at(made)->position = record->position;
                    matrix3_turn(&facing, 0.0f);
                    av1_fn_002dca58(made, record->position, facing.m);
                    if (record->name[0]) {
                        av1_fn_0038131c(name, actor_at(made)->name);
                        av1_fn_00324dc0(made, record->name);
                        av1_fn_00324df0(made, record->name);
                    }
                    if (record->parameter < 0) actor_at(made)->parameter = -1;
                    else actor_at(made)->parameter = record->parameter;
                    if (!initialise(made)) {
                        destroy(made);
                        break;
                    }
                    if (name[0]) av1_fn_0038131c(actor_at(made)->name, name);
                    actor_at(made)->phases = record->phases;
                    {
                        u32 type_bits[4];
                        av1_fn_00152578(type_bits, av1_fn_00152540(record->kind));
                        actor_at(made)->type_bits |= type_bits[0];
                    }
                    animated = made;
                }
                av1_fn_00143d90(self, av1_g_003f35b0, made);
                break;
            }
            case 2: {
                s32 made = av1_fn_00146fe0(av1_fn_0021d158(0x570));
                av1_fn_002f1938(av1_g_0042ad84, made);
                actor_at(made)->is_placed = 1;
                actor_at(made)->phases = record->phases;
                break;
            }
            }
            if (animated) {
                s32 j;
                for (j = 3; j >= 0; j--) {
                    if (record->animations[j] && !model_of(animated)->slots[j]) {
                        s32 animation = av1_fn_0028c2f0(record->animations[j], 0);
                        if (av1_fn_002b8128(actor_at(animated)->model, j, animation, j == 3 ? 0x25 : 0x26, 1) && j == 3) {
                            ((Slot *)PS2_PTR(model_of(animated)->slots[3]))->flags |= 2;
                            av1_fn_002b8838(actor_at(animated)->model, 3, 0);
                            av1_fn_002b88a8(actor_at(animated)->model, 3, 1);
                        }
                    }
                }
            }
        }
        record = (ActorRecord *)PS2_PTR(PS2_ADDR(record) + size_of(record));
    }
}
