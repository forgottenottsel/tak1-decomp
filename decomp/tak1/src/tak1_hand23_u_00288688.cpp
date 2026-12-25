#include "ps2_types.h"
#include "ps2_new.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    s32 kind;       /* 0x00 */
    u8 pad04[0xc];
    ps2_u128 start; /* 0x10 */
    ps2_u128 span;  /* 0x20 */
    u32 filter;     /* 0x30 */
    f32 nearest;    /* 0x34 */
    f32 farthest;   /* 0x38 */
    u8 pad3c[8];
    u8 found;       /* 0x44 */
    u8 pad45[0xb];
} Ray;

typedef struct { s32 pad00[3]; s32 top; s32 last; } Mark;

typedef struct {
    s32 base;   /* 0x00 */
    s32 pad04;
    u32 size;   /* 0x08 */
    s32 top;    /* 0x0c */
    s32 last;   /* 0x10 */
    s32 limit;  /* 0x14 */
    s32 pad18[5];
    s32 mark;   /* 0x2c */
} Pool;

typedef struct {
    s32 pad00;
    Pool pool; /* 0x04 */
    s32 pad34[11];
    s32 world;    /* 0x60 */
} Scene;

typedef struct {
    u8 pad000[0x804];
    s32 query;   /* 0x804 */
    s32 current; /* 0x808 */
} Caster;

extern "C" {
extern s32 av1_g_0042861c;
extern const u32 av1_g_0042863c;
extern const u32 av1_g_00428644;
extern const u32 av1_g_0042864c;
extern const u32 av1_g_00428650;
extern const u32 av1_g_00428660;
extern const u32 av1_g_00428664;
extern const u32 av1_g_00428668;
extern const u8 av1_g_0040f070[];
extern s32 av1_fn_0023c5c0(void *query);
extern void av1_fn_00249850(u8 *stack);
}

/* A query with its own work stack. */
struct Query {
    s32 pool;    /* 0x000 */
    s32 previous;    /* 0x004 */
    s32 end;         /* 0x008 */
    s32 end2;        /* 0x00c */
    s32 table;       /* 0x010 */
    s32 pad14[3];
    s32 next;        /* 0x020 */
    s32 pad24[3];
    s32 ray;     /* 0x030 */
    s32 world;       /* 0x034 */
    s32 pad38[14];
    s32 count;       /* 0x070 */
    s32 pad74[11];
    s32 hits;        /* 0x0a0 */
    s32 padA4[7];
    s32 pool2;   /* 0x0c0 */
    s32 padC4[3];
    u8 stack[0xba0]; /* 0x0d0 */

    Query(Ray *ray, s32 world, Pool *pool) {
        this->pool = PS2_ADDR(pool);
        table = PS2_ADDR(av1_g_0040f070);
        next = 0;
        this->ray = PS2_ADDR(ray);
        this->world = world;
        av1_fn_00249850(stack);
        pool2 = PS2_ADDR(pool);
        count = 0;
        hits = 0;
    }
};

static __inline__ ps2_u128 subtract(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(sub, xyzw, r, a, b);
    return r;
}

static __inline__ ps2_u128 vec(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

/* Replaces the bits of `mask` in *filter. */
static __inline__ void set_bits(u32 *filter, u32 value, u32 mask) {
    *filter = (*filter & ~mask) | (value & mask);
}

static __inline__ void init_ray(Ray *ray) {
    u32 filter = 0;
    ps2_u128 zero;
    ray->kind = 1;
    PS2_MMI_ZERO_NV(zero);
    ray->start = zero;
    ray->span = vec(1.0f, 0.0f, 0.0f);
    set_bits(&filter, av1_g_0042864c, av1_g_00428664);
    set_bits(&filter, av1_g_0042863c, av1_g_00428660);
    set_bits(&filter, av1_g_00428650, av1_g_00428668);
    ray->filter = filter;
    ray->nearest = 0.0f;
    ray->farthest = 1.0f;
    ray->found = 0;
}

/* Takes one query from the pool, or returns 0 when it is full. */
static __inline__ Query *take(Pool *pool) {
    Query *query;
    if (pool->top + sizeof(Query) >= pool->size) return 0;
    query = (Query *)PS2_PTR(pool->base + pool->top);
    query->previous = pool->last;
    pool->last = pool->top;
    pool->top += sizeof(Query);
    query->end = pool->top;
    query->end2 = pool->top;
    return query;
}

static __inline__ Query *new_query(Ray *ray, s32 world, Pool *pool) {
    if (pool != 0) {
        Query *query = take(pool);
        if (query != 0) new (query) Query(ray, world, pool);
        return query;
    } else {
        return PS2_NEW Query(ray, world, 0);
    }
}

/* Casts a ray from `from` to `to` through the scene; returns the first hit, or 0. */
extern "C" s32 func_00288688(Caster *self, ps2_u128 from, ps2_u128 to) {
    Ray ray;
    Pool *pool;
    Scene *scene;

    init_ray(&ray);
    ray.start = from;
    ray.span = subtract(to, from);
    set_bits(&ray.filter, av1_g_00428644, av1_g_00428664);
    set_bits(&ray.filter, av1_g_00428650, av1_g_00428668);
    scene = (Scene *)PS2_PTR(av1_g_0042861c);
    pool = &scene->pool;
    pool->top = ((const Mark *)PS2_PTR(pool->mark))->top;
    pool->last = ((const Mark *)PS2_PTR(pool->mark))->last;
    pool->limit = pool->size;
    self->query = PS2_ADDR(new_query(&ray, scene->world, pool));
    if (self->query == 0) return 0;
    self->current = 0;
    return av1_fn_0023c5c0(PS2_PTR(self->query));
}
