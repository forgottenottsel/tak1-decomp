#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_gp_00421f38;
extern void av1_fn_0014d430(void *self, f32 seconds);

typedef struct {
    s32 pad00;
    s32 next;             /* 0x04 */
    s32 pad08[2];
    ps2_u128 position;    /* 0x10 */
    u8 pad20[0xb8];
    f32 timer;            /* 0xd8 */
} Pickup;
typedef struct { u8 pad00[0x1c]; s32 pickups; } PickupList;
typedef struct { u8 pad00[0x2c]; s32 pickup_list; } Session;
typedef struct { u8 pad00[0x40]; ps2_u128 position; } Body;
typedef struct { u8 pad00[0xc8]; s32 body; } Node;

static __inline__ ps2_u128 vec_one(void) { ps2_u128 v; PS2_VU0J_ONE(v); return v; }
static __inline__ ps2_u128 vec_sub(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a, b); return r; }
static __inline__ f32 vec_length_sq(ps2_u128 v) {
    ps2_u128 one = vec_one(), acc;
    s32 bits;
    f32 f;
    PS2_VU0J_V3(mul, xyzw, v, v, v);
    PS2_VU0J_ADDAY_T(acc, v);
    PS2_VU0J_MADDZK_T(v, one, acc, v);
    PS2_VU0J_QMFC2(bits, v);
    PS2_FPU_MTC1(f, bits);
    return f;
}

/* Starts the timer of every idle pickup near the object: a short one when it is very close, a longer one when it is near. */
void func_00173368(const Node *self) {
    const Body *body = (const Body *)PS2_PTR(self->body);
    const PickupList *list = (const PickupList *)PS2_PTR(((const Session *)PS2_PTR(av1_gp_00421f38))->pickup_list);

    if (list) {
        Pickup *next = (Pickup *)PS2_PTR(list->pickups);
        while (next) {
            Pickup *pickup = next;
            next = (Pickup *)PS2_PTR(pickup->next);
            if (pickup->timer == 0.0f) {
                f32 distance = vec_length_sq(vec_sub(body->position, pickup->position));
                if (distance < 0.5f) av1_fn_0014d430(pickup, 0.2f);
                else if (distance < 2.25f) av1_fn_0014d430(pickup, 2.0f);
            }
        }
    }
}
