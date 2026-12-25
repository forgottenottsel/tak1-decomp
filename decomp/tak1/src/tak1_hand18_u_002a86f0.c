#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0028e020(s32 list, s32 index);
extern f32 av1_fn_002a7b08(f32 value, s32 spread); /* moves a value at random within its spread */
extern s32 av1_fn_002a8150(s32 bank, s32 kind, s32 id, s32 place, s32 target, s32 direction, s32 live,
                           s32 size_spread, s32 rate_spread, s32 fixed, s32 list, s32 view, f32 near, f32 far, f32 size, f32 rate,
                           f32 follow, f32 reach, f32 life, f32 limit, f32 start, f32 delay, f32 shape0, f32 shape1, f32 shape2,
                           f32 shape3, f32 shape4);
extern void av1_fn_002a8aa0(s32 effect, s32 target, f32 amount, f32 angle);
extern u8 av1_g_00440d10[];
extern f32 av1_g_0042b860;

/* How an effect is stored in its bank: small whole numbers for fractions of a range. */
typedef struct {
    u16 id;                 /* 0x00 */
    u8 kind;                /* 0x02 */
    u8 rate;                /* 0x03 */
    u8 rate_spread;         /* 0x04 */
    u8 flags;               /* 0x05 */
    u8 follow;              /* 0x06 */
    u8 amount;              /* 0x07 */
    s16 angle;              /* 0x08 */
    u16 reach;              /* 0x0a */
    u16 limit;              /* 0x0c */
    u16 start;              /* 0x0e */
    u16 size;               /* 0x10 */
    u8 size_spread;         /* 0x12 */
    u8 near;                /* 0x13 */
    u8 far;                 /* 0x14 */
    u8 life;                /* 0x15 */
    u8 life_spread;         /* 0x16 */
    u8 delay;               /* 0x17 */
    u16 shape0;             /* 0x18 */
    u16 shape1;             /* 0x1a */
    u16 shape3;             /* 0x1c */
    u8 shape2;              /* 0x1e */
    u8 shape4;              /* 0x1f */
} Recipe;

typedef struct {
    s32 pad_00;
    s32 flags;              /* 0x04 */
    u8 pad_08[0x4c];
    s32 target;             /* 0x54 */
    u8 pad_58[0xd8];
} Effect;

typedef struct {
    u8 pad_00[0x98];
    s32 banks[9];           /* 0x98 */
    s32 effects;            /* 0xbc */
} System;

#define SYSTEM ((System *)(void *)av1_g_00440d10)

enum { KEEP_RATE_SPREAD = 1, KEEP_SIZE_SPREAD = 2, FOLLOWS_TARGET = 4 };
enum { HAS_TARGET = 0x20 };
enum { KIND_TURNING = 1, KIND_AIMED = 4 };

#define BYTE_TO(n, most) ((f32)(n) * ((most) * (1.0f / 255.0f)))
#define SHORT_TO(n, most) ((f32)(n) * ((most) * (1.0f / 65535.0f)))

/* Starts the effect that a bank describes. Returns its handle, or 0. */
s32 func_002A86F0(s32 bank, s32 index, s32 place, s32 target, s32 direction, s32 live, s32 aim, s32 fixed, u16 list, s32 view) {
    const Recipe *r;
    f32 life, size, rate;
    s32 size_spread, rate_spread, effect;
    Effect *e;

    if (PS2_ADDR(SYSTEM->banks) == 0) return 0;
    r = (const Recipe *)PS2_PTR(av1_fn_0028e020(SYSTEM->banks[bank], index));
    life = av1_fn_002a7b08(BYTE_TO(r->life, 30.0f), r->life_spread);
    size = SHORT_TO(r->size, 100.0f);
    size_spread = r->size_spread;
    if (!(r->flags & KEEP_SIZE_SPREAD)) {
        size = av1_fn_002a7b08(size, size_spread);
        size_spread = 0;
    }
    if (r->rate == 0) return 0;
    rate = BYTE_TO(r->rate, 10.0f);
    rate_spread = r->rate_spread;
    if (!(r->flags & KEEP_RATE_SPREAD)) {
        rate = av1_fn_002a7b08(rate, rate_spread);
        rate_spread = 0;
    }
    effect = av1_fn_002a8150(bank, r->kind, r->id, place, target, direction, live, size_spread, rate_spread, fixed, list, view,
        (f32)r->near * 0.01f, (f32)r->far * 0.01f, size, rate, BYTE_TO(r->follow, 10.0f), SHORT_TO(r->reach, 1000.0f), life, SHORT_TO(r->limit, 1000.0f),
        SHORT_TO(r->start, 1000.0f), BYTE_TO(r->delay, 10.0f), SHORT_TO(r->shape0, 1000.0f), SHORT_TO(r->shape1, 1000.0f), BYTE_TO(r->shape2, 10.0f),
        SHORT_TO(r->shape3, 1000.0f), BYTE_TO(r->shape4, 10.0f));
    if (effect == 0) return 0;
    e = &((Effect *)PS2_PTR(SYSTEM->effects))[effect & 0xffff];
    if (e->target != 0 && (r->flags & FOLLOWS_TARGET)) e->flags |= HAS_TARGET;
    if (r->kind == KIND_TURNING || r->kind == KIND_AIMED) {
        av1_fn_002a8aa0(effect, aim, BYTE_TO(r->amount, 50.0f), (f32)r->angle * (av1_g_0042b860 * 10000.0f * (1.0f / 32767.0f)));
    }
    return effect;
}
