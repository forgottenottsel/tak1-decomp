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
} Clock;

typedef struct { u8 pad00[0x20]; s32 methods; } Screen;

typedef struct {
    u8 pad000[0xc8];
    Clock clock;        /* 0x0c8 */
    s32 screen;         /* 0x17c */
    s32 active;         /* 0x180 */
    PtrList actors;     /* 0x184: entries with a virtual destructor */
    PtrList nodes;      /* 0x18c */
    Pool pools[2];      /* 0x194 */
    Pool node_pool;     /* 0x1b4 */
    LinkList effects;   /* 0x1c4 */
} Registry;

extern void av1_fn_0021d2b8(s32 block);
extern void av1_fn_00380e38(s32 to, s32 value, s32 size);
extern void av1_fn_0034df28(void *clock, f32 time);
extern void av1_fn_0034e128(void *clock);
extern s32 av1_fn_00350a68(void *effect);
extern s32 av1_fn_00350a78(void *effect);
extern void av1_fn_003509e0(void *effect);
extern void av1_fn_0034b7d0(void *self, s32 actor);
extern void av1_fn_00355660(void);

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
#define SCREEN(self) ((const Screen *)PS2_PTR((self)->screen))
static __inline__ void recycle_node(Registry *self, s32 node) {
    if (node != 0) {
        *(s32 *)PS2_PTR(node) = self->node_pool.free;
        self->node_pool.free = node;
    }
}

/* Sets both clocks back to zero and rewinds or removes the effects; unless `keep`, also forgets every entry. */
void func_00349470(Registry *self, s32 keep) {
    Link *effect;
    s32 i;

    av1_fn_0034df28(self, 0.0f);
    av1_fn_0034e128(self);
    av1_fn_0034df28(&self->clock, 0.0f);
    av1_fn_0034e128(&self->clock);
    effect = LINK(self->effects.first);
    while (effect != 0) {
        Link *next = LINK(effect->next);
        if (av1_fn_00350a68(effect) || av1_fn_00350a78(effect)) {
            remove_link(&self->effects, effect);
        } else {
            av1_fn_003509e0(effect);
        }
        effect = next;
    }
    if (!keep) {
        Link *first;
        while ((first = LINK(self->effects.first)) != 0) remove_link(&self->effects, first);
        for (i = 0; i < word_count(ARRAY(&self->nodes)); i++) recycle_node(self, *word_at(ARRAY(&self->nodes), i));
        empty_nodes(&self->nodes);
        for (i = 0; i < word_count(ARRAY(&self->actors)); i++) av1_fn_0034b7d0(self, *word_at(ARRAY(&self->actors), i));
        empty_actors(&self->actors);
        if (self->screen != 0) CALL(s32, (void *), self->screen, SCREEN(self)->methods, 17));
        av1_fn_00355660();
    }
    if (self->screen != 0) {
        CALL(s32, (void *, s32, f32), self->screen, SCREEN(self)->methods, 31), 1, 0.0f);
        if (self->screen != 0) CALL(void, (void *), self->screen, SCREEN(self)->methods, 10));
    }
}
