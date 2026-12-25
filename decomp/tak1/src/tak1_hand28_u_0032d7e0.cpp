/*
 * 0x32d7e0: updates an actor after it moved: ends the movement, growth and fade that reached their goals, and
 * looks up what the ground below it is made of.
 * Built with -fno-regmove, as its neighbour 0x32e340: retail copies a vector before each lane it sets, also the last
 * time, when the old value is no longer needed. None of the functions that break with the setting lies between 0x3299c0
 * and 0x330f20.
 */
#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern s32 av1_g_0042861c; /* Game */
extern u8 av1_g_00408d90[]; /* BlockTable of ContactList */
extern u8 av1_g_00408e80[]; /* table of Probe */
extern u8 av1_g_0040ee38[]; /* ShapeTable of Query */
extern u8 av1_g_004144b8[]; /* ShapeTable of Shape */
extern u8 av1_g_0041cdd0[]; /* ShapeTable of GroundQuery */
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
extern const s32 av1_g_0042c770[2]; /* Kind */
extern s32 av1_fn_0021d158(s32 size); /* operator new */
extern void av1_fn_0020c8a8(void *query, s32 how); /* destroys a GroundQuery */
extern void av1_fn_00233d58(void *game, s32 contacts, void *arena, void *query);
extern void av1_fn_002dd570(void *self, s32 surface);
extern void av1_fn_0032c2e0(void *self);
extern void av1_fn_002dc8b8(void *self, f32 seconds);
extern void av1_fn_002dd250(void *self);
void func_0032D7E0(void *object);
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
    void set(const s32 &to) { bits = to; }
    void add(const s32 &more) { bits |= more; }
};

typedef struct {
    u8 pad_00[0x24];
    s32 object;         /* 0x24: Thing */
    s32 shape;          /* 0x28 */
    u8 pad_2c[8];
    s32 next;           /* 0x34: Place */
} Place;

typedef struct {
    u8 pad_00[0x24];
    s32 object;         /* 0x24: Thing */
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

typedef struct {
    s32 kind;           /* 0x00 */
} Thing;

typedef struct {
    s32 unk_00;
    u16 surface;        /* 0x04 */
} Face;

typedef struct {
    u8 pad_00[0x58];
    u16 surface;        /* 0x58 */
} Solid;

/* A shape that a ray met. */
typedef struct {
    u8 pad_00[0x20];
    s32 type;           /* 0x20 */
    u8 pad_24[0x10];
    s32 solid;          /* 0x34: Solid */
    u8 pad_38[0x38];
    s32 face;           /* 0x70: Face */
} HitShape;

enum { HIT_FACE, HIT_SOLID };
enum { NO_SURFACE = 0xffff };

#define FLAGS(global) (*(const Flags *)(const void *)&(global))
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

static __inline__ f32 vec_y(ps2_u128 v) {
    f32 f;
    PS2_MMI_PROT3W_W1_NV(f, v);
    return f;
}

static __inline__ f32 vec_z(ps2_u128 v) {
    f32 f;
    PS2_MMI_PEXTUW_Z_W2_NV(f, v);
    return f;
}

/* What a shape may meet. */
class Filter {
public:
    Flags groups;       /* 0x00 */
    Flags hits_any;     /* 0x04 */
    Flags hits_not;     /* 0x08 */
    Flags skips_any;    /* 0x0c */
    Flags skips_not;    /* 0x10 */

    void reset() {
        groups.set(av1_g_0042c670);
        hits_any.set(av1_g_0042c6c8);
        hits_not.set(av1_g_0042c670);
        skips_any.set(av1_g_0042c670);
        skips_not.set(av1_g_0042c670);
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

    Shape(const s32 &a, const s32 &b, const s32 &c, const s32 &d) {
        table = PS2_ADDR(av1_g_004144b8);
        bounds[0] = a;
        bounds[1] = b;
        bounds[2] = c;
        bounds[3] = d;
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
    SearchShape(const s32 &a, const s32 &b, const s32 &c, const s32 &d) : Shape(a, b, c, d) {
        table = PS2_ADDR(av1_g_0040ee38);
    }
};

/* A search by the shape itself or by a mesh, among the things of a group. */
class Query : public SearchShape {
public:
    u8 has_mesh;        /* 0x34 */
    Probe probe;        /* 0x38 */
    s32 group;          /* 0x40: Group */
    u8 owns_group;      /* 0x44 */
    ArenaScope scope;   /* 0x48: holds the group */

    Query(const s32 &a, const s32 &b, const s32 &c, const s32 &d) : SearchShape(a, b, c, d) {
        scope_clear(&scope);
        filter.groups.add(av1_g_0042c688);
        group = 0;
        owns_group = 0;
        is_mesh = 1;
    }
    void set_mesh(s32 to) {
        has_mesh = 1;
        mesh = to;
        probe.set(to);
    }
    /* Notes whether the group holds several things, one, or none. */
    void count() {
        const Group *things = (const Group *)PS2_PTR(group);
        if (things == 0) {
            is_mesh = 0;
            only = 0;
        } else {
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
    }
};

static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

static __inline__ ps2_u128 vector_zero(void) {
    ps2_u128 v;
    PS2_MMI_ZERO_NV(v);
    return v;
}

/* The y of a vector raised by d. */
static __inline__ f32 y_plus(f32 d, ps2_u128 v) {
    ps2_u128 h;
    f32 r;
    PS2_VU0J_QMTC2(h, d);
    PS2_VU0J_VBC(add, y, x, h, h, v);
    PS2_VU0J_QMFC2(r, h);
    return r;
}
static __inline__ ps2_u128 at_y(ps2_u128 v, f32 y) { ps2_u128 r = v; PS2_VU0J_SETI_K(y, r, y); return r; }

/* A vector with the x of another one. */
static __inline__ ps2_u128 with_x_of(ps2_u128 v, ps2_u128 from) {
    ps2_u128 r = v;
    f32 x;
    PS2_MMI_W0_MOVE_NV(x, from);
    PS2_VU0J_SETI_K(x, r, x);
    return r;
}
static __inline__ ps2_u128 at_x(ps2_u128 v, f32 x) { ps2_u128 r = v; PS2_VU0J_SETI_K(x, r, x); return r; }
static __inline__ ps2_u128 at_z(ps2_u128 v, f32 z) { ps2_u128 r = v; PS2_VU0J_SETI_K(z, r, z); return r; }

class Vector {
public:
    ps2_u128 v;

    void set(f32 x, f32 y, f32 z) { v = vector(x, y, z); }
    void set_x(f32 x) { v = at_x(v, x); }
    void take_x(ps2_u128 from) { v = with_x_of(v, from); }
    void set_y(f32 y) { v = at_y(v, y); }
    void set_z(f32 z) { v = at_z(v, z); }
};

class Line {
public:
    Vector start;       /* 0x00 */
    Vector span;        /* 0x10 */

    void reset() {
        start.v = vector_zero();
        span.set(1.0f, 0.0f, 0.0f);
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
    s32 shape;          /* 0x40: HitShape, what it met */
    u8 found;           /* 0x44 */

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

    /* Lets the ray reach as far down as it goes. */
    void look_down() {
        set_filter(av1_g_0042864c, av1_g_00428664);
        set_filter(av1_g_0042863c, av1_g_00428660);
        set_filter(av1_g_00428654, av1_g_00428668);
        nearest = 0.0f;
        farthest = av1_g_0042c108;
    }

    bool met() const {
        s32 how = filter & av1_g_00428668;
        return how == av1_g_00428654 || how == av1_g_00428658;
    }
};

/* Looks for the ground below a place. */
class GroundQuery : public Query {
public:
    Ray ray;            /* 0x60 */

    GroundQuery() : Query(av1_g_0042c7b0, av1_g_0042c7b4, av1_g_0042c7b8, av1_g_0042c7bc) {
        only = 0;
        has_mesh = 0;
        table = PS2_ADDR(av1_g_0041cdd0);
        ray.reset();
        is_mesh = 0;
        set_mesh(PS2_ADDR(&ray));
        count();
    }
};

/* A ray that looks straight down, from a height of its own. */
class DownQuery : public GroundQuery {
public:
    Vector ground;      /* 0xb0: where it met the ground */

    /* Looks down from a point. */
    void aim(f32 x, f32 y, f32 z) {
        ray.line.span.set(0.0f, -1.0f, 0.0f);
        ray.line.start.set_y(y);
        ray.line.start.set_x(x);
        ray.line.start.set_z(z);
    }
    /* Looks down on a point, from above. */
    void aim_above(ps2_u128 point, f32 above) {
        ray.line.span.set(0.0f, -1.0f, 0.0f);
        ray.line.start.set_y(y_plus(above, point));
        ray.line.start.take_x(point);
        ray.line.start.set_z(vec_z(point));
    }
    /* The ray it looks along. */
    const Ray *line_of_sight() const { return &ray; }
    DownQuery() {
        ray.look_down();
        aim(0.0f, av1_g_0042c100, 0.0f);
    }
};

/* Everything in the game that meets the query, or 0. */
static __inline__ s32 game_find(Game *game, Query *query) {
    Arena *arena = &game->arena;
    s32 contacts = contacts_new(arena);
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

static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
typedef struct {
    s32 value;          /* 0x00 */
    s32 mask;           /* 0x04 */
} Kind;

static __inline__ const Kind *solid_kind(void) { return (const Kind *)(const void *)av1_g_0042c770; }
/* Whether a thing is of a kind or of one below it. */
static __inline__ bool thing_is(const Thing *thing, const Kind *kind) { return (thing->kind & kind->mask) == kind->value; }

/* The contact that a shape belongs to. */
static __inline__ const Contact *contacts_find(const ContactList *contacts, const Ray *ray) {
    const Contact *contact;
    const Place *place;
    for (contact = (const Contact *)PS2_PTR(contacts->first); contact != 0; contact = (const Contact *)PS2_PTR(contact->next)) {
        for (place = (const Place *)PS2_PTR(contact->places); place != 0; place = (const Place *)PS2_PTR(place->next)) {
            if (place->shape == ray->shape) return contact;
        }
    }
    return 0;
}

/* The face that a shape stands for, if it has one. */
static __inline__ const s32 *shape_face(const HitShape *shape) { return shape->face != 0 ? &shape->face : 0; }

/* What the surface that a ray met is made of. */
static __inline__ u16 ray_surface(const Ray *ray, const ContactList *contacts) {
    if (ray->met()) {
        const HitShape *shape = (const HitShape *)PS2_PTR(ray->shape);
        switch (shape->type) {
        case HIT_FACE: {
            return ((const Face *)PS2_PTR(*shape_face(shape)))->surface;
        }
        case HIT_SOLID: {
            const Contact *contact = contacts_find(contacts, ray);
            if (thing_is((const Thing *)PS2_PTR(contact->object), solid_kind())) {
                return ((const Solid *)PS2_PTR(shape->solid))->surface;
            }
            return NO_SURFACE;
        }
        default:
            return NO_SURFACE;
        }
    }
    return NO_SURFACE;
}

typedef struct {
    u8 pad_00[0x8c];
    f32 fade;           /* 0x8c */
} Node;

typedef struct {
    u8 pad_00[0x10];
    Virtual arrived;    /* 0x10 */
} FollowerTable;

typedef struct {
    u8 pad_00[0x18];
    s32 table;          /* 0x18: FollowerTable */
} Follower;

/* A thing whose speed, size and fade run towards goals of their own. */
typedef struct {
    u8 pad_000[0x40];
    ps2_u128 position;  /* 0x040 */
    u8 pad_050[0x40];
    Vector velocity;    /* 0x090 */
    u8 pad_0a0[4];
    s32 node;           /* 0x0a4: Node */
    u8 pad_0a8[0x60];
    s32 state;          /* 0x108 */
    u8 pad_10c[0xf4];
    Follower follower;  /* 0x200 */
    u8 pad_21c[0x54];
    s32 stop;           /* 0x270: -1 for none */
    u8 pad_274;
    bool moves_x;       /* 0x275 */
    bool moves_y;       /* 0x276 */
    bool moves_z;       /* 0x277 */
    bool turns;         /* 0x278 */
    u8 pad_279[2];
    bool grows;         /* 0x27b */
    bool unk_27c;
    bool ends_with_x;   /* 0x27d: its fade starts when the size is reached */
    bool ends_with_y;   /* 0x27e */
    bool ends_with_z;   /* 0x27f */
    bool ends_with_fade; /* 0x280 */
    u8 pad_281[5];
    bool active;        /* 0x286 */
    u8 pad_287[0x39];
    Vector place;       /* 0x2c0 */
    Vector place_goal;  /* 0x2d0 */
    Vector turn_speed;  /* 0x2e0 */
    Vector size;        /* 0x2f0 */
    u8 pad_300[0x10];
    Vector size_goal;   /* 0x310 */
    Vector size_speed;  /* 0x320 */
    Vector unk_330;
    f32 fade_goal;      /* 0x340 */
    f32 fade_speed;     /* 0x344 */
} Actor;

static __inline__ f32 magnitude(f32 x) { f32 r; PS2_FPU_ABS_S(r, x); return r; }
static __inline__ s32 is_small(f32 x, f32 e) { return magnitude(x) < e; }
static __inline__ bool is_near(f32 a, f32 b) { return is_small(a - b, 0.0001f); }

static __inline__ bool any_lane(ps2_u128 v) {
    return lane_x(v) != 0.0f || vec_y(v) != 0.0f || vec_z(v) != 0.0f;
}

/* Stops each lane of the velocity that has brought the actor to its goal. */
static __inline__ void actor_stop_moving(Actor *self) {
    if (self->moves_x && is_near(lane_x(self->place.v), lane_x(self->place_goal.v))) {
        self->moves_x = false;
        self->velocity.set_x(0.0f);
    }
    if (self->moves_y && is_near(vec_y(self->place.v), vec_y(self->place_goal.v))) {
        self->moves_y = false;
        self->velocity.set_y(0.0f);
    }
    if (self->moves_z && is_near(vec_z(self->place.v), vec_z(self->place_goal.v))) {
        self->moves_z = false;
        self->velocity.set_z(0.0f);
    }
}

static __inline__ bool reached_x(const Actor *self) {
    return lane_x(self->size_speed.v) != 0.0f && is_near(lane_x(self->size.v), lane_x(self->size_goal.v));
}
static __inline__ bool reached_y(const Actor *self) {
    return vec_y(self->size_speed.v) != 0.0f && is_near(vec_y(self->size.v), vec_y(self->size_goal.v));
}
static __inline__ bool reached_z(const Actor *self) {
    return vec_z(self->size_speed.v) != 0.0f && is_near(vec_z(self->size.v), vec_z(self->size_goal.v));
}

/* Grows a step further, and stops each lane that has its size. */
static __inline__ void actor_grow(Actor *self) {
    av1_fn_0032c2e0(self);
    if (reached_x(self)) {
        self->size_speed.set_x(0.0f);
        if (self->ends_with_x) av1_fn_002dc8b8(self, 0.0f);
    }
    if (reached_y(self)) {
        self->size_speed.set_y(0.0f);
        if (self->ends_with_y) av1_fn_002dc8b8(self, 0.0f);
    }
    if (reached_z(self)) {
        self->size_speed.set_z(0.0f);
        if (self->ends_with_z) av1_fn_002dc8b8(self, 0.0f);
    }
    self->grows = any_lane(self->size_speed.v);
    self->unk_27c = any_lane(self->unk_330.v);
}

/* Notes what the ground below the actor is made of. */
static __inline__ void actor_find_ground(Actor *self) {
    DownQuery query;
    query.filter.hits_any.set(av1_g_0042c6d8);
    query.aim_above(self->position, 1.0f);
    arena_reset(ARENA());
    const ContactList *contacts = (const ContactList *)PS2_PTR(game_find(GAME(), &query));
    if (contacts != 0) {
        av1_fn_002dd570(self, ray_surface(query.line_of_sight(), contacts));
    } else {
        av1_fn_002dd570(self, NO_SURFACE);
    }
    av1_fn_0020c8a8(&query, 2);
}

static __inline__ void actor_arrive(Actor *self) {
    Follower *follower = &self->follower;
    const Virtual *v = &((const FollowerTable *)PS2_PTR(self->follower.table))->arrived;
    PS2_CALLFN(void, (s32, s32, s32, Actor *), v->call)(PS2_ADDR(follower) + v->adjust, self->stop, 0, self);
}

/* Updates an actor after it moved: ends the movement, growth and fade that reached their goals. */
void func_0032D7E0(void *object) {
    Actor *self = (Actor *)object;
    if (!self->active) return;
    actor_stop_moving(self);
    if (self->turns) self->turns = any_lane(self->turn_speed.v);
    if (self->grows) actor_grow(self);
    if (self->fade_speed != 0.0f && is_near(((const Node *)PS2_PTR(self->node))->fade, self->fade_goal)) {
        self->fade_speed = 0.0f;
        if (self->ends_with_fade) av1_fn_002dc8b8(self, 0.0f);
    }
    if (self->state == 1) actor_find_ground(self);
    av1_fn_002dd250(self);
    if (self->stop >= 0) actor_arrive(self);
}
