#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern s32 av1_g_0042861c; /* Game */
extern u8 av1_g_003ff560[]; /* ShapeTable of BoxQuery */
extern u8 av1_g_00408cf0[]; /* ShapeTable of SphereQuery */
extern u8 av1_g_00408d90[]; /* BlockTable of ContactList */
extern u8 av1_g_00408e80[]; /* table of Probe */
extern u8 av1_g_0040ee38[]; /* ShapeTable of Query */
extern u8 av1_g_004144b8[]; /* ShapeTable of Shape */
extern u8 av1_g_0043f9a0[]; /* Clock */
extern u8 av1_g_004442a8[]; /* the messages */
extern const s32 av1_g_0042c670;
extern const s32 av1_g_0042c678;
extern const s32 av1_g_0042c688;
extern const s32 av1_g_0042c6c8;
extern const s32 av1_g_0042c6e8;
extern const s32 av1_g_0042c6f0;
extern const s32 av1_g_0042c708;
extern const s32 av1_g_0042c720;
extern const s32 av1_g_0042c7c0;
extern const s32 av1_g_0042c7c4;
extern const s32 av1_g_0042c7c8;
extern const s32 av1_g_0042c7cc;
extern const s32 av1_g_0042c7f0;
extern const s32 av1_g_0042c7f4;
extern const s32 av1_g_0042c7f8;
extern const s32 av1_g_0042c7fc;
extern s32 av1_fn_0014fc88(void *self, void *holder);
extern ps2_u128 av1_fn_00151438(const void *self, void *holder, s32 kind, u8 *part); /* where a part of the holder is */
extern s32 av1_fn_001514b0(void *self, void *holder, s32 part);
extern void av1_fn_0020cee0(void *query, s32 how); /* destroys a SphereQuery */
extern void av1_fn_0020f148(void *query, s32 how); /* destroys a BoxQuery */
extern s32 av1_fn_0021d158(s32 size); /* operator new */
extern void av1_fn_00233d58(void *game, s32 contacts, void *arena, void *query);
extern s32 av1_fn_0029f7c0(s32 a0, s32 mask);
extern void av1_fn_0029f830(s32 a0, s32 a1);
extern s32 av1_fn_002c2410(s32 object, s16 kind, s32 a2);
extern void av1_fn_002c3b48(void *messages, s32 kind, s32 a2, s32 a3);
extern void av1_fn_002db8b8(s32 effect);
extern void av1_fn_002db9c0(s32 effect, f32 time);
extern void av1_fn_002db9f8(s32 effect, void *ids);
extern void av1_fn_002dba68(s32 effect, void *low, void *high, s32 merge);
extern void av1_fn_002dd030(void *holder, s32 part, void *axes); /* how a part of the holder is turned */
extern void av1_fn_00331a78(void *axes); /* makes the axes straight and of length 1 */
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
    void set(const s32 &to) { bits = to; }
    void add(const s32 &more) { bits |= more; }
};

typedef struct {
    u8 pad_00[0x24];
    s32 object;         /* 0x24 */
    u8 pad_28[0x0c];
    s32 next;           /* 0x34: Place */
} Place;

typedef struct {
    u8 pad_00[0x28];
    s32 places;         /* 0x28: Place */
    u8 pad_2c[8];
    s32 next;           /* 0x34: Contact */
} Contact;

typedef struct {
    Block block;        /* 0x00 */
    s32 first;          /* 0x20: Contact */
    u8 pad_24[0x0c];
} ContactList;

class Vec3 {
public:
    f32 x, y, z;
    Vec3() {}
    Vec3(f32 to_x, f32 to_y, f32 to_z) : x(to_x), y(to_y), z(to_z) {}
    Vec3 operator=(ps2_u128 v);
    Vec3 minus(f32 by) const { return Vec3(x - by, y - by, z - by); }
    Vec3 plus(f32 by) const { return Vec3(x + by, y + by, z + by); }
};

enum { MAX_IDS = 50, BOX = 3, SPHERE = 4 };

typedef struct {
    u8 pad_00[0x24];
    s32 count;          /* 0x24 */
    u8 pad_28[4];
    s32 items;          /* 0x2c */
} Group;

typedef struct {
    f32 right[4];
    f32 up[4];
    f32 at[4];
    f32 position[4];
} Matrix;

typedef struct {
    s32 unk_00;
    Vec3 centre;        /* 0x04 */
} Model;

/* A model for each distance. */
typedef struct {
    s32 near;           /* 0x00: Model */
    s32 far;            /* 0x04: Model */
    union {
        f32 ranges[2];
        s32 last;       /* Model; the same word as the first range */
    };                  /* 0x08 */
} ModelSet;

typedef struct {
    u8 pad_00[0x20];
    Virtual measure;    /* 0x20 */
} ShownTable;

/* Something that knows how to work out the bounds of its node. */
typedef struct {
    s32 table;          /* 0x00: ShownTable */
} Shown;

typedef struct {
    u8 unk_00;
    u8 flags;           /* 0x01 */
    u16 more_flags;     /* 0x02 */
    u8 pad_04[0x0c];
    Matrix matrix;      /* 0x10 */
    Vec3 centre;        /* 0x50 */
    f32 radius;         /* 0x5c */
    Vec3 min;           /* 0x60 */
    Vec3 max;           /* 0x6c */
    s32 shown;          /* 0x78: Model, ModelSet or Shown */
} Node;

enum { NODE_MEASURED_BY_SHOWN = 0x20, NODE_HAS_SET = 4 };

class IdList {
public:
    s32 unk_00;
    s32 count;          /* 0x04 */
    s32 capacity;       /* 0x08 */
    s32 ids;            /* 0x0c */

    IdList() : count(0), capacity(0), ids(0) {}
};
/* A list that brings its own room. */
class IdBuffer : public IdList {
public:
    s32 room[MAX_IDS];  /* 0x10 */

    IdBuffer() {
        capacity = MAX_IDS;
        ids = PS2_ADDR(room);
    }
};

/* Three axes. */
class Axes {
public:
    f32 m[3][3];

    Axes() {}
    void set(f32 xx, f32 xy, f32 xz, f32 yx, f32 yy, f32 yz, f32 zx, f32 zy, f32 zz) {
        m[0][0] = xx; m[0][1] = xy; m[0][2] = xz;
        m[1][0] = yx; m[1][1] = yy; m[1][2] = yz;
        m[2][0] = zx; m[2][1] = zy; m[2][2] = zz;
    }
    void set_identity() {
        m[0][0] = 1.0f; m[0][1] = 0.0f; m[0][2] = 0.0f;
        m[1][0] = 0.0f; m[1][1] = 1.0f; m[1][2] = 0.0f;
        m[2][0] = 0.0f; m[2][1] = 0.0f; m[2][2] = 1.0f;
    }
    void copy(const Axes &from) {
        m[0][0] = from.m[0][0]; m[0][1] = from.m[0][1]; m[0][2] = from.m[0][2];
        m[1][0] = from.m[1][0]; m[1][1] = from.m[1][1]; m[1][2] = from.m[1][2];
        m[2][0] = from.m[2][0]; m[2][1] = from.m[2][1]; m[2][2] = from.m[2][2];
    }
    /* This rotation followed by another one. */
    Axes times(const Axes &by) const {
        Axes result;
        result.set(m[0][0] * by.m[0][0] + m[0][1] * by.m[1][0] + m[0][2] * by.m[2][0],
                   m[0][0] * by.m[0][1] + m[0][1] * by.m[1][1] + m[0][2] * by.m[2][1],
                   m[0][0] * by.m[0][2] + m[0][1] * by.m[1][2] + m[0][2] * by.m[2][2],
                   m[1][0] * by.m[0][0] + m[1][1] * by.m[1][0] + m[1][2] * by.m[2][0],
                   m[1][0] * by.m[0][1] + m[1][1] * by.m[1][1] + m[1][2] * by.m[2][1],
                   m[1][0] * by.m[0][2] + m[1][1] * by.m[1][2] + m[1][2] * by.m[2][2],
                   m[2][0] * by.m[0][0] + m[2][1] * by.m[1][0] + m[2][2] * by.m[2][0],
                   m[2][0] * by.m[0][1] + m[2][1] * by.m[1][1] + m[2][2] * by.m[2][1],
                   m[2][0] * by.m[0][2] + m[2][1] * by.m[1][2] + m[2][2] * by.m[2][2]);
        return result;
    }
    Axes scaled(f32 by) const {
        Axes result;
        result.m[0][0] = m[0][0] * by;
        result.m[0][1] = m[0][1] * by;
        result.m[0][2] = m[0][2] * by;
        result.m[1][0] = m[1][0] * by;
        result.m[1][1] = m[1][1] * by;
        result.m[1][2] = m[1][2] * by;
        result.m[2][0] = m[2][0] * by;
        result.m[2][1] = m[2][1] * by;
        result.m[2][2] = m[2][2] * by;
        return result;
    }
    /* The same product, worked out and stored one number at a time. */
    Axes multiplied(const Axes &by) const {
        Axes product;
        product.m[0][0] = m[0][0] * by.m[0][0] + m[0][1] * by.m[1][0] + m[0][2] * by.m[2][0];
        product.m[0][1] = m[0][0] * by.m[0][1] + m[0][1] * by.m[1][1] + m[0][2] * by.m[2][1];
        product.m[0][2] = m[0][0] * by.m[0][2] + m[0][1] * by.m[1][2] + m[0][2] * by.m[2][2];
        product.m[1][0] = m[1][0] * by.m[0][0] + m[1][1] * by.m[1][0] + m[1][2] * by.m[2][0];
        product.m[1][1] = m[1][0] * by.m[0][1] + m[1][1] * by.m[1][1] + m[1][2] * by.m[2][1];
        product.m[1][2] = m[1][0] * by.m[0][2] + m[1][1] * by.m[1][2] + m[1][2] * by.m[2][2];
        product.m[2][0] = m[2][0] * by.m[0][0] + m[2][1] * by.m[1][0] + m[2][2] * by.m[2][0];
        product.m[2][1] = m[2][0] * by.m[0][1] + m[2][1] * by.m[1][1] + m[2][2] * by.m[2][1];
        product.m[2][2] = m[2][0] * by.m[0][2] + m[2][1] * by.m[1][2] + m[2][2] * by.m[2][2];
        return product;
    }
    void rotate(ps2_u128 angles);
};

/* How something is held: where, how it is turned, and how it grows. */
typedef struct {
    s32 kind;            /* 0x00 */
    s32 has_bounds;      /* 0x04 */
    s32 look;            /* 0x08 */
    s32 path;            /* 0x0c */
    ps2_u128 offset;     /* 0x10 */
    ps2_u128 angles;     /* 0x20 */
    u8 pad_30[0x14];
    f32 scale;           /* 0x44 */
    f32 growth;          /* 0x48: a second */
    u8 pad_4c[0x0c];
    s32 flags;           /* 0x58 */
} Pose;
enum { TAKES_KIND = 2, MAY_EXCEED = 0x80, GROWS_BY_PART = 0x100 };
enum { WHIP = 0x1a, LASSO = 0x21 };

/* The model of what is held. */
typedef struct {
    Node node;           /* 0x000 */
    u8 pad_07c[0x8c];
    u16 kind;            /* 0x108 */
    u8 pad_10a[0x6a];
    s32 object;          /* 0x174 */
} HeldModel;

typedef struct {
    u8 pad_00[0x0c];
    s32 skeleton;        /* 0x00c */
    u8 pad_10[0xf8];
    u16 kind;            /* 0x108 */
} HolderModel;
typedef struct {
    u8 pad_00[0x40];
    ps2_u128 position;   /* 0x40 */
    Axes axes;           /* 0x50 */
    u8 pad_74[0x30];
    s32 model;           /* 0xa4: HolderModel */
} Holder;

typedef struct { u8 pad_00[0x30]; ps2_u128 position; } Joint;
typedef struct { u8 pad_00[0x84]; f32 radius; u8 pad_88[8]; } Link;
/* A rope or a trail that hangs from what is held. */
typedef struct {
    u8 pad_00[8];
    s32 count;           /* 0x08 */
    s32 joints;          /* 0x0c: Joint */
    u8 pad_10[0x44];
    s32 links;           /* 0x54: Link */
    u8 pad_58[0x40];
    f32 step;            /* 0x98: a second */

    f32 radius(s32 link) const { return ((const Link *)PS2_PTR(links))[link].radius; }
    const ps2_u128 &position(s32 joint) const { return ((const Joint *)PS2_PTR(joints))[joint].position; }
} Rope;
typedef struct { s32 rope; } Trail;
typedef struct { u8 pad_000[0x1b0]; ps2_u128 position; } Ends;
typedef struct { u8 pad_000[0x380]; ps2_u128 before, speed; } Motion;

typedef struct {
    s32 pose;            /* 0x00: Pose */
    u8 pad_04[0x28];
    s32 model;           /* 0x2c: HeldModel */
    s32 trail;           /* 0x30: Trail */
    s32 swings;          /* 0x34 */
    u8 pad_38[8];
    ps2_u128 swing;      /* 0x40 */
    u8 trail_is_new;     /* 0x50 */
} Held;

typedef struct { u8 pad_00[0x1c]; f32 step; } Clock;
#define CLOCK ((const Clock *)(const void *)av1_g_0043f9a0)
#define POSE(self) ((Pose *)PS2_PTR((self)->pose))
#define MODEL(self) ((HeldModel *)PS2_PTR((self)->model))
#define HOLDER_MODEL(holder) ((const HolderModel *)PS2_PTR((holder)->model))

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

static __inline__ f32 vec_x(ps2_u128 v) {
    f32 f;
    PS2_MMI_W0_F(f, v);
    return f;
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

inline Vec3 Vec3::operator=(ps2_u128 v) {
    PS2_MMI_SW_W0(&x, v);
    y = vec_y(v);
    z = vec_z(v);
    return *this;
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

static __inline__ ps2_u128 vec_zero(void) {
    ps2_u128 v;
    PS2_MMI_ZERO_NV(v);
    return v;
}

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

class Box {
public:
    s32 kind;           /* 0x00 */
    Vec3 min;           /* 0x04 */
    Vec3 max;           /* 0x10 */

    void start() { kind = BOX; }
    void set(ps2_u128 low, ps2_u128 high) {
        min = low;
        max = high;
    }
};

/* The part of a BoxQuery that is ready before its box is. */
class BoxQueryBase : public Query {
public:
    BoxQueryBase() : Query(av1_g_0042c7c0, av1_g_0042c7c4, av1_g_0042c7c8, av1_g_0042c7cc) {
        only = 0;
        has_mesh = 0;
        table = PS2_ADDR(av1_g_003ff560);
    }
};

class BoxQuery : public BoxQueryBase {
public:
    Box box;            /* 0x5c */

    BoxQuery() {
        box.start();
        set_mesh(PS2_ADDR(&box));
        count();
    }
};

/* A vector that starts at 0. */
class Vector {
public:
    ps2_u128 v;

    Vector() { v = vec_zero(); }
};

class Sphere {
public:
    s32 kind;           /* 0x00 */
    Vector center;      /* 0x10 */
    f32 radius;         /* 0x20 */

    Sphere() : kind(SPHERE) {
        radius = 0.0f;
    }
    void set(ps2_u128 to, f32 size) {
        center.v = to;
        radius = size;
    }
};

/* The part of a SphereQuery that is ready before its sphere is. */
class SphereQueryBase : public Query {
public:
    SphereQueryBase() : Query(av1_g_0042c7f0, av1_g_0042c7f4, av1_g_0042c7f8, av1_g_0042c7fc) {
        only = 0;
        has_mesh = 0;
        table = PS2_ADDR(av1_g_00408cf0);
    }
};

class SphereQuery : public SphereQueryBase {
public:
    Sphere sphere;      /* 0x60 */

    Sphere &shape() { return sphere; }
    SphereQuery() {
        set_mesh(PS2_ADDR(&sphere));
        count();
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

#define IDS(list) ((s32 *)PS2_PTR((list)->ids))

/* Notes every object that was met, as far as there is room. */
static __inline__ void ids_collect(IdList *list, const ContactList *contacts) {
    const Contact *contact;
    const Place *place;
    if (contacts == 0) {
        return;
    }
    for (contact = (const Contact *)PS2_PTR(contacts->first); contact != 0; contact = (const Contact *)PS2_PTR(contact->next)) {
        for (place = (const Place *)PS2_PTR(contact->places); place != 0; place = (const Place *)PS2_PTR(place->next)) {
            if (list->count >= list->capacity) {
                return;
            }
            IDS(list)[list->count++] = place->object;
        }
    }
}

/* The model that is shown at a distance. */
static __inline__ const Model *node_model(const Node *node, f32 distance) {
    if (!(node->more_flags & NODE_HAS_SET)) return (const Model *)PS2_PTR(node->shown);
    {
        const ModelSet *set = (const ModelSet *)PS2_PTR(node->shown);
        if (distance < set->ranges[0]) return (const Model *)PS2_PTR(set->near);
        if (distance < set->ranges[1]) return (const Model *)PS2_PTR(set->far);
        return (const Model *)PS2_PTR(set->last);
    }
}

static __inline__ ps2_u128 vector(f32 x, f32 y, f32 z) {
    ps2_u128 v;
    PS2_MMI_PEXTLW_NV(v, z, x);
    PS2_MMI_PEXTLW_NV(v, y, v);
    return v;
}

static __inline__ ps2_u128 transformed(const Vec3 *v, const Matrix *by) {
    return vector(v->x * by->right[0] + v->y * by->up[0] + v->z * by->at[0] + by->position[0],
                  v->x * by->right[1] + v->y * by->up[1] + v->z * by->at[1] + by->position[1],
                  v->x * by->right[2] + v->y * by->up[2] + v->z * by->at[2] + by->position[2]);
}

static __inline__ void shown_measure(const Shown *self, Node *node) {
    const Virtual *v = &((const ShownTable *)PS2_PTR(self->table))->measure;
    PS2_CALLFN(void, (s32, Node *), v->call)(PS2_ADDR(self) + v->adjust, node);
}

/* Works out where the bounds of a node are. */
static __inline__ void node_measure(Node *node) {
    if (node->flags & NODE_MEASURED_BY_SHOWN) {
        shown_measure((const Shown *)PS2_PTR(node->shown), node);
    } else {
        const Model *model = node_model(node, 0.0f);
        if (model != 0) {
            node->centre = transformed(&model->centre, &node->matrix);
            node->min = node->centre.minus(node->radius);
            node->max = node->centre.plus(node->radius);
        }
    }
}

/* The same as vec_x, for a number that is an angle. */
static __inline__ f32 pitch_of(ps2_u128 v) {
    f32 f;
    PS2_MMI_W0_MOVE_NV(f, v);
    return f;
}
static __inline__ void sine_cosine(f32 angle, f32 *sine, f32 *cosine) {
    PS2_VU0J_MICRO2(*sine, *cosine, 0xd0, angle);
}
/* The rotation for a pitch about x, a heading about y and a bank about z. */
inline void Axes::rotate(ps2_u128 angles) {
    f32 sx, cx, sy, cy, sz, cz;
    sine_cosine(pitch_of(angles), &sx, &cx);
    sine_cosine(vec_y(angles), &sy, &cy);
    sine_cosine(vec_z(angles), &sz, &cz);
    m[0][0] = cy * cz;
    m[0][1] = sz;
    m[0][2] = -sy * cz;
    m[1][0] = -cx * cy * sz + sx * sy;
    m[1][1] = cx * cz;
    m[1][2] = cx * sy * sz + sx * cy;
    m[2][0] = sx * cy * sz + cx * sy;
    m[2][1] = -sx * cz;
    m[2][2] = -sx * sy * sz + cx * cy;
}

static __inline__ ps2_u128 add(const ps2_u128 &a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(add, xyzw, r, a, b);
    return r;
}
static __inline__ ps2_u128 sub(const ps2_u128 &a, ps2_u128 b) {
    ps2_u128 r;
    PS2_VU0J_V3(sub, xyzw, r, a, b);
    return r;
}
static __inline__ ps2_u128 scaled(ps2_u128 v, f32 s) {
    ps2_u128 k, r;
    PS2_VU0J_QMTC2(k, s);
    PS2_VU0J_VBC(mul, x, xyzw, r, v, k);
    return r;
}
static __inline__ f32 length_squared(ps2_u128 v) {
    ps2_u128 sum;
    f32 f;
    PS2_VU0J_ONE(sum);
    PS2_VU0J_SQR(v, v);
    PS2_VU0J_ADDAY_MADDZK(sum, v);
    PS2_VU0J_QMFC2(f, sum);
    return f;
}
static __inline__ ps2_u128 turned(ps2_u128 v, const Axes *by) {
    f32 x = vec_x(v), y = vec_y(v), z = vec_z(v);
    return vector(x * by->m[0][0] + y * by->m[1][0] + z * by->m[2][0],
                  x * by->m[0][1] + y * by->m[1][1] + z * by->m[2][1],
                  x * by->m[0][2] + y * by->m[1][2] + z * by->m[2][2]);
}

/* A matrix that turns, and does not move. */
static __inline__ void matrix_set(Matrix *to, const Axes &from) {
    to->right[0] = from.m[0][0];
    to->right[1] = from.m[0][1];
    to->right[2] = from.m[0][2];
    to->right[3] = 0.0f;
    to->up[0] = from.m[1][0];
    to->up[1] = from.m[1][1];
    to->up[2] = from.m[1][2];
    to->up[3] = 0.0f;
    to->at[0] = from.m[2][0];
    to->at[1] = from.m[2][1];
    to->at[2] = from.m[2][2];
    to->at[3] = 0.0f;
    to->position[0] = 0.0f;
    to->position[1] = 0.0f;
    to->position[2] = 0.0f;
    to->position[3] = 1.0f;
}
static __inline__ void matrix_move(Matrix *to, ps2_u128 position) {
    PS2_MMI_SW_W0(&to->position[0], position);
    to->position[1] = vec_y(position);
    to->position[2] = vec_z(position);
}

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
/* How fast the end of a rope moves. */
static __inline__ ps2_u128 rope_speed(const Rope *rope) {
    if (division_overflows(1.0f, rope->step)) return ((const Motion *)PS2_PTR(rope->links))->speed;
    const f32 rate = 1.0f / rope->step;
    return scaled(sub(((const Ends *)PS2_PTR(rope->joints))->position, ((const Motion *)PS2_PTR(rope->links))->before), rate);
}
#define ROPE(self) ((const Rope *)PS2_PTR(((const Trail *)PS2_PTR((self)->trail))->rope))

/* Places what is held in the hand of its holder; 0 when it can not be. */
extern "C" s32 func_0014FE20(Held *self, Holder *holder, s32 kind, Axes *turn, Axes *shown, ps2_u128 *place, s16 look, u8 *met) {
    s32 has_skeleton = HOLDER_MODEL(holder)->skeleton != 0;
    u8 part;
    if (av1_fn_0014fc88(self, holder)) return 0;
    if (has_skeleton) {
        *place = av1_fn_00151438(self, holder, kind, &part);
        if (!av1_fn_001514b0(self, holder, part)) return 0;
    } else {
        *place = holder->position;
    }
    if (POSE(self)->flags & GROWS_BY_PART) {
        POSE(self)->scale += POSE(self)->scale * POSE(self)->growth * CLOCK->step;
    } else {
        POSE(self)->scale += POSE(self)->growth * CLOCK->step;
    }
    if (!(POSE(self)->flags & MAY_EXCEED)) {
        if (POSE(self)->scale > 1.0f) POSE(self)->scale = 1.0f;
    }
    Axes own;
    own.set_identity();
    if (length_squared(POSE(self)->angles) > 0.0f) own.rotate(POSE(self)->angles);
    if (has_skeleton && POSE(self)->kind != WHIP && POSE(self)->kind != LASSO) {
        Axes hand;
        av1_fn_002dd030(holder, part, &hand);
        av1_fn_00331a78(&hand);
        turn->copy(hand.times(holder->axes));
    } else {
        turn->copy(holder->axes);
    }
    HeldModel *model = MODEL(self);
    matrix_set(&model->node.matrix, own.multiplied(turn->scaled(POSE(self)->scale)));
    shown->copy(own.multiplied(*turn));
    matrix_move(&MODEL(self)->node.matrix, add(*place, turned(POSE(self)->offset, turn)));
    if (POSE(self)->has_bounds) node_measure(&MODEL(self)->node);
    if (self->trail != 0) {
        if (POSE(self)->kind == WHIP || POSE(self)->kind == LASSO) {
            const Rope *rope = ROPE(self);
            s32 last = rope->count - 1;
            SphereQuery query;
            query.shape().set(scaled(add(rope->position(last), rope->position(last - 1)), 0.5f), (rope->radius(last) + rope->radius(last - 1)) * 0.65f);
            query.filter.hits_any.set(av1_g_0042c720);
            arena_reset(ARENA());
            if (game_find(GAME(), &query) != 0) {
                *met = 1;
                if (POSE(self)->kind == LASSO) av1_fn_002c3b48(av1_g_004442a8, 0x800e8, 0, 0);
            }
            av1_fn_0020cee0(&query, 2);
        }
        if (self->swings) self->swing = rope_speed(ROPE(self));
        av1_fn_002db9c0(self->trail, CLOCK->step);
        if (av1_fn_0029f7c0(0, 0x10)) av1_fn_0029f830(0, 0);
        ps2_u128 low, high;
        av1_fn_002dba68(self->trail, &low, &high, 0);
        {
            BoxQuery query;
            query.box.set(low, high);
            arena_reset(ARENA());
            query.filter.skips_any = FLAGS(av1_g_0042c678) | FLAGS(av1_g_0042c6e8) | FLAGS(av1_g_0042c6f0) | FLAGS(av1_g_0042c708) | FLAGS(av1_g_0042c720);
            IdBuffer found;
            ids_collect(&found, (const ContactList *)PS2_PTR(game_find(GAME(), &query)));
            av1_fn_002db9f8(self->trail, &found);
            if (self->trail_is_new) {
                av1_fn_002db8b8(self->trail);
                self->trail_is_new = 0;
            }
            av1_fn_0020f148(&query, 2);
        }
    }
    if (MODEL(self)->object != 0) {
        if (POSE(self)->flags & TAKES_KIND) {
            MODEL(self)->kind = HOLDER_MODEL(holder)->kind;
            av1_fn_002c2410(MODEL(self)->object, 0, 1);
        } else {
            av1_fn_002c2410(MODEL(self)->object, look, 1);
        }
    }
    return 1;
}
