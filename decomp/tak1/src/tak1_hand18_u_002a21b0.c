#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_0028cfa0(s32 owner, s32 flags);
extern void av1_fn_002a2638(s32 slot, s32 list);
extern s32 av1_fn_002a2980(s32 owner);
extern void av1_fn_002a2b00(s32 owner);
extern void av1_fn_002a2c40(s32 owner);
extern void av1_fn_002b4460(s32 owner);
extern void av1_fn_002b44f0(s32 owner);
extern u8 av1_g_00440d10[];

typedef struct {
    s32 data;
    s32 count;
    s32 capacity;
} Array;

typedef struct {
    u8 pad_000[0xc];
    s32 effects;            /* 0x00c */
    u8 pad_010[0x70];
    s32 effect_names[3];    /* 0x080: per owner slot */
    s32 group_names[3];     /* 0x08c */
    s32 emitter_names[3];   /* 0x098 */
    s32 trail_names[3];     /* 0x0a4 */
    s32 light_names[3];     /* 0x0b0 */
    s32 emitters;           /* 0x0bc */
    u8 pad_0c0[0x18];
    s32 queue;              /* 0x0d8 */
    u8 pad_0dc[0x18];
    s32 trails;             /* 0x0f4 */
    u8 pad_0f8[0x1c];
    s32 owners[3];          /* 0x114 */
    s32 textures[3];        /* 0x120 */
    u8 pad_12c[0xc];
    s32 lists[5];           /* 0x138: arrays sorted by name */
    s32 steps[5];           /* 0x14c: where a search of each starts */
    u8 pad_160[0xc0];
} EffectPools;

#define POOLS ((EffectPools *)(void *)av1_g_00440d10)
#define LIST(i) ((Array *)PS2_PTR(POOLS->lists[i]))

/* Sets the first step of a search in a list: the smallest power of two above the number of entries. */
static __inline__ void set_step(s32 i) {
    const Array *array = LIST(i);
    if (array->count == 0) {
        POOLS->steps[i] = 0;
    } else {
        POOLS->steps[i] = 1;
        while (POOLS->steps[i] <= array->count) POOLS->steps[i] *= 2;
    }
}

/* Lets go of an owner: stops its effects, drops its names from the lists and gives its slot back. */
void func_002A21B0(s32 owner) {
    s32 slot = av1_fn_002a2980(owner);
    if (slot == 3) return;
    av1_fn_002a2b00(owner);
    av1_fn_002a2c40(owner);
    av1_fn_002b44f0(owner);
    av1_fn_002b4460(owner);
    av1_fn_002a2638(slot, POOLS->lists[0]);
    av1_fn_002a2638(slot, POOLS->lists[1]);
    av1_fn_002a2638(slot, POOLS->lists[2]);
    av1_fn_002a2638(slot, POOLS->lists[3]);
    av1_fn_002a2638(slot, POOLS->lists[4]);
    set_step(0);
    set_step(1);
    set_step(2);
    set_step(3);
    set_step(4);
    av1_fn_0028cfa0(owner, 0);
    POOLS->owners[slot] = 0;
    POOLS->textures[slot] = 0;
}
