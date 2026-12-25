#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s16 delta; s16 index; s32 fn; } Method;

/* A kind of object: its id fits when the bits of the mask are the bits of the value. */
typedef struct { s32 value; s32 mask; } Kind;

typedef struct { s32 id; u8 pad04[0x58]; } Shape;

typedef struct {
    u8 pad00[8];
    s32 shapes;            /* 0x08 */
    s32 shape_count;       /* 0x0c */
} ShapeList;

typedef struct { Method unused_00[17]; Method shapes; /* 0x88 */ } BodyMethods;
typedef struct { Method unused_00[12]; Method carry; /* 0x60 */ } CarriedMethods;
typedef struct { Method unused_00[19]; Method touched; /* 0x98 */ } StateMethods;

typedef struct { s32 word_0; s32 methods; } State;
typedef struct { s32 methods; } Body;

typedef struct { u8 pad00[0xa]; s16 action; } Animation;
typedef struct { u8 pad00[0xf0]; s32 animation; } Script;

/* A place where two objects touch; the shapes are those of the first and the second. */
typedef struct {
    u8 pad00[0x20];
    s32 shape_a;           /* 0x20 */
    s32 shape_b;           /* 0x24 */
    u8 pad28[0xc];
    s32 next;              /* 0x34 */
} Contact;

typedef struct {
    u8 pad00[0x24];
    s32 second;            /* 0x24 */
    s32 contacts;          /* 0x28 */
} Touch;

typedef struct {
    u8 pad00[0x30];
    s32 methods;           /* 0x30 */
    u8 pad34[0xc];
    ps2_u128 position;     /* 0x40 */
    u8 pad50[0x30];
    ps2_u128 offset;       /* 0x80 */
} Carried;

typedef struct {
    s32 id;                /* 0x000 */
    u8 pad0004[0x3c];
    ps2_u128 position;     /* 0x040 */
    u8 pad0050[0x54];
    s32 script;            /* 0x0a4 */
    u8 pad00a8[0x148];
    Body body;             /* 0x1f0 */
    u8 pad01f4[0xc];
    u8 receiver[0x68];     /* 0x200: takes the events */
    s32 type;              /* 0x268 */
} Item;

typedef struct {
    u8 pad000[0x40];
    u8 parts[0x604];       /* 0x040 */
} Effects;

typedef struct {
    u8 pad0000[0x40];
    ps2_u128 position;     /* 0x0040 */
    f32 turn[9];           /* 0x0050 */
    u8 pad0074[0x30];
    s32 script;            /* 0x00a4 */
    u8 pad00a8[0x284];
    s32 state_index;       /* 0x032c */
    u8 pad0330[0xf8];
    s32 state;             /* 0x0428 */
    u8 pad042c[0x3a1c];
    s32 bag;               /* 0x3e48 */
    u8 pad3e4c[4];
    Effects effects;       /* 0x3e50 */
    s32 carried;           /* 0x4494 */
} Player;

enum { ITEM_SWITCH = 0, ITEM_CHASER = 9, ITEM_PLANT = 13, ITEM_LEVER = 20, ITEM_DOOR = 0x8e, ITEM_GATE = 0x8f };

extern s32 av1_g_0042c820[2];  /* the kind "item" */
extern u8 av1_g_004442a8[];    /* the event queue */
extern u8 av1_g_00425a18[];    /* "chasingAvatar" */
extern u8 av1_g_003fbf40[];    /* "plant_tenticle_hit" */
extern s32 av1_fn_00151700(void *parts);
extern void av1_fn_001b95d8(void *player, ps2_u128 from, f32 force);
extern void av1_fn_001bea38(void *player, f32 amount);
extern s32 av1_fn_001c19a0(void *player, s32 a1, s32 a2, s32 a3, s32 a4, s32 a5);
extern void av1_fn_001c48a8(void *bag, s32 remove);
extern ps2_u128 av1_fn_001c7180(void *effects);
extern s32 av1_fn_00288230(const void *name, ps2_u128 position, s32 a2);
extern s32 av1_fn_002be530(s32 script, s32 a1, const void *name);
extern s32 av1_fn_002be8c8(s32 script, s32 a1);
extern void av1_fn_002c3920(void *events, s32 event, void *data, void *from, void *to);

static __inline__ void send(s32 event, void *data, void *from, void *to) {
    av1_fn_002c3920(av1_g_004442a8, event, data, from, to);
}

static __inline__ s32 is_kind(const Item *item, const Kind *kind) { return (item->id & kind->mask) == kind->value; }
static __inline__ void *receiver_of(Item *item) { return item ? item->receiver : 0; }

static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }
static __inline__ ps2_u128 vec_make(f32 x, f32 y, f32 z) { ps2_u128 q; PS2_MMI_PEXTLW_NV(q, z, x); PS2_MMI_PEXTLW_NV(q, y, q); return q; }

static __inline__ ps2_u128 rotate(const f32 *m, ps2_u128 v) {
    f32 x = lane_x(v), y = lane_y(v), z = lane_z(v);
    return vec_make(x * m[0] + y * m[3] + z * m[6], x * m[1] + y * m[4] + z * m[7], x * m[2] + y * m[5] + z * m[8]);
}

static __inline__ f32 dot(ps2_u128 a, ps2_u128 b) {
    ps2_u128 products, sum;
    f32 r;
    PS2_VU0J_ONE(sum);
    PS2_VU0J_V3(mul, xyzw, products, b, a);
    PS2_VU0J_ADDAY_MADDZK(sum, products);
    PS2_VU0J_QMFC2(r, sum);
    return r;
}
static __inline__ s32 vec_length(ps2_u128 v) {
    f32 length;
    s32 bits;
    PS2_FPU_SQRT_S(length, dot(v, v));
    PS2_FPU_MFC1(bits, length);
    return bits;
}
static __inline__ f32 as_float(s32 bits) { f32 f; PS2_BITS_F32(f, bits); return f; }
static __inline__ u32 exponent(f32 x) { union { f32 f; u32 u; } b; b.f = x; return (b.u >> 23) & 0xff; }

/* Would n / d overflow? */
static __inline__ u8 bad_div(f32 n, f32 d) { u32 e = exponent(d); if (e != 0) return !(exponent(n) < e + 0x7f); return 1; }

static __inline__ void scale(ps2_u128 *v, f32 by) {
    ps2_u128 q;
    PS2_VU0J_QMTC2(q, by);
    PS2_VU0J_VBC(mul, x, xyzw, *v, *v, q);
}
/* Gives the vector length 1, unless it is too short for that. */
static __inline__ void normalize(ps2_u128 *v) {
    s32 length = vec_length(*v);
    if (!bad_div(1.0f, as_float(length))) scale(v, 1.0f / as_float(length));
}
/* The first vector with one lane of the second added. */
static __inline__ ps2_u128 plus_x(ps2_u128 v, ps2_u128 by) {
    ps2_u128 x;
    PS2_VU0J_VBC(add, x, x, x, v, by);
    PS2_VU0J_VBCK_VF0(add, x, x, v, x);
    return v;
}
static __inline__ ps2_u128 plus_z(ps2_u128 v, ps2_u128 by) {
    ps2_u128 z;
    PS2_VU0J_VBC(add, z, z, z, v, by);
    PS2_VU0J_VBCK_VF0(add, z, z, v, z);
    return v;
}

static __inline__ ps2_u128 vec_between(const ps2_u128 *a, const ps2_u128 *b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, *a, *b); return r; }

static __inline__ const ShapeList *body_shapes(Body *body) {
    const Method *method = &((const BodyMethods *)PS2_PTR(body->methods))->shapes;
    return PS2_CALLFN(const ShapeList *, (void *), method->fn)((u8 *)body + method->delta);
}

/* Place of a shape in the list, -1 when it is not there. */
static __inline__ s32 shape_find(const ShapeList *list, s32 shape) {
    u32 i;
    for (i = 0; i < (u32)list->shape_count; i++) {
        if (shape == PS2_ADDR(&((const Shape *)PS2_PTR(list->shapes))[i]) + 4) return i;
    }
    return -1;
}

static __inline__ s16 script_action(s32 script) { return av1_fn_002be8c8(script, 1); }
static __inline__ s16 current_action(s32 script) {
    return ((const Animation *)PS2_PTR(((const Script *)PS2_PTR(script))->animation))->action;
}

/* The player touches something: items react in their own way, then the state the player is in gets its turn. */
void func_001BD560(Player *self, Item *item, const Touch *touch) {
    State *state;
    if (is_kind(item, (const Kind *)(const void *)av1_g_0042c820)) {
        switch (item->type) {
        case ITEM_SWITCH:
        case ITEM_LEVER:
            av1_fn_002c3920(av1_g_004442a8, 0x2001e, 0, self, receiver_of(item));
            break;
        case ITEM_CHASER: {
            Effects *effects = &self->effects;
            if ((av1_fn_00151700(effects->parts) == 5 || av1_fn_00151700(effects->parts) == 6) &&
                av1_fn_002be530(item->script, 3, av1_g_00425a18)) {
                Carried *carried;
                Carried *held;
                const Method *method;
                ((Carried *)PS2_PTR(self->carried))->offset = rotate(self->turn, vec_make(0.0f, 4.0f, 2.0f));
                carried = (Carried *)PS2_PTR(self->carried);
                carried->position = av1_fn_001c7180(effects);
                held = (Carried *)PS2_PTR(self->carried);
                method = &((const CarriedMethods *)PS2_PTR(held->methods))->carry;
                PS2_CALLFN(void, (void *, s32), method->fn)((u8 *)held + method->delta, 0);
                av1_fn_001c48a8(PS2_PTR(self->bag), 0);
                if (self->state_index != 6) av1_fn_001c19a0(self, 0x1400, 0, 0, 0, 1);
                send(0x800f6, 0, self, 0);
            }
            break;
        }
        case ITEM_DOOR:
        case ITEM_GATE:
            send(0x1002d, 0, self, 0);
            break;
        case ITEM_PLANT: {
            const ShapeList *shapes = body_shapes(&item->body);
            if (shapes) {
                s32 is_second = touch->second == PS2_ADDR(item);
                const Contact *contact;
                for (contact = (const Contact *)PS2_PTR(touch->contacts); contact; contact = (const Contact *)PS2_PTR(contact->next)) {
                    s32 index = is_second ? shape_find(shapes, contact->shape_b) : shape_find(shapes, contact->shape_a);
                    if (index >= 2 && (script_action(item->script) == 0x200 || script_action(item->script) == 0x300)) {
                        ps2_u128 from = item->position;
                        ps2_u128 way = vec_between(&self->position, &from);
                        normalize(&way);
                        scale(&way, 6.0f);
                        from = plus_x(from, way);
                        from = plus_z(from, way);
                        av1_fn_00288230(av1_g_003fbf40, self->position, 0);
                        if (current_action(self->script) != 0x200 && current_action(self->script) != 1) {
                            av1_fn_001b95d8(self, from, 2.5f);
                        }
                        av1_fn_001bea38(self, -0.1f);
                        break;
                    }
                }
            }
            break;
        }
        }
    }
    state = (State *)PS2_PTR(self->state);
    PS2_CALLFN(void, (void *, void *, const void *), ((const StateMethods *)PS2_PTR(state->methods))->touched.fn)(
        (u8 *)state + ((const StateMethods *)PS2_PTR(state->methods))->touched.delta, item, touch);
}
