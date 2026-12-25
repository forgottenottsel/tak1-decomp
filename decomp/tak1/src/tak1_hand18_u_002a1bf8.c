#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0021d098(s32 memory);
extern void av1_fn_0021d2b8(s32 memory);
extern void av1_fn_002a21b0(s32 owner);
extern void av1_fn_00380e38(void *to, s32 value, s32 size);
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

static __inline__ void array_clear(Array *array) {
    if (array->data != 0) av1_fn_0021d2b8(array->data);
    array->count = 0;
    array->capacity = 0;
    array->data = 0;
}

static __inline__ void array_delete(Array *array) {
    if (array != 0) {
        if (array->data != 0) av1_fn_0021d2b8(array->data);
        av1_fn_0021d2b8(PS2_ADDR(array));
    }
}

/* Shuts the effect system down: lets go of its owners and frees all its memory. */
void func_002A1BF8(void) {
    s32 i;
    if (POOLS->effects == 0) return;
    for (i = 0; i < 3; i++) {
        if (POOLS->owners[i] != 0) av1_fn_002a21b0(POOLS->owners[i]);
    }
    av1_fn_0021d098(POOLS->effects);
    av1_fn_0021d098(POOLS->emitters);
    av1_fn_0021d098(POOLS->queue);
    av1_fn_0021d098(POOLS->trails);
    array_clear(LIST(0));
    array_clear(LIST(1));
    array_clear(LIST(2));
    array_clear(LIST(3));
    array_clear(LIST(4));
    POOLS->steps[0] = 0;
    POOLS->steps[1] = 0;
    POOLS->steps[2] = 0;
    POOLS->steps[3] = 0;
    POOLS->steps[4] = 0;
    array_delete(LIST(0));
    array_delete(LIST(1));
    array_delete(LIST(2));
    array_delete(LIST(3));
    array_delete(LIST(4));
    av1_fn_00380e38(POOLS, 0, sizeof(EffectPools));
}
