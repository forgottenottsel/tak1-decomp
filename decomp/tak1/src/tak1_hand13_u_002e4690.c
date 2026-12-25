#include "ps2_types.h"
#include "ps2_vu0_mmi.h"

extern void av1_fn_0020c258(void *, void *);
extern s32 av1_fn_002e4ae0(void *, s32, void *, void *);
extern s32 av1_fn_002e4ca0(void *, s32, void *, void *);
extern s32 av1_g_0042861c;

#define NO_BLOCK 0xffffffffU

typedef struct {
    s16 this_offset;
    s16 unk2;
    s32 call;
} Method;

typedef struct {
    u8 unk0[8];
    Method destroy;
} BlockMethods;

/* A block of a heap; the places of its neighbours and its end count from the start of the heap's memory. */
typedef struct {
    s32 heap;
    u32 previous;
    u32 next;
    u32 end;
    s32 vtable;
    u8 unk14[12];
} Block;

typedef struct {
    s32 memory;
    s32 unk4;
    s32 unk8;
    u32 used;
    u32 last;
    u32 size;
    u8 unk18[0x14];
    s32 newest;
} Heap;

/* Holds a block and gives it back when done; the holders of one heap form a list. */
typedef struct {
    s32 block;
    s32 older;
    s32 newer;
    u32 end;
    u32 start;
} Holder;

typedef struct {
    s32 unk0;
    Heap heap;
    s32 first_pool[0x414];
    s32 second_pool[1];
} Globals;

typedef struct {
    u8 unk0[0x100];
    Method ignores;     /* 0x100: nonzero if the body does not care about these contacts */
    Method touched;     /* 0x108 */
} BodyMethods;

typedef struct {
    u8 unk0[0x30];
    s32 vtable;
} Body;

typedef struct {
    s32 body;
    u8 unk4[0x10];
    s32 next;
} Link;

typedef struct {
    s32 first;
} LinkList;

#define LINK(address) ((const Link *)PS2_PTR(address))
#define BODY(address) ((Body *)PS2_PTR(address))
#define HEAP(address) ((Heap *)PS2_PTR(address))
#define HOLDER(address) ((Holder *)PS2_PTR(address))
#define BLOCK_AT(heap, place) ((Block *)PS2_PTR((heap)->memory + (place)))
#define GLOBALS ((Globals *)PS2_PTR(av1_g_0042861c))

static __inline__ void holder_clear(Holder *holder) {
    holder->block = 0;
    holder->older = 0;
    holder->newer = 0;
    holder->end = 0;
    holder->start = NO_BLOCK;
}

static __inline__ Block *heap_extend(Heap *heap, u32 size) {
    u32 start = heap->used;
    Block *block;
    if (start + size >= heap->size) return NULL;
    block = BLOCK_AT(heap, start);
    block->previous = heap->last;
    heap->last = heap->used;
    heap->used += size;
    block->next = heap->used;
    block->end = heap->used;
    return block;
}

static __inline__ void holder_take(Holder *holder, Heap *heap) {
    u32 start = heap->used;
    Block *block = heap_extend(heap, sizeof(Block));
    if (block) {
        av1_fn_0020c258(block, heap);
        holder->block = PS2_ADDR(block);
        holder->older = heap->newest;
        holder->newer = 0;
        holder->end = heap->used;
        holder->start = start;
        HOLDER(heap->newest)->newer = PS2_ADDR(holder);
        heap->newest = PS2_ADDR(holder);
    }
}

static __inline__ void block_destroy(Block *block) {
    const Method *destroy = &((const BlockMethods *)PS2_PTR(block->vtable))->destroy;
    PS2_CALLFN(void, (s32, s32), destroy->call)(PS2_ADDR(block) + destroy->this_offset, 2);
}

static __inline__ void heap_remove(Heap *heap, const Block *block) {
    if (block->end == heap->used) {
        heap->last = block->previous;
        if (heap->last == NO_BLOCK) {
            heap->used = 0;
        } else {
            Block *last = BLOCK_AT(heap, heap->last);
            heap->used = last->end;
            last->next = heap->used;
        }
    } else {
        BLOCK_AT(heap, block->next)->previous = block->previous;
        if (block->previous != NO_BLOCK) BLOCK_AT(heap, block->previous)->next = block->next;
    }
}

static __inline__ void holder_release(Holder *holder) {
    if (holder->block) {
        Heap *heap = HEAP(((Block *)PS2_PTR(holder->block))->heap);
        if (PS2_ADDR(holder) == heap->newest) heap->newest = holder->older;
        HOLDER(holder->older)->newer = holder->newer;
        if (holder->newer) HOLDER(holder->newer)->older = holder->older;
        block_destroy((Block *)PS2_PTR(holder->block));
        heap_remove(heap, (const Block *)PS2_PTR(holder->block));
        holder_clear(holder);
    }
}

/* Calls a method of a body; the arguments follow the body. */
#define BODY_CALL(ret, types, body, name) \
    PS2_CALLFN(ret, types, ((const BodyMethods *)PS2_PTR((body)->vtable))->name.call)
#define BODY_THIS(body, name) \
    ((u8 *)(body) + ((const BodyMethods *)PS2_PTR((body)->vtable))->name.this_offset)

static __inline__ void body_touched(Body *body, void *by, s32 contacts) {
    BODY_CALL(void, (void *, void *, s32), body, touched)(BODY_THIS(body, touched), by, contacts);
}

static __inline__ s32 body_ignores(Body *body, void *by, s32 contacts) {
    return BODY_CALL(s32, (void *, void *, s32), body, ignores)(BODY_THIS(body, ignores), by, contacts);
}

/* Hands out the contacts of a step: to each body those with either pool, and to each pair of bodies those between them. */
void func_002E4690(LinkList *self, s32 contacts) {
    Holder holder;
    const Link *link;
    const Link *other;

    holder_clear(&holder);
    holder_take(&holder, &GLOBALS->heap);
    for (link = LINK(self->first); link != 0; link = LINK(link->next)) {
        Body *body = BODY(link->body);
        s32 found = av1_fn_002e4ca0(self, contacts, body, GLOBALS->first_pool);

        if (found) {
            body_touched(body, GLOBALS->first_pool, found);
        }
        found = av1_fn_002e4ca0(self, contacts, body, GLOBALS->second_pool);
        if (found) {
            body_touched(body, GLOBALS->second_pool, found);
        }
        for (other = LINK(link->next); other != 0; other = LINK(other->next)) {
            Body *second = BODY(other->body);

            found = av1_fn_002e4ae0(self, contacts, body, second);
            if (found && !body_ignores(body, second, found) && !body_ignores(second, body, found)) {
                body_touched(body, second, found);
                body_touched(second, body, found);
            }
        }
    }
    holder_release(&holder);
    holder_release(&holder);
}
