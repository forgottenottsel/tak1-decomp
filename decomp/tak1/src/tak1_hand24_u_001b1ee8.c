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
typedef struct { u8 pad00[0x40]; Vector position; } Target;
typedef struct { ps2_u128 q; } Number; /* the game's own number: an f32 in the low lane of a quadword */

typedef struct {
    u8 pad000[0x10];
    s32 target;      /* 0x010: Target */
    f32 height;      /* 0x014 */
    u8 pad018[0x18];
    Vector position; /* 0x030 */
    u8 pad040[0x20];
    Vector focus;    /* 0x060 */
    u8 pad070[0x141];
    u8 is_released;  /* 0x1b1 */
    u8 pad1b2[0x26];
    f32 still;       /* 0x1d8: for how long the target has not moved */
    u8 pad1dc[4];
    Vector last;     /* 0x1e0: where the target was */
    u8 is_turning;   /* 0x1f0 */
} Camera;

/* What one controller sends. */
typedef struct {
    u8 pad00[0x34];
    f32 x, y;        /* 0x34 */
    u8 pad3c[0x30];
    u8 is_connected; /* 0x6c */
} Pad;
typedef struct { u8 pad00[0x1c]; f32 step; } Clock;

extern const s32 av1_g_0042c7a0;
extern const s32 av1_g_0042c7a4;
extern const s32 av1_g_0042c7a8;
extern const s32 av1_g_0042c7ac;
extern const s32 av1_g_0042c670;
extern const s32 av1_g_0042c688;
extern const s32 av1_g_0042c6c8;
extern const s32 av1_g_0042c6d8;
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
extern s32 av1_g_0042a8fc;  /* the controllers, which start with their vtable */
extern u8 av1_g_0043f9a0[]; /* the clock of the game */
extern void av1_fn_001b1bb0(void *self, f32 angle, f32 time);
extern void av1_fn_001b1e70(void *self);
extern void av1_fn_001b2620(void *self);
extern f32 av1_fn_002249f8(void *self, f32 height);
extern void av1_fn_00224c70(void *self, void *view);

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
    q->only = 0;
    q->has_ray = 0;
    q->vtable = PS2_ADDR(av1_g_0041ce80);
    ray_init(&q->ray);
    q->many = 0;
    q->has_ray = 1;
    q->target = PS2_ADDR(&q->ray);
    shape_set_ray(&q->shape, &q->ray);
}

static __inline__ void ray_set_filter(Ray *ray, s32 value, s32 mask) { ray->filter = (ray->filter & ~mask) | (value & mask); }

static __inline__ ps2_u128 minus(ps2_u128 a, ps2_u128 b) { PS2_VU0J_V3(sub, xyzw, a, a, b); return a; }
static __inline__ f32 length_squared(ps2_u128 v) {
    ps2_u128 one, squares, sum;
    PS2_VU0J_ACC(acc);
    f32 r;
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_ADDAY_H(acc, squares);
    PS2_VU0J_MADDZ_H(sum, one, acc, squares);
    PS2_MMI_W0_F(r, sum);
    return r;
}
static __inline__ Number vec_length(ps2_u128 v) {
    f32 length;
    Number n;
    PS2_FPU_SQRT_S(length, length_squared(v));
    PS2_FPU_MFC1_Q(n.q, length);
    return n;
}
static __inline__ f32 value(Number n) { f32 f; PS2_MMI_W0_F(f, n.q); return f; }
static __inline__ void scale(ps2_u128 *v, f32 by) {
    ps2_u128 q;
    PS2_VU0J_QMTC2(q, by);
    PS2_VU0J_VBC(mul, x, xyzw, *v, *v, q);
}
static __inline__ void normalize(ps2_u128 *v) { scale(v, 1.0f / value(vec_length(*v))); }

#define CLOCK ((const Clock *)(const void *)av1_g_0043f9a0)

static __inline__ const Pad *pad_state(s32 pads, s32 player) {
    const Method *m = METHOD(*(const s32 *)PS2_PTR(pads), 0x28);
    return (const Pad *)PS2_PTR(PS2_CALLFN(s32, (s32, s32), m->call)(pads + m->adjust, player));
}
static __inline__ f32 pad_x(const Pad *pad) { return pad->is_connected ? pad->x : 0.0f; }
static __inline__ f32 pad_y(const Pad *pad) { return pad->is_connected ? pad->y : 0.0f; }

/* Turns and raises the camera with the stick. Something between it and what it looks at, or a target that stands
 * still for two seconds, sends it round to the back of the target. */
void func_001B1EE8(Camera *self, void *view) {
    Query query;
    const Pad *pad;
    Ray *ray;
    f32 step, turn, rise;
    ps2_u128 span, position;

    if (self->is_released) {
        av1_fn_001b1e70(self);
        self->is_released = 0;
    }
    pad = pad_state(av1_g_0042a8fc, 0);
    turn = pad_x(pad);
    rise = pad_y(pad);
    step = CLOCK->step;
    rise = rise * step * 2.0f;
    self->height += rise;
    (void)av1_fn_002249f8(self, self->height + rise);
    turn *= step * 10.0f;
    if (turn != 0.0f) av1_fn_001b1bb0(self, turn, 3.0f);
    av1_fn_00224c70(self, view);

    query_init(&query);
    query_count(&query);
    ray = &query.ray;
    span = minus(self->position.xyz, self->focus.xyz);
    normalize(&span);
    query.hits_any = FLAGS(av1_g_0042c6d8);
    ray->line.start.xyz = self->position.xyz;
    ray->line.span.xyz = span;
    ray_set_filter(ray, av1_g_0042865c, av1_g_00428668);
    pool_open(&((Collider *)PS2_PTR(av1_g_0042861c))->pool);
    if (find_contacts((Collider *)PS2_PTR(av1_g_0042861c), PS2_ADDR(&query)) != 0) av1_fn_001b2620(self);

    position = ((const Target *)PS2_PTR(self->target))->position.xyz;
    if (value(vec_length(minus(self->last.xyz, position))) < 0.001f) {
        if (!self->is_turning && self->still > 2.0f) av1_fn_001b2620(self);
        self->still += CLOCK->step;
    } else {
        self->still = 0.0f;
        self->is_turning = 0;
    }
    self->last.xyz = position;
    av1_fn_0020d1c8(&query, 2);
}
