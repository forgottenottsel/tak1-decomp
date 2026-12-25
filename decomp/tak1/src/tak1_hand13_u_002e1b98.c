#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_0043f9a0[];
extern s32 av1_fn_002e1ea0(void *, void *);
extern void av1_fn_002e4690(void *, s32);

typedef struct {
    s16 offset;
    s16 index;
    s32 code;
} Method;

typedef struct {
    u8 pad_00[0xc8];
    Method keep;        /* 0xc8 */
    Method move;        /* 0xd0 */
    Method finish;      /* 0xd8 */
    Method skip;        /* 0xe0 */
} BodyMethods;

typedef struct {
    u8 pad_00[0x30];
    s32 methods; /* 0x030 */
    u8 pad_34[0x6c];
    f32 longest_step;   /* 0x0a0 */
    u8 pad_a4[0x13c];
    u8 trying;          /* 0x1e0 */
} Body;

typedef struct Link {
    s32 body; /* Body * */
    u8 pad_04[0x10];
    s32 next;  /* 0x14 */
} Link;

typedef struct {
    s32 bodies; /* Link * */
} World;

typedef struct {
    u8 pad_00[0x1c];
    f32 step;           /* 0x1c: seconds since the last frame */
} Clock;

enum { HIT_NONE, HIT_TOUCHING, HIT_TOO_DEEP };

#define BODY_CALL(b, m, t) \
    PS2_CALLFN(void, (void *, f32), ((const BodyMethods *)PS2_PTR(((Body *)PS2_PTR((b)))->methods))->m.code)((u8 *)PS2_PTR((b)) + ((const BodyMethods *)PS2_PTR(((Body *)PS2_PTR((b)))->methods))->m.offset, t)

static __inline__ void body_try(Body *b) {
    PS2_CALLFN(void, (void *), ((const BodyMethods *)PS2_PTR(b->methods))->keep.code)((u8 *)b + ((const BodyMethods *)PS2_PTR(b->methods))->keep.offset);
    b->trying = 1;
}

/* Moves all bodies on by one frame. Each step is halved again and again until the bodies just touch. */
void func_002E1B98(World *self) {
    const Link *link;
    f32 step = 100.0f;
    f32 frame;
    f32 time;

    for (link = (Link *)PS2_PTR(self->bodies); link != 0; link = (struct Link *)PS2_PTR(link->next)) {
        f32 longest = ((Body *)PS2_PTR(link->body))->longest_step;
        if (longest < step) {
            step = longest;
        }
    }
    frame = ((const Clock *)(const void *)av1_g_0043f9a0)->step;
    time = 0.0f;
    do {
        f32 start = time;
        f32 low, high, moved;

        time += step;
        if (frame < time) {
            time = frame;
        }
        for (link = (Link *)PS2_PTR(self->bodies); link != 0; link = (struct Link *)PS2_PTR(link->next)) {
            body_try((Body *)PS2_PTR(link->body));
        }
        low = start;
        high = time;
        for (;;) {
            s32 hit;
            s32 contact;

            moved = time - start;
            for (link = (Link *)PS2_PTR(self->bodies); link != 0; link = (struct Link *)PS2_PTR(link->next)) {
                BODY_CALL(link->body, move, moved);
            }
            hit = HIT_NONE;
            contact = 0;
            if (moved > 0.0f) {
                hit = av1_fn_002e1ea0(self, &contact);
            }
            if ((hit == HIT_NONE && time >= high) || hit == HIT_TOUCHING) {
                for (link = (Link *)PS2_PTR(self->bodies); link != 0; link = (struct Link *)PS2_PTR(link->next)) {
                    ((Body *)PS2_PTR(link->body))->trying = 0;
                }
                if (contact != 0) {
                    av1_fn_002e4690(self, contact);
                }
                break;
            }
            if (high - low <= 0.01f) {
                for (link = (Link *)PS2_PTR(self->bodies); link != 0; link = (struct Link *)PS2_PTR(link->next)) {
                    ((Body *)PS2_PTR(link->body))->trying = 0;
                }
                for (link = (Link *)PS2_PTR(self->bodies); link != 0; link = (struct Link *)PS2_PTR(link->next)) {
                    BODY_CALL(link->body, finish, moved);
                }
                moved = frame - time;
                for (link = (Link *)PS2_PTR(self->bodies); link != 0; link = (struct Link *)PS2_PTR(link->next)) {
                    BODY_CALL(link->body, skip, moved);
                }
                return;
            }
            if (hit == HIT_TOO_DEEP) {
                high = time;
            } else {
                low = time;
            }
            time = (low + high) * 0.5f;
        }
        for (link = (Link *)PS2_PTR(self->bodies); link != 0; link = (struct Link *)PS2_PTR(link->next)) {
            BODY_CALL(link->body, finish, moved);
        }
    } while (time < frame);
}
