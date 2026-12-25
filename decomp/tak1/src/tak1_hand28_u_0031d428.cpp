/* Built with -fno-regmove, as its neighbours 0x3118b0, 0x311910, 0x311980 and 0x312278: without it gcc drops register copies that
   retail keeps. No promoted function that breaks with the flag lies between 0x2e85d0 and 0x328af8. */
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
extern u8 av1_g_00408e50[]; /* table of Overlap */
extern u8 av1_g_00408e68[]; /* and of its base */
extern const s32 av1_g_0042c830[2]; /* Kind of what can be pushed */
extern s32 av1_g_0042ad84; /* Level */
extern s32 av1_fn_0023eb48(void *overlap);
void func_0031D428(void *actor);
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
    ps2_u128 xz, all;
    PS2_MMI_PEXTLW_NV(xz, z, x);
    PS2_MMI_PEXTLW_NV(all, y, xz);
    return all;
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
    void set(ps2_u128 to) { v = to; }
    void set(f32 x, f32 y, f32 z) { v = vector(x, y, z); }
};

class Line {
public:
    Vector start;       /* 0x00 */
    Vector span;        /* 0x10 */

    void reset() {
        start.set(vector_zero());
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
    u8 pad_3c[8];
    u8 found;           /* 0x44 */
    u8 pad_45[0x0b];
    Vector hit;         /* 0x50 */

    /* Changes the bits of a mask. */
    void set_filter(s32 value, s32 mask) { filter = (filter & ~mask) | (value & mask); }

    void reset() {
        kind = 1;
        line.reset();
        found = 0;
        nearest = 0.0f;
        farthest = 1.0f;
        filter = 0;
        set_filter(av1_g_0042864c, av1_g_00428664);
        set_filter(av1_g_0042863c, av1_g_00428660);
        set_filter(av1_g_00428650, av1_g_00428668);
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

static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_MOVE_NV(f, v); return f; }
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
        ray.nearest = 0.0f;
        ray.farthest = av1_g_0042c108;
        ray.set_filter(av1_g_0042864c, av1_g_00428664);
        ray.set_filter(av1_g_0042863c, av1_g_00428660);
        ray.set_filter(av1_g_00428654, av1_g_00428668);
        ray.line.span.set(0.0f, -1.0f, 0.0f);
        ray.line.start.v = at_y(ray.line.start.v, av1_g_0042c100);
        ray.line.start.v = at_x(ray.line.start.v, 0.0f);
        ray.line.start.v = at_z(ray.line.start.v, 0.0f);
    }
};

class Vec3 {
public:
    f32 x, y, z;

    Vec3() {}
    void set(f32 to_x, f32 to_y, f32 to_z) { x = to_x; y = to_y; z = to_z; }
    f32 sum() const { return x + y + z; }
};

/* The box round a thing, from its middle. */
typedef struct {
    s32 kind;           /* 0x00 */
    Vec3 low;           /* 0x04 */
    Vec3 high;          /* 0x10 */
    f32 radius;         /* 0x1c */
} Bounds;

/* The directions of an actor's own axes. */
typedef struct {
    f32 x[3];
    f32 y[3];
    f32 z[3];
} Axes;

typedef struct {
    s32 flags;          /* 0x000 */
    u8 pad_004[0x3c];
    Vector position;    /* 0x040 */
    Axes axes;          /* 0x050 */
    u8 pad_074[0x11c];
    Bounds bounds;      /* 0x190 */
    u8 pad_1b0[0xdd];
    u8 fixed_center;    /* 0x28d */
    u8 pad_28e[0x12];
    Vector center;      /* 0x2a0 */
    Vector local_center; /* 0x2b0 */
} Actor;

/* An object of the level, in the list of all of them. */
typedef struct {
    s32 object;         /* 0x00: Actor */
    u8 pad_04[0x10];
    s32 next;           /* 0x14: Entry */
} Entry;

typedef struct {
    u8 pad_00[0x2c];
    s32 first;          /* 0x2c: Entry */
} Level;

#define LEVEL() ((const Level *)PS2_PTR(av1_g_0042ad84))

/* What two shapes have in common at one point. */
class Contact {
public:
    u8 pad_00[0x18];

    Contact() {}
};

/* A test in which things take part. */
class Test {
public:
    s32 count;          /* 0x00 */
    u8 pad_04[0x0c];
    s32 table;          /* 0x10 */
    u8 pad_14[0x0c];

    Test() {
        table = PS2_ADDR(av1_g_00408e68);
        count = 0;
    }
    ~Test() { table = PS2_ADDR(av1_g_00408e68); }
};

/* A test of a kind of its own. */
class KindTest : public Test {
public:
    s32 kind;           /* 0x20 */
    u8 pad_24[0x0c];

    KindTest(s32 of) : kind(of) {}
};

/* A test of two shapes against each other. */
class PairTest : public KindTest {
public:
    s32 first;          /* 0x30: Bounds */
    s32 second;         /* 0x34: Bounds */

    PairTest(const Bounds *one, const Bounds *other) : KindTest(3) {
        table = PS2_ADDR(av1_g_00408e50);
        first = PS2_ADDR(one);
        second = PS2_ADDR(other);
    }
};

/* The same, with room for where they touch. */
class Overlap : public PairTest {
public:
    s32 state;          /* 0x38 */
    u8 pad_3c[4];
    Contact contacts[48]; /* 0x40 */
    u8 pad_4c0[0x20];

    Overlap(const Bounds *one, const Bounds *other) : PairTest(one, other) { state = 0; }
};

static __inline__ Vector add(Vector a, Vector b) { ps2_u128 r; PS2_VU0J_V3(add, xyzw, r, a.v, b.v); return Vector(r); }
static __inline__ Vector subtract(Vector a, Vector b) { ps2_u128 r; PS2_VU0J_V3(sub, xyzw, r, a.v, b.v); return Vector(r); }
static __inline__ Vector scaled(Vector v, f32 by) { ps2_u128 r; PS2_VU0J_VBC(mul, x, xyzw, r, v.v, number(by)); return Vector(r); }
static __inline__ f32 root(f32 v) { f32 r; PS2_FPU_SQRT_S(r, v); return r; }
static __inline__ bool less(f32 a, f32 b) { return a < b; }

static __inline__ f32 square(Vector a) {
    ps2_u128 one, sum, squares;
    f32 r;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, squares, a.v, a.v);
    PS2_VU0J_ADDAY_H(acc, squares);
    PS2_VU0J_MADDZ_H(sum, one, acc, squares);
    PS2_VU0J_QMFC2(r, sum);
    return r;
}
/* The square of a length. */
static __inline__ f32 square(const Vec3 &v) {
    Vec3 squares;
    squares.set(v.x * v.x, v.y * v.y, v.z * v.z);
    return squares.sum();
}

/* Length of a vector, as the bits of a float. */
static __inline__ s32 length(const Vector *v) {
    s32 bits;
    PS2_FPU_MFC1(bits, root(square(*v)));
    return bits;
}
static __inline__ f32 as_float(s32 bits) { f32 f; PS2_BITS_F32(f, bits); return f; }
/* A vector over a length, which comes as the bits of a float. */
static __inline__ Vector divided(Vector v, s32 length) {
    f32 by;
    PS2_FPU_MTC1(by, length);
    return scaled(v, 1.0f / by);
}
static __inline__ u32 exponent(f32 x) {
    union { f32 f; u32 u; } b;
    b.f = x;
    return (b.u >> 23) & 0xff;
}
/* True when n / d could overflow, or d is zero or denormal. */
static __inline__ bool division_overflows(f32 n, f32 d) {
    u32 e = exponent(d);
    if (e != 0) return !(exponent(n) < e + 0x7f);
    return true;
}
/* Gives v length 1; false if it is too short for that. */
static __inline__ bool normalize(Vector *v) {
    s32 size = length(v);
    if (division_overflows(1.0f, as_float(size))) return false;
    *v = divided(*v, size);
    return true;
}

/* Turns a vector from an actor's own axes to those of the world. */
static __inline__ Vector turned(const Axes *axes, ps2_u128 v) {
    f32 x = number_x(v), y = lane_y(v), z = lane_z(v);
    return Vector(vector(x * axes->x[0] + y * axes->y[0] + z * axes->z[0],
                         x * axes->x[1] + y * axes->y[1] + z * axes->z[1],
                         x * axes->x[2] + y * axes->y[2] + z * axes->z[2]));
}

/* A kind of object, and the bits that tell it. */
typedef struct { s32 value, mask; } Kind;
#define KIND(global) (*(const Kind *)(const void *)&(global))

/* Whether an object is of a kind. */
static __inline__ bool object_is(const Actor *object, const Kind &kind) { return (object->flags & kind.mask) == kind.value; }

/* Pushes an actor out of all others it overlaps, and puts it on the ground there. */
void func_0031D428(void *actor) {
    Actor *self = (Actor *)actor;
    f32 own_size = square(self->bounds.high);
    s32 entry = LEVEL()->first;

    while (entry != 0) {
        Actor *other = (Actor *)PS2_PTR(((const Entry *)PS2_PTR(entry))->object);
        const Level *level = LEVEL();
        if (entry != 0) {
            entry = ((const Entry *)PS2_PTR(entry))->next;
        } else {
            entry = level->first;
        }
        if (other == self) continue;
        if (!object_is(other, KIND(av1_g_0042c830))) continue;
        const Bounds *bounds = &other->bounds;
        f32 size = square(bounds->high);
        if (size > 1000.0f) continue;

        Vector away = subtract(self->position, other->position);
        if (less(square(away), own_size + size)) {
            Overlap overlap(&self->bounds, bounds);
            if (av1_fn_0023eb48(&overlap)) {
                away.v = at_y(away.v, 0.0f);
                if (!normalize(&away)) {
                    away.set(1.0f, 0.0f, 0.0f);
                }
                away = scaled(away, root(own_size + size));
                self->position = add(self->position, away);

                arena_reset(ARENA());
                DownQuery query;
                query.filter.skips_any = FLAGS(av1_g_0042c6a8);
                query.set_object(PS2_ADDR(self));
                query.ray.line.start.v = at_y(query.ray.line.start.v, y_plus(1.0f, self->position.v));
                query.ray.line.start.v = at_x(query.ray.line.start.v, lane_x(self->position.v));
                f32 z = lane_z(self->position.v);
                query.ray.line.span.set(0.0f, -1.0f, 0.0f);
                query.ray.line.start.v = at_z(query.ray.line.start.v, z);
                if (game_find(GAME(), &query) != 0) {
                    self->position.v = at_y(self->position.v, lane_y(query.ray.hit.v));
                }
                if (!self->fixed_center) {
                    self->center = add(turned(&self->axes, self->local_center.v), self->position);
                }
                av1_fn_0020c8a8(&query, 2);
            }
        }
    }
}
