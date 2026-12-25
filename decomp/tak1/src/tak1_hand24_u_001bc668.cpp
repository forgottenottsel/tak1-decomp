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
extern const s32 av1_g_0042c6a8;
extern const s32 av1_g_0042c6e8;
extern const s32 av1_g_0042c6f0;
extern s32 av1_gp_00421628; /* World */
extern f32 av1_g_0043f9c4[]; /* length of a frame */
extern const u8 av1_g_004258d0[]; /* "currentTime" */
extern const s32 av1_g_0042c6c8;
extern const s32 av1_g_0042c7c0;
extern const s32 av1_g_0042c7c4;
extern const s32 av1_g_0042c7c8;
extern const s32 av1_g_0042c7cc;
extern s32 av1_fn_0021d158(s32 size); /* operator new */
extern void av1_fn_0020c258(void *block, void *arena);
extern void av1_fn_0020f148(void *query, s32 how); /* destroys a Query */
extern void av1_fn_00233d58(void *game, s32 contacts, void *arena, void *query);
extern s32 av1_fn_002347e8(s32 arena, void *object, s32 a2);
extern void av1_fn_002dd948(void *self, s32 a1);
extern s32 av1_fn_002ddd98(void *self, void *min, void *max);
extern void av1_fn_002dde58(void *self, void *ids);
extern u32 av1_fn_00136bf0(void); /* Session */
extern void av1_fn_001be208(void *self, const void *name, f32 value, s32 a2);
extern void av1_fn_001c71e0(void *lock);
void func_001BC668(void *object);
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

enum { MAX_IDS = 50, BOX = 3 };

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

typedef struct {
    u8 pad_00[0x70];
    Virtual update;     /* 0x70 */
} MoverTable;

typedef struct {
    s32 unk_00;
    s32 table;          /* 0x04: MoverTable */
} Mover;

typedef struct {
    u8 pad_00[0xa8];
    Virtual move;       /* 0xa8 */
} ObjectTable;

typedef struct {
    u8 pad_0000[0x30];
    s32 table;          /* 0x0030: ObjectTable */
    u8 pad_0034[0x70];
    s32 node;           /* 0x00a4: Node */
    u8 pad_00a8[0x284];
    s32 state;          /* 0x032c */
    u8 pad_0330[0x50];
    bool unk_380;       /* 0x0380 */
    u8 pad_0381[0xa7];
    s32 mover;          /* 0x0428: Mover */
    u8 pad_042c[0x3a24];
    u8 lock[0x4e4];     /* 0x3e50 */
    f32 fade;           /* 0x4334 */
} Object;

typedef struct {
    s32 unk_00;
    s32 kind;           /* 0x04 */
} Level;

typedef struct {
    u8 pad_000[0x21c];
    s32 level;          /* 0x21c: Level */
} Session;

typedef struct {
    u8 pad_00[0x2c];
    s32 flags;          /* 0x2c */
} Options;

typedef struct {
    u8 pad_0000[0x51dc];
    s32 options;        /* 0x51dc: Options */
} World;

typedef struct {
    s32 unk_00;
    s32 count;          /* 0x04 */
    s32 capacity;       /* 0x08 */
    s32 ids;            /* 0x0c */
} IdList;


#define FLAGS(global) (*(const Flags *)(const void *)&(global))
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

/* The model that is shown from nearby. */
static __inline__ const Model *node_model(const Node *node) {
    const ModelSet *set;
    if (!(node->more_flags & NODE_HAS_SET)) return (const Model *)PS2_PTR(node->shown);
    set = (const ModelSet *)PS2_PTR(node->shown);
    if (set->ranges[0] > 0.0f) return (const Model *)PS2_PTR(set->near);
    if (set->ranges[1] > 0.0f) return (const Model *)PS2_PTR(set->far);
    return (const Model *)PS2_PTR(set->last);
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
        const Model *model = node_model(node);
        if (model != 0) {
            node->centre = transformed(&model->centre, &node->matrix);
            node->min = node->centre.minus(node->radius);
            node->max = node->centre.plus(node->radius);
        }
    }
}

static __inline__ void mover_update(Mover *self) {
    const Virtual *v = &((const MoverTable *)PS2_PTR(self->table))->update;
    PS2_CALLFN(void, (s32), v->call)(PS2_ADDR(self) + v->adjust);
}

static __inline__ void object_move(Object *self) {
    const Virtual *v = &((const ObjectTable *)PS2_PTR(self->table))->move;
    PS2_CALLFN(void, (s32), v->call)(PS2_ADDR(self) + v->adjust);
}

static __inline__ s32 level_kind(const Session *session) { return ((const Level *)PS2_PTR(session->level))->kind; }

static __inline__ s32 is_unlocked(const World *world) {
    return (((const Options *)PS2_PTR(world->options))->flags >> 11) & 1;
}

/* Moves an object for one frame, among the things inside its box. */
void func_001BC668(void *object) {
    Object *self = (Object *)object;
    struct {
        IdList list;
        s32 ids[MAX_IDS];
    } found;
    ps2_u128 min, max;
    mover_update((Mover *)PS2_PTR(self->mover));
    ids_construct(&found.list, MAX_IDS, found.ids);
    if (av1_fn_002ddd98(self, &min, &max)) {
        arena_reset(ARENA());
        BoxQuery query;
        query_set_object(&query, self);
        query.filter.skips_any = FLAGS(av1_g_0042c6e8) | FLAGS(av1_g_0042c6f0) | FLAGS(av1_g_0042c6a8) | FLAGS(av1_g_0042c678);
        query.box.set(min, max);
        s32 contacts = game_find(GAME(), &query);
        ids_collect(&found.list, (const ContactList *)PS2_PTR(contacts));
        av1_fn_0020f148(&query, 2);
    }
    av1_fn_002dde58(self, &found.list);
    if (level_kind((const Session *)PS2_PTR(av1_fn_00136bf0())) != 14 || self->state != 6) {
        av1_fn_001be208(self, av1_g_004258d0, av1_g_0043f9c4[0], 0);
    }
    if (self->fade > 0.0f) {
        self->unk_380 = true;
    }
    av1_fn_002dd948(self, self->unk_380);
    self->unk_380 = false;
    object_move(self);
    node_measure((Node *)PS2_PTR(self->node));
    if (!is_unlocked((const World *)PS2_PTR(av1_gp_00421628))) {
        av1_fn_001c71e0(self->lock);
    }
}
