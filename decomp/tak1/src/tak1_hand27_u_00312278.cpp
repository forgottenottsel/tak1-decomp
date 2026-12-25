/* Built with -fno-regmove, as its neighbours 0x3118b0, 0x311910 and 0x311980: without it gcc drops register copies that retail keeps.
   No promoted function that breaks with the flag lies between 0x2e85d0 and 0x328af8. */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern s32 av1_g_0042861c; /* Game */
extern u8 av1_g_00408d90[]; /* BlockTable of ContactList */
extern u8 av1_g_00408e80[]; /* table of Probe */
extern u8 av1_g_0040ee38[]; /* ShapeTable of Query */
extern u8 av1_g_004144b8[]; /* ShapeTable of Shape */
extern u8 av1_g_0041cdd0[]; /* ShapeTable of RayQuery */
extern const s32 av1_g_0042c670;
extern const s32 av1_g_0042c688;
extern const s32 av1_g_0042c6c8;
extern const s32 av1_g_0042c7b0;
extern const s32 av1_g_0042c7b4;
extern const s32 av1_g_0042c7b8;
extern const s32 av1_g_0042c7bc;
extern const s32 av1_g_0042863c;
extern const s32 av1_g_0042864c;
extern const s32 av1_g_00428650;
extern const s32 av1_g_00428654;
extern const s32 av1_g_00428660;
extern const s32 av1_g_00428664;
extern const s32 av1_g_00428668;
extern s32 av1_fn_0021d158(s32 size); /* operator new */
extern void av1_fn_0020c8a8(void *query, s32 how); /* destroys a RayQuery */
extern void av1_fn_00233d58(void *game, s32 contacts, void *arena, void *query);
extern const f32 av1_g_0042c100;
extern const f32 av1_g_0042c108;
extern const s32 av1_g_0042c6a8;
extern s32 av1_g_00428724; /* Arena for the shapes of a search */
extern void av1_fn_0020c258(void *block, void *arena);
extern s32 av1_fn_002347e8(s32 arena, void *object, s32 a2); /* Group of one thing */
extern const f32 av1_g_0042b840; /* half a turn */
extern const f32 av1_g_0042b844; /* a full turn */
extern const f32 av1_g_0042b860; /* a degree */
extern f32 av1_fn_0037cdc8(f32 y, f32 x);
extern void av1_fn_003284a0(void *actor, f32 pitch); /* tilts an actor */
void func_00312278(void *actor, f32 front, f32 back);
}

typedef struct {
    s16 adjust;         /* 0x00 */
    s16 index;          /* 0x02 */
    s32 call;           /* 0x04 */
} Virtual;

typedef struct {
    Virtual type;       /* 0x00 */
    Virtual destroy;    /* 0x08 */
} BlockTable;

/* Head of each block taken from an arena; the neighbours are offsets into its buffer. */
typedef struct {
    s32 arena;          /* 0x00: Arena, 0 when the block came from the heap */
    u32 before;         /* 0x04 */
    u32 after;          /* 0x08 */
    u32 end;            /* 0x0c */
    s32 table;          /* 0x10: BlockTable */
    u8 pad_14[0x0c];
} Block;

/* Memory that is handed out from the bottom up. */
typedef struct {
    s32 buffer;         /* 0x00 */
    s32 unk_04;
    u32 capacity;       /* 0x08 */
    u32 top;            /* 0x0c */
    u32 last;           /* 0x10: the newest block */
    u32 limit;          /* 0x14 */
    u8 pad_18[0x14];
    s32 scope;          /* 0x2c: ArenaScope, the newest */
} Arena;

#define SCOPE(address) ((ArenaScope *)PS2_PTR(address))
#define NO_BLOCK 0xffffffffU
#define BLOCK_AT(arena, offset) ((Block *)PS2_PTR((arena)->buffer + (s32)(offset)))

/* Memory taken while a scope is open is given back when it ends. */
typedef struct {
    s32 block;          /* 0x00: Block */
    s32 outer;          /* 0x04: ArenaScope */
    s32 inner;          /* 0x08: ArenaScope */
    u32 top;            /* 0x0c */
    u32 last;           /* 0x10 */
} ArenaScope;

typedef struct {
    s32 unk_00;
    Arena arena;        /* 0x04 */
} Game;

/* A set of flags. */
class Flags {
public:
    s32 bits;
    Flags() {}
    Flags(s32 from) : bits(from) {}
    Flags(const Flags &from) : bits(from.bits) {}
    Flags &operator=(const Flags &from) {
        bits = from.bits;
        return *this;
    }
    Flags operator|(const Flags &other) const {
        Flags both(bits | other.bits);
        return both;
    }
    void add(const Flags &more) { bits |= more.bits; }
};

typedef struct {
    Block block;        /* 0x00 */
    s32 first;          /* 0x20: Contact */
    u8 pad_24[0x0c];
} ContactList;

typedef struct {
    u8 pad_00[0x24];
    s32 count;          /* 0x24 */
    u8 pad_28[4];
    s32 items;          /* 0x2c */
} Group;

#define GAME() ((Game *)PS2_PTR(av1_g_0042861c))
#define ARENA() (&GAME()->arena)

/* Unlinks a block; the newest one also gives its memory back. */
static __inline__ void arena_free(Arena *arena, Block *block) {
    if (block->end == arena->top) {
        arena->last = block->before;
        if (arena->last == NO_BLOCK) {
            arena->top = 0;
        } else {
            Block *last = BLOCK_AT(arena, arena->last);
            arena->top = last->end;
            last->after = arena->top;
        }
    } else {
        BLOCK_AT(arena, block->after)->before = block->before;
        if (block->before != NO_BLOCK) {
            BLOCK_AT(arena, block->before)->after = block->after;
        }
    }
}

static __inline__ void block_destroy(Block *block, s32 mode) {
    const Virtual *v = &((const BlockTable *)PS2_PTR(block->table))->destroy;
    PS2_CALLFN(void, (s32, s32), v->call)(PS2_ADDR(block) + v->adjust, mode);
}

/* Goes back to where the newest scope began. */
static __inline__ void arena_reset(Arena *arena) {
    const ArenaScope *scope = (const ArenaScope *)PS2_PTR(arena->scope);
    arena->top = scope->top;
    arena->last = scope->last;
    arena->limit = arena->capacity;
}

/* Takes a block off the arena; 0 when it is full. */
static __inline__ s32 arena_take(Arena *arena, u32 size) {
    Block *block;
    if (!(arena->top + size < arena->limit)) {
        return 0;
    }
    block = BLOCK_AT(arena, arena->top);
    block->before = arena->last;
    arena->last = arena->top;
    arena->top += size;
    block->after = arena->top;
    block->end = arena->top;
    return PS2_ADDR(block);
}

static __inline__ void scope_clear(ArenaScope *scope) {
    scope->block = 0;
    scope->outer = 0;
    scope->inner = 0;
    scope->top = 0;
    scope->last = NO_BLOCK;
}

static __inline__ void scope_close(ArenaScope *scope) {
    if (scope->block != 0) {
        Arena *arena = (Arena *)PS2_PTR(((Block *)PS2_PTR(scope->block))->arena);
        if (PS2_ADDR(scope) == arena->scope) {
            arena->scope = scope->outer;
        }
        SCOPE(scope->outer)->inner = scope->inner;
        if (scope->inner != 0) {
            SCOPE(scope->inner)->outer = scope->outer;
        }
        block_destroy((Block *)PS2_PTR(scope->block), 2);
        arena_free(arena, (Block *)PS2_PTR(scope->block));
        scope_clear(scope);
    }
}

static __inline__ void scope_open(ArenaScope *scope, Arena *arena) {
    u32 start;
    s32 block;
    scope_close(scope);
    start = arena->top;
    block = arena_take(arena, sizeof(Block));
    if (block != 0) {
        av1_fn_0020c258(PS2_PTR(block), arena);
        scope->block = block;
        scope->outer = arena->scope;
        scope->inner = 0;
        scope->top = arena->top;
        scope->last = start;
        SCOPE(arena->scope)->inner = PS2_ADDR(scope);
        arena->scope = PS2_ADDR(scope);
    }
}

/* Gives a block back to where it came from. */
static __inline__ void block_delete(Block *block) {
    if (block->arena != 0) {
        block_destroy(block, 2);
        arena_free((Arena *)PS2_PTR(block->arena), block);
    } else {
        block_destroy(block, 3);
    }
}

static __inline__ void contacts_construct(s32 address, s32 arena) {
    ContactList *list = (ContactList *)PS2_PTR(address);
    list->block.arena = arena;
    list->block.table = PS2_ADDR(av1_g_00408d90);
    list->first = 0;
}

/* Makes a list of contacts in the arena, or on the heap without one. */
static __inline__ s32 contacts_new(Arena *arena) {
    if (arena != 0) {
        s32 list = arena_take(arena, sizeof(ContactList));
        if (list != 0) {
            contacts_construct(list, PS2_ADDR(arena));
        }
        return list;
    } else {
        s32 list = av1_fn_0021d158(sizeof(ContactList));
        contacts_construct(list, 0);
        return list;
    }
}

#define FLAGS(global) (*(const Flags *)(const void *)&(global))

/* What a shape may meet. */
class Filter {
public:
    Flags groups;       /* 0x00 */
    Flags hits_any;     /* 0x04 */
    Flags hits_not;     /* 0x08 */
    Flags skips_any;    /* 0x0c */
    Flags skips_not;    /* 0x10 */

    void reset() {
        groups = FLAGS(av1_g_0042c670);
        hits_any = FLAGS(av1_g_0042c6c8);
        hits_not = FLAGS(av1_g_0042c670);
        skips_any = FLAGS(av1_g_0042c670);
        skips_not = FLAGS(av1_g_0042c670);
    }
};

class Shape {
public:
    s32 bounds[4];      /* 0x00 */
    Filter filter;      /* 0x10 */
    s32 is_mesh;        /* 0x24 */
    s32 only;           /* 0x28 */
    s32 mesh;           /* 0x2c */
    s32 table;          /* 0x30: ShapeTable */

    Shape(const Flags &a, const Flags &b, const Flags &c, const Flags &d) {
        table = PS2_ADDR(av1_g_004144b8);
        bounds[0] = a.bits;
        bounds[1] = b.bits;
        bounds[2] = c.bits;
        bounds[3] = d.bits;
        filter.reset();
        is_mesh = 1;
        only = 0;
        mesh = 0;
    }
};

/* What a probe has in common with others of its kind. */
class ProbeBase {
public:
    s32 table;          /* 0x00 */

    ProbeBase() {}
};

/* Lets a mesh be searched with. */
class Probe : public ProbeBase {
public:
    s32 mesh;           /* 0x04 */

    Probe() {
        table = PS2_ADDR(av1_g_00408e80);
        mesh = 0;
    }
    void set(s32 to) { mesh = to; }
};

/* A shape that is used to search with. */
class SearchShape : public Shape {
public:
    SearchShape() : Shape(FLAGS(av1_g_0042c7b0), FLAGS(av1_g_0042c7b4), FLAGS(av1_g_0042c7b8), FLAGS(av1_g_0042c7bc)) {
        table = PS2_ADDR(av1_g_0040ee38);
    }
};

/* A search by the shape itself or by a mesh, among the things of a group. */
class Query : public SearchShape {
public:
    u8 has_mesh;      /* 0x34 */
    Probe probe;        /* 0x38 */
    s32 group;          /* 0x40: Group */
    u8 owns_group;    /* 0x44 */
    ArenaScope scope;   /* 0x48: holds the group */

    Query() {
        scope_clear(&scope);
        filter.groups.add(FLAGS(av1_g_0042c688));
        group = 0;
        owns_group = 0;
        is_mesh = 1;
    }
    void set_mesh(s32 to) {
        is_mesh = 0;
        has_mesh = 1;
        mesh = to;
        probe.set(to);
    }
    /* Notes whether the group, which is there, holds several things, one, or none. */
    void count_things() {
        const Group *things = (const Group *)PS2_PTR(group);
        s32 number = things->count;
        if (number >= 2) {
            is_mesh = 1;
        } else {
            is_mesh = 0;
            if (number == 1) {
                only = *(const s32 *)PS2_PTR(things->items);
            } else {
                only = 0;
            }
        }
    }
    void count() {
        if (group == 0) {
            is_mesh = 0;
            only = 0;
        } else {
            count_things();
        }
    }
    /* Searches as an object does. */
    void set_object(s32 object) {
        if (owns_group) {
            scope_close(&scope);
            if (group != 0) {
                block_delete((Block *)PS2_PTR(group));
            }
        }
        if (has_mesh) {
            is_mesh = 0;
            only = object;
        }
        if (object == 0) {
            group = 0;
            owns_group = 0;
        } else {
            group = av1_fn_002347e8(av1_g_00428724, PS2_PTR(object), 0);
            owns_group = 1;
            scope_open(&scope, (Arena *)PS2_PTR(av1_g_00428724));
        }
    }
};

static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 t;
    PS2_MMI_PEXTLW_NV(t, z, x);
    PS2_MMI_PEXTLW_NV(t, y, t);
    return t;
}

static __inline__ ps2_u128 vector_zero(void) {
    ps2_u128 v;
    PS2_MMI_ZERO_NV(v);
    return v;
}

static __inline__ ps2_u128 at_x(ps2_u128 v, f32 x) { ps2_u128 r = v; PS2_VU0J_SETI_K(x, r, x); return r; }
static __inline__ ps2_u128 at_y(ps2_u128 v, f32 y) { ps2_u128 r = v; PS2_VU0J_SETI_K(y, r, y); return r; }
static __inline__ ps2_u128 at_z(ps2_u128 v, f32 z) { ps2_u128 r = v; PS2_VU0J_SETI_K(z, r, z); return r; }

class Vector {
public:
    ps2_u128 v;

    Vector() {}
    Vector(ps2_u128 from) : v(from) {}
    void set(f32 x, f32 y, f32 z) { v = vector(x, y, z); }
};

class Line {
public:
    Vector start;       /* 0x00 */
    Vector span;        /* 0x10 */

    void reset() {
        start.v = vector_zero();
        span.v = vector(1.0f, 0.0f, 0.0f);
    }
};


class Ray {
public:
    s32 kind;           /* 0x00 */
    u8 pad_04[0x0c];
    Line line;          /* 0x10 */
    s32 filter;         /* 0x30 */
    f32 nearest;        /* 0x34 */
    f32 farthest;       /* 0x38 */
    u8 pad_3c[8];
    u8 found;           /* 0x44 */
    u8 pad_45[0x0b];
    Vector hit;         /* 0x50 */

    /* Changes the bits of a mask. */
    void set_filter(s32 value, s32 mask) { filter = (filter & ~mask) | (value & mask); }

    void reset() {
        kind = 1;
        line.reset();
        nearest = 0.0f;
        farthest = 1.0f;
        filter = 0;
        set_filter(av1_g_0042864c, av1_g_00428664);
        set_filter(av1_g_0042863c, av1_g_00428660);
        set_filter(av1_g_00428650, av1_g_00428668);
        found = 0;
    }
    /* Points the ray straight down. */
    void look_down() {
        set_filter(av1_g_0042864c, av1_g_00428664);
        set_filter(av1_g_0042863c, av1_g_00428660);
        set_filter(av1_g_00428654, av1_g_00428668);
        nearest = 0.0f;
        farthest = av1_g_0042c108;
        line.span.set(0.0f, -1.0f, 0.0f);
    }
};

class RayQuery : public Query {
public:
    Ray ray;            /* 0x60 */

    RayQuery() {
        only = 0;
        has_mesh = 0;
        table = PS2_ADDR(av1_g_0041cdd0);
        ray.reset();
        set_mesh(PS2_ADDR(&ray));
        count();
    }
};

/* Everything in the game that meets the query, or 0. */
static __inline__ s32 game_find(Game *game, Query *query) {
    Arena *arena = &game->arena;
    s32 contacts;
    contacts = contacts_new(arena);
    if (contacts == 0) {
        return 0;
    }
    av1_fn_00233d58(game, contacts, arena, query);
    if (((ContactList *)PS2_PTR(contacts))->first == 0) {
        block_delete((Block *)PS2_PTR(contacts));
        contacts = 0;
    }
    return contacts;
}

static __inline__ f32 low(ps2_u128 v) { f32 f; PS2_VU0J_QMFC2(f, v); return f; }
static __inline__ f32 number_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

static __inline__ ps2_u128 number(f32 k) { ps2_u128 r; PS2_VU0J_QMTC2(r, k); return r; }
/* The y of a vector raised by d. */
static __inline__ f32 y_plus(f32 d, ps2_u128 v) {
    ps2_u128 h;
    f32 r;
    PS2_VU0J_VBC(add, y, x, h, number(d), v);
    PS2_VU0J_QMFC2(r, h);
    return r;
}

/* A ray that looks straight down, from a height of its own. */
class DownQuery : public RayQuery {
public:
    DownQuery() {
        ray.look_down();
        ray.line.start.v = at_y(ray.line.start.v, av1_g_0042c100);
        ray.line.start.v = at_x(ray.line.start.v, 0.0f);
        ray.line.start.v = at_z(ray.line.start.v, 0.0f);
    }

    /* Starts the ray one above a place. */
    void look_down_from(ps2_u128 place) {
        ray.line.start.v = at_y(ray.line.start.v, y_plus(1.0f, place));
        ray.line.start.v = at_x(ray.line.start.v, low(place));
        f32 z = lane_z(place);
        ray.line.span.set(0.0f, -1.0f, 0.0f);
        ray.line.start.v = at_z(ray.line.start.v, z);
    }
};

/* The directions of an actor's own axes. */
typedef struct {
    f32 x[3];
    f32 y[3];
    f32 z[3];
} Axes;

typedef struct {
    u8 pad_000[0x40];
    Vector position;    /* 0x040 */
    Axes axes;          /* 0x050 */
    u8 pad_074[0x24c];
    Vector angles;      /* 0x2c0 */
} Actor;

static __inline__ ps2_u128 add(ps2_u128 a, ps2_u128 b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a, b); return r; }
static __inline__ ps2_u128 scaled(ps2_u128 v, f32 by) { ps2_u128 r; PS2_VU0J_VBC(mul, x, xyzw, r, v, number(by)); return r; }
static __inline__ f32 x_plus(ps2_u128 v, f32 d) {
    ps2_u128 h;
    f32 r;
    PS2_VU0J_VBC(add, x, x, h, v, number(d));
    PS2_VU0J_QMFC2(r, h);
    return r;
}
static __inline__ f32 size(f32 a) { f32 r; PS2_FPU_ABS_S(r, a); return r; }

/* The direction an actor looks in. */
static __inline__ Vector facing(const Axes *axes) { Vector to; to.set(axes->z[0], axes->z[1], axes->z[2]); return to; }

/* An angle brought within half a turn either way. */
static __inline__ f32 wrapped(f32 a) {
    if (a > 1000.0f || a < -1000.0f) {
        a = 0.0f;
    }
    while (a < -av1_g_0042b840) {
        a += av1_g_0042b844;
    }
    while (a > av1_g_0042b840) {
        a -= av1_g_0042b844;
    }
    return a;
}

/* Tilts an actor towards the slope of the ground between a point in front of it and one behind it. */
void func_00312278(void *actor, f32 front, f32 back) {
    Actor *self = (Actor *)actor;
    arena_reset(ARENA());
    DownQuery query;
    query.set_object(PS2_ADDR(self));
    query.filter.skips_any = FLAGS(av1_g_0042c6a8);
    Vector ahead = facing(&self->axes);

    ps2_u128 place = add(self->position.v, scaled(ahead.v, front));
    query.look_down_from(place);
    if (game_find(GAME(), &query) == 0) {
        av1_fn_0020c8a8(&query, 2);
        return;
    }
    f32 front_height = lane_y(query.ray.hit.v);

    place = add(self->position.v, scaled(ahead.v, back));
    query.look_down_from(place);
    if (game_find(GAME(), &query) == 0) {
        av1_fn_0020c8a8(&query, 2);
        return;
    }
    f32 back_height = lane_y(query.ray.hit.v);

    f32 slope = av1_fn_0037cdc8(back_height - front_height, size(front) + size(back));
    f32 turn = wrapped(slope - number_x(self->angles.v));
    f32 pitch = x_plus(self->angles.v, turn * 0.2f);
    if (size(wrapped(-pitch)) > av1_g_0042b860 * 20.0f) {
        av1_fn_0020c8a8(&query, 2);
        return;
    }
    /* Retail compares here too, and does the same either way. */
    if (size(wrapped(-pitch)) < av1_g_0042b860 * 5.0f) {
        av1_fn_003284a0(self, pitch);
    } else {
        av1_fn_003284a0(self, pitch);
    }
    av1_fn_0020c8a8(&query, 2);
}
