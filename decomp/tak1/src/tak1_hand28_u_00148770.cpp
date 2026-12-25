/* Built with -fno-regmove: the plain profiles lose the copies that the lane setters make (50 lines). 0x151730 and 0x1517a8
   match only without the flag, so this function and 0x154e40 cannot share one file with them. */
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
extern const s32 av1_g_00428660;
extern const s32 av1_g_00428664;
extern const s32 av1_g_00428668;
extern const f32 av1_g_0042c100;
extern const f32 av1_g_0042c108;
extern s32 av1_fn_0021d158(s32 size); /* operator new */
extern void av1_fn_0020c8a8(void *query, s32 how); /* destroys a RayQuery */
extern u8 av1_g_0042cdf0[8]; /* random numbers */
extern const char av1_g_00422d50[];
extern const char av1_g_00422768[];
extern const char av1_g_003f3280[];
extern const char av1_g_00422d60[];
extern s32 av1_fn_002c5ee0(void *random, s32 low, s32 high);
extern f32 av1_fn_002c5f90(void *random, f32 low, f32 high);
extern s32 av1_fn_0018dfb0(const char *name, const char *model, const char *type, const void *position, s32 owner, f32 speed); /* makes an object */
extern void av1_fn_002fece0(s32 model);
extern s32 av1_fn_002a2f48(const char *name, void *position, s32 a2, s32 a3, s32 a4, s32 a5, f32 delay, f32 r, f32 g, f32 b, s32 a10, s32 a11, s32 a12); /* starts an effect */
extern void av1_fn_00233d58(void *game, s32 contacts, void *arena, void *query);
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
    bool is(const Flags &kind, const Flags &mask) const { return (bits & mask.bits) == kind.bits; }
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

    const void *data() const { return &v; }
    void set(ps2_u128 to) { v = to; }
    void set_x(f32 x) { ps2_u128 r = v; PS2_VU0J_SETI_K(x, r, x); v = r; }
    void set_y(f32 y) { ps2_u128 r = v; PS2_VU0J_SETI_K(y, r, y); v = r; }
    void set_z(f32 z) { ps2_u128 r = v; PS2_VU0J_SETI_K(z, r, z); v = r; }
    /* Takes one lane of another vector. */
    void take_x(ps2_u128 from) { ps2_u128 r = v; PS2_VU0J_VBCK_VF0(add, x, x, r, from); v = r; }
    void take_z(ps2_u128 from) { ps2_u128 r = v; PS2_VU0J_VBCK_VF0(add, z, z, r, from); v = r; }
};

class Line {
public:
    Vector start;       /* 0x00 */
    Vector span;        /* 0x10 */

    /* Looks down from a point. */
    void aim(f32 x, f32 y, f32 z) {
        span.set(vector(0.0f, -1.0f, 0.0f));
        start.set_y(y);
        start.set_x(x);
        start.set_z(z);
    }

    void reset() {
        start.v = vector_zero();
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
        filter = 0;
        set_filter(av1_g_0042864c, av1_g_00428664);
        set_filter(av1_g_0042863c, av1_g_00428660);
        set_filter(av1_g_00428650, av1_g_00428668);
        found = 0;
        nearest = 0.0f;
        farthest = 1.0f;
    }

    /* Looks straight down from the usual height. */
    void look_down() {
        set_filter(av1_g_0042864c, av1_g_00428664);
        set_filter(av1_g_0042863c, av1_g_00428660);
        set_filter(av1_g_00428654, av1_g_00428668);
        nearest = 0.0f;
        farthest = av1_g_0042c108;
        line.aim(0.0f, av1_g_0042c100, 0.0f);
    }
};

class RayQuery : public Query {
public:
    Ray ray;            /* 0x60 */

    RayQuery() {
        only = 0;
        table = PS2_ADDR(av1_g_0041cdd0);
        has_mesh = 0;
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

static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_VU0J_QMFC2(f, v); return f; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

/* The sum of the x of one vector and the y of another, in the x of the result. */
static __inline__ ps2_u128 x_and_y(ps2_u128 x, ps2_u128 v) { PS2_VU0J_VBCK(add, y, x, x, x, v); return x; }
static __inline__ ps2_u128 lane(f32 x) { ps2_u128 v; PS2_VU0J_QMTC2(v, x); return v; }
/* The y of a vector raised by d. */
static __inline__ f32 y_plus(f32 d, ps2_u128 v) { f32 r; PS2_VU0J_QMFC2(r, x_and_y(lane(d), v)); return r; }

/* A ray that looks straight down, from a height of its own. */
class DownQuery : public RayQuery {
public:
    Vector hit() const { return ray.hit; }
    DownQuery() {
        ray.look_down();
    }
};

static __inline__ ps2_u128 add(ps2_u128 a, ps2_u128 b) { PS2_VU0J_V3(add, xyzw, a, a, b); return a; }
static __inline__ ps2_u128 subtract(ps2_u128 a, ps2_u128 b) { PS2_VU0J_V3(sub, xyzw, a, a, b); return a; }
static __inline__ ps2_u128 scaled(ps2_u128 v, f32 s) {
    ps2_u128 k, r;
    PS2_VU0J_QMTC2(k, s);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, k);
    return r;
}
static __inline__ ps2_u128 cross(ps2_u128 a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_OPMULA_H(acc, a, b);
    PS2_VU0J_OPMSUB_H(r, b, a, acc);
    return r;
}
/* The x or z of a vector moved by d, in the x of the result. */
static __inline__ ps2_u128 x_plus(ps2_u128 v, f32 d) { ps2_u128 k, r; PS2_VU0J_QMTC2(k, d); PS2_VU0J_VBC(add, x, x, r, v, k); return r; }
static __inline__ ps2_u128 z_plus(f32 d, ps2_u128 v) { ps2_u128 k, r; PS2_VU0J_QMTC2(k, d); PS2_VU0J_VBC(add, z, x, r, k, v); return r; }
/* A vector with another x or z. */
static __inline__ ps2_u128 with_z(ps2_u128 v, ps2_u128 x) { PS2_VU0J_VBCK_VF0(add, x, z, v, x); return v; }

/* A number kept in a general register, as this compiler keeps the result of a vector function. */
typedef ps2_u128 Number;
static __inline__ Number number(f32 value) { Number n; PS2_FPU_MFC1_Q(n, value); return n; }
static __inline__ f32 value_of(Number n) { f32 r; PS2_MMI_W0_F(r, n); return r; }
/* The same through an integer register, where the exponent is looked at. */
static __inline__ f32 float_of(Number n) { f32 f; PS2_MMI_W0_MOVE_NV(f, n); return f; }

static __inline__ u32 exponent(f32 x) {
    union { f32 f; u32 u; } b;
    b.f = x;
    return (b.u >> 23) & 0xff;
}
/* True when num / den could overflow, or den is zero or denormal. */
static __inline__ bool division_overflows(f32 num, Number den) {
    u32 e = exponent(float_of(den));
    if (e != 0) return !(exponent(num) < e + 0x7f);
    return true;
}
/* The square of the length of a vector, in the x of the result. */
static __inline__ ps2_u128 square_length(ps2_u128 v) {
    ps2_u128 sum;
    ps2_u128 squares;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_V3(mul, xyzw, squares, v, v);
    PS2_VU0J_ONE(sum);
    PS2_VU0J_ADDAY_H(acc, squares);
    PS2_VU0J_MADDZ_H(sum, sum, acc, squares);
    return sum;
}
/* The length of a vector. */
static __inline__ Number vec_length(ps2_u128 v) {
    return number(__builtin_sqrtf(value_of(square_length(v))));
}
/* Gives a vector length 1, unless it is too short for that. */
static __inline__ void normalize(Vector *v) {
    Number length = vec_length(v->v);
    if (!division_overflows(1.0f, length)) v->v = scaled(v->v, 1.0f / value_of(length));
}

typedef struct {
    u8 pad_00[0xc8];
    Virtual start;      /* 0x0c8 */
    u8 pad_d0[0xa0];
    Virtual show;       /* 0x170 */
} ObjectTable;

typedef struct {
    u8 pad_00[0x30];
    s32 table;          /* 0x30: ObjectTable */
    u8 pad_34[0x0c];
    Vector position;    /* 0x40 */
    u8 pad_50[0x54];
    s32 model;          /* 0xa4 */
} Object;

typedef struct {
    u8 pad_000[0x40];
    Vector position;    /* 0x040 */
    u8 pad_050[0x420];
    Vector facing;      /* 0x470 */
} Thrower;

static __inline__ void object_start(Object *object) {
    const Virtual *entry = &((const ObjectTable *)PS2_PTR(object->table))->start;
    PS2_CALLFN(void, (s32), entry->call)(PS2_ADDR(object) + entry->adjust);
}
static __inline__ void object_show(Object *object) {
    const Virtual *entry = &((const ObjectTable *)PS2_PTR(object->table))->show;
    PS2_CALLFN(void, (s32), entry->call)(PS2_ADDR(object) + entry->adjust);
}

/* Drops two to four things around an object, side by side, onto the ground. */
extern "C" void func_00148770(const Thrower *self) {
    s32 count = av1_fn_002c5ee0(av1_g_0042cdf0, 2, 4);
    Vector place;
    Vector side;
    s32 i;
    const ps2_u128 up = vector(0.0f, 1.0f, 0.0f);
    side.v = self->facing.v;
    place.v = self->position.v;
    side.set_y(0.0f);
    normalize(&side);
    side.v = cross(side.v, up);
    for (i = 0; i < count; i++) {
        switch (i) {
        case 0:
            break;
        case 1:
            place.v = add(place.v, side.v);
            break;
        case 2:
            place.v = self->position.v;
            place.v = subtract(place.v, side.v);
            break;
        case 3:
            place.v = self->position.v;
            place.v = add(place.v, scaled(side.v, 2.0f));
            break;
        }
        place.take_x(x_plus(place.v, av1_fn_002c5f90(av1_g_0042cdf0, -0.9f, 0.9f)));
        place.v = with_z(place.v, z_plus(av1_fn_002c5f90(av1_g_0042cdf0, -0.9f, 0.9f), place.v));
        Vector above = self->position;
        above.take_x(place.v);
        above.take_z(place.v);
        DownQuery query;
        query.filter.hits_any = FLAGS(av1_g_0042c6d8);
        query.ray.line.aim(lane_x(above.v), y_plus(0.2f, above.v), lane_z(above.v));
        arena_reset(ARENA());
        if (game_find(GAME(), &query) != 0) {
            Object *object = (Object *)PS2_PTR(av1_fn_0018dfb0(av1_g_00422d50, av1_g_00422768, av1_g_003f3280, query.hit().data(), -1, 0.0f));
            object_start(object);
            av1_fn_002fece0(object->model);
            av1_fn_002a2f48(av1_g_00422d60, &object->position, 0, 0, 0, 0, 0.0f, 1.0f, 1.0f, 1.0f, 0, -1, 0);
            object_show(object);
        }
        av1_fn_0020c8a8(&query, 2);
    }
}
