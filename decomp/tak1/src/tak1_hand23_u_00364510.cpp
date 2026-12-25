#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* how a ray keeps its length limit (in flags) */
enum { LIMIT_LINE = 0x10, LIMIT_SEGMENT = 0x20, LIMIT_CURRENT = 0x30 };

typedef struct {
    u8 pad0000[0x30];
    u32 flags;         /* 0x30 */
    f32 segment_limit; /* 0x34 */
    f32 line_limit;    /* 0x38 */
    f32 limit;         /* 0x3c */
    s32 owner;         /* 0x40: the query that last shortened the ray */
    u8 shared;         /* 0x44: several queries use the ray */
} Ray;

typedef struct {
    s32 word_00;
    u8 pad0004[0xc];
    s32 methods;       /* 0x10 */
    u8 pad0014[0xc];
    s32 word_20;
    u8 pad0024[0xc];
    s32 ray;           /* 0x30 */
    s32 triangle;      /* 0x34 */
    u32 known;         /* 0x38: which results have been computed */
    u8 hit;            /* 0x3c */
    u8 byte_3d;
    u8 byte_3e;
    u8 pad003f;
    s32 word_40;
    f32 float_44;
    s32 word_48;
    f32 float_4c;
    ps2_u128 vector_50;
    ps2_u128 vector_60;
    ps2_u128 vector_70;
    ps2_u128 vector_80;
    u8 shortened;      /* 0x90: this query has shortened the ray */
    u8 pad0091[3];
    s32 old_owner;     /* 0x94 */
    f32 old_limit;     /* 0x98 */
    u8 pad009c[0x24];
} Query;

typedef struct { u8 pad0000[4]; u8 triangle[0x58]; } Face;
typedef struct { u8 pad0000[4]; s32 bounds; s32 faces; u32 face_count; } Polyhedron;

extern "C" {
extern u32 av1_g_00428668; /* mask of the limit bits */
extern u32 av1_g_00428680; /* flags of Query.known */
extern u32 av1_g_00428684;
extern u32 av1_g_00428688;
extern u32 av1_g_0042868c;
extern u32 av1_g_00428690;
extern u8 av1_g_00408e68[];
extern u8 av1_g_0040f040[];
extern void av1_fn_0023b140(void *query); /* computes hit and distance */
}

static __inline__ void ray_begin(Ray *ray) {
    ray->shared = 1;
    ray->owner = 0;
    switch (ray->flags & av1_g_00428668) {
    case LIMIT_LINE: ray->limit = ray->line_limit; break;
    case LIMIT_SEGMENT: ray->limit = ray->segment_limit; break;
    }
}

static __inline__ void ray_end(Ray *ray) {
    f32 old, limit;
    ray->shared = 0;
    switch (ray->flags & av1_g_00428668) {
    case LIMIT_LINE:
        old = ray->line_limit;
        limit = ray->limit;
        ray->limit = old;
        ray->line_limit = limit;
        break;
    case LIMIT_SEGMENT:
        old = ray->segment_limit;
        limit = ray->limit;
        ray->limit = old;
        ray->segment_limit = limit;
        break;
    }
}

static __inline__ void ray_restore(Ray *ray, const Query *query, s32 owner, f32 limit) {
    if (ray->shared && PS2_ADDR(query) == ray->owner) {
        ray->owner = owner;
        switch (ray->flags & av1_g_00428668) {
        case LIMIT_LINE: ray->line_limit = limit; break;
        case LIMIT_SEGMENT: ray->segment_limit = limit; break;
        case LIMIT_CURRENT: ray->limit = limit; break;
        }
    }
}

static __inline__ void query_init(Query *query) {
    query->word_00 = 0;
    query->methods = PS2_ADDR(av1_g_00408e68);
    query->methods = PS2_ADDR(av1_g_0040f040);
    query->word_20 = 1;
    query->ray = 0;
    query->triangle = 0;
    query->shortened = 0;
    query->known = 0;
}

static __inline__ void query_set(Query *query, const void *triangle, Ray *ray) {
    if (query->shortened) ray_restore((Ray *)PS2_PTR(query->ray), query, query->old_owner, query->old_limit);
    query->shortened = 0;
    query->known = 0;
    query->ray = PS2_ADDR(ray);
    query->triangle = PS2_ADDR(triangle);
}

static __inline__ u8 query_hit(Query *query) {
    if (!(query->known & av1_g_00428680)) av1_fn_0023b140(query);
    return query->hit;
}

static __inline__ void query_copy(Query *to, const Query *from) {
    to->ray = from->ray;
    to->triangle = from->triangle;
    to->known = from->known;
    if (to->known & av1_g_00428680) {
        to->hit = from->hit;
        to->byte_3d = from->byte_3d;
        to->byte_3e = from->byte_3e;
        to->word_40 = from->word_40;
        to->float_44 = from->float_44;
        to->word_48 = from->word_48;
        to->float_4c = from->float_4c;
    }
    if (to->known & av1_g_00428684) to->vector_50 = from->vector_50;
    if (to->known & av1_g_00428688) to->vector_60 = from->vector_60;
    if (to->known & av1_g_0042868c) to->vector_70 = from->vector_70;
    if (to->known & av1_g_00428690) to->vector_80 = from->vector_80;
    to->shortened = 0;
}

static __inline__ void query_destroy(Query *query) {
    query->methods = PS2_ADDR(av1_g_0040f040);
    if (query->shortened) ray_restore((Ray *)PS2_PTR(query->ray), query, query->old_owner, query->old_limit);
    query->methods = PS2_ADDR(av1_g_00408e68);
}

static __inline__ const void *triangle_of(const Face *face) { return face->triangle; }

/* Finds the face of a polyhedron that the ray hits first. Each hit shortens the ray, so the last one found is the nearest.
 * Returns its index, or -1, and copies its results. */
extern "C" s32 func_00364510(const Polyhedron *self, Ray *ray, Query *result) {
    Query query;
    s32 nearest = -1;
    u32 i;

    query_init(&query);
    ray_begin(ray);
    query_set(&query, PS2_PTR(self->bounds), ray);
    if (query_hit(&query)) {
        for (i = 0; i < self->face_count; i++) {
            query_set(&query, triangle_of(&((const Face *)PS2_PTR(self->faces))[i]), ray);
            if (query_hit(&query)) {
                query_copy(result, &query);
                nearest = i;
            }
        }
    }
    ray_end(ray);
    query_destroy(&query);
    return nearest;
}
