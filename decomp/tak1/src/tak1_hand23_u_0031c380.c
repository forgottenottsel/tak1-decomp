#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* Scratch memory that hands out blocks from one end; blocks know their neighbours by offset. */
typedef struct {
    s32 base;     /* 0x00 */
    s32 pad04;
    s32 capacity; /* 0x08 */
    s32 next;     /* 0x0c: where the next block goes */
    u32 last;     /* 0x10: the newest block */
    s32 limit;    /* 0x14 */
    u8 pad18[0x14];
    s32 parent;   /* 0x2c */
} Pool;

/* The list of things found touching an object; starts with the header of its pool block. */
typedef struct {
    s32 pool;       /* 0x00: 0 when it came from the heap */
    u32 prevBlock;  /* 0x04 */
    s32 nextBlock;  /* 0x08 */
    s32 end;        /* 0x0c */
    s32 vtable;     /* 0x10 */
    u8 pad14[0xc];
    s32 first;      /* 0x20 */
    u8 pad24[0xc];
} Contacts;

typedef struct { s16 adjust; s16 index; s32 call; } Method;
typedef struct { u8 pad00[4]; Pool pool; } Collider;

typedef struct { ps2_u128 xyz; } Vector;
typedef struct { Vector start, span; } Line;
typedef struct {
    s32 active; u8 pad04[0xc]; Line line; s32 filter; f32 nearest; f32 farthest; u8 pad3c[8]; u8 found;
    u8 pad45[0xb];
} Ray;
typedef struct { u8 pad00[0x24]; s32 count; u8 pad28[4]; s32 items; } Group;
typedef struct { s32 vtable; s32 ray; } Shape;
/* Keeps the memory of the group for as long as the query lives. */
typedef struct { s32 block, outer, inner, top; u32 last; } Scope;
/* What a collision search looks for, and the ray it looks along. */
typedef struct {
    s32 kinds[4];
    s32 groups, hits_any, hits_not, skips_any, skips_not;
    s32 many;   /* 0x24 */
    s32 only;   /* 0x28 */
    s32 target; /* 0x2c */
    s32 vtable; /* 0x30 */
    u8 has_ray; /* 0x34 */
    Shape shape;
    s32 group;  /* 0x40 */
    u8 owns_group;
    Scope scope; /* 0x48 */
    Ray ray;    /* 0x60 */
} Query;
typedef struct { u8 pad00[0x40]; Vector position; } Actor;

extern const s32 av1_g_0042c7a0;
extern const s32 av1_g_0042c7a4;
extern const s32 av1_g_0042c7a8;
extern const s32 av1_g_0042c7ac;
extern const s32 av1_g_0042c670;
extern const s32 av1_g_0042c688;
extern const s32 av1_g_0042c6c8;
extern const s32 av1_g_0042c6a8;
extern const s32 av1_g_0042863c;
extern const s32 av1_g_0042864c;
extern const s32 av1_g_00428650;
extern const s32 av1_g_0042865c;
extern const s32 av1_g_00428660;
extern const s32 av1_g_00428664;
extern const s32 av1_g_00428668;
extern s32 av1_g_0042861c;
extern u8 av1_g_00408d90[];
extern u8 av1_g_00408e80[];
extern u8 av1_g_0040ee38[];
extern u8 av1_g_0041ce80[];
extern s32 av1_fn_0021d158(s32 size);
extern void av1_fn_00233d58(s32 collider, s32 contacts, s32 pool, s32 query);
extern void av1_fn_0020d1c8(void *query, s32 how);

/* One word of flags of a query. */
typedef struct { s32 bits; } Flags;
#define FLAGS(global) (((const Flags *)(const void *)&(global))->bits)
#define NO_BLOCK 0xffffffffU
#define METHOD(vtable, offset) ((const Method *)PS2_PTR((vtable) + (offset)))
#define BLOCK(pool, offset) ((Contacts *)PS2_PTR((pool)->base + (offset)))

static __inline__ void pool_open(Pool *pool) {
    const Pool *parent = (const Pool *)PS2_PTR(pool->parent);
    s32 capacity = pool->capacity;
    pool->next = parent->next;
    pool->last = parent->last;
    pool->limit = capacity;
}

static __inline__ Contacts *pool_take(Pool *pool, s32 size) {
    Contacts *block;
    if (!((u32)(pool->next + size) < (u32)pool->limit)) return 0;
    block = BLOCK(pool, pool->next);
    block->prevBlock = pool->last;
    pool->last = pool->next;
    pool->next = pool->next + size;
    block->nextBlock = pool->next;
    block->end = pool->next;
    return block;
}

static __inline__ void contacts_init(Contacts *c, s32 pool) {
    c->pool = pool;
    c->first = 0;
    c->vtable = PS2_ADDR(av1_g_00408d90);
}

static __inline__ Contacts *contacts_new(Pool *pool) {
    if (pool != 0) {
        Contacts *c = pool_take(pool, sizeof(Contacts));
        if (c != 0) contacts_init(c, PS2_ADDR(pool));
        return c;
    } else {
        Contacts *c = (Contacts *)PS2_PTR(av1_fn_0021d158(sizeof(Contacts)));
        contacts_init(c, 0);
        return c;
    }
}

static __inline__ void contacts_destroy(Contacts *c, s32 how) {
    const Method *m = METHOD(c->vtable, 8);
    PS2_CALLFN(void, (s32, s32), m->call)(PS2_ADDR(c) + m->adjust, how);
}

static __inline__ void contacts_delete(Contacts *c) {
    if (c->pool != 0) {
        Pool *pool;
        contacts_destroy(c, 2);
        pool = (Pool *)PS2_PTR(c->pool);
        if (c->end == pool->next) {
            pool->last = c->prevBlock;
            if (pool->last == NO_BLOCK) {
                pool->next = 0;
            } else {
                Contacts *prev = BLOCK(pool, pool->last);
                pool->next = prev->end;
                prev->nextBlock = pool->next;
            }
        } else {
            BLOCK(pool, c->nextBlock)->prevBlock = c->prevBlock;
            if (c->prevBlock != NO_BLOCK) BLOCK(pool, c->prevBlock)->nextBlock = c->nextBlock;
        }
    } else {
        contacts_destroy(c, 3);
    }
}

/* Everything the collider finds that meets the query, or 0. */
static __inline__ Contacts *find_contacts(Collider *collider, s32 query) {
    Pool *pool = &collider->pool;
    Contacts *found;
    found = contacts_new(pool);
    if (found == 0) return 0;
    av1_fn_00233d58(PS2_ADDR(collider), PS2_ADDR(found), PS2_ADDR(pool), query);
    if (found->first == 0) {
        contacts_delete(found);
        found = 0;
    }
    return found;
}

static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 t;
    PS2_MMI_PEXTLW_NV(t, z, x);
    PS2_MMI_PEXTLW_NV(t, y, t);
    return t;
}
static __inline__ void set_y(Vector *v, f32 y) { PS2_VU0J_SETI_K(y, v->xyz, y); }
static __inline__ void set_bits(s32 *filter, s32 value, s32 mask) { *filter = (*filter & ~mask) | (value & mask); }

static __inline__ void shape_init(Shape *s) { s->vtable = PS2_ADDR(av1_g_00408e80); s->ray = 0; }
static __inline__ void shape_set_ray(Shape *s, const Ray *ray) { s->ray = PS2_ADDR(ray); }
static __inline__ void scope_init(Scope *s) { s->block = 0; s->outer = 0; s->inner = 0; s->top = 0; s->last = NO_BLOCK; }
/* A search along nothing yet. */
static __inline__ void search_init(Query *q) {
    q->kinds[0] = FLAGS(av1_g_0042c7a0);
    q->kinds[1] = FLAGS(av1_g_0042c7a4);
    q->kinds[2] = FLAGS(av1_g_0042c7a8);
    q->kinds[3] = FLAGS(av1_g_0042c7ac);
    q->groups = FLAGS(av1_g_0042c670);
    q->hits_any = FLAGS(av1_g_0042c6c8);
    q->hits_not = FLAGS(av1_g_0042c670);
    q->skips_any = FLAGS(av1_g_0042c670);
    q->skips_not = FLAGS(av1_g_0042c670);
    q->many = 1;
    q->only = 0;
    q->target = 0;
    q->vtable = PS2_ADDR(av1_g_0040ee38);
    shape_init(&q->shape);
    scope_init(&q->scope);
    q->group = 0;
    q->owns_group = 0;
    q->groups |= FLAGS(av1_g_0042c688);
    q->many = 1;
}
static __inline__ void line_init(Line *line) {
    PS2_MMI_ZERO_NV(line->start.xyz);
    line->span.xyz = vector(1.0f, 0.0f, 0.0f);
}
static __inline__ void ray_init(Ray *ray) {
    s32 filter = 0;

    line_init(&ray->line);
    ray->active = 1;
    ray->nearest = 0.0f;
    ray->farthest = 1.0f;
    set_bits(&filter, av1_g_0042864c, av1_g_00428664);
    set_bits(&filter, av1_g_0042863c, av1_g_00428660);
    set_bits(&filter, av1_g_00428650, av1_g_00428668);
    ray->filter = filter;
    ray->found = 0;
}
/* Notes whether the group to search holds several things, one, or none. */
static __inline__ void query_count(Query *q) {
    const Group *group = (const Group *)PS2_PTR(q->group);

    if (group == 0) {
        q->many = 0;
        q->only = 0;
    } else {
        s32 count = group->count;

        if (count >= 2) {
            q->many = 1;
        } else {
            q->many = 0;
            if (count == 1) q->only = *(const s32 *)PS2_PTR(group->items);
            else q->only = 0;
        }
    }
}
static __inline__ void query_init(Query *q) {
    search_init(q);
    q->vtable = PS2_ADDR(av1_g_0041ce80);
    q->has_ray = 0;
    q->only = 0;
    ray_init(&q->ray);
    q->many = 0;
    q->has_ray = 1;
    q->target = PS2_ADDR(&q->ray);
    shape_set_ray(&q->shape, &q->ray);
}

static __inline__ void ray_set_filter(Ray *ray, s32 value, s32 mask) { ray->filter = (ray->filter & ~mask) | (value & mask); }

static __inline__ ps2_u128 copied(ps2_u128 v) {
    ps2_u128 r;
    PS2_VU0J_V2(move, xyzw, r, v);
    return r;
}
static __inline__ ps2_u128 with_y(ps2_u128 v, ps2_u128 y) {
    PS2_VU0J_VBCK_VF0(add, x, y, v, y);
    return v;
}
static __inline__ ps2_u128 plus_y(f32 d, ps2_u128 v) {
    ps2_u128 h;
    PS2_VU0J_QMTC2(h, d);
    PS2_VU0J_VBCK(add, y, x, h, h, v);
    return h;
}
/* Moves a point up. */
static __inline__ void lift(Vector *v, f32 d) { v->xyz = with_y(copied(v->xyz), plus_y(d, v->xyz)); }
static __inline__ ps2_u128 scaled(ps2_u128 v, f32 by) {
    ps2_u128 k;
    PS2_VU0J_QMTC2(k, by);
    PS2_VU0J_VBC(mul, x, xyzw, v, v, k);
    return v;
}
static __inline__ ps2_u128 sum(ps2_u128 a, ps2_u128 b) {
    PS2_VU0J_V3(add, xyzw, a, a, b);
    return a;
}
/* Is the ground missing `distance` ahead of the actor in a level direction? Flattens the direction. */
s32 func_0031C380(const Actor *self, Vector *direction, f32 distance) {
    Query query;
    Ray *ray;
    s32 missing;

    set_y(direction, 0.0f);
    pool_open(&((Collider *)PS2_PTR(av1_g_0042861c))->pool);
    query_init(&query);
    query_count(&query);
    ray = &query.ray;
    query.skips_any = FLAGS(av1_g_0042c6a8);
    ray_set_filter(ray, av1_g_0042865c, av1_g_00428668);
    query.ray.line.start.xyz = sum(self->position.xyz, scaled(direction->xyz, distance));
    lift(&query.ray.line.start, 0.1f);
    query.ray.line.span.xyz = vector(0.0f, -0.5f, 0.0f);
    missing = find_contacts((Collider *)PS2_PTR(av1_g_0042861c), PS2_ADDR(&query)) == 0;
    av1_fn_0020d1c8(&query, 2);
    return missing;
}
