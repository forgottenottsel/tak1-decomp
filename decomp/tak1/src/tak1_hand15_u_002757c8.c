#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern u8 av1_g_0042ccc4;
extern s32 av1_g_0042ccac;
extern s32 av1_g_0042ccb0;
extern s32 av1_g_0042ccbc;
extern s32 av1_g_0043f8b0[];
extern s32 av1_g_0043f8b8[];
extern s32 av1_g_0043f8c0[];
extern s32 av1_g_0043f8c8[];
extern void av1_fn_0021d2b8(void *memory);
extern void av1_fn_0021d348(s32 memory);
extern void av1_fn_0025d288(s32 self, s32 how);
extern void av1_fn_00268f28(void *shape, s32 how);
extern void av1_fn_00380e38(void *dst, s32 val, u32 len);

/* A growing array of pointers. */
typedef struct {
    s32 items;       /* 0x00 */
    s32 count;       /* 0x04 */
    s32 capacity;    /* 0x08 */
    s32 grow;        /* 0x0c */
    u8 clear;        /* 0x10: zero the room that is freed */
} PtrList;
/* A list that may own the objects in it. */
typedef struct {
    s32 list;        /* 0x00: PtrList */
    s32 owns;        /* 0x04 */
} EffectList;
/* A screen effect. */
typedef struct {
    u8 pad00[0x2c];
    s32 shape;       /* 0x2c */
} Effect;

#define LIST(p) ((PtrList *)PS2_PTR(p))

/* Address of an entry; a negative index means the last one. Null when out of range. */
static __inline__ s32 *list_at(const PtrList *list, s32 index) {
    if (index < 0) index = list->count - 1;
    else if (index >= list->count) return 0;
    return &((s32 *)PS2_PTR(list->items))[index];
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
/* Deletes every effect of a list that owns them. */
static __inline__ void effects_delete_all(EffectList *effects) {
    if (effects->owns) {
        u32 count = LIST(effects->list)->count;
        u32 i;
        for (i = 0; i < count; i++) {
            Effect *effect = effect_at(effects, i);
            if (effect != 0) effect_delete(effect);
        }
    }
}
static __inline__ void list_clear(PtrList *list) {
    if (list->clear && list->items != 0) av1_fn_00380e38(PS2_PTR(list->items), 0, list->capacity * 4);
    list->count = 0;
}
static __inline__ void list_free(PtrList *list) {
    if (list->items != 0) av1_fn_0021d2b8(PS2_PTR(list->items));
    list->count = 0;
    list->capacity = 0;
    list->items = 0;
}
static __inline__ void effects_free(EffectList *effects) {
    effects_delete_all(effects);
    list_clear(LIST(effects->list));
    list_free(LIST(effects->list));
}

/* Shuts the screen effects down: frees the four lists and what goes with them. */
void func_002757C8(void) {
    if (!av1_g_0042ccc4) return;
    av1_g_0042ccc4 = 0;
    effects_free((EffectList *)(void *)av1_g_0043f8c0);
    effects_free((EffectList *)(void *)av1_g_0043f8c8);
    effects_free((EffectList *)(void *)av1_g_0043f8b0);
    effects_free((EffectList *)(void *)av1_g_0043f8b8);
    if (av1_g_0042ccac != 0) {
        s32 object = av1_g_0042ccac;
        s32 vtable = *(s32 *)PS2_PTR(object + 0x18);
        PS2_CALLFN(void, (s32, s32), *(s32 *)PS2_PTR(vtable + 0xc))(object + *(s16 *)PS2_PTR(vtable + 8), 3);
    }
    av1_g_0042ccac = 0;
    if (av1_g_0042ccb0 != 0) av1_fn_0025d288(av1_g_0042ccb0, 3);
    av1_g_0042ccb0 = 0;
    if (av1_g_0042ccbc != 0) av1_fn_0021d348(av1_g_0042ccbc);
    av1_g_0042ccbc = 0;
}
