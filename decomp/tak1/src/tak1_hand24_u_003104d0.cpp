#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern s32 av1_g_0042861c; /* Game */
extern u8 av1_g_00408d90[]; /* BlockTable of ContactList */
extern u8 av1_g_00408e80[]; /* table of Probe */
extern u8 av1_g_0040ee38[]; /* ShapeTable of Query */
extern u8 av1_g_004144b8[]; /* ShapeTable of Shape */
extern u8 av1_g_0041ce80[]; /* ShapeTable of RayQuery */
extern const s32 av1_g_0042c670;
extern const s32 av1_g_0042c688;
extern const s32 av1_g_0042c6c8;
extern const s32 av1_g_0042c7a0;
extern const s32 av1_g_0042c7a4;
extern const s32 av1_g_0042c7a8;
extern const s32 av1_g_0042c7ac;
extern const s32 av1_g_0042863c;
extern const s32 av1_g_0042864c;
extern const s32 av1_g_00428650;
extern const s32 av1_g_0042865c;
extern const s32 av1_g_00428660;
extern const s32 av1_g_00428664;
extern const s32 av1_g_00428668;
extern s32 av1_fn_0021d158(s32 size); /* operator new */
extern void av1_fn_0020d1c8(void *query, s32 how); /* destroys a RayQuery */
extern void av1_fn_00233d58(void *game, s32 contacts, void *arena, void *query);
extern const f32 av1_g_0042b840; /* pi */
extern const f32 av1_g_0042b844; /* 2 pi */
extern const s32 av1_g_0042ad60; /* no result */
extern const s32 av1_g_0042ad68; /* result: it was turned */
extern const s32 av1_g_0042ad74; /* result: it lost speed */
extern const s32 av1_g_0042c6d8;
extern f32 av1_fn_0037cdc8(f32 x, f32 z);
s32 func_003104D0(void *mover, const void *point, const void *wall);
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
    SearchShape() : Shape(FLAGS(av1_g_0042c7a0), FLAGS(av1_g_0042c7a4), FLAGS(av1_g_0042c7a8), FLAGS(av1_g_0042c7ac)) {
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

static __inline__ ps2_u128 vector_zero(void) {
    ps2_u128 v;
    PS2_MMI_ZERO_NV(v);
    return v;
}

static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 t;
    PS2_MMI_PEXTLW_NV(t, z, x);
    PS2_MMI_PEXTLW_NV(t, y, t);
    return t;
}

static __inline__ ps2_u128 subtract(ps2_u128 a, ps2_u128 b) { PS2_VU0J_V3(sub, xyzw, a, a, b); return a; }
static __inline__ ps2_u128 with_y(ps2_u128 v, ps2_u128 y) { PS2_VU0J_VBCK_VF0(add, x, y, v, y); return v; }
static __inline__ ps2_u128 plus_y(f32 d, ps2_u128 v) {
    ps2_u128 h;
    PS2_VU0J_QMTC2(h, d);
    PS2_VU0J_VBCK(add, y, x, h, h, v);
    return h;
}
static __inline__ ps2_u128 at_y(ps2_u128 v, f32 y) { PS2_VU0J_SETI_K(y, v, y); return v; }

class Vector {
public:
    ps2_u128 v;

    void set(f32 x, f32 y, f32 z) {
        v = vector(x, y, z);
    }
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
    u8 pad_3c[8];
    u8 found;           /* 0x44 */

    /* Points the ray from one place to another. */
    void aim(ps2_u128 from, ps2_u128 to) {
        line.start.v = from;
        line.span.v = subtract(to, from);
    }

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
};

class RayQuery : public Query {
public:
    Ray ray;            /* 0x60 */

    RayQuery() {
        only = 0;
        table = PS2_ADDR(av1_g_0041ce80);
        has_mesh = 0;
        ray.reset();
        set_mesh(PS2_ADDR(&ray));
        count();
    }
    /* Changes the height the ray starts at. */
    void start_at(ps2_u128 height) { ray.line.start.v = with_y(ray.line.start.v, height); }
    /* Makes the ray level. */
    void level() { ray.line.span.v = at_y(ray.line.span.v, 0.0f); }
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

typedef struct { f32 sine, cosine; } SinCos;

/* Three axes, one after the other. */
class Matrix {
public:
    f32 m[3][3];

    void set(f32 xx, f32 xy, f32 xz, f32 yx, f32 yy, f32 yz, f32 zx, f32 zy, f32 zz) {
        m[0][0] = xx; m[0][1] = xy; m[0][2] = xz;
        m[1][0] = yx; m[1][1] = yy; m[1][2] = yz;
        m[2][0] = zx; m[2][1] = zy; m[2][2] = zz;
    }
    void forward(Vector *to) const { to->set(m[2][0], m[2][1], m[2][2]); }
    void rotate_y(f32 angle);
};

typedef struct {
    u8 pad_00[0x40];
    Vector position;     /* 0x040 */
    Matrix axes;         /* 0x050 */
    u8 pad_74[0x0c];
    Vector velocity;     /* 0x080 */
    u8 pad_90[0x4e0];
    s32 blocked;         /* 0x570: how often it ran straight into a wall */
} Mover;

static __inline__ ps2_u128 add(ps2_u128 a, ps2_u128 b) { PS2_VU0J_V3(add, xyzw, a, a, b); return a; }
static __inline__ ps2_u128 scaled(ps2_u128 v, f32 s) {
    ps2_u128 k, r;
    PS2_VU0J_QMTC2(k, s);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, k);
    return r;
}
static __inline__ f32 lane_x(ps2_u128 v) { f32 f; PS2_MMI_W0_F(f, v); return f; }
static __inline__ f32 lane_y(ps2_u128 v) { f32 f; PS2_MMI_PROT3W_W1_NV(f, v); return f; }
static __inline__ f32 lane_z(ps2_u128 v) { f32 f; PS2_MMI_PEXTUW_Z_W2_NV(f, v); return f; }

/* Moves a point along a way. */
static __inline__ void move_by(Vector *point, ps2_u128 way) { point->v = add(point->v, way); }

/* The dot product of two vectors, in every use the same ones vector. */
static __inline__ ps2_u128 dot_lane(const ps2_u128 *of, const ps2_u128 *with) {
    ps2_u128 one, sum, a = *of, b = *with;
    PS2_VU0J_ACC(acc);
    PS2_VU0J_ONE(one);
    PS2_VU0J_V3(mul, xyzw, a, a, b);
    PS2_VU0J_ADDAY_H(acc, a);
    PS2_VU0J_MADDZ_H(sum, one, acc, a);
    return sum;
}
static __inline__ f32 dot(const ps2_u128 *a, const ps2_u128 *b) { f32 f; PS2_VU0J_QMFC2(f, dot_lane(a, b)); return f; }
static __inline__ f32 minus_dot(const ps2_u128 *a, const ps2_u128 *b) {
    ps2_u128 v = dot_lane(a, b);
    f32 f;
    PS2_VU0J_VBC_VF0(sub, x, x, v, v);
    PS2_VU0J_QMFC2(f, v);
    return f;
}

/* Length of a vector, as the bits of a float. */
static __inline__ s32 vec_length(const Vector *of) {
    f32 length = dot(&of->v, &of->v);
    s32 bits;
    PS2_FPU_SQRT_S(length, length);
    PS2_FPU_MFC1(bits, length);
    return bits;
}
static __inline__ f32 as_float(s32 bits) { f32 f; PS2_BITS_F32(f, bits); return f; }
static __inline__ u32 exponent(f32 x) {
    union { f32 f; u32 u; } b;
    b.f = x;
    return (b.u >> 23) & 0xff;
}
/* True when num / den could overflow, or den is zero or denormal. */
static __inline__ bool division_overflows(f32 num, f32 den) {
    u32 e = exponent(den);
    if (e != 0) return !(exponent(num) < e + 0x7f);
    return true;
}
/* Gives v length 1, unless it is too short for that. */
static __inline__ void normalize(Vector *v) {
    s32 length = vec_length(v);
    if (!division_overflows(1.0f, as_float(length))) {
        v->v = scaled(v->v, 1.0f / as_float(length));
    }
}

static __inline__ void sine_cosine(f32 angle, SinCos *to) {
    f32 s, c;
    PS2_VU0J_MICRO2(s, c, 0xd0, angle);
    to->sine = s;
    to->cosine = c;
}

inline void Matrix::rotate_y(f32 angle) {
    SinCos a;
    sine_cosine(angle, &a);
    set(a.cosine, 0.0f, -a.sine,
        0.0f, 1.0f, 0.0f,
        a.sine, 0.0f, a.cosine);
}

/* Angle wrapped to [-pi, pi]; anything absurdly large counts as 0. */
static __inline__ f32 wrap_angle(f32 angle) {
    if (angle > 1000.0f || angle < -1000.0f) angle = 0.0f;
    while (angle < -av1_g_0042b840) angle += av1_g_0042b844;
    while (angle > av1_g_0042b840) angle -= av1_g_0042b844;
    return angle;
}
static __inline__ f32 heading(ps2_u128 way) { return av1_fn_0037cdc8(lane_x(way), lane_z(way)); }

/* Takes the speed into a wall away from a mover, and turns the mover when it faces a steep wall. */
s32 func_003104D0(void *mover, const void *point, const void *wall) {
    Mover *self = (Mover *)mover;
    const Vector *place = (const Vector *)point;
    const Vector *normal = (const Vector *)wall;
    s32 result = av1_g_0042ad60;

    if (dot(&self->velocity.v, &normal->v) < 0.0f) {
        Vector ahead;
        result |= av1_g_0042ad74;
        move_by(&self->velocity, scaled(normal->v, minus_dot(&self->velocity.v, &normal->v)));
        ahead.v = subtract(place->v, self->position.v);
        normalize(&ahead);
        arena_reset(ARENA());
        RayQuery query;
        Ray *ray = &query.ray;
        ray->set_filter(av1_g_0042865c, av1_g_00428668);
        query.filter.hits_any = FLAGS(av1_g_0042c6d8);
        ray->aim(self->position.v, add(place->v, ahead.v));
        query.start_at(plus_y(0.5f, self->position.v));
        query.level();
        if (game_find(GAME(), &query) != 0) {
            Vector forward;
            self->axes.forward(&forward);
            normalize(&forward);
            f32 away = heading(normal->v);
            f32 facing = heading(forward.v);
            f32 turn = wrap_angle(facing - away);
            if (lane_y(normal->v) < 0.8f) {
                if (turn > 2.7f || turn < -2.7f) {
                    self->blocked++;
                } else {
                    if (turn > 0.0f) {
                        self->axes.rotate_y(facing - 0.3f);
                    } else {
                        self->axes.rotate_y(facing + 0.3f);
                    }
                    result |= av1_g_0042ad68;
                }
            }
        }
        av1_fn_0020d1c8(&query, 2);
    }
    return result;
}
