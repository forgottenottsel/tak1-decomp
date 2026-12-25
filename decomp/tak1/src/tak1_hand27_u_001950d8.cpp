/* Built with -fno-regmove: every plain profile loses the copy before the last lane that DownQuery::aim sets. No promoted
 * neighbour breaks with the flag; the nearest that do are 0x186510 and 0x1acec8. */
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
extern const s32 av1_g_0042c6d8;
extern const s32 av1_g_0042c7b0;
extern const s32 av1_g_0042c7b4;
extern const s32 av1_g_0042c7b8;
extern const s32 av1_g_0042c7bc;
extern const s32 av1_g_0042863c;
extern const s32 av1_g_0042864c;
extern const s32 av1_g_00428650;
extern const s32 av1_g_00428654;
extern const s32 av1_g_00428658;
extern const s32 av1_g_00428660;
extern const s32 av1_g_00428664;
extern const s32 av1_g_00428668;
extern const f32 av1_g_0042c100;
extern const f32 av1_g_0042c108;
extern u8 av1_g_0042c770[8]; /* Kind of things made of solids */
extern s32 av1_fn_0021d158(s32 size); /* operator new */
extern void av1_fn_0020c8a8(void *query, s32 how); /* destroys a RayQuery */
extern void av1_fn_00233d58(void *game, s32 contacts, void *arena, void *query);
extern void av1_fn_002dd570(void *self, u16 color); /* tints an actor */
void func_001950D8(void *actor);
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

/* A kind of object: the flags that make it one, and which flags to look at. */
typedef struct {
    s32 value;          /* 0x00 */
    s32 mask;           /* 0x04 */
} Kind;

typedef struct {
    s32 flags;          /* 0x00 */
} Object;

typedef struct {
    u16 pad_00[2];
    u16 color;          /* 0x04 */
} Face;

typedef struct {
    u8 pad_00[0x58];
    u16 color;          /* 0x58 */
} Solid;

/* The part of an object that was met. */
typedef struct {
    u8 pad_00[0x20];
    s32 kind;           /* 0x20 */
    u8 pad_24[0x10];
    s32 solid;          /* 0x34: Solid */
    u8 pad_38[0x38];
    s32 face;           /* 0x70: Face */
} Part;

enum { PART_FACE = 0, PART_SOLID = 1 };
#define NO_COLOR 0xffff

typedef struct {
    u8 pad_00[0x28];
    s32 part;           /* 0x28: Part */
    u8 pad_2c[8];
    s32 next;           /* 0x34: Place */
} Place;

typedef struct {
    u8 pad_00[0x24];
    s32 object;         /* 0x24: Object */
    s32 places;         /* 0x28: Place */
    u8 pad_2c[8];
    s32 next;           /* 0x34: Contact */
} Contact;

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

class Vector {
public:
    ps2_u128 v;

    void set(ps2_u128 to) { v = to; }
};

class Line {
public:
    Vector start;       /* 0x00 */
    Vector span;        /* 0x10 */

    void reset() {
        start.set(vector_zero());
        span.set(vector(1.0f, 0.0f, 0.0f));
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
    u8 pad_3c[4];
    s32 part;           /* 0x40: Part */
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
        line.span.set(vector(0.0f, -1.0f, 0.0f));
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


static __inline__ ps2_u128 at_x(ps2_u128 v, f32 x) { PS2_VU0J_SETI_K(x, v, x); return v; }
static __inline__ ps2_u128 at_y(ps2_u128 v, f32 y) { PS2_VU0J_SETI_K(y, v, y); return v; }
static __inline__ ps2_u128 at_z(ps2_u128 v, f32 z) { PS2_VU0J_SETI_K(z, v, z); return v; }
static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_MOVE_NV(f, v); return f; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

/* The y of a vector raised by d. */
static __inline__ f32 y_plus(f32 d, ps2_u128 v) {
    ps2_u128 h;
    f32 r;
    PS2_VU0J_QMTC2(h, d);
    PS2_VU0J_VBC(add, y, x, h, h, v);
    PS2_VU0J_QMFC2(r, h);
    return r;
}

static __inline__ const Kind *solid_kind(void) { return (const Kind *)(const void *)av1_g_0042c770; }

/* Whether an object is of a kind or of one below it. */
static __inline__ bool object_is(const Object *object, const Kind *kind) { return (object->flags & kind->mask) == kind->value; }

/* The contact that a part belongs to, or 0. */
static __inline__ const Contact *contact_of(const ContactList *contacts, const Ray *ray) {
    const Contact *contact;
    const Place *place;
    for (contact = (const Contact *)PS2_PTR(contacts->first); contact != 0; contact = (const Contact *)PS2_PTR(contact->next)) {
        for (place = (const Place *)PS2_PTR(contact->places); place != 0; place = (const Place *)PS2_PTR(place->next)) {
            if (place->part == ray->part) return contact;
        }
    }
    return 0;
}

/* The face of a part, or 0 when it has none. */
static __inline__ const s32 *part_face(const Part *part) { return part->face != 0 ? &part->face : 0; }

/* Whether a ray looks for the nearest thing, in either way. */
static __inline__ bool ray_finds_part(const Ray *ray) {
    s32 mode = ray->filter & av1_g_00428668;
    return mode == av1_g_00428654 || mode == av1_g_00428658;
}

/* The color of what a ray met. */
static __inline__ u16 color_met(const ContactList *contacts, const Ray *ray) {
    if (ray_finds_part(ray)) {
        const Part *part = (const Part *)PS2_PTR(ray->part);
        switch (part->kind) {
        case PART_FACE:
            return ((const Face *)PS2_PTR(*part_face(part)))->color;
        case PART_SOLID:
            if (object_is((const Object *)PS2_PTR(contact_of(contacts, ray)->object), solid_kind())) {
                return ((const Solid *)PS2_PTR(part->solid))->color;
            }
            break;
        }
    }
    return NO_COLOR;
}

/* A ray that looks straight down, from a height of its own. */
class DownQuery : public RayQuery {
public:
    /* Looks down from a point. */
    void aim(f32 x, f32 y, f32 z) {
        ps2_u128 down = vector(0.0f, -1.0f, 0.0f);
        ray.line.span.set(down);
        ray.line.start.v = at_y(ray.line.start.v, y);
        ray.line.start.v = at_x(ray.line.start.v, x);
        ray.line.start.v = at_z(ray.line.start.v, z);
    }
    DownQuery() {
        ray.look_down();
        ray.line.start.v = at_y(ray.line.start.v, av1_g_0042c100);
        ray.line.start.v = at_x(ray.line.start.v, 0.0f);
        ray.line.start.v = at_z(ray.line.start.v, 0.0f);
    }
    /* The color of what the ray met. */
    u16 color(const ContactList *contacts) const { return color_met(contacts, &ray); }
};

typedef struct {
    u8 pad_00[2];
    u16 flags;          /* 0x02 */
} Node;

enum { NODE_80 = 0x80, STATE_1 = 1 };

typedef struct {
    u8 pad_000[0x40];
    ps2_u128 position;  /* 0x040 */
    u8 pad_050[0x54];
    s32 node;           /* 0x0a4: Node */
    u8 pad_0a8[0x60];
    s32 tint_state;     /* 0x108 */
} Actor;

/* Gives an actor the color of the ground below it. */
void func_001950D8(void *actor) {
    Actor *self = (Actor *)actor;
    if (!(((const Node *)PS2_PTR(self->node))->flags & NODE_80) && self->tint_state == STATE_1) {
        arena_reset(ARENA());
        DownQuery query;
        query.filter.hits_any = FLAGS(av1_g_0042c6d8);
        query.aim(lane_x(self->position), y_plus(0.1f, self->position), lane_z(self->position));
        const ContactList *contacts = (const ContactList *)PS2_PTR(game_find(GAME(), &query));
        if (contacts != 0) {
            av1_fn_002dd570(self, query.color(contacts));
        } else {
            av1_fn_002dd570(self, NO_COLOR);
        }
        av1_fn_0020c8a8(&query, 2);
    }
}
