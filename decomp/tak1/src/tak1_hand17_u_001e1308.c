#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { u8 pad00[0x10]; s16 get_delta; s16 pad12; s32 get; } Methods;
typedef struct { s32 pad00; s32 methods; } Object;
typedef struct {
    u32 flags;            /* 0x000 */
    u8 pad004[0xa0];
    s32 script;           /* 0x0a4 */
    u8 pad0a8[0x1c0];
    s32 kind;             /* 0x268 */
    u8 pad26c[0x2fc];
    u8 is_open;           /* 0x568 */
    u8 pad569[0x7b];
    s32 holder;           /* 0x5e4 */
} Item;
typedef struct { u8 pad000[0x320]; s32 ground; } Hands;
typedef struct {
    u8 pad0000[0xad];
    u8 is_hurt;           /* 0x00ad */
    u8 pad00ae[2];
    s32 health;           /* 0x00b0 */
    u8 pad00b4[0x33c];
    s32 busy_query;       /* 0x03f0 */
    u8 pad03f4[0x18];
    s32 item_query;       /* 0x040c */
    s32 rope_query;       /* 0x0410 */
    u8 pad0414[0x3a34];
    s32 hands;            /* 0x3e48 */
} Body;
typedef struct {
    s32 body;             /* 0x000 */
    s32 pad004;
    s32 next;             /* 0x008 */
    s32 current;          /* 0x00c */
    u8 lift[0x12c];       /* 0x010 */
    u8 swim_lift[0x154];  /* 0x13c */
    u8 swing[0xf0];       /* 0x290 */
    s32 item;             /* 0x380 */
} Carrier;

enum { KIND_CRATE = 4, KIND_CREATURE = 5, KIND_CHEST = 12, KIND_SHELL = 60, GROUND_WATER = 31 };

#define BODY(self) ((const Body *)PS2_PTR((self)->body))

extern u32 av1_g_0042c820[2];      /* flags of an item, and the bits to compare */
extern const char av1_g_00422da8[];
extern const char av1_g_003fcd48[];
extern s32 av1_fn_002be530(s32 script, s32 type, const char *name);
extern void av1_fn_002174f0(const char *text);

static __inline__ void get(s32 address, void *value) {
    const Methods *methods = (const Methods *)PS2_PTR(((const Object *)PS2_PTR(address))->methods);
    PS2_CALLFN(void, (s32, void *), methods->get)(address + methods->get_delta, value);
}
typedef struct { u8 yes; } Answer;
static __inline__ Answer is_dead(const Body *body) {
    Answer dead;
    dead.yes = body->is_hurt && body->health < 1;
    return dead;
}
static __inline__ s32 is_in_water(const Hands *hands) { return hands->ground == GROUND_WATER; }
static __inline__ void go_to(Carrier *self, const void *state) {
    self->current = PS2_ADDR(state);
    self->next = PS2_ADDR(state);
}
static __inline__ s32 take(Carrier *self, s32 item, const void *state) {
    self->item = item;
    go_to(self, state);
    return 1;
}

/* Decides whether the player can pick up what is in reach, and which state does it. */
s32 func_001E1308(Carrier *self) {
    u8 is_busy;
    s32 found, rope;
    if (is_dead(BODY(self)).yes) return 0;
    if (self->item) return 1;
    found = 0;
    get(BODY(self)->item_query, &found);
    if (found) {
        s32 address;
        const Item *item;
        get(BODY(self)->busy_query, &is_busy);
        address = found;
        item = (const Item *)PS2_PTR(address);
        if ((item->flags & av1_g_0042c820[1]) == av1_g_0042c820[0]) {
            switch (item->kind) {
            case KIND_CRATE:
                if (is_busy) return 0;
                return take(self, address, self->lift);
            case KIND_SHELL:
                if (is_in_water((const Hands *)PS2_PTR(BODY(self)->hands))) return take(self, address, self->swim_lift);
                break;
            case KIND_CREATURE:
                if (is_busy) return 0;
                if (item->holder) return 0;
                if (av1_fn_002be530(item->script, 3, av1_g_00422da8)) return 0;
                return take(self, address, self->lift);
            case KIND_CHEST:
                if (is_busy) return 0;
                if (!item->is_open) {
                    av1_fn_002174f0(av1_g_003fcd48);
                    return 0;
                }
                return take(self, address, self->lift);
            }
        }
    }
    rope = 0;
    get(BODY(self)->rope_query, &rope);
    if (rope) {
        go_to(self, self->swing);
        return 1;
    }
    return 0;
}
