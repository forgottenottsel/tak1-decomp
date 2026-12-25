#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_g_0042861c; /* Game */
extern u8 av1_g_0040f0a0[]; /* BlockTable of Contact */
extern const s32 av1_g_0042ad60; /* no result */
extern const s32 av1_g_0042ad64; /* result: the object changed */
extern const s32 av1_g_0042ad6c; /* result: stop */
extern s32 av1_fn_0021d158(s32 size); /* operator new */
extern s32 av1_fn_00234b70(void *object, void *other, void *arena);
extern void av1_fn_0020c258(void *block, void *arena);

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
    u8 bounds[0x1050];  /* 0x34: Object, touched last */
    u8 ground[4];       /* 0x1084: Object, touched in several places at once */
} Game;

/* Entry of an object on a list. */
typedef struct {
    s32 object;         /* 0x00: Object */
    u8 pad_04[0x10];
    s32 next;           /* 0x14: Link */
} Link;

typedef struct {
    s32 head;           /* 0x00: Link */
    s32 pool;           /* 0x04 */
    s32 unk_08, unk_0c;
} List;

typedef struct {
    u8 pad_00[0xf0];
    u8 pad_f0[8];
    Virtual touch;      /* 0xf8 */
} ObjectTable;

typedef struct {
    u8 pad_00[0x30];
    s32 table;          /* 0x30: ObjectTable */
} Object;

/* Place where two objects touch. */
typedef struct {
    u8 pad_00[0x2c];
    s32 owner;          /* 0x2c: Contact */
    s32 prev;           /* 0x30: Place */
    s32 next;           /* 0x34: Place */
} Place;

typedef struct {
    s32 first;          /* 0x00: Place */
} PlaceList;

/* Contact of two objects. */
typedef struct {
    Block block;        /* 0x00 */
    s32 first;          /* 0x20: Object */
    s32 second;         /* 0x24: Object */
    PlaceList places;   /* 0x28 */
    s32 owner;          /* 0x2c: ContactList */
    s32 prev;           /* 0x30: Contact */
    s32 next;           /* 0x34: Contact */
    s32 unk_38;
    u8 linked;          /* 0x3c */
} Contact;

typedef struct {
    u8 pad_00[0x20];
    s32 first;          /* 0x20: Contact */
} ContactList;

#define GAME() ((Game *)PS2_PTR(av1_g_0042861c))
#define ARENA() (&GAME()->arena)
#define SCOPE(address) ((ArenaScope *)PS2_PTR(address))
#define PLACE(address) ((Place *)PS2_PTR(address))
#define LINK(address) ((Link *)PS2_PTR(address))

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

static __inline__ Link *link_next(const List *list, const Link *link) {
    if (link != 0) {
        return LINK(link->next);
    }
    return LINK(list->head);
}

static __inline__ s32 object_touch(Object *self, void *other, Contact *contact, s32 changed) {
    const Virtual *v = &((const ObjectTable *)PS2_PTR(self->table))->touch;
    return PS2_CALLFN(s32, (s32, void *, s32, s32), v->call)(PS2_ADDR(self) + v->adjust, other, PS2_ADDR(contact), changed);
}

static __inline__ void contact_attach(Contact *contact, s32 owner, s32 prev, s32 next, s32 linked) {
    contact->owner = owner;
    contact->next = next;
    contact->prev = prev;
    contact->linked = linked;
}

/* Puts a contact in front. */
static __inline__ void contacts_add(ContactList *list, Contact *contact) {
    contact_attach(contact, PS2_ADDR(list), 0, list->first, 1);
    list->first = PS2_ADDR(contact);
}

static __inline__ void contact_construct(Contact *contact, s32 arena) {
    contact->block.arena = arena;
    contact->block.table = PS2_ADDR(av1_g_0040f0a0);
    contact->first = 0;
    contact->second = 0;
    contact->places.first = 0;
    contact->owner = 0;
    contact->prev = 0;
    contact->next = 0;
    contact->linked = 0;
}

/* Makes a contact in the arena, or on the heap without one. */
static __inline__ Contact *contact_new(Arena *arena) {
    if (arena != 0) {
        Contact *contact = (Contact *)PS2_PTR(arena_take(arena, sizeof(Contact)));
        if (contact != 0) {
            contact_construct(contact, PS2_ADDR(arena));
        }
        return contact;
    } else {
        Contact *contact = (Contact *)PS2_PTR(av1_fn_0021d158(sizeof(Contact)));
        contact_construct(contact, 0);
        return contact;
    }
}

static __inline__ void places_remove(PlaceList *list, Place *place) {
    if (place->prev != 0) {
        PLACE(place->prev)->next = place->next;
    } else {
        list->first = place->next;
    }
    if (place->next != 0) {
        PLACE(place->next)->prev = place->prev;
    }
}

static __inline__ void place_attach(Place *place, s32 owner, s32 prev, s32 next) {
    place->owner = owner;
    place->prev = prev;
    place->next = next;
}

/* Moves a place to the empty list of another contact. */
static __inline__ void places_move(PlaceList *list, Place *place, PlaceList *to, Contact *owner) {
    places_remove(list, place);
    place_attach(place, PS2_ADDR(owner), 0, 0);
    to->first = PS2_ADDR(place);
}

static __inline__ void contact_set_objects(Contact *contact, s32 first, s32 second) {
    contact->first = first;
    contact->second = second;
}

/* Splits the first place off into a contact of its own. Returns the contact itself when it has only one
   place or when there is no memory. */
static __inline__ Contact *contact_split(Contact *self, PlaceList *places) {
    Contact *part = self;
    if (PLACE(places->first)->next != 0) {
        part = contact_new(ARENA());
        if (part != 0) {
            places_move(places, PLACE(places->first), &part->places, part);
            contact_set_objects(part, self->first, self->second);
        } else {
            part = self;
        }
    }
    return part;
}

/* Lets an object touch those on a list after `link` (all when it is 0), then the ground and the bounds. */
s32 func_002E25E8(void *self, s32 *contacts, Object *object, List *list, Link *link) {
    ArenaScope scope;
    s32 result;
    Contact *contact;
    (void)self;
    scope_clear(&scope);
    result = av1_g_0042ad60;
    while ((link = link_next(list, link)) != 0) {
        Object *other = (Object *)PS2_PTR(link->object);
        contact = (Contact *)PS2_PTR(av1_fn_00234b70(object, other, ARENA()));
        if (contact != 0) {
            s32 mine, theirs;
            scope_open(&scope, ARENA());
            mine = object_touch(object, other, contact, 0);
            result |= mine;
            theirs = object_touch(other, object, contact, (mine & av1_g_0042ad64) != 0);
            arena_reset(ARENA());
            scope_close(&scope);
            result |= theirs;
            if (result & av1_g_0042ad6c) {
                scope_close(&scope);
                return result;
            }
            contacts_add((ContactList *)PS2_PTR(*contacts), contact);
        }
    }
    contact = (Contact *)PS2_PTR(av1_fn_00234b70(object, GAME()->ground, ARENA()));
    if (contact != 0) {
        PlaceList *places = &contact->places;
        if (places->first != 0) {
            Contact *part;
            do {
                part = contact_split(contact, places);
                scope_open(&scope, ARENA());
                result |= object_touch(object, GAME()->ground, part, 0);
                arena_reset(ARENA());
                scope_close(&scope);
                if (result & av1_g_0042ad6c) {
                    scope_close(&scope);
                    return result;
                }
                contacts_add((ContactList *)PS2_PTR(*contacts), part);
            } while (part != contact);
        }
    }
    contact = (Contact *)PS2_PTR(av1_fn_00234b70(object, GAME()->bounds, ARENA()));
    if (contact != 0) {
        scope_open(&scope, ARENA());
        result |= object_touch(object, GAME()->bounds, contact, 0);
        arena_reset(ARENA());
        scope_close(&scope);
        if (result & av1_g_0042ad6c) {
            scope_close(&scope);
            return result;
        }
        contacts_add((ContactList *)PS2_PTR(*contacts), contact);
    }
    scope_close(&scope);
    return result;
}
