#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern "C" {
extern s32 av1_g_0042861c; /* Game */
extern s32 av1_g_00428724; /* Arena for the shapes of a search */
extern u8 av1_g_003ff560[]; /* ShapeTable of BoxQuery */
extern u8 av1_g_00408d90[]; /* BlockTable of ContactList */
extern u8 av1_g_00408e80[]; /* table of Probe */
extern u8 av1_g_0040ee38[]; /* ShapeTable of Query */
extern u8 av1_g_004144b8[]; /* ShapeTable of Shape */
extern const s32 av1_g_0042c670;
extern const s32 av1_g_0042c678;
extern const s32 av1_g_0042c688;
extern const s32 av1_g_0042c6c8;
extern const s32 av1_g_0042c7c0;
extern const s32 av1_g_0042c7c4;
extern const s32 av1_g_0042c7c8;
extern const s32 av1_g_0042c7cc;
extern s32 av1_fn_0021d158(s32 size); /* operator new */
extern void av1_fn_0020c258(void *block, void *arena);
extern void av1_fn_0020f148(void *query, s32 how); /* destroys a Query */
extern void av1_fn_00220980(s32 id);
extern void av1_fn_00220ae0(s32 id);
extern void av1_fn_00233d58(void *game, s32 contacts, void *arena, void *query);
extern s32 av1_fn_002347e8(s32 arena, void *object, s32 a2);
extern void av1_fn_002dd948(void *self, s32 a1);
extern s32 av1_fn_002ddd98(void *self, void *min, void *max);
extern void av1_fn_002dde58(void *self, void *ids);
extern void av1_fn_002efc60(void *self);
void func_002EEB20(void *object, s32 a1);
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

typedef struct {
    u8 pad_00[0x120];
    Virtual unk_120;
} ObjectTable;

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
    u8 pad_00[0x30];
    s32 table;          /* 0x30: ObjectTable */
    u8 pad_34[0x158];
    Flags flags;        /* 0x18c */
} Object;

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
    Vec3 operator=(ps2_u128 v);
};

enum { MAX_IDS = 50, BOX = 3 };

typedef struct {
    u8 pad_00[0x24];
    s32 count;          /* 0x24 */
    u8 pad_28[4];
    s32 items;          /* 0x2c */
} Group;

typedef struct {
    s32 unk_00;
    s32 count;          /* 0x04 */
    s32 capacity;       /* 0x08 */
    s32 ids;            /* 0x0c */
} IdList;


#define SKIPPED (*(const Flags *)(const void *)&av1_g_0042c678)
#define SCOPE(address) ((ArenaScope *)PS2_PTR(address))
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

/* A shape that is used to search with. */
class SearchShape : public Shape {
public:
    SearchShape() : Shape(av1_g_0042c7c0, av1_g_0042c7c4, av1_g_0042c7c8, av1_g_0042c7cc) {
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

class BoxQuery : public Query {
public:
    Box box;            /* 0x5c */

    BoxQuery() {
        table = PS2_ADDR(av1_g_003ff560);
        box.start();
        only = 0;
        has_mesh = 0;
        set_mesh(PS2_ADDR(&box));
        count();
    }
};

/* Searches as an object does. */
static __inline__ void query_set_object(Query *q, Object *object) {
    if (q->owns_group) {
        scope_close(&q->scope);
        if (q->group != 0) {
            block_delete((Block *)PS2_PTR(q->group));
        }
    }
    if (q->has_mesh) {
        q->is_mesh = 0;
        q->only = PS2_ADDR(object);
    }
    if (object == 0) {
        q->group = 0;
        q->owns_group = 0;
    } else {
        q->group = av1_fn_002347e8(av1_g_00428724, object, 0);
        q->owns_group = 1;
        scope_open(&q->scope, (Arena *)PS2_PTR(av1_g_00428724));
    }
}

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

static __inline__ void ids_construct(IdList *list, s32 capacity, s32 *ids) {
    list->capacity = capacity;
    list->ids = PS2_ADDR(ids);
    list->count = 0;
}

static __inline__ s32 object_unk_120(Object *self) {
    const Virtual *v = &((const ObjectTable *)PS2_PTR(self->table))->unk_120;
    return PS2_CALLFN(s32, (s32), v->call)(PS2_ADDR(self) + v->adjust);
}

/* Finds what is inside the box of an object and tells it. */
void func_002EEB20(void *object, s32 a1) {
    Object *self = (Object *)object;
    struct {
        IdList list;
        s32 ids[MAX_IDS];
    } found;
    ps2_u128 min, max;
    av1_fn_00220980(0x1b);
    ids_construct(&found.list, MAX_IDS, found.ids);
    if (av1_fn_002ddd98(self, &min, &max)) {
        arena_reset(ARENA());
        BoxQuery query;
        query.box.set(min, max);
        query.filter.skips_any = SKIPPED | self->flags;
        query_set_object(&query, self);
        s32 contacts = game_find(GAME(), &query);
        ids_collect(&found.list, (const ContactList *)PS2_PTR(contacts));
        av1_fn_0020f148(&query, 2);
    }
    av1_fn_002dde58(self, &found.list);
    av1_fn_00220ae0(0x1b);
    av1_fn_002dd948(self, a1);
    if (object_unk_120(self)) {
        av1_fn_002efc60(self);
    }
}
