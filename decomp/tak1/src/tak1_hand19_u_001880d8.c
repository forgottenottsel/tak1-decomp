#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* A class id and the flag bits that hold it. */
typedef struct { s32 id; s32 mask; } Kind;
typedef struct {
    s32 flags;             /* 0x000 */
    u8 pad004[0x3c];
    ps2_u128 position;     /* 0x040 */
    u8 pad050[0x30];
    ps2_u128 velocity;     /* 0x080 */
    u8 pad090[0x1d8];
    s32 action;            /* 0x268 */
    u8 pad26c[0x55c];
    s32 mode;              /* 0x7c8 */
    u8 pad7cc[0x74];
    ps2_u128 goal;         /* 0x840 */
} Actor;
typedef struct { u8 pad00[0x24]; s32 first; } Contact;

extern s32 av1_g_0042c790[2];
extern s32 av1_g_0042c820[2];
extern s32 av1_fn_001847c0(void *self);
extern void av1_fn_00184798(void *self, f32 rate);
extern void av1_fn_0018a000(void *self);
extern void av1_fn_0018a2d0(void *self);
extern s32 av1_fn_0018a938(void *self, ps2_u128 normal, s32 side, void *left);
extern void av1_fn_002dccf0(void *self, s32 clip, s32 a2, s32 a3, s32 t0);
extern s32 av1_fn_00366510(s32 contact, void *point, void *normal);
extern void av1_fn_00367e18(s32 contact, ps2_u128 point, ps2_u128 normal, void *first, void *second);

static __inline__ s32 is_kind(const Actor *actor, const void *kind) {
    const Kind *k = (const Kind *)kind;
    return (actor->flags & k->mask) == k->id;
}
static __inline__ f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
/* a.y - b.y, in lane y. */
static __inline__ ps2_u128 sub_y(ps2_u128 a, ps2_u128 b) {
    ps2_u128 d;
    PS2_VU0J_VBC(sub, y, y, d, a, b);
    return d;
}

/* What an actor does when it runs into something. */
void func_001880D8(Actor *self, Actor *other, s32 contact) {
    ps2_u128 point;
    ps2_u128 normal;
    u8 first;
    u8 second;
    u8 left;
    s32 result;
    s32 state = av1_fn_001847c0(self);
    if (other != 0 && is_kind(other, av1_g_0042c820)) {
        switch (other->action) {
        case 40:
        case 41:
            av1_fn_0018a2d0(self);
            return;
        }
    }
    if (state == 9) return;
    if (self->mode != 2 && lane_y(sub_y(self->goal, self->position)) > 30.0f) {
        av1_fn_0018a2d0(self);
        return;
    }
    if (state != 3) return;
    if (is_kind(other, av1_g_0042c790)) return;
    if (av1_fn_00366510(contact, &point, &normal) == 0) return;
    av1_fn_00367e18(contact, point, normal, &first, &second);
    if (self == (Actor *)PS2_PTR(((const Contact *)PS2_PTR(contact))->first))
        result = av1_fn_0018a938(self, normal, first, &left);
    else
        result = av1_fn_0018a938(self, normal, second, &left);
    if (result == 0) {
        self->velocity = PS2_U128_ZERO;
        av1_fn_0018a000(self);
    } else if (result == 1) {
        return;
    } else if (result == 2 || result == 3) {
        if (result == 2) av1_fn_00184798(self, 1.0f);
        else av1_fn_00184798(self, 3.0f);
        if (left) av1_fn_002dccf0(self, 0x1300, 0, 0, 0);
        else av1_fn_002dccf0(self, 0x1400, 0, 0, 0);
    }
}
