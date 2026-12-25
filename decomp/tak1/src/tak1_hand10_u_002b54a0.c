#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0021ca78(s32 size, s32 align, s32 flags);
extern void *av1_fn_002a43c8(s32 file, s32 index);
extern void av1_fn_002b56d8(void *emitter, const void *def);

typedef struct {
    u16 index;           /* 0x00 */
    u8 pad_02[0xe];
    f32 f10;             /* 0x10 */
    f32 life;            /* 0x14 */
    f32 rate;            /* 0x18 */
    f32 f1c;             /* 0x1c */
    f32 period;          /* 0x20 */
    f32 f24;             /* 0x24 */
    f32 f28;             /* 0x28 */
    f32 f2c;             /* 0x2c */
    s32 burst;           /* 0x30 */
    u8 b34, b35, b36, b37;
} EmitterDef;

typedef struct {
    u8 pad_00[2];
    u8 frames;           /* 0x02 */
} Effect;

typedef struct {
    u8 pad_00[8];
    u32 flags;           /* 0x08 */
    s32 file;            /* 0x0c */
    u8 pad_10[0x28];
    s32 first;           /* 0x38 */
    s32 count;           /* 0x3c */
    s32 capacity;        /* 0x40 */
    u8 pad_44[0xc];
    f32 f50;             /* 0x50 */
    s32 i54;             /* 0x54 */
    f32 life;            /* 0x58 */
    f32 rate;            /* 0x5c */
    s32 i60;             /* 0x60 */
    f32 f64;             /* 0x64 */
    f32 f68;             /* 0x68 */
    s32 i6c;             /* 0x6c */
    f32 f70;             /* 0x70 */
    s32 i74;             /* 0x74 */
    s32 burst;           /* 0x78 */
    f32 period;          /* 0x7c */
    f32 f80;             /* 0x80 */
    s32 lanes[7];        /* 0x84: one array of f32 for each property */
    s32 ia0;             /* 0xa0 */
} Emitter;

#define LANE(e) av1_fn_0021ca78((e)->capacity * 4, 16, 0)

/* Copies an emitter's settings and makes room for the most particles that it can have alive. */
void func_002B54A0(Emitter *e, const EmitterDef *def) {
    const Effect *effect;
    f32 time;
    e->f50 = def->f10;
    e->i54 = def->b34;
    e->life = def->life;
    e->rate = def->rate;
    e->i60 = def->b35;
    e->f64 = def->f1c;
    e->f68 = def->f28;
    e->i6c = def->b36;
    e->f70 = def->f2c;
    e->i74 = def->b37;
    e->burst = def->burst;
    e->period = def->period;
    e->f80 = def->f24;
    effect = (const Effect *)av1_fn_002a43c8(e->file, def->index);
    time = e->life / e->rate + (f32)effect->frames * 0.039215688f;
    e->capacity = e->burst;
    for (; time > 0.0f; time -= e->period) {
        e->capacity += e->burst;
    }
    av1_fn_002b56d8(e, def);
    e->lanes[0] = LANE(e);
    e->lanes[1] = LANE(e);
    e->lanes[2] = LANE(e);
    e->lanes[3] = LANE(e);
    e->lanes[4] = LANE(e);
    e->lanes[5] = LANE(e);
    e->lanes[6] = LANE(e);
    e->first = 0;
    e->count = 0;
    e->flags &= 0xfffffff8U;
    e->ia0 = 0;
}
