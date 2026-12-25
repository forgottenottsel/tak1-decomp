#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

typedef struct {
    u8 pad00[0x10];
    u32 groups;       /* 0x10: groups this shape belongs to */
    u32 hits_any;     /* 0x14 */
    u32 hits_not;     /* 0x18 */
    u32 skips_any;    /* 0x1c */
    u32 skips_not;    /* 0x20 */
    s32 is_mesh;      /* 0x24 */
} Shape;

typedef struct { u8 yes; } Answer;
typedef struct { u8 pad00[8]; s16 delta; s16 pad0a; s32 destroy; } ContactVtbl;

#define NO_BLOCK 0xffffffffU
/* An arena hands out blocks one after the other. Blocks find their neighbours by offset from its memory. */
typedef struct { s32 memory; u8 pad04[8]; u32 used; u32 last; } Arena;

typedef struct {
    s32 arena;        /* 0x00: 0 when it came from the heap */
    u32 previous;     /* 0x04 */
    u32 next;         /* 0x08 */
    u32 end;          /* 0x0c */
    s32 vtable;
    u8 pad14[0xc];
    s32 first;
    s32 second;
    s32 point_count;  /* 0x28 */
} Contact;

extern s32 av1_fn_00234df8(const void *first, const void *second, void *contact, s32 arena);
extern s32 av1_fn_00236340(const void *mesh, const void *other, s32 swapped, void *contact, s32 arena);
extern s32 av1_fn_00238b80(const void *first, const void *second, void *contact, s32 arena);

/* Whether a shape reacts to the groups another one belongs to. */
static __inline__ u8 shape_accepts(const Shape *shape, const Shape *other) {
    Answer accepts;
    accepts.yes = 0;
    if ((shape->hits_any & other->groups) || (shape->hits_not & ~other->groups)) {
        if (!(shape->skips_any & other->groups) && !(shape->skips_not & ~other->groups)) accepts.yes = 1;
    }
    return accepts.yes;
}

static __inline__ Contact *block_before(const Arena *arena, const Contact *block) { return (Contact *)PS2_PTR(arena->memory + block->previous); }
static __inline__ Contact *block_after(const Arena *arena, const Contact *block) { return (Contact *)PS2_PTR(arena->memory + block->next); }

/* Gives a block back: the last one shortens the arena, any other is only unlinked. */
static __inline__ void arena_release(Arena *arena, const Contact *block) {
    if (block->end == arena->used) {
        u32 previous = block->previous;
        arena->last = previous;
        if (previous == NO_BLOCK) {
            arena->used = 0;
        } else {
            Contact *last = (Contact *)PS2_PTR(arena->memory + previous);
            arena->used = last->end;
            last->next = arena->used;
        }
    } else {
        block_after(arena, block)->previous = block->previous;
        if (block->previous != NO_BLOCK) block_before(arena, block)->next = block->next;
    }
}

static __inline__ void contact_destroy(Contact *contact, s32 how) {
    const ContactVtbl *vtable = (const ContactVtbl *)PS2_PTR(contact->vtable);
    PS2_CALLFN(void, (void *, s32), vtable->destroy)((u8 *)contact + vtable->delta, how);
}
static __inline__ void contact_delete(Contact *contact) {
    if (contact->arena) {
        contact_destroy(contact, 2);
        arena_release((Arena *)PS2_PTR(contact->arena), contact);
    } else {
        contact_destroy(contact, 3);
    }
}

static __inline__ Contact *contact_at(s32 address) { return (Contact *)PS2_PTR(address); }

/* Tests two shapes that accept each other; returns their contact, or nothing if they do not touch. */
s32 func_00234B70(const Shape *first, const Shape *second, s32 arena) {
    s32 contact;
    s32 touching;

    if (first == second || !shape_accepts(first, second) || !shape_accepts(second, first)) return 0;
    contact = 0;
    switch ((u32)(first->is_mesh << 1 | second->is_mesh)) {
        case 0: touching = av1_fn_00234df8(first, second, &contact, arena); break;
        case 1: touching = av1_fn_00236340(second, first, 0, &contact, arena); break;
        case 2: touching = av1_fn_00236340(first, second, 1, &contact, arena); break;
        case 3: touching = av1_fn_00238b80(first, second, &contact, arena); break;
    }
    if (!contact) return 0;
    if (!touching || contact_at(contact)->point_count == 0) {
        contact_delete(contact_at(contact));
        return 0;
    }
    contact_at(contact)->first = PS2_ADDR(first);
    contact_at(contact)->second = PS2_ADDR(second);
    return contact;
}
