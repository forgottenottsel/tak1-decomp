#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern s32 av1_g_0042861c; /* Game */
extern u8 av1_g_00408cf0[]; /* ShapeTable of SphereQuery */
extern u8 av1_g_00408d90[]; /* BlockTable of ContactList */
extern u8 av1_g_00408e80[]; /* table of Probe */
extern u8 av1_g_0040ee38[]; /* ShapeTable of Query */
extern u8 av1_g_004144b8[]; /* ShapeTable of Shape */
extern const s32 av1_g_0042c670;
extern const s32 av1_g_0042c688;
extern const s32 av1_g_0042c6b0;
extern const s32 av1_g_0042c6c8;
extern const s32 av1_g_0042c7f0;
extern const s32 av1_g_0042c7f4;
extern const s32 av1_g_0042c7f8;
extern const s32 av1_g_0042c7fc;
extern s32 av1_g_0042c820[2]; /* Kind of an actor */
extern const s32 av1_g_0042c990[2]; /* Kind of the player */
extern void av1_fn_0020cee0(void *query, s32 how); /* destroys a SphereQuery */
extern s32 av1_fn_0021d158(s32 size); /* operator new */
extern void av1_fn_00233d58(void *game, s32 contacts, void *arena, void *query);
extern s32 av1_fn_002be098(void *script, void *args); /* the next argument, a number or an address */
extern f32 av1_fn_002be0f8(void *script, void *args); /* the next argument, a float */
extern void av1_fn_002dc8b8(void *object, f32 seconds);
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
    s32 flags;          /* 0x00 */
    u8 pad_04[0x264];
    s32 type;           /* 0x268 */
} Object;

/* A group of objects: those whose flags are `value` where `mask` is set. */
typedef struct {
    s32 value;          /* 0x00 */
    s32 mask;           /* 0x04 */
} Kind;

typedef struct {
    u8 pad_00[0x24];
    s32 object;         /* 0x24: Object */
    u8 pad_28[0x0c];
    s32 next;           /* 0x34: Contact */
} Contact;

typedef struct {
    Block block;        /* 0x00 */
    s32 first;          /* 0x20: Contact */
    u8 pad_24[0x0c];
} ContactList;

enum { SPHERE = 4, TYPE_9 = 9 };

typedef struct {
    u8 pad_00[0x24];
    s32 count;          /* 0x24 */
    u8 pad_28[4];
    s32 items;          /* 0x2c */
} Group;

#define GAME() ((Game *)PS2_PTR(av1_g_0042861c))
#define ARENA() (&GAME()->arena)
#define ACTOR_KIND ((const Kind *)(const void *)av1_g_0042c820)
#define PLAYER_KIND ((const Kind *)(const void *)av1_g_0042c990)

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

static __inline__ ps2_u128 vec_zero(void) {
    ps2_u128 v;
    PS2_MMI_ZERO_NV(v);
    return v;
}

/* A vector that may lie at any address. */
static __inline__ ps2_u128 vec_at(s32 address) {
    ps2_u128 v;
    PS2_MMI_LOAD_UNALIGNED(v, PS2_PTR(address));
    return v;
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
    SearchShape() : Shape(av1_g_0042c7f0, av1_g_0042c7f4, av1_g_0042c7f8, av1_g_0042c7fc) {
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

    Query() {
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
};

/* The part of a SphereQuery that is ready before its sphere is. */
class SphereQueryBase : public Query {
public:
    SphereQueryBase() {
        only = 0;
        has_mesh = 0;
        table = PS2_ADDR(av1_g_00408cf0);
    }
};

class SphereQuery : public SphereQueryBase {
public:
    Sphere sphere;      /* 0x60 */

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

/* Script call: calls 2dc8b8 on the players and the actors of type 9 inside a sphere, given by its radius and center. */
extern "C" void func_00172E28(void *script, void *args) {
    f32 radius = av1_fn_002be0f8(script, args);
    s32 center = av1_fn_002be098(script, args);
    SphereQuery query;
    ps2_u128 middle = vec_at(center);
    Sphere &sphere = query.sphere;
    sphere.center.v = middle;
    sphere.radius = radius;
    query.filter.hits_any.set(av1_g_0042c6b0);
    arena_reset(ARENA());
    s32 contacts = game_find(GAME(), &query);
    if (contacts != 0) {
        const Contact *contact;
        for (contact = (const Contact *)PS2_PTR(((const ContactList *)PS2_PTR(contacts))->first); contact != 0;
             contact = (const Contact *)PS2_PTR(contact->next)) {
            const Kind *player = PLAYER_KIND;
            const Kind *actor = ACTOR_KIND;
            Object *object = (Object *)PS2_PTR(contact->object);
            if ((object->flags & player->mask) == player->value ||
                ((object->flags & actor->mask) == actor->value && object->type == TYPE_9)) {
                av1_fn_002dc8b8(object, 0.0f);
            }
        }
    }
    av1_fn_0020cee0(&query, 2);
}
