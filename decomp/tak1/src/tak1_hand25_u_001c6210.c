#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* A pointer to a member function, and an object that calls one on its target. */
typedef struct { u8 bytes[8]; } Method;
typedef struct {
    s32 vtable;
    s32 target;
    Method method;
} Callback;

#define METHOD(global) (*(const Method *)(const void *)(global))

typedef struct {
    s32 items;
    s32 count;
    s32 capacity;
    s32 grow_by;
    u8 is_shared;
    u8 is_sorted;
} List;

typedef struct { s32 list; s32 current; } ListHolder;

typedef struct {
    Callback on_hide;     /* 0x00 */
    Callback on_show;     /* 0x10 */
    Callback on_launch;   /* 0x20 */
    Callback on_collide;  /* 0x30 */
    u8 model[0x1fc];      /* 0x40 */
    s32 unk23c;
    ps2_u128 offset;      /* 0x240 */
    f32 scale;            /* 0x250 */
    u8 unk254;
    u8 is_visible;        /* 0x255 */
    u8 pad256[0x1e];
    ListHolder attachments; /* 0x274 */
    s32 owner;            /* 0x27c */
} Weapon;

extern u8 av1_g_00401608[];
extern const u8 av1_g_00425fc8[];
extern const u8 av1_g_00425fe0[];
extern const u8 av1_g_00425ff8[];
extern const u8 av1_g_00426010[];
extern const char av1_g_00425fd0[]; /* "WeaponHide" */
extern const char av1_g_00425fe8[]; /* "WeaponShow" */
extern const char av1_g_00426000[]; /* "WeaponLaunch" */
extern const char av1_g_003fc508[]; /* "WeaponEnableCollision" */
extern void *av1_fn_00380e38(void *dst, s32 val, u32 len);
extern void av1_fn_001514f0(void *model, s32);
extern s32 av1_fn_0021d158(s32 size);
extern s32 av1_fn_0021d208(s32 size);
extern s32 av1_fn_001be138(s32 owner, void *callback, const char *event, s32);

/* A callback that calls nothing; none receives the cleared method. */
static __inline__ void callback_init(Callback *c, Method *none) {
    c->vtable = PS2_ADDR(av1_g_00401608);
    av1_fn_00380e38(none, 0, sizeof(*none));
    c->target = 0;
    c->method = *none;
}

/* Has the callback call a method of the target. */
static __inline__ void callback_set(Callback *c, s32 target, const Method *method) {
    c->target = target;
    c->method = *method;
}

static __inline__ void list_init(List *list, s32 items, s32 capacity) {
    list->items = items;
    list->capacity = capacity;
    list->grow_by = capacity;
    list->is_shared = 0;
    list->is_sorted = 0;
    list->count = 0;
}

static __inline__ void holder_init(ListHolder *holder, s32 capacity) {
    List *list = (List *)PS2_PTR(av1_fn_0021d158(sizeof(List)));
    s32 items = av1_fn_0021d208(capacity * 4);
    holder->list = PS2_ADDR(list);
    list_init(list, items, capacity);
    holder->current = 0;
}

/* A weapon in its owner's hand: ready to be hidden, shown and launched by the owner's animation events. */
u8 * func_001C6210(u8 *memory, s32 owner) {
    Weapon *self = (Weapon *)memory;
    Method no_hide, no_show, no_launch, no_collide, handler;

    callback_init(&self->on_hide, &no_hide);
    callback_init(&self->on_show, &no_show);
    callback_init(&self->on_launch, &no_launch);
    callback_init(&self->on_collide, &no_collide);
    av1_fn_001514f0(self->model, 0);
    holder_init(&self->attachments, 8);
    handler = METHOD(av1_g_00425fc8);
    self->unk23c = 1;
    self->is_visible = 1;
    self->scale = 1.0f;
    self->owner = owner;
    PS2_MMI_ZERO_NV(self->offset);
    callback_set(&self->on_hide, PS2_ADDR(self), &handler);
    av1_fn_001be138(self->owner, &self->on_hide, av1_g_00425fd0, 0);
    handler = METHOD(av1_g_00425fe0);
    callback_set(&self->on_show, PS2_ADDR(self), &handler);
    av1_fn_001be138(self->owner, &self->on_show, av1_g_00425fe8, 0);
    handler = METHOD(av1_g_00425ff8);
    callback_set(&self->on_launch, PS2_ADDR(self), &handler);
    av1_fn_001be138(self->owner, &self->on_launch, av1_g_00426000, 0);
    handler = METHOD(av1_g_00426010);
    callback_set(&self->on_collide, PS2_ADDR(self), &handler);
    av1_fn_001be138(self->owner, &self->on_collide, av1_g_003fc508, 0);
    return memory;
}
