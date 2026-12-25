#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct { s32 memory; s32 unk04; s32 unk08; u32 used; u32 last; } Arena;
typedef struct { s32 unk00; s32 unk04; s32 unk08; u32 used; u32 last; s32 unk14; Arena own; s32 arena; } ContactPool;
typedef struct { s32 groups, hits_any, hits_not, skips_any, skips_not; } Filter;
typedef struct {
    s32 bounds[4];
    Filter filter;    /* 0x10 */
    s32 is_mesh;      /* 0x24 */
    s32 unk28;
    s32 meshes;       /* 0x2c */
    s32 vtable;       /* 0x30 */
} Shape;
typedef struct { s32 first; s32 count; u8 owned; u8 pad09[3]; s32 unk0c; } List;
typedef struct { s32 unk00; s32 references; List list; u8 pad18[0x1000]; s32 count; } Contacts;
typedef struct { Shape shape; Contacts contacts; } Ground;
typedef struct { s32 vtable; s32 references; } Listener;
typedef struct { Shape shape; Listener listener; List list; } Water;
typedef struct { s32 vtable; s32 unk04; s32 unk08; } Query;
typedef struct {
    s32 unk0000;
    ContactPool pool;      /* 0x0004 */
    Ground ground;         /* 0x0034 */
    Water water;           /* 0x1084 */
    Query query;           /* 0x10d0 */
    u8 pad10dc[4];
    s32 unk10e0;
    List actors;           /* 0x10e4 */
    s32 references;        /* 0x10f4 */
} World;

extern void av1_fn_00233d48(void *world);
extern u8 av1_g_0040eea0[];
extern u8 av1_g_0040eed0[];
extern u8 av1_g_0040ef10[];
extern u8 av1_g_0040ef40[];
extern u8 av1_g_0040ef70[];
extern u8 av1_g_004144b8[];
extern s32 av1_g_0042c670[1];
extern s32 av1_g_0042c678[1];
extern s32 av1_g_0042c680[1];
extern s32 av1_g_0042c6c8[1];
extern s32 av1_g_0042c760[1];
extern s32 av1_g_0042c764[1];
extern s32 av1_g_0042c768[1];
extern s32 av1_g_0042c76c[1];
extern s32 av1_g_0042c770[1];
extern s32 av1_g_0042c774[1];
extern s32 av1_g_0042c778[1];
extern s32 av1_g_0042c77c[1];

static __inline__ void arena_init(Arena *arena) {
    arena->memory = 0;
    arena->last = 0xffffffffU;
    arena->used = 0;
    arena->unk04 = 0;
    arena->unk08 = 0;
}
/* Points the pool at an arena and starts from the arena's current end. */
static __inline__ void pool_use(ContactPool *pool, Arena *arena) {
    pool->arena = PS2_ADDR(arena);
    pool->unk08 = 0;
    pool->used = arena->used;
    pool->last = arena->last;
    pool->unk14 = 0;
}
static __inline__ void pool_init(ContactPool *pool) {
    arena_init(&pool->own);
    pool->unk00 = 0;
    pool->unk14 = 0;
    pool_use(pool, &pool->own);
}
static __inline__ void list_init(List *list) {
    list->count = 0;
    list->first = 0;
    list->owned = 1;
    list->unk0c = 0;
}
static __inline__ void word_clear(s32 *word) { *word = 0; }
static __inline__ void word_set(s32 *word, const s32 *mask) { *word |= *mask; }
static __inline__ void word_copy(s32 *word, const s32 *from) { *word = *from; }
static __inline__ void filter_init(Filter *filter) {
    word_clear(&filter->groups);
    word_clear(&filter->hits_any);
    word_clear(&filter->hits_not);
    word_clear(&filter->skips_any);
    word_clear(&filter->skips_not);
}
static __inline__ void filter_default(Filter *filter) {
    word_copy(&filter->groups, av1_g_0042c670);
    word_copy(&filter->hits_any, av1_g_0042c6c8);
    word_copy(&filter->hits_not, av1_g_0042c670);
    word_copy(&filter->skips_any, av1_g_0042c670);
    word_copy(&filter->skips_not, av1_g_0042c670);
}
/* A shape starts as a mesh of the default groups. */
static __inline__ void shape_init(Shape *shape, const s32 *x, const s32 *y, const s32 *z, const s32 *radius) {
    shape->vtable = PS2_ADDR(av1_g_004144b8);
    shape->bounds[0] = *x;
    shape->bounds[1] = *y;
    shape->bounds[2] = *z;
    shape->bounds[3] = *radius;
    filter_init(&shape->filter);
    filter_default(&shape->filter);
    shape->is_mesh = 1;
    shape->unk28 = 0;
    shape->meshes = 0;
}
static __inline__ void contacts_init(Contacts *contacts, s32 *references) {
    contacts->unk00 = 0;
    contacts->references = PS2_ADDR(references);
    list_init(&contacts->list);
    contacts->count = 0;
}
static __inline__ void ground_init(Ground *ground, s32 *references) {
    shape_init(&ground->shape, av1_g_0042c760, av1_g_0042c764, av1_g_0042c768, av1_g_0042c76c);
    ground->shape.vtable = PS2_ADDR(av1_g_0040ef70);
    contacts_init(&ground->contacts, references);
    word_set(&ground->shape.filter.groups, av1_g_0042c678);
    ground->shape.meshes = PS2_ADDR(&ground->contacts);
    ground->shape.unk28 = 0;
    ground->shape.is_mesh = 0;
}
static __inline__ void listener_init(Listener *listener) { listener->vtable = PS2_ADDR(av1_g_0040ef40); }
static __inline__ void water_init(Water *water, s32 *references) {
    shape_init(&water->shape, av1_g_0042c770, av1_g_0042c774, av1_g_0042c778, av1_g_0042c77c);
    listener_init(&water->listener);
    water->listener.vtable = PS2_ADDR(av1_g_0040eea0);
    water->shape.vtable = PS2_ADDR(av1_g_0040eed0);
    water->listener.references = PS2_ADDR(references);
    list_init(&water->list);
}
static __inline__ void query_init(Query *query) {
    query->vtable = PS2_ADDR(av1_g_0040ef10);
    query->unk08 = 0;
}
static __inline__ void query_reset(Query *query) { query->unk04 = 0; }

/* Constructs the collision world: its contact pool, its two built-in shapes and its lists. */
s32 func_00232500(World *self) {
    pool_init(&self->pool);
    ground_init(&self->ground, &self->references);
    water_init(&self->water, &self->references);
    query_init(&self->query);
    word_set(&self->water.shape.filter.groups, av1_g_0042c680);
    query_reset(&self->query);
    self->unk10e0 = 0;
    list_init(&self->actors);
    self->references = 1;
    av1_fn_00233d48(self);
    return PS2_ADDR(self);
}
