#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_0042ccc4;
extern f32 av1_g_0043f9bc[];
extern s32 av1_g_0043f8b0[];
extern s32 av1_g_0043f8b8[];
extern s32 av1_g_0043f8c0[];
extern s32 av1_g_0043f8c8[];
extern void av1_fn_0021d2b8(void *memory);
extern void av1_fn_00268f28(void *shape, s32 how);
extern void av1_fn_00380d34(void *to, const void *from, s32 size);
extern void av1_fn_00380e38(void *dst, s32 val, u32 len);

/* A growing array of pointers. */
typedef struct {
    s32 items;       /* 0x00 */
    s32 count;       /* 0x04 */
    s32 capacity;    /* 0x08 */
    s32 grow;        /* 0x0c */
    u8 clear;        /* 0x10: zero the room freed by a removal */
} PtrList;
/* A list that may own the objects in it. */
typedef struct {
    s32 list;        /* 0x00: PtrList */
    s32 owns;        /* 0x04 */
} EffectList;
/* Something that fades in, stays for a while and fades out. */
typedef struct {
    f32 fade_in;     /* 0x00: seconds */
    f32 hold;        /* 0x04 */
    f32 fade_out;    /* 0x08 */
    u8 pad0c[8];
    f32 time;        /* 0x14: in the current phase */
    f32 opacity;     /* 0x18 */
    u8 pad1c[0x10];
    s32 shape;       /* 0x2c */
    u8 pad30;
    u8 keep;         /* 0x31: neither fades nor ends */
} Effect;

#define LIST(p) ((PtrList *)PS2_PTR(p))

/* Address of an entry; a negative index means the last one. Null when out of range. */
static __inline__ s32 *list_at(const PtrList *list, s32 index) {
    if (index < 0) index = list->count - 1;
    else if (index >= list->count) return 0;
    return &((s32 *)PS2_PTR(list->items))[index];
}
static __inline__ u8 list_remove(PtrList *list, s32 index) {
    s32 *slot;
    s32 next;
    s32 after;
    if (index < 0) index = list->count - 1;
    else if (index >= list->count) return 0;
    slot = &((s32 *)PS2_PTR(list->items))[index];
    next = index + 1;
    after = list->count - next;
    if (after > 0) av1_fn_00380d34(slot, slot + 1, after * 4);
    list->count--;
    if (list->clear) av1_fn_00380e38(&((s32 *)PS2_PTR(list->items))[list->count], 0, 4);
    return 1;
}
static __inline__ void effect_delete(Effect *effect) {
    s32 shape = effect->shape;
    if (shape != 0) {
        av1_fn_00268f28(PS2_PTR(shape + 0xc), 2);
        av1_fn_0021d2b8(PS2_PTR(shape));
    }
    av1_fn_0021d2b8(effect);
}
static __inline__ Effect *effect_at(const EffectList *effects, s32 index) { return (Effect *)PS2_PTR(*list_at(LIST(effects->list), index)); }
static __inline__ s32 effects_count(const EffectList *effects) { return LIST(effects->list)->count; }
/* Takes an effect out of the list, deleting it when the list owns it. */
static __inline__ u8 effects_remove(EffectList *effects, s32 index) {
    if (effects->owns) {
        const s32 *slot = list_at(LIST(effects->list), index);
        if (slot != 0) {
            Effect *effect = (Effect *)PS2_PTR(*slot);
            if (effect != 0) effect_delete(effect);
        }
    }
    return list_remove(LIST(effects->list), index);
}
/* Moves an effect on through its phases; returns 0 when it has ended. */
static __inline__ u8 effect_update(Effect *effect, f32 seconds) {
    effect->time += seconds;
    if (!effect->keep) {
        if (effect->fade_in < effect->time && effect->fade_in > 0.0f) {
            effect->time -= effect->fade_in;
            effect->fade_in = 0.0f;
        } else if (effect->fade_in == 0.0f && effect->time > effect->hold && effect->hold > 0.0f) {
            effect->time -= effect->hold;
            effect->hold = 0.0f;
        }
        if (effect->fade_in > 0.0f) {
            effect->opacity = 1.0f - (effect->fade_in - effect->time) / effect->fade_in;
        } else if (effect->hold > 0.0f) {
            effect->opacity = 1.0f;
        } else {
            effect->opacity = (effect->fade_out - effect->time) / effect->fade_out;
            if (effect->fade_out < effect->time) return 0;
        }
    }
    return 1;
}
/* Moves all screen effects on by one frame, unless they are switched off. */
void func_00277080(void) {
    f32 seconds;
    s32 i;
    if (!av1_g_0042ccc4) return;
    seconds = av1_g_0043f9bc[0];
    for (i = effects_count((EffectList *)(void *)av1_g_0043f8b0) - 1; i >= 0; i--) {
        Effect *effect = effect_at((EffectList *)(void *)av1_g_0043f8b0, i);
        if (!effect_update(effect, seconds)) effects_remove((EffectList *)(void *)av1_g_0043f8b0, i);
    }
    for (i = effects_count((EffectList *)(void *)av1_g_0043f8b8) - 1; i >= 0; i--) {
        Effect *effect = effect_at((EffectList *)(void *)av1_g_0043f8b8, i);
        if (!effect_update(effect, seconds)) effects_remove((EffectList *)(void *)av1_g_0043f8b8, i);
    }
    for (i = effects_count((EffectList *)(void *)av1_g_0043f8c0) - 1; i >= 0; i--) {
        Effect *effect = effect_at((EffectList *)(void *)av1_g_0043f8c0, i);
        if (!effect_update(effect, seconds)) effects_remove((EffectList *)(void *)av1_g_0043f8c0, i);
    }
    for (i = effects_count((EffectList *)(void *)av1_g_0043f8c8) - 1; i >= 0; i--) {
        Effect *effect = effect_at((EffectList *)(void *)av1_g_0043f8c8, i);
        if (!effect_update(effect, seconds)) effects_remove((EffectList *)(void *)av1_g_0043f8c8, i);
    }
}
