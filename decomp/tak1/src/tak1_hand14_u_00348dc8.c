#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

/* A virtual function, as the game's compiler stores it. */
typedef struct { s16 this_offset; s16 index; s32 function; } Method;

/* Growable array of 32-bit words. */
typedef struct {
    s32 data;
    s32 count;
    s32 capacity;
    s32 grow;
    u8 zero_free;       /* 0x10: clear slots that become unused */
} WordArray;

/* List of pointers; owned entries are deleted with it. */
typedef struct {
    s32 array;          /* WordArray * */
    s32 owns;
} PtrList;

/* Hands out nodes from chunks of memory. */
typedef struct {
    s32 free;           /* linked through the first word of a node */
    s32 per_chunk;
    s32 chunks;         /* WordArray * */
    s32 pad0c;
} Pool;

typedef struct {
    u8 pad00[0x34];
    s32 prev;           /* 0x34 */
    s32 next;           /* 0x38 */
    s32 methods;        /* 0x3c */
} Link;

typedef struct {
    s32 first;
    s32 last;
    u8 owns;
    s32 count;
} LinkList;

typedef struct {
    u8 pad00[0xb0];
    s32 methods;        /* 0xb0 */
    u8 padb4[4];
} Clock;

typedef struct {
    u8 pad000[0xc8];
    Clock clock;        /* 0x0c8 */
    s32 active;         /* 0x180 */
    PtrList actors;     /* 0x184: entries with a virtual destructor */
    PtrList nodes;      /* 0x18c */
    Pool pools[2];      /* 0x194 */
    Pool node_pool;     /* 0x1b4 */
    LinkList effects;   /* 0x1c4 */
} Registry;

extern void av1_fn_0021d2b8(s32 block);
extern void av1_fn_0021d348(s32 block);
extern void av1_fn_00380e38(s32 to, s32 value, s32 size);
extern void av1_fn_00349280(void *self);
extern void av1_fn_0034dd20(void *clock, s32 flags);
extern void av1_fn_0034b8e0(void *self, s32 flags);
extern const u8 av1_g_00419df8[]; /* methods of Clock */

#define ARRAY(list) ((WordArray *)PS2_PTR((list)->array))
#define LINK(p) ((Link *)PS2_PTR(p))
#define CALL(ret, args, object, methods, i) \
    PS2_CALLFN(ret, args, ((const Method *)PS2_PTR(methods))[i].function)((u8 *)PS2_PTR(object) + ((const Method *)PS2_PTR(methods))[i].this_offset

static __inline__ s32 word_count(const WordArray *array) { return array->count; }
/* A negative index means the last word, past the end means none. */
static __inline__ s32 *word_at(const WordArray *array, s32 i) {
    if (i < 0) {
        i = array->count - 1;
    } else if (i >= array->count) {
        return 0;
    }
    return &((s32 *)PS2_PTR(array->data))[i];
}
static __inline__ void clear_words(WordArray *array) {
    if (array->zero_free && array->data != 0) av1_fn_00380e38(array->data, 0, array->capacity * 4);
    array->count = 0;
}
static __inline__ void delete_node(s32 node) {
    if (node != 0) av1_fn_0021d2b8(node);
}
static __inline__ void delete_actor(s32 actor) {
    if (actor != 0) CALL(void, (void *, s32), actor, ((const s32 *)PS2_PTR(actor))[0x64 / 4], 4), 3);
}
static __inline__ void empty_nodes(PtrList *list) {
    if (list->owns) {
        u32 i, count = word_count(ARRAY(list));
        for (i = 0; i < count; i++) delete_node(*word_at(ARRAY(list), i));
    }
    clear_words(ARRAY(list));
}
static __inline__ void empty_actors(PtrList *list) {
    if (list->owns) {
        u32 i, count = word_count(ARRAY(list));
        for (i = 0; i < count; i++) delete_actor(*word_at(ARRAY(list), i));
    }
    clear_words(ARRAY(list));
}
static __inline__ void remove_link(LinkList *list, Link *link) {
    if (list->first == PS2_ADDR(link)) {
        list->first = link->next;
    } else {
        LINK(link->prev)->next = link->next;
    }
    if (list->last == PS2_ADDR(link)) {
        list->last = link->prev;
    } else {
        LINK(link->next)->prev = link->prev;
    }
    if (list->owns) {
        if (link != 0) CALL(void, (void *, s32), PS2_ADDR(link), link->methods, 5), 3);
    } else {
        link->prev = 0;
        link->next = 0;
    }
    list->count--;
}
static __inline__ s32 *nth_word(const WordArray *array, s32 i) { return &((s32 *)PS2_PTR(array->data))[i]; }
static __inline__ void delete_array(WordArray *array) {
    if (array != 0) {
        if (array->data != 0) av1_fn_0021d2b8(array->data);
        av1_fn_0021d2b8(PS2_ADDR(array));
    }
}
static __inline__ void empty_links(LinkList *list) {
    if (list->owns) {
        while (list->first != 0) remove_link(list, LINK(list->first));
    }
}
static __inline__ void free_pool(Pool *pool) {
    if (pool->chunks != 0) {
        s32 i, count = ((WordArray *)PS2_PTR(pool->chunks))->count;
        for (i = 0; i < count; i++) {
            s32 chunk = *nth_word((const WordArray *)PS2_PTR(pool->chunks), i);
            if (chunk != 0) av1_fn_0021d348(chunk);
        }
        delete_array((WordArray *)PS2_PTR(pool->chunks));
        pool->chunks = 0;
    }
}
static __inline__ void destroy_nodes(PtrList *list) {
    empty_nodes(list);
    delete_array(ARRAY(list));
}
static __inline__ void destroy_actors(PtrList *list) {
    empty_actors(list);
    delete_array(ARRAY(list));
}
static __inline__ void destroy_clock(Clock *clock) {
    clock->methods = PS2_ADDR(av1_g_00419df8);
    av1_fn_0034dd20(clock, 2);
}

/* Destroys the registry with everything it still holds. */
void func_00348DC8(Registry *self, s32 flags) {
    av1_fn_00349280(self);
    empty_links(&self->effects);
    free_pool(&self->node_pool);
    free_pool(&self->pools[1]);
    free_pool(&self->pools[0]);
    destroy_nodes(&self->nodes);
    destroy_actors(&self->actors);
    destroy_clock(&self->clock);
    av1_fn_0034b8e0(self, 2);
    if (flags & 1) av1_fn_0021d2b8(PS2_ADDR(self));
}
