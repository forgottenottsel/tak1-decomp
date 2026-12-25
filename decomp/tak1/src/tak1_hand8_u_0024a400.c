#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0024a560(s32 query, void *sphere, s32 node, s32 box);

typedef struct Sphere_24a400 {
    f32 x;
    f32 y;
    f32 z;
    f32 r;
} Sphere_24a400;

typedef struct Mesh_24a400 {
    s32 pad00[7];
    Sphere_24a400 bound;   /* 0x1c */
} Mesh_24a400;

typedef struct Mark_24a400 {
    s32 stamp;
    s32 pad04[13];
} Mark_24a400;

typedef struct Marks_24a400 {
    s32 stamp;     /* 0x00 */
    s32 items;     /* 0x04 */
    s32 count;     /* 0x08 */
} Marks_24a400;

typedef struct Tree_24a400 {
    s32 pad00;
    s32 mesh;               /* 0x04 */
    s32 pad08;
    s32 root;               /* 0x0c */
    Marks_24a400 marks;     /* 0x10 */
} Tree_24a400;

typedef struct Hits_24a400 {
    s32 pad00[2];
    s32 count;      /* 0x08 */
    s32 unk0c;
    s32 unk10;
} Hits_24a400;

typedef struct Vec3_24a400 {
    f32 x;
    f32 y;
    f32 z;
} Vec3_24a400;

typedef struct Box_24a400 {
    Vec3_24a400 min;      /* 0x00 */
    Vec3_24a400 max;      /* 0x0c */
} Box_24a400;

typedef struct Query_24a400 {
    Box_24a400 box;       /* 0x00 */
    Hits_24a400 hits;     /* 0x18 */
} Query_24a400;

/* Starts a new visit; the marks are cleared when the stamp wraps to 0. */
static __inline__ void marks_next(Marks_24a400 *m) {
    if (++m->stamp == 0) {
        s32 i;
        for (i = 0; i < m->count; i++) ((Mark_24a400 *)PS2_PTR(m->items))[i].stamp = 0;
        m->stamp = 1;
    }
}

static __inline__ void hits_reset(Hits_24a400 *h) {
    h->count = 0;
    h->unk0c = 0;
    h->unk10 = 0;
}

static __inline__ s32 hits_any(Hits_24a400 *h) {
    return h->count != 0;
}

static __inline__ s32 box_touches(const Box_24a400 *box, const Sphere_24a400 *s) {
    s32 hit = 0;
    const Vec3_24a400 *max = &box->max;
    if (s->x - s->r <= max->x && box->min.x <= s->x + s->r && s->y - s->r <= max->y
        && box->min.y <= s->y + s->r && s->z - s->r <= max->z && box->min.z <= s->z + s->r) {
        hit = 1;
    }
    return hit;
}

/* Collects what a box touches in a collision tree. Returns whether there was anything. */
s32 func_0024A400(Query_24a400 *query, Tree_24a400 *tree) {
    Sphere_24a400 bound;
    marks_next(&tree->marks);
    hits_reset(&query->hits);
    bound = ((Mesh_24a400 *)PS2_PTR(tree->mesh))->bound;
    if ((u8)box_touches(&query->box, &bound)) {
        av1_fn_0024a560(PS2_ADDR(query), &bound, tree->root, PS2_ADDR(query));
    }
    return hits_any(&query->hits);
}
