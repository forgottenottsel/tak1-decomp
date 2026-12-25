#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern s32 av1_fn_00353ce0(s32 e);
extern s32 av1_fn_00353e68(s32 e);
extern s32 av1_fn_00385298(s32 a, s32 b);
extern void av1_fn_0034b7d0(void *self, s32 e);
extern void av1_fn_0021d2b8(s32 p);
extern void av1_fn_00380d34(s32 dst, s32 src, s32 len);
extern void av1_fn_00380e38(s32 dst, s32 val, s32 len);

/* Growable array of 32-bit words. */
typedef struct {
    s32 data;
    s32 count;
    s32 capacity;
    s32 grow;
    u8 zero_free; /* 0x10: clear slots that become unused */
} WordArray;

/* List of pointers; owned entries are deleted when they are removed. */
typedef struct {
    s32 array; /* WordArray * */
    s32 owns;
} PtrList;

typedef struct {
    u8 pad000[0x184];
    PtrList actors;  /* 0x184: entries with a virtual destructor */
    PtrList nodes;   /* 0x18c */
    u8 pad194[0x20];
    s32 free_nodes;  /* 0x1b4: linked through the first word of a node */
} Registry;

typedef struct {
    s16 delta;
    s16 index;
    s32 fn;
} VEntry;

#define ARRAY(list) ((WordArray *)PS2_PTR((list)->array))
#define VTABLE(o) ((VEntry *)PS2_PTR(*(s32 *)PS2_PTR((o) + 0x64)))
#define DELETE_ACTOR(o) PS2_CALLFN(void, (s32, s32), VTABLE(o)[4].fn)((o) + VTABLE(o)[4].delta, 3)

static __inline__ s32 word_count(WordArray *arr) { return arr->count; }

/* A negative index means the last word, past the end means none. */
static __inline__ s32 *word_at(WordArray *arr, s32 i) {
    if (i < 0) {
        i = arr->count - 1;
    } else if (i >= arr->count) {
        return 0;
    }
    return (s32 *)PS2_PTR(arr->data + i * 4);
}

static __inline__ void word_remove(WordArray *arr, s32 i) {
    s32 slot;
    s32 next;
    s32 tail;
    if (i >= 0) {
        if (i < arr->count) {
            goto in_range;
        }
        return;
    }
    i = arr->count - 1;
in_range:
    slot = arr->data + i * 4;
    next = i + 1;
    tail = arr->count - next;
    if (tail > 0) {
        av1_fn_00380d34(slot, slot + 4, tail * 4);
    }
    arr->count--;
    if (arr->zero_free) {
        av1_fn_00380e38(arr->data + arr->count * 4, 0, 4);
    }
}

static __inline__ void recycle_node(Registry *self, s32 node) {
    if (node != 0) {
        *(s32 *)PS2_PTR(node) = self->free_nodes;
        self->free_nodes = node;
    }
}

static __inline__ void remove_node(PtrList *list, s32 i) {
    if (list->owns) {
        s32 *slot = word_at(ARRAY(list), i);
        if (slot != 0 && *slot != 0) {
            av1_fn_0021d2b8(*slot);
        }
    }
    word_remove(ARRAY(list), i);
}

static __inline__ void remove_actor(PtrList *list, s32 i) {
    if (list->owns) {
        s32 *slot = word_at(ARRAY(list), i);
        if (slot != 0) {
            s32 actor = *slot;
            if (actor != 0) {
                DELETE_ACTOR(actor);
            }
        }
    }
    word_remove(ARRAY(list), i);
}

/* Removes the entry with the given name, looking at the nodes first and then at the actors. Returns 1 if found. */
s32 func_0034AB30(Registry *self, s32 name) {
    s32 i;

    for (i = 0; i < word_count(ARRAY(&self->nodes)); i++) {
        if (av1_fn_00385298(av1_fn_00353ce0(*word_at(ARRAY(&self->nodes), i)), name) == 0) {
            recycle_node(self, *word_at(ARRAY(&self->nodes), i));
            remove_node(&self->nodes, i);
            return 1;
        }
    }
    for (i = 0; i < word_count(ARRAY(&self->actors)); i++) {
        if (av1_fn_00385298(av1_fn_00353e68(*word_at(ARRAY(&self->actors), i)), name) == 0) {
            av1_fn_0034b7d0(self, *word_at(ARRAY(&self->actors), i));
            remove_actor(&self->actors, i);
            return 1;
        }
    }
    return 0;
}
